// New batch 176 (main session): functions the gate never had useful inputs for. Written by hand from
// `tools/disasm` as structured C — a draft batch, not yet verified. Names are the ELF addresses: none
// has evidence. The helpers cover the shapes the batch repeats (a destructor that releases a held
// object before its base finishes, the range walker that hands every element to a release helper, the
// two-lock member teardown, the "apply a virtual's answer into the caller's reference" family).
//
// Delay slots are read as "before the branch / call": a `jal`'s delay slot runs before the callee, a
// branch-likely's only when taken. `v0` is left as the asm leaves it on every exit path, including the
// early ones (the register a caller reads after the call), and every argument register a callee reads
// is passed. Frames are the original prologues' sizes.
//
// Not in this batch: 0x08BB1534 (`j` to itself, an endless loop) and 0x08B35530 (`break 0`, a trap the
// host has no helper for) are not expressible as C, and 0x08B7B2E4 stores s0-s7/sp/fp/ra/f20-f31 into
// a record (a setjmp-shaped function, excluded by the batch rules).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_176_p5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s64 = std::int64_t;

// A `jal`: afterwards `v0` holds the callee's result, as the instruction after the call sees it.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same, with the registers the callee leaves behind: `v0`/`v1`/`f0` and `$a1` (caller-saved, but a
// later call that does not pass `a1` hands the callee whatever the previous one left there).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target,
                      std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate (the disasm prints the
// unrelocated half).
constexpr u32 high_half(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
// Allegrex `wsbw`: the four bytes of a word reversed (these records are big-endian).
u32 byte_swapped(u32 value) { return __builtin_bswap32(value); }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// Saves the caller's callee-saved registers selected by `mask` (bit n = s_n) and restores them on
// scope exit.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, u32 mask) : ctx_(ctx), mask_(mask) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i)
            if (mask_ & (1u << i)) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 mask_;
};

// --- destructors ---------------------------------------------------------------------------------------------------
// 0x0892BC00 (a0 = this): the vtable word 0x08CC6740 is stored, the object held at +0x264 is released through the first
// virtual of its vtable with the word at +0x260 as its argument, both words are cleared and the base at 0x08B22550 runs as
// a tail call.

// 0x08885F14 (a0 = this): destructor — the vtable word 0x08CC16E8, the base setup 0x0888598C, the object held at +0xC
// released twice (0x08885CEC and 0x08B64654) and the field cleared, then the base vtable word 0x08CBF428 (v0).

// 0x08809FDC and 0x0880BD5C (a0 = this): two vtable words are stored (at +0 and +0x38), the helper at `offset` is
// released through the first virtual of its vtable with the word at `offset` as its argument, both words are cleared and
// `tail` finishes with this as its only argument.
void release_held_then_base(Runtime &rt, AllegrexContext &ctx, u32 first_vtable, u32 offset, u32 second_vtable,
                            u32 tail) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx, 3u);  // s0, s1
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[17] = self + offset;
        ctx.gpr[16] = self;
        put(rt, self, first_vtable);
        put(rt, self + 0x38u, second_vtable);
        ctx.gpr[2] = second_vtable;
        const u32 held = word(rt, self + offset + 4u);
        ctx.gpr[3] = held;
        if (held != 0u) {
            const u32 entry = word(rt, word(rt, held));
            ctx.gpr[2] = entry;
            call_indirect(rt, ctx, entry, {held, word(rt, self + offset)});
            put(rt, self + offset + 4u, 0u);
            put(rt, self + offset, 0u);
        }
    }
    tail_call(ctx, tail, {self});
}

