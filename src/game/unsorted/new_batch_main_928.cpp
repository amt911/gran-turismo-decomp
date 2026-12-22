// New batch, main session 928: twenty-three to twenty-five instruction functions drafted from `tools.disasm`, written as
// structured C (named locals, if/while, `G[n]` only at the call boundary). A delay slot runs before its branch or call, the
// callee-saved registers are set where the asm sets them and put back by an RAII helper, frames are the original's
// `addiu sp, sp, -N`, and v0 (with v1 / f0 where the code after a call reads them) ends as the asm leaves it on every path.
// No names: none of these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_928 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;

// A `jal`: afterwards v0 holds the callee's result, as the instruction after the call sees it.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same where the code after the call reads v1: it is the callee's.
GuestResult call_keeping(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate (the disasm prints the unrelocated half).
constexpr u32 high_half(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
s32 sign_extend8(u32 value) { return static_cast<s8>(value & 0xFFu); }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
// Saves the caller's callee-saved registers selected by `mask` (bit n = s_n) and restores them on scope exit.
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
    u32 mask_;
    u32 saved_[8];
};

// --- 96-byte functions ------------------------------------------------------------------------------------------------

// 0x08829DF8, 0x0882A278 (a0 unused, a1 / a2 = two slots): 0x088297A8 fills a local smart pointer at sp; the object it
// holds (assert 0x08C9A2F8 when null) goes through 0x088294D0, the local is released, and the answer goes through this
// function's converter and then its second step, which leaves v0.
void slot_conversion(Runtime &rt, AllegrexContext &ctx, u32 convert, u32 finish) {
    SavedRegisters saved(ctx, 1u);  // s0
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088297A8u, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 converted = call(rt, ctx, 0x088294D0u, {object});
    ctx.gpr[16] = converted;
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    const u32 value = call(rt, ctx, convert, {converted});
    call(rt, ctx, finish, {value});
}

// 0x0883D988 (a0 = destination slot, a1 = a count, a2 = a key): a count of zero or less returns the caller's v0
// untouched. Otherwise the key goes through 0x0883B848 (a pair in v0/v1), the pair through 0x08930DD8, and the result is
// wrapped into a local that the destination receives (0x08A5BAD8) unless it is the local itself; the local is released.

// 0x088BBCF8 (a0 unused, a1 = an object, a2 = an output float or 0): 0x088BBC40(a1) decides; when it answers, an output
// is asked for through 0x088BBC70(a1, 1) and the entry's float at +0x14 copied to it, and f0 = the float at
// word(a1 + 0x24) + 0x1C. Nothing found leaves v0 = 0 and f0 = 0.
void func_088BBCF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    SavedRegisters saved(ctx, 3u);  // s0, s1
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = object;
    ctx.gpr[17] = out;
    const u32 found = call(rt, ctx, 0x088BBC40u, {object});
    ctx.fpr[0] = 0.0f;
    if (found == 0u) return;
    if (out != 0u) {
        const u32 entry = call(rt, ctx, 0x088BBC70u, {object, 1u});
        put_float(rt, out, float_at(rt, entry + 0x14u));
    }
    const u32 holder = word(rt, object + 0x24u);
    ctx.gpr[2] = holder;
    ctx.fpr[0] = float_at(rt, holder + 0x1Cu);
}

// 0x088E4754 (a0 = object holding a lock at +0, a1 = an offset): the lock at word(self) + 0x1C8 is taken (0x08B344E0),
// the signed byte at a1 + word(self) + 0x460 is read and cleared, the lock is released (0x08B3457C); v0 = that byte,
// sign-extended.

