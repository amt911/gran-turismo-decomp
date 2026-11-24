// Main-session batch 977: drafts whose earlier versions mismatched the differential gate (or were skipped twice), rewritten
// from `tools.disasm` as structured C (named typed locals, `if`/loops, guest memory through the existing helpers). Each
// body's gate detail from `/home/andres/repos/gt-ops/drafts/fix_info.txt` is quoted above it, with the instruction the
// earlier draft read wrong. Not verified yet.
//
// 0x08B75710 is setjmp-shaped (0x08B7470C stores ra/sp/s0-s7 into the record at its sp, and the epilogue restores sp from
// the last call's v0) and is not drafted here.
// Delay slots are read as "before the branch / call". The callee-saved registers the original keeps a live value in are set
// where the asm sets them (a callee may read them) and put back at the end; `v0` ends as the asm leaves it on every path.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_977 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call with the argument registers the original sets before the `jal` (a0-a3, t0-t3 in order). Afterwards v0 / v1
// and a1 hold the callee's, as after the original's `jal`.
u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: the object's first word is its vtable, and the callee starts with v1 = it.
u32 call_object(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_keep(rt, ctx, ctx.gpr[2], arguments);
}
u8 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_byte(Runtime &rt, u32 address, u8 value) { rt.memory().store8(address, value); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// `seh rd, rt`: the low half sign-extended.
u32 sign_extend_half(u32 value) { return static_cast<u32>(static_cast<std::int16_t>(value & 0xFFFFu)); }

// s0-s7 and fp are callee-saved: the body sets them where the original does (a callee reads them from the caller's
// context) and the caller's values come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), fp_(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 fp_;
    u32 saved_[8];
};

// --- a message object assembled from an argument (a0 = destination, a1, a2 = signed count, a3 = pointer to the value) -----
// 0x0884F138: 0x0884D660(&temp, a1) fills a temporary; its word 0 must not be 0 (0x08A5BB7C reports it), 0x0884D3D8 answers
// the text buffer and 0x08A5B9EC releases the temporary. With a positive count the object at word(a3) is asked through its
// virtual +0xC for a sub-value that 0x08B7C830 copies 0x80 bytes of the text of. Without one, 0x08B85EB8(&a, text, &b) and
// 0x08A6D2D4(&c, &a) build a temporary string, assigned to a0 (0x08A5BAD8 unless a0 is the temporary itself) and released.
// Both paths end by handing the buffer at a0-0xC to 0x08B8542C when the header is not the static 0x08D74FD0 and
// 0x08B60804(buffer - 4, -1) did not answer positively; v0 is that last answer (or 0x08D74FD0 on the static path).
void release_message_buffer(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) {
        ctx.gpr[2] = 0x08D74FD0u;
        return;
    }
    const u32 answer = call_keep(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(answer) > 0) {
        ctx.gpr[2] = answer;
        return;
    }
    call_keep(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// --- a stream object's block set up from a record (a0 = this, a1 = the record) -----------------------------------------
// 0x08B40514: this's virtual +0x9C decides whether anything runs (a zero answer returns 0). The record's word goes to this
// +0x944; with its byte +4 set, this's word +0xB0 is asked through virtual +0x54 with (0x4E9B, 0, 1) and a negative answer
// returns 0, then this +0x990 is cleared (0x348 bytes), 0x20 bytes of the record from +5 go to this +0x998 and 0x200 bytes
// from +0x25 to this +0x9B8, and the record's halfword +0x22C goes to this +0xBCE behind a 1 at +0xBD0. Then this +0x12C is
// locked (0x08B344E0), 0x08B402E4(this, this + 0xBB8, -1, 1, 0) runs, it is unlocked (0x08B3457C), and the bytes +0xBA/+0xB6/
// +0xB7 are set with the word +0x93C cleared: v0 = 1.

// --- an object record rebuilt from a name (a0 = out, a1 = name, a2 = signed count, a3 = pointer to the source) -----------
// 0x08832E2C: with a positive count the object at word(a3) is asked through its virtual +0x3C (a missing object is reported
// by 0x08A5BB7C). 0x088297A8(&first, name), 0x088294D0(object) and 0x08A5B9EC(&first) answer a value that 0x0885EE58 turns
// into the record the 0x14C-byte block from 0x08B62344 copies. 0x088221F4(&second) answers an object that 0x08A52AB8(&first,
// object, block, -1, 0x08829350, 0) consumes; the result is assigned to a0 (0x08A5BAD8 unless a0 is the local) and both
// temporaries are released. v0 is the last of those releases.

// --- the entries of one vector released (a0 = this) ---------------------------------------------------------------------
// 0x088890AC: 0x088884D4(this) answers a signed count (a zero or negative one returns it). For each index the object is
// asked through virtual +0x28 with (this + 0, this, index): the word it leaves at this + 0 is asked through its virtual +0x30
// and released, and the object at this + 4 gets both its reference words +4 and +8 decremented (0x08B35254-style: at 1 the
// object's virtual +8 / +0xC run). Then the object is asked through virtual +0x30 with the same arguments and the same
// release repeats. v0 is the last call's answer.
u32 decrement_word(Runtime &rt, u32 address) {  // ll/sc: one thread, so the load and the store cannot interleave
    const u32 previous = word(rt, address);
    put(rt, address, previous - 1u);
    return previous;
}
void release_holder(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 object = word(rt, holder + 4u);
    if (object == 0u) return;
    if (decrement_word(rt, object + 4u) != 1u) return;
    call_object(rt, ctx, object, 8u, {object});
    if (decrement_word(rt, object + 8u) != 1u) return;
    call_object(rt, ctx, object, 0xCu, {object});
}
void release_index(Runtime &rt, AllegrexContext &ctx, u32 self, u32 holder, u32 index, u32 slot) {
    call_object(rt, ctx, self, slot, {holder, self, index});
    const u32 released = word(rt, holder);
    if (released != 0u) call_object(rt, ctx, released, 0x30u, {released});
    release_holder(rt, ctx, holder);
}
void func_088890AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const s32 count = static_cast<s32>(call_keep(rt, ctx, 0x088884D4u, {self}));
    if (count <= 0) return;
    const u32 total = static_cast<u32>(count);
    for (u32 index = 0u; index != total; ++index) {
        release_index(rt, ctx, self, frame.at(0u), index, 0x28u);
        release_index(rt, ctx, self, frame.at(0u), index, 0x30u);
    }
}