// 0x08A1D6B8 (a0 = this): the vtable word is stored, the object at +0x18 is released through the first virtual of its
// vtable (its argument the word at +0x14), both words are cleared, 0x08A780B0(this) runs and 0x08A5BC54(this, 0x1C, 4)
// frees the object as the tail call.
void destroy_then_free(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx, 3u);  // s0, s1
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[17] = self + 0x14u;
        put(rt, self, vtable);
        ctx.gpr[2] = vtable;
        const u32 held = word(rt, self + 0x18u);
        ctx.gpr[3] = held;
        if (held != 0u) {
            const u32 entry = word(rt, word(rt, held));
            ctx.gpr[2] = entry;
            call_indirect(rt, ctx, entry, {held, word(rt, self + 0x14u)});
            put(rt, self + 0x18u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        call(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x1Cu, 4u});
}

// 0x08BF8B64 (a0 = the list's sentinel): every node before the sentinel has the object at +8 released (0x08A5B9EC) and
// the node itself freed by 0x08A5BC54(node, 0xC, 4), until the walk returns to the sentinel. An empty list (the sentinel
// first) returns without touching anything, v0 left as it came in.

// --- containers -----------------------------------------------------------------------------------------------------
// 0x08C4B740 and 0x08C4B7A0 (a0 = a three-word container): its three words are taken (begin, end, capacity), the
// container is emptied, the words go to a stack triple (sp+4, sp+8, sp+0xC) and `target` runs with
// (begin, end, sp, end, capacity); the word at sp+4 the call leaves behind is released by 0x08B35254 when it is set.
// v0 is that call's result, or the word at sp+4 when it stayed.
void drain_container(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 second = word(rt, self + 4u);
    const u32 first = word(rt, self);
    const u32 third = word(rt, self + 8u);
    put(rt, self + 8u, 0u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, frame.at(0xCu), third);
    put(rt, frame.at(4u), first);
    put(rt, frame.at(8u), second);
    ctx.gpr[2] = self;
    call(rt, ctx, target, {first, second, frame.at(0u), second, third});
    const u32 held = word(rt, frame.at(4u));
    ctx.gpr[2] = held;
    if (held != 0u) call(rt, ctx, 0x08B35254u, {held});
}
void func_08C4B7A0(Runtime &rt, AllegrexContext &ctx) { drain_container(rt, ctx, 0x08C498C4u); }

// 0x08C026FC, 0x08C25298 and 0x08C30A6C (a0 = first, a1 = end, a2 = destination): every element of [a0, a1) — `stride`
// bytes each — is handed to `release` as (destination, element) when the destination is not null, both pointers advancing
// together. v0 ends as the advanced destination (a2 itself when the range is empty).
void copy_elements(Runtime &rt, AllegrexContext &ctx, u32 stride, u32 release) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 destination = ctx.gpr[6];
    SavedRegisters saved(ctx, 7u);  // s0, s1, s2
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[18] = end;
    if (begin != end) {
        u32 source = begin;
        do {
            ctx.gpr[16] = source + stride;  // s0, advanced before the destination is tested
            ctx.gpr[17] = destination;
            if (destination != 0u) call(rt, ctx, release, {destination, source});
            source += stride;
            destination += stride;
        } while (source != end);
    }
    ctx.gpr[2] = destination;
}

// --- members locked, used and released -------------------------------------------------------------------------------
// 0x089BFB70 (a0 = this): 0x089E0288(this) first, then the block at +0x2B0 is locked (0x08B344E0); with the word at
// +0x264 zero the record at +0x22C is moved to the stack by 0x089C5680(sp, this + 0x22C), the moved-to reference is
// updated by 0x08A5BAD8(this + 0x264, sp[0]) when it is not the temporary, and the temporary is released
// (0x08A5B9EC(sp)). The block is released last (0x08B3457C).