// 0x08978080 (a1 = a count, a2 = a slot): a count of zero or less answers 1. Otherwise the object at word(a2) - assert
// 0x08CA2F84 when it is null - answers its virtual +0x54 as a number of minutes: v0 = trunc(f0 * 60), which 0x089C4558
// gets as its argument (a tail call).
void func_08978080(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 slot = ctx.gpr[6];
    u32 minutes = 1u;
    {
        SavedRegisters saved(ctx, 1u);  // s0
        GuestFrame frame(ctx, 0x10u);
        if (count > 0) {
            ctx.gpr[16] = word(rt, slot);
            const u32 object = ctx.gpr[16];
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2F84u});
            const u32 vtable = word(rt, object);
            ctx.gpr[3] = vtable;
            const u32 method = word(rt, vtable + 0x54u);
            call_indirect(rt, ctx, method, {object});
            minutes = static_cast<u32>(trunc_w_s(psp_mul(ctx.fpr[0], 60.0f)));
            ctx.fpr[0] = std::bit_cast<float>(minutes);  // `trunc.w.s` leaves the integer's bits in f0
        }
    }
    tail_call(ctx, 0x089C4558u, {minutes});
}

// 0x08A4CD1C (a0 = object): 0x08B2EEB8(0x08CF68F0) sets a resource up, 0x08B62344(0x2C) answers a block that 0x08A50A7C
// initializes and the object keeps at +0x78, then 0x08A50400 runs it and 0x08B6461C(0x1000) answers a second block kept
// at +0x98 (its answer is the function's v0).

// 0x08AC7428 (a0 = object, a1 = an argument): the lock is taken (0x08B344E0(self)), 0x08C7AB58(word(self + 0x2C), a1)
// decides: a negative answer marks the object (byte +0x28 = 1) and answers 0, anything else answers 1; the lock is
// released with the object (0x08B3457C).

// 0x08B098A8 (a0 = object): while the word at 0x08D4744C is nonzero, 0x08B2EFDC(-1, -1) runs and, if the word is still
// nonzero, 0x08B09824(self) runs; the word is the loop's only condition and v0 holds its last value.

// 0x08B2DD88: a handle at 0x08CE0C78 that is not negative is closed (0x08C7AF68) and set to -1, then a positive counter
// at 0x08D68D64 is released (0x08C7A9C0) and cleared.

// 0x08B343D0: 0x08B3433C(&local) fills a 16-byte block; for a negative answer v0 / v1 = -1 (and so do a0 / a1), otherwise
// v0 / v1 and a0 / a1 are a 64-bit product of the block's words: word +8 * word +0xC, then that low word times word +4
// with word +0xC * the high word added (the Allegrex multu / mtlo / madd sequence).

// 0x08B58E84 (a0 = object or 0): 0x08C7AAD8(a0) and 0x08C7AC48(0) set the graphics state up; the object is the argument's,
// or the one at 0x08D6CE00 + 0x2D4 when it is null. 0x08C7AC40(word(object + 8), 0, word(0x08D6CE00 + 0x30), 0) answers a
// handle that 0x08D6CE00 + 0x34 keeps.

// 0x08BDDC68 (a0 = first record, a1 = end): each 16-byte record of [a0, a1) is handed to 0x08BDD7D8(word +4, word +8,
// &local) and the record's word +4, when it is still set, released by 0x08B35254. v0 holds that word (or the release's
// answer).

// Five functions (a0 = the list's sentinel): every node before the sentinel is walked from word(node) and has its object at
// +8 released (0x08A5B9EC) and the node itself freed by 0x08A5BC54(node, 0xC, 4), until the walk returns to the sentinel.
void destroy_list_nodes(Runtime &rt, AllegrexContext &ctx) {
    const u32 sentinel = ctx.gpr[4];
    SavedRegisters saved(ctx, 7u);  // s0, s1, s2
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[18] = sentinel;
    u32 node = word(rt, sentinel);
    ctx.gpr[17] = node;
    u32 next = word(rt, node);
    for (;;) {
        ctx.gpr[16] = next;
        call(rt, ctx, 0x08A5B9ECu, {node + 8u});
        call(rt, ctx, 0x08A5BC54u, {node, 0x0000000Cu, 4u});
        node = next;
        ctx.gpr[17] = node;
        if (node == sentinel) break;
        next = word(rt, node);
    }
}

// 0x08C0E814 (a0 = first element, a1 = end, a2 = an element to skip): every 12-byte element of [a0, a1) except a2 goes to
// 0x08C0E654(element, a2); the walk stops when the next element is the end, and v0 holds that next element (the end).

