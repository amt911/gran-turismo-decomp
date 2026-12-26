// New batch 13 (drafted by the delegate LLM, reviewed against the asm): the twenty-three to twenty-five instruction functions
// of `drafts/b13_candidates.txt` that the emitter batches wrote register-level and never registered, rewritten here as
// structured C (named locals, if/while, `G[n]` only at the call boundary) so the synthetic gate can verify them.
// Every body is read from `tools.disasm` address by address; a delay slot runs before its branch or call (a branch-likely
// delay slot only when taken), the callee-saved registers are set where the asm sets them and put back by an RAII helper
// (a callee may read them), frames are the original's `addiu sp, sp, -N`, and `v0` (with `v1` / `f0` where the code after a
// call reads them) ends as the asm leaves it on every path. No names: none of these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_13 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

// A `jal`: afterwards `v0` holds the callee's result, as the instruction after the call sees it.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same where the code after the call reads `v1` or `f0`: those are the callee's (a callee that never writes v0 hands the
// caller's own v0 on, which `call_guest` starts it with).
GuestResult call_keeping(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                         std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
// Allegrex `wsbw`: the four bytes of a word reversed (records in this engine are stored big-endian).
u32 wsbw(u32 value) { return __builtin_bswap32(value); }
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

// The same for one float register (f20 and up are callee-saved).
class SavedFloat {
public:
    SavedFloat(AllegrexContext &ctx, unsigned reg) : ctx_(ctx), reg_(reg), value_(ctx.fpr[reg]) {}
    ~SavedFloat() { ctx_.fpr[reg_] = value_; }
    SavedFloat(const SavedFloat &) = delete;
    SavedFloat &operator=(const SavedFloat &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned reg_;
    float value_;
};

// --- 92-byte functions ----------------------------------------------------------------------------------------------

// 0x08B340D0: a counter at 0x08D69274: while it is positive, the block (0x08CB54FC, 0x02415822, &local, 4, 0, 0) is finished by
// 0x08C7A820 and the counter's value is released by 0x08C7A9C0, then the counter is cleared.

// 0x08C15DB8 (a0 = this): constructor - vtable word 0x08CD04B0, field +0x14 cleared, two members set up (0x08B28BE0 at +0xD8 and
// +0xAC), 0x08A1A9A0 at +0x18, the base (0x08A2A4B0), and a release of 0x1B0 bytes with alignment 4 as a tail call.

// 0x08C4AD04 (a0 = source, a1 = end, a2 = destination): copies records of 0x70 bytes from [a0, a1) to a2 and answers the end of
// the destination. A null destination skips its first record (the asm tests the destination at the loop head only once) and
// writes from 0x70 on; v0 = a2 + records * 0x70.

// A table lookup by key: 0x08B5C2B0(key) answers an index; `self` holds the entries at +4 and the count at +8. The entry is
// answered when the index is in range and set, otherwise 0x08B5A9FC throws (the original has no code after it).
void facet(Runtime &rt, AllegrexContext &ctx, u32 key) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {key});
    ctx.gpr[4] = index;
    const u32 table = word(rt, self);
    const u32 entries = word(rt, table + 4u);
    ctx.gpr[3] = entries;
    if (index < word(rt, table + 8u)) {
        const u32 entry = word(rt, entries + index * 4u);
        ctx.gpr[2] = entry;
        if (entry != 0u) return;
    }
    call(rt, ctx, 0x08B5A9FCu, {index});
}
// --- 96-byte functions ----------------------------------------------------------------------------------------------

// 0x0880BAD8 (a0 = object, a1 = a slot, a2 = a slot, f12 = a scale): 0x08B344E0 locks the object, 0x08869BB4(self + 0x30, the
// words at a1 and a2) gets the scale as f12, and 0x08B3457C unlocks it (a tail call). f20 carries the scale over the calls.