// 0x0885D010 (a0 = this): the member at +8 is locked (0x08B344E0); the byte at vtable +0x17 picks 0x0885BF5C(this) or
// 0x0885CF00(this), the member is released (0x08B3457C) and the pick's result is v0.
void func_0885D010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, 3u);  // s0, s1
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[17] = self + 8u;
    ctx.gpr[16] = self;
    call(rt, ctx, 0x08B344E0u, {self + 8u});
    const u32 vtable = word(rt, self);
    ctx.gpr[3] = vtable;
    u32 result;
    if (rt.memory().load8(vtable + 0x17u) != 0u) {
        result = call(rt, ctx, 0x0885BF5Cu, {self});
    } else {
        result = call(rt, ctx, 0x0885CF00u, {self});
    }
    ctx.gpr[16] = result;
    call(rt, ctx, 0x08B3457Cu, {self + 8u});
    ctx.gpr[2] = result;
}

// --- the property-bag family: a virtual's answer into the caller's reference -----------------------------------------
// 0x08A78E6C, 0x08A79040 and 0x08A7972C (a0 = the caller's reference, a1 = the holder): the holder's object
// (a1[0], null reports through 0x08A5BB7C(0x08CB0E38)) is asked through the virtual at `member`, the answer is wrapped
// into a temporary at sp by `constructor`, copied into the caller's reference by 0x08A5BAD8 when that is not the
// temporary, and the temporary is released (0x08A5B9EC(sp)); v0 is the release's result.
void assign_member_from_holder(Runtime &rt, AllegrexContext &ctx, u32 member, u32 constructor) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, 3u);  // s0, s1
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = self;
    const u32 object = word(rt, ctx.gpr[5]);
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, object) + member), {object});
    call(rt, ctx, constructor, {frame.at(0u), value});
    if (self != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// --- small actions -----------------------------------------------------------------------------------------------------
// 0x088152F8 (a0 unused, a1 = a holder, a2 = first, a3 = second): the construction 0x0880F0C0(sp, holder) writes a new
// object to the stack (null is an error: the string 0x08C986F4); the object's owned member at +0xE8 then takes
// (first, second) through 0x08813284, and the record is released (0x08A5B9EC(sp)). v0 is that release's result.

// 0x089B17B8 (a0 = this): 0x089B17AC(this) then five members are reset (0x089B0044, 0x089AB008, 0x089B05F8,
// 0x089B08E4, 0x089AFF3C), each with a zero argument, and 0x089B0284(this, 0) finishes as the tail call.
void func_089B17B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, 1u);  // s0
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    call(rt, ctx, 0x089B17ACu, {self});
    call(rt, ctx, 0x089B0044u, {self, 0u});
    call(rt, ctx, 0x089AB008u, {self, 0u});
    call(rt, ctx, 0x089B05F8u, {self, 0u});
    call(rt, ctx, 0x089B08E4u, {self, 0u});
    call(rt, ctx, 0x089AFF3Cu, {self, 0u});
    tail_call(ctx, 0x089B0284u, {self, 0u});
}

// 0x08B180F4 (a0 = this): the first virtual (vtable +0x1C) runs with a1 = 0, the record at this + 0x1860 + index * 8
// (index at +0x1874) goes to 0x08B24D84(this, second, third), the index flips between 0 and 1, and the second virtual
// (vtable +0x18) finishes with this as the tail call.

// 0x08B09448 (a0 stored in the record at sp + 0xC): a four-word record {0, 0x2000, 0x08B098A8, a0} is built on the
// stack, 0x08B2E314(3, -6) and 0x08B2E134 feed 0x08B2E7DC(record + 8, record, size), and its result is stored to the
// global 0x08D4744C and handed to 0x08B2E214 (the store happens before that call). v0 = the last call's result.

// 0x0892EE54: 0x08936DBC and 0x089363FC set the table up and 0x089378D4(answer, word(0x08D69524), this) runs; then the
// two register arrays at 0x08CF296C and 0x08CF297C (2 words each) are cleared. v0 ends as the loop's bound 0x08CF2984.
void func_0892EE54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, 1u);  // s0
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    call(rt, ctx, 0x08936DBCu, {self});
    const u32 answer = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x089378D4u, {answer, word(rt, 0x08D69524u), self});
    u32 first = 0x08CF297Cu;
    u32 second = 0x08CF296Cu;
    do {
        put(rt, first, 0u);
        first += 4u;
        put(rt, second, 0u);
        second += 4u;
    } while (first != 0x08CF2984u);
    ctx.gpr[2] = 0x08CF2984u;
}