// 0x08C30DAC (a0 = first source word, a1 = end, a2 = destination or 0): each source word goes to 0x08B88F44(destination,
// word) and the destination advances by four regardless; v0 = a2 + 4 * words.

// 0x08C3EB78 (a0 = first slot, a1 = end, a2 = an argument): each 8-byte slot's object at +0 answers its first virtual,
// called with (object, a2); v0 = a2.

// Two functions (a0 = a 3-word container): the container is emptied into a local {unused, word +0, word +4, word +8} and
// the target gets (word +0, word +4, &local); the word at +0 the call leaves in the local is released by 0x08B35254 when it
// is set, and v0 holds it (or the release's answer).
void container_step(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 first = word(rt, self);
    const u32 second = word(rt, self + 4u);
    const u32 third = word(rt, self + 8u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, frame.at(4u), first);
    put(rt, frame.at(8u), second);
    put(rt, frame.at(0xCu), third);
    call(rt, ctx, target, {first, second, frame.at(0u)});
    const u32 leftover = word(rt, frame.at(4u));
    ctx.gpr[2] = leftover;
    if (leftover != 0u) call(rt, ctx, 0x08B35254u, {leftover});
}
void func_08C4B740(Runtime &rt, AllegrexContext &ctx) { container_step(rt, ctx, 0x08C498B4u); }

// --- 100-byte functions -----------------------------------------------------------------------------------------------

// 0x08805B1C (a0 = object, a1 = an argument): 0x08B2E434(self, a1), then 0x08B36264(word(self), a1), then 0x08805C70(),
// 0x08B19FA4() and 0x08B19F10(its answer, &local, 0) with two cleared words in front of the local.

// 0x08805C0C: the teardown sequence 0x08B1F12C, 0x08AD0878, 0x08B0EC2C, 0x08AD0830, 0x08B340D0, 0x08B336F0, 0x08B2DD88,
// 0x08B33294, 0x08AD0828, 0x08AD08D0, then 0x08AD096C as a tail call - all of them without arguments.

// 0x0881B950 (a0, a1 = two objects, a2, a3 = two output words): 0x0881B820(first, second, 1) is stored at a2 and
// 0x0881B820(second, first, 1) at a3.

// 0x0884D550 (a0 passed on, a1 = a slot): 0x0884D3D8(a0, a1) answers an object; the slot's object - assert 0x08C9D158 when
// null - answers its virtual +0xDC with (object, 0), and the pair (the first answer, that one) goes to 0x088972BC as a tail
// call.

// Two functions (a0 = this): destructor - vtable word 0x08CC16E8 (stored in the first call's delay slot), the base setup
// 0x0888598C, the object held at +0xC released twice (0x08885CEC and 0x08B64654) and the field cleared, then the base
// vtable word 0x08CBF428 (the function's v0).
void destroy_held_object(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, 3u);  // s0, s1
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[17] = self;
    put(rt, self, 0x08CC16E8u);
    ctx.gpr[2] = 0x08CC16E8u;
    call(rt, ctx, 0x0888598Cu, {self});
    const u32 held = word(rt, self + 0xCu);
    ctx.gpr[16] = held;
    if (held != 0u) {
        call(rt, ctx, 0x08885CECu, {held});
        call(rt, ctx, 0x08B64654u, {held});
    }
    put(rt, self + 0xCu, 0u);
    put(rt, self, 0x08CBF428u);
    ctx.gpr[2] = 0x08CBF428u;
}

// 0x089405AC (a0, a1, a2 passed on): 0x0894052C(a0, a1, a2), 0x08940328(a0, a1, a2), 0x08940290(a0, a1), then
// 0x08940218(a0, a1, 1) as a tail call.

} // namespace

#define NEW928(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_928::name, gt::ReturnKind::kind)
NEW928(0x088BBCF8u, func_088BBCF8, Float);
NEW928(0x08978080u, func_08978080, Word);
NEW928(0x08C4B740u, func_08C4B740, Word);
} // namespace new_batch_main_928
} // namespace gt::game