// Three functions (a0 = destination slot, a1 = a count, a2 = a key): for a positive count the key goes through 0x0883B848 or
// 0x0883B950 (which answers a pair in v0/v1), the pair through the row lookup, and the result is wrapped into a local that the
// destination receives (0x08A5BAD8) unless it is the local itself; the local is then released.
void keyed_lookup(Runtime &rt, AllegrexContext &ctx, u32 pair_of, u32 lookup) {
    const u32 destination = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    SavedRegisters saved(ctx, 1u);  // s0
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[16] = destination;
    if (static_cast<s32>(count) > 0) {
        const GuestResult pair = call_keeping(rt, ctx, pair_of, {key, count});
        const u32 value = call(rt, ctx, lookup, {pair.v0, pair.v1});
        call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), value});
        if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
}
// 0x088BBCF8 (a0 unused, a1 = an object, a2 = an output float or 0): 0x088BBC40(a1) decides; when it answers, an output is asked
// for through 0x088BBC70(a1, 1) and the object's float field copied to it, and f0 = the float at word(a1 + 0x24) + 0x1C. Nothing
// found leaves f0 = 0.
void float_field_copy(Runtime &rt, AllegrexContext &ctx, u32 selector, u32 field) {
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
        const u32 entry = call(rt, ctx, 0x088BBC70u, {object, selector});
        put_float(rt, out, float_at(rt, entry + 0x14u));
    }
    const u32 holder = word(rt, object + 0x24u);
    ctx.gpr[2] = holder;
    ctx.fpr[0] = float_at(rt, holder + field);
}
// 0x088E4754 (a0 = object holding a lock at +0, a1 = an offset): the lock at word(self) + 0x1C8 is taken (0x08B344E0), the signed
// byte at a1 + word(self) + 0x460 is read and cleared, the lock is released (0x08B3457C); v0 = that byte, sign-extended.

// 0x08978080 (a1 = a count, a2 = a slot): a count of zero or less answers 1. Otherwise the object at word(a2) - assert
// 0x08CA2F84 when it is null - answers its virtual +0x54 as a number of minutes: v0 = trunc(f0 * 60), which 0x089C4558 gets
// as its argument (a tail call).

// 0x08A4CD1C (a0 = object): 0x08B2EEB8(0x08CF68F0) sets a resource up, 0x08B62344(0x2C) answers a block that 0x08A50A7C
// initializes and the object keeps at +0x78, then 0x08A50400 runs it and 0x08B6461C(0x1000) answers a second block kept at +0x98.

// 0x08AC7428 (a0 = object, a1 = an argument): the lock is taken (0x08B344E0(self)), 0x08C7AB58(word(self + 0x2C), a1) decides:
// a negative answer marks the object (byte +0x28 = 1) and answers 0, anything else answers 1; the lock is released.

// 0x08B098A8 (a0 = object): while the word at 0x08D4744C is nonzero, 0x08B2EFDC(-1, -1) runs and, if the word is still nonzero,
// 0x08B09824(self) runs; the word is the loop's only condition.

// 0x08B2DD88: a handle at 0x08CE0C78 that is not negative is closed (0x08C7AF68) and set to -1, then a positive counter at
// 0x08D68D64 is released (0x08C7A9C0) and cleared.

// 0x08B343D0: 0x08B3433C(&local) fills a 16-byte block; for a negative answer v0 / v1 = -1, otherwise v0 / v1 is a 64-bit
// product of the block's words (word +8 * word +0xC, then that low word times word +4 with word +0xC * the high word added).

// 0x08B58E84 (a0 = object or 0): 0x08C7AAD8(a0) and 0x08C7AC48(0) set the graphics state up; the object is the argument's, or the
// one at 0x08D6CE00 + 0x2D4 when it is null. 0x08C7AC40(word(object + 8), 0, word(0x08D6CE00 + 0x30), 0) answers a handle that
// 0x08D6CE00 + 0x34 keeps.

// 0x08BDDC68 (a0 = first record, a1 = end): each 16-byte record of [a0, a1) is handed to 0x08BDD7D8(word +4, word +8, &local)
// and the record's word +4, when it is still set, released by 0x08B35254.