// 0x08AC45F4: 0x08C1A1B8(0x08CFFD10) gives a count, count * 0x9A00 bytes are obtained (0x08B2B4D8(0x80, size)) and filled
// (0x08B2B760(0x08CFFCF4, buffer, size, 0x9A00)); 0x08B2EEB8(0x08CFFCB8) then 0x08C7ACD0(0x08CFFCB8) finish as the tail
// call.

// 0x08B58E84 (a0 = an object or 0): the object is a0, or the one the graphics state keeps at 0x08D6CE00 + 0x2D4 when a0
// is null (s0 holds the `lui` half until the add that sits in the first call's delay slot). 0x08C7AAD8() and
// 0x08C7AC48(0) run, then 0x08C7AC40(object + 8, 0, word(0x08D6CE00 + 0x30), 0) answers the word stored at
// 0x08D6CE00 + 0x34; v0 = that answer.
void func_08B58E84(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, 3u);  // s0, s1
    GuestFrame frame(ctx, 0x10u);
    const u32 argument = ctx.gpr[4];
    ctx.gpr[16] = high_half(kGuState);
    ctx.gpr[2] = kGuState;
    u32 object = argument;
    if (object == 0u) object = word(rt, kGuState + 0x2D4u);
    ctx.gpr[17] = object;
    ctx.gpr[16] = kGuState;  // `addiu s0, s0, -0x3200` in the first call's delay slot
    call_keep(rt, ctx, 0x08C7AAD8u, {});
    call(rt, ctx, 0x08C7AC48u, {0u});
    ctx.gpr[2] = call(rt, ctx, 0x08C7AC40u, {word(rt, object + 8u), 0u, word(rt, kGuState + 0x30u), 0u});
    put(rt, kGuState + 0x34u, ctx.gpr[2]);
}

// 0x08B098A8 (a0 = a handle): while the word 0x08D4744C is non-zero, 0x08B2EFDC(-1, -1) runs; when the word is still
// non-zero the handle goes to 0x08B09824, and the loop repeats. v0 is the word that ended the loop (0 on every exit).

// 0x08978080 (a0 unused, a1 = a count, a2 = the holder): with count > 0 the object at a2[0] (null reports through
// 0x08A5BB7C(0x08CA2F84)) is asked for its float with the virtual at vtable +0x54 and a0 = trunc(f0 * 60.0f);
// otherwise a0 = 1. It ends in the tail jump 0x089C4558(a0).

// 0x08B0B7DC (a0 = a record, a1 = a callback): with a callback, the count at +0xC (big-endian: `wsbw` reverses it) words
// of the array at +0x24, 0x10 bytes apart, are handed to the callback one by one, each byte-swapped (`wsbw`);
// v0 is the raw count word when the count is not positive, the last callback's result otherwise, and untouched when
// there is no callback.

// 0x08B56270 (a0 = a matrix holder, f12 / f13 / f14 = three scales): the matrix is the word at
// a0 + 0xD00 + 4 * word(a0 + 0xD10); its column C020 is scaled by f12, C030 by f13 and C010 by f14, and the four words
// at +0xD18..+0xD24 are ORed in pairs (v0 = the first pair, v1 = the second). No frame.

} // namespace
} // namespace new_batch_main_176_p5
} // namespace gt::game

#define NEW176(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_176_p5::name, gt::ReturnKind::kind)
NEW176(0x0885D010u, func_0885D010, Word);
NEW176(0x0892EE54u, func_0892EE54, Word);
NEW176(0x089B17B8u, func_089B17B8, Word);
NEW176(0x08B58E84u, func_08B58E84, Word);
NEW176(0x08C4B7A0u, func_08C4B7A0, Word);