// --- 100 records copied from an array into this (a0 = this, a1 = the source) ---------------------------------------------
// 0x08817C2C: 0x08817988(this, source) and 0x08817960(this) prepare it, the source's word 0 goes to this's, and its word +4
// is a signed count. For each of 100 indices below that count the 0x94-byte record at source + 8 + index * 0x94 is copied to
// the local, and to this + 0x14 + word(this + 8) * 0x94; then 0x08B89DD4(this + 4, 1) runs. v0 = source + 8 + 0x94 * 100.
void func_08817C2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0xC0u);
    const u32 local = frame.at(4u);
    call_keep(rt, ctx, 0x08817988u, {self, source});
    call_keep(rt, ctx, 0x08817960u, {self});
    put(rt, self, word(rt, source));
    const s32 count = static_cast<s32>(word(rt, source + 4u));
    const u32 entries = source + 8u;
    for (u32 index = 0u; index != 0x64u; ++index) {
        if (static_cast<s32>(index) < count) {
            for (u32 byte = 0u; byte < 0x94u; ++byte) {
                put_byte(rt, local + byte, byte_at(rt, entries + index * 0x94u + byte));
            }
            const u32 target = self + 4u + word(rt, self + 8u) * 0x94u + 0x10u;
            for (u32 byte = 0u; byte < 0x94u; ++byte) put_byte(rt, target + byte, byte_at(rt, local + byte));
            call_keep(rt, ctx, 0x08B89DD4u, {self + 4u, 1u});
        }
    }
    ctx.gpr[2] = entries + 0x94u * 0x64u;
}