// 0x08C0E814 (a0 = first element, a1 = end, a2 = an element to skip): every 12-byte element of [a0, a1) except a2 goes to
// 0x08C0E654(element, a2); v0 = the end of the walk.

// 0x08C30DAC (a0 = first source word, a1 = end, a2 = destination or 0): each source word goes to 0x08B88F44(destination, word)
// and the destination advances by four regardless; v0 = a2 + 4 * words.

// 0x08C3EB78 (a0 = first slot, a1 = end, a2 = an argument): each 8-byte slot's object at +0 answers its first virtual, called
// with (object, a2); v0 = a2.

// Four functions (a0 = a 3-word container): the container is emptied into a local {unused, word +0, word +4, word +8} and the
// target gets (word +0, word +4, &local); the word at +0 the call leaves in the local is released by 0x08B35254 when it is set.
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
    ctx.gpr[2] = leftover;  // `lw v0, 0x4(sp)` before the release branch
    if (leftover != 0u) call(rt, ctx, 0x08B35254u, {leftover});
}
// --- 100-byte functions ---------------------------------------------------------------------------------------------

// 0x08805B1C (a0 = object, a1 = an argument): 0x08B2E434(self, a1), then 0x08B36264(word(self), a1), then 0x08805C70(),
// 0x08B19FA4() and 0x08B19F10(its answer, &local, 0) with two cleared words in front of it.

// 0x08805C0C: the teardown sequence 0x08B1F12C, 0x08AD0878, 0x08B0EC2C, 0x08AD0830, 0x08B340D0, 0x08B336F0, 0x08B2DD88,
// 0x08B33294, 0x08AD0828, 0x08AD08D0, then 0x08AD096C as a tail call - all of them without arguments.

// 0x0881B950 (a0, a1 = two objects, a2, a3 = two output words): 0x0881B820(first, second, 1) is stored at a2 and
// 0x0881B820(second, first, 1) at a3.

// 0x0884D550 (a0 passed on, a1 = a slot): 0x0884D3D8(a0, a1) answers an object; the slot's object - assert 0x08C9D158 when
// null - answers its virtual +0xDC with (object, 0), and the pair (the first answer, that one) goes to 0x088972BC as a tail call.

// 0x089405AC (a0, a1, a2 passed on): 0x0894052C(a0, a1, a2), 0x08940328(a0, a1, a2), 0x08940290(a0, a1), then
// 0x08940218(a0, a1, 1) as a tail call.

// 0x08961310 (a0 = a list's sentinel): every node before the sentinel hands its object at +8 to that object's virtual +0x10
// (called with the object), then 0x08BBC0A0(sentinel) runs and the sentinel is made an empty list.

// 0x08A23F00 (a0 = this): vtable word 0x08CD06F8, the base setup 0x08A23A2C(self), the helper held at +0x18 (with the word at
// +0x14) released through its first virtual and both words cleared, then 0x08A780B0(self) as a tail call.

// 0x08A4D37C: the singleton at 0x08CF68E8, when it is set: 0x08A4DD4C(it), the word is cleared and the instance (read again)
// goes to 0x08A4D308 and then to 0x08B64654 as a tail call (the release chain).

// 0x08A6538C (a0 = this, a2 passed on): the class word 7 is stored at +4 and the table word 0x08CD29A8 at +0, then the members at
// +8 (0x08A6972C) and +0xC (0x08A75D04 with a2) are set up and 0x08A5D438(self + 0x18) is the tail call.

// 0x08A78D20 (a0 = a destination slot, a1 = a slot holding the object): the object at word(a1) - assert 0x08CB0E38 when null -
// goes to 0x08A77444(&local, object); the destination receives the local's word unless it is the local itself, and the local is
// released.

} // namespace
} // namespace new_batch_13
} // namespace gt::game

#define NEW13(address, name, kind) GT_DECOMP(address, gt::game::new_batch_13::name, gt::ReturnKind::kind)