// --- a stream object torn down (a0 = this with words +0 and +4) ---------------------------------------------------------
// 0x088E60B4: this's two members have their +0xC4 locks released, 0x088ECA80(word 0) answers the state object (nothing more
// happens when it is 0). A zero byte at its +8 goes to 0x088ECA54; otherwise 0x088ECA38 decides (non-zero skips the virtual)
// and word(this)'s virtual +0x54 runs with (word(this), state, &a, &b); a non-zero answer is kept and, when word(object)+0x548
// is -1 or differs from +0x54C, 0x088EE154(object) runs. With word(object)+0xB4 set a record is built at this frame
// ({a, b}, word(state + 4), -1, state's word 0 or the answer, word(object)+0xC0) and handed either to 0x088EDD5C(object,
// answer, &record) or to that +0xB4 virtual with (0, &record, word(object)+0xBC). 0x088ECAA4(word(this)) always follows, then
// both +0xC4 locks are released: v0 is the last release's answer.

// --- a 0x08C70FE8-family virtual update (see the note on the family below) ------------------------------------------------
// 0x08C70314(&guard, this) fills a local {byte valid, this}; when the byte is set, the object derived from this's vptr
// (this + word(vptr - 0xC)) hands its word +0x80 to the virtual with (host, &{count, empty}, derived, the signed byte at
// +0x74, the argument[, the second argument]), where count = derived + 0x78 and empty = count < 1; the byte at +0x75 makes
// 0x08C5477C(derived, 0x20) fill +0x74 once. A nonzero v1 from the virtual sets bit 0 of the derived object's flags at +0x14
// (0x08C54CFC). Then the derived object's flags at +0xC are tested for 0x2000: with it set, 0x08B62318 asks whether to go on
// and the object at +0x78 (if any) is asked with its virtual +0x18; -1 from that virtual sets the flags too. A missing host
// (word +0x80 is 0) goes to 0x08B5A9FC, which does not return. v0 = this on every exit that returns.
void update_through_vtable(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 argument, bool two_arguments,
                           u32 second) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    ctx.gpr[18] = self;      // s2
    if (two_arguments) {
        ctx.gpr[20] = argument;  // s4 = a2
        ctx.gpr[21] = second;    // s5 = a3
    } else {
        ctx.gpr[21] = argument;  // s5 = a1
    }
    call_keep(rt, ctx, 0x08C70314u, {frame.at(0x10u), self});
    if (byte_at(rt, frame.at(0x10u)) != 0u) {
        const u32 derived = self + word(rt, word(rt, self) - 0xCu);  // s0
        ctx.gpr[16] = derived;
        const u32 host = word(rt, derived + 0x80u);  // s1
        ctx.gpr[17] = host;
        if (host == 0u) {
            call_keep(rt, ctx, 0x08B5A9FCu, {});
            return;
        }
        const u32 count = word(rt, derived + 0x78u);  // s3
        ctx.gpr[19] = count;
        const u32 empty = count < 1u ? 1u : 0u;  // `sltiu` in the bnez's delay: s4, or s6 for the two-argument ones
        if (two_arguments) {
            ctx.gpr[22] = empty;
        } else {
            ctx.gpr[20] = empty;
        }
        if (byte_at(rt, derived + 0x75u) == 0u) {
            put_byte(rt, derived + 0x74u, static_cast<u8>(call_keep(rt, ctx, 0x08C5477Cu, {derived, 0x20u})));
            put_byte(rt, derived + 0x75u, 1u);
        }
        const u32 local = frame.at(8u);  // {word count; byte empty} handed to the virtual
        put(rt, local, count);
        put_byte(rt, local + 4u, static_cast<u8>(empty));
        const u32 first = static_cast<u32>(signed_byte_at(rt, derived + 0x74u));
        ctx.gpr[3] = word(rt, host);  // 0x08C71068: the callee starts with the vtable in v1
        const u32 function = word(rt, ctx.gpr[3] + slot);
        if (two_arguments) {
            call_keep(rt, ctx, function, {host, local, derived, first, argument, second});
        } else {
            call_keep(rt, ctx, function, {host, local, derived, first, argument});
        }
        put(rt, frame.at(0u), ctx.gpr[2]);
        put(rt, frame.at(0x20u), ctx.gpr[2]);
        put(rt, frame.at(0x24u), ctx.gpr[3]);
        put_byte(rt, frame.at(4u), static_cast<u8>(ctx.gpr[3]));
        if ((ctx.gpr[3] & 0xFFu) != 0u) {
            const u32 owner = self + word(rt, word(rt, self) - 0xCu);
            call_keep(rt, ctx, 0x08C54CFCu, {owner, word(rt, owner + 0x14u) | 1u});
        }
    }
    const u32 guard = word(rt, frame.at(0x14u));
    const u32 derived = guard + word(rt, word(rt, guard) - 0xCu);
    if ((word(rt, derived + 0xCu) & 0x2000u) == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    if (call_keep(rt, ctx, 0x08B62318u, {}) != 0u) {
        ctx.gpr[2] = self;
        return;
    }
    const u32 again = word(rt, frame.at(0x14u));
    const u32 inner = again + word(rt, word(rt, again) - 0xCu);
    const u32 held = word(rt, inner + 0x78u);
    if (held == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    const u32 answer = call_object(rt, ctx, held, 0x18u, {held});
    if (answer != 0xFFFFFFFFu) {
        ctx.gpr[2] = self;
        return;
    }
    const u32 object = word(rt, frame.at(0x14u));
    const u32 base = object + word(rt, word(rt, object) - 0xCu);
    call_keep(rt, ctx, 0x08C54CFCu, {base, word(rt, base + 0x14u) | 1u});
    ctx.gpr[2] = self;
}
// Five functions of this family (0x08C70FE8, 0x08C71544, 0x08C717C8, 0x08C71A7C, 0x08C71D00) hold the same body and differ
// in the vtable slot (0x8, 0x18, 0x1C, 0x20, 0x24) and in the argument that reaches t0 (the caller's a1, masked to a byte for
// 0x08C70FE8) and t1 (the caller's a3 for the two-argument ones).
//
// Gate detail of the earlier drafts: `import replay: the decompiled run called StdioForUser::0xF78BA90A`, on all five. The
// virtual is called through `lw v1, 0(host); lw v0, slot(v1); jalr v0` (0x08C71068), so v1 holds the *vtable* when the
// callee starts; the drafts left the earlier call's v1 in it.
void func_08C70FE8(Runtime &rt, AllegrexContext &ctx) {
    update_through_vtable(rt, ctx, 0x8u, ctx.gpr[5] & 0xFFu, false, 0u);
}

// --- a buffered read over an object (a0 = this, a1, a2 = a signed length) ------------------------------------------------
// 0x08C77F9C: word(this + 0x90) is the reader; a missing one goes to 0x08B5A9FC, which does not return. The reader's
// virtual +0x18 is asked with the reader, and bit 0x10 of this's word +0x2C decides whether this's byte +0x81 is consulted:
// with both set, the buffer is refilled. The span is word(+0x18) - word(+0x14); a zero byte at this +0x82 keeps it, else
// word(+0x7C) - 1 when that is at least 2. The length is clamped up to 0x400 (`slti`/`movz`), and a request shorter than it
// goes to 0x08C73160(this, a1, a2). Otherwise 0x08B617E4(this + 0x24, word(+0x10), word(+0x14) - word(+0x10), a1, a2) moves
// the bytes: unless it answered a2 + span, v0 = 0 when span < the answer else answer - span. On a full move word(this + 0x78)
// is stored at this + 4/+8/+0xC; with bit 0x10 set and word(+0x7C) at least 2, +0x18 = base + size - 1, +0x14/+0x10 = base,
// else all three are 0; the byte +0x82 becomes 1. v0 is the same span difference.

// --- a formatted buffer built in a stack block (seven arguments) ---------------------------------------------------------
// 0x08B42E74 (a0-a3, t0-t3, then the seventh in the caller's stack word; a1-a3 are `seh`-ed and t3 masked to a byte):
// this's virtual +0x98 gets the whole argument group and an answer below 2 returns 0. 0x08B3EBD0(this + 0x154, a2) answers a
// record; a zero one returns 0 as well. Its word 0 (when a6 is set) plus 0x18 is the block size: the stack drops by
// (size + 0x1E) & ~0xF, the block is cleared and filled with {a7>>31, -1, a1, a2, a3, a6 != 0, t3, t0, t1}. With a6 set
// 0x08B79A88(block + 0x18, a6, word(record)) fills the tail. A negative seventh argument goes to 0x08B42A90(this, 0x4E27,
// block, size, 0, 1, 0, 0), else to 0x08B411D4(this, seventh, 0x4E27, block, size, 1); v0 = 1 when that answer is nonzero.
void func_08B42E74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument1 = sign_extend_half(ctx.gpr[5]);
    const u32 argument2 = sign_extend_half(ctx.gpr[6]);
    const u32 argument3 = sign_extend_half(ctx.gpr[7]);
    const u32 fourth = ctx.gpr[8];
    const u32 fifth = ctx.gpr[9];
    const u32 sixth = ctx.gpr[10];
    const u32 seventh = ctx.gpr[11] & 0xFFu;
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    const u32 stack_argument = word(rt, frame.at(0x50u));  // the seventh, on the caller's stack
    const u32 answer = call_object(rt, ctx, self, 0x98u,
                                   {self, argument1, argument2, argument3, fourth, fifth, sixth, seventh});
    if (static_cast<s32>(answer) < 2) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 record = call_keep(rt, ctx, 0x08B3EBD0u, {self + 0x154u, argument2});
    if (record == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 size = sixth == 0u ? 0x18u : word(rt, record) + 0x18u;
    const u32 block_bytes = ((size + 0x1Eu) >> 4) << 4;  // `ins v0, zero, 0, 4`
    ctx.gpr[29] -= block_bytes;  // `subu sp, sp, v0`: the variable block, restored by the frame below it
    const u32 block = ctx.gpr[29];
    call_keep(rt, ctx, 0x08B36018u, {block, 0u, size});
    put(rt, block + 0x10u, fourth);
    put_half(rt, block + 8u, argument1);
    put(rt, block + 0x14u, fifth);
    put_half(rt, block + 0xAu, argument2);
    put_half(rt, block + 0xCu, argument3);
    put_byte(rt, block + 0xEu, sixth == 0u ? 0u : 1u);
    put(rt, block + 4u, 0xFFFFFFFFu);
    put_byte(rt, block, static_cast<u8>(stack_argument >> 31));
    put_byte(rt, block + 0xFu, static_cast<u8>(seventh));
    if (sixth != 0u) call_keep(rt, ctx, 0x08B79A88u, {block + 0x18u, sixth, word(rt, record)});
    u32 status;
    if ((stack_argument >> 31) != 0u) {
        status = call_keep(rt, ctx, 0x08B42A90u, {self, 0x4E27u, block, size, 0u, 1u, 0u, 0u});
    } else {
        status = call_keep(rt, ctx, 0x08B411D4u, {self, stack_argument, 0x4E27u, block, size, 1u});
    }
    ctx.gpr[2] = status != 0u ? 1u : 0u;
}

// --- an object's member list rebuilt under a lock (a0 = this, a1 = the holder) -------------------------------------------
// 0x089ABDCC: 0x089A6A7C(&local, a1) fills a temporary under 0x08CF4ACC's lock (0x08B344E0/0x08B3457C); a non-empty local
// re-assigns this + 0x68 (0x08A5BAD8), its word 0 gives the byte +0x6C (0x089A7120), 0x089A7644(&other, 0) runs and the
// temporaries are released (0x08A5B9EC). Then 0x08B1C47C runs, the local's object gets 0x089A81C4(object, this), and
// word(a1)'s object (0x089A70D4/0x089A6C20, a missing one reported by 0x08A5BB7C) is assigned to the local's object. The
// local's object is asked through 0x089A71C8(object, this), the lock is retaken and released and the local is freed: v0 is
// the last of those.

} // namespace
} // namespace new_batch_main_977
} // namespace gt::game

#define MAIN977(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_977::name, gt::ReturnKind::kind)
MAIN977(0x08817C2Cu, func_08817C2C, Word);
MAIN977(0x088890ACu, func_088890AC, Word);
MAIN977(0x08B42E74u, func_08B42E74, Word);
MAIN977(0x08C70FE8u, func_08C70FE8, Word);
