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
namespace new_batch_13_p9 {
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

// 0x08B3EA88 (a0 = object, a1 = a value): index = trunc(100 * a1 / word(a0 + 0x644)) clamped to [.., count - 1], 1 when not
// positive; v0 / v1 = the pair at a0 + 0x320 + index * 8 (the arithmetic is the FPU's: divide, multiply, truncate toward zero).

// 0x08B4257C (a0 = object, a2 passed on): 0x08B3FF90(&local, a2) and 0x08B3FA3C(&local, 0x4E9C) fill a local block, then the
// object's helper at +0xB0 runs its virtual +0x60 with (helper, 0x2714, self + 0x990, 0x348, &local, 1).

// 0x08B8DA64 (a1 = a slot holding {a value, a pointer}): when the pointer exists, its first virtual is called with the helper and
// the held value and both words are cleared; the slot is then released by 0x08B64654 (a tail call). A null slot returns the
// caller's v0 untouched (the asm's early exit writes no v0).

// 0x08C15DB8 (a0 = this): constructor - vtable word 0x08CD04B0, field +0x14 cleared, two members set up (0x08B28BE0 at +0xD8 and
// +0xAC), 0x08A1A9A0 at +0x18, the base (0x08A2A4B0), and a release of 0x1B0 bytes with alignment 4 as a tail call.

// 0x08C47150 (a0 = container with an end pointer at +4, a1 = an element): when the container's end is not a1 + 4, the range
// [a1 + 4, end) is moved down over a1 (0x08B79BAC), then the end shrinks by one element; v0 = a1.

// 0x08C4AD04 (a0 = source, a1 = end, a2 = destination): copies records of 0x70 bytes from [a0, a1) to a2 and answers the end of
// the destination. A null destination skips its first record (the asm tests the destination at the loop head only once) and
// writes from 0x70 on; v0 = a2 + records * 0x70.

// An adjustor call: 0x08C5477C(self + the vtable's -0xC word, 0xA) answers a value that 0x08B5FB4C(self, a1, a2, value) gets as
// its fourth argument (a tail call).
void adjusted_tail(Runtime &rt, AllegrexContext &ctx, u32 tail_target) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    u32 adjusted;
    {
        SavedRegisters saved(ctx, 7u);  // s0, s1, s2
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[18] = third;
        ctx.gpr[17] = second;
        ctx.gpr[16] = self;
        adjusted = call(rt, ctx, 0x08C5477Cu, {self + word(rt, word(rt, self) - 0xCu), 0x0000000Au});
    }
    tail_call(ctx, tail_target, {self, second, third, adjusted});
}
void func_08C572C8(Runtime &rt, AllegrexContext &ctx) { adjusted_tail(rt, ctx, 0x08C57080u); }

// --- 96-byte functions ----------------------------------------------------------------------------------------------

// 0x0880BAD8 (a0 = object, a1 = a slot, a2 = a slot, f12 = a scale): 0x08B344E0 locks the object, 0x08869BB4(self + 0x30, the
// words at a1 and a2) gets the scale as f12, and 0x08B3457C unlocks it (a tail call). f20 carries the scale over the calls.

// Three functions (a0 unused, a1 = a slot, a2 = a slot): 0x088297A8 fills a local smart pointer; the object it holds is
// 0x088294D0's argument, the local is released (0x08A5B9EC), and the object goes through a converter and then the function's own
// second step. A null object trips the assert at 0x08A5BB7C with 0x08C9A2F8 first.
void slot_conversion(Runtime &rt, AllegrexContext &ctx, u32 convert, u32 finish) {
    SavedRegisters saved(ctx, 1u);  // s0
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088297A8u, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 found = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, convert, {found});
    call(rt, ctx, finish, {ctx.gpr[2]});
}
void func_08829DF8(Runtime &rt, AllegrexContext &ctx) { slot_conversion(rt, ctx, 0x0885EE70u, 0x08891574u); }

// 0x088824F8 (a0 = object with a handler at +0xC, a1 = a block of four floats or 0): bit 0x10 of the handler's word 0x16E0 is set
// and the four floats go to the handler's 0xDA8 / 0xE60 / 0xF18 / 0xFD0; a null block clears the bit instead.

// 0x088909BC (a0 = object, a1 = an index): 0x0888F550(self) answers a record; a nonzero word +4 selects the byte at +0xDC alone,
// a zero one adds word(*self) to it; the answer is that byte-reversed value plus index * 32.

// 0x08893DD0 (a0 = holder, a1 = an output record): the count at word(*a0) + 4 is stored at a1 and that many 32-byte rows of
// word(*a0) + 8 are copied after it (0x08B79A88); v0 = a1 + 4 + count * 32.

// 0x088D2BC8 (a0 = holder, f12 = a scale): 0x088DB5C4(word(a0)) decides; when it answers, 0x088DB5C4(word(a0)) is called again
// and the answer goes on to 0x088FB0C8(a0 = answer, f12 = the scale) as a tail call. f0 = the scale on the way out.

// 0x088DE874 (a0 = object): 0x088D9E58(self) selects the byte to test - a zero answer tests +0x20 (0x088DC48C), a nonzero one
// +0x21 (0x088DE740) - and 0x088D9E58(self) runs again.

// 0x088E4754 (a0 = object holding a lock at +0, a1 = an offset): the lock at word(self) + 0x1C8 is taken (0x08B344E0), the signed
// byte at a1 + word(self) + 0x460 is read and cleared, the lock is released (0x08B3457C); v0 = that byte, sign-extended.

// 0x088F2D38 (a0 = an array header {unused, rows at +4, first index at +8 as a halfword}): walks the rows of 64 bytes: a row's
// product of its floats at +0xC and +0x10 replaces the smallest so far (start 1e7) and the row's index is the answer; the next
// index is the row's word +0 sign-extended from 13 bits, and the walk ends on a negative one. v0 = the smallest row's index.

// 0x08905F54 (a0 = object, a1 passed on): the words at +4, +8, +0xC and +0x10 are each handed to 0x08905F30 with a1, and the
// word at +0x14 goes to it as a tail call (each read happens after the previous call, as in the asm).

// 0x08978080 (a1 = a count, a2 = a slot): a count of zero or less answers 1. Otherwise the object at word(a2) - assert
// 0x08CA2F84 when it is null - answers its virtual +0x54 as a number of minutes: v0 = trunc(f0 * 60), which 0x089C4558 gets
// as its argument (a tail call).

// 0x08A4CD1C (a0 = object): 0x08B2EEB8(0x08CF68F0) sets a resource up, 0x08B62344(0x2C) answers a block that 0x08A50A7C
// initializes and the object keeps at +0x78, then 0x08A50400 runs it and 0x08B6461C(0x1000) answers a second block kept at +0x98.

// 0x08AA6178 (a0 = object, a1 = a slot): 0x08AA5E90(self, word(word(slot) - 0xC)) runs first; then the word at
// word(slot) - 0xC is the third argument of the tail call 0x08AA5D2C(self, word(slot), it). A zero third argument answers 0.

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

// 0x08C4B568 (a0 = first record, a1 = end, a2 = destination or 0): copies records of 0x18 bytes from [a0, a1) to a2 (a null
// destination skips the copy of its first record) and answers the end of the destination.

// 0x08C769D8 (a0 = an output word, a1 = a slot, a2 = an offset, a3 = a count, t0 = an argument): when the object at word(a1)
// holds at least `offset` bytes, `count` bytes from it are handed to 0x08C76750(base + offset, offset + base + count, t0) and
// its answer is stored at a0; a range past the object's end throws 0x08B5AEDC(0x08CB594C).

// --- 100-byte functions ---------------------------------------------------------------------------------------------

// 0x08805B1C (a0 = object, a1 = an argument): 0x08B2E434(self, a1), then 0x08B36264(word(self), a1), then 0x08805C70(),
// 0x08B19FA4() and 0x08B19F10(its answer, &local, 0) with two cleared words in front of it.

// 0x08805C0C: the teardown sequence 0x08B1F12C, 0x08AD0878, 0x08B0EC2C, 0x08AD0830, 0x08B340D0, 0x08B336F0, 0x08B2DD88,
// 0x08B33294, 0x08AD0828, 0x08AD08D0, then 0x08AD096C as a tail call - all of them without arguments.
void func_08805C0C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kSteps[] = {0x08B1F12Cu, 0x08AD0878u, 0x08B0EC2Cu, 0x08AD0830u, 0x08B340D0u,
                              0x08B336F0u, 0x08B2DD88u, 0x08B33294u, 0x08AD0828u, 0x08AD08D0u};
    {
        GuestFrame frame(ctx, 0x10u);
        for (const u32 step : kSteps) call(rt, ctx, step, {});
    }
    tail_call(ctx, 0x08AD096Cu, {});
}

// 0x0881B950 (a0, a1 = two objects, a2, a3 = two output words): 0x0881B820(first, second, 1) is stored at a2 and
// 0x0881B820(second, first, 1) at a3.

// 0x0884D550 (a0 passed on, a1 = a slot): 0x0884D3D8(a0, a1) answers an object; the slot's object - assert 0x08C9D158 when
// null - answers its virtual +0xDC with (object, 0), and the pair (the first answer, that one) goes to 0x088972BC as a tail call.

// 0x0885ECF4 (a0 = object, a1 = an argument, a2 = an index; negative when not given): a negative index is looked up first by
// 0x088F8A14(word(word(self) + 0x5B4)) and a still negative one answers 0. 0x088F8D0C(that, a1, index) then answers the entry;
// v0 = entry + 0x20, or 0 when there is none.

// 0x08860AD8 (a0 = object, a1 = an argument, a2 = a block or 0): when the block exists and its signed byte +3 is not -1,
// 0x08860AD0(self, a1, that code) runs; then 0x088D7560(word(word(self) + 0x5AC), a1, the block) is the tail call.

// Two functions (a0 = this): destructor - vtable word 0x08CC16E8, the base setup 0x0888598C, the object held at +0xC released
// twice (0x08885CEC and 0x08B64654) and the field cleared, then the base vtable word 0x08CBF428.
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
void func_08885EB0(Runtime &rt, AllegrexContext &ctx) { destroy_held_object(rt, ctx); }

// 0x0889722C (a0 = holder, a1 and a2 = two values): a1 lands at word(a0) + 0xAB and a2 at +0xA8, each 10 below 10, its low
// byte below 201 and 200 from 201 on (the `movn` pair); the six bytes between the two are cleared.

// 0x088B0754 (a0 = this): the sub-object at +0x20 is set up (0x08B34888), the bytes at +8 are prepared from word +0x10
// (0x08B9355C), the four words +0x10..+0x1C describe an empty buffer of self + 0xC, and 0x08B34B24(self + 0x20) finishes.

// 0x088F9C80 (a0 = holder of a table, a1 = a key): the table's records are at word(holder) + 4 .. + 8, four bytes each with a
// signed halfword key at +0 and a value at +2. v0 = the value (its low 17 bits sign-extended) of the first record whose key is
// `key`, -1 when none is.

// 0x088FD9F0 (a0 = a header {count, base}, a1 = an addend): the base word at +4 is a big-endian offset, its own value plus the
// addend, and then for every index below a big-endian count the big-endian word of the table at base + index * 4 is increased by
// the addend (the engine's out-of-order record array; entries that are zero stay zero).

// 0x0891C840 (a0 = object): 0x08926C2C(self), then three blank records at +0x1F8, +0x204 and +0x210 (the third with 1.0 at +8)
// and the counters at +0x238 and +0x23C cleared; v0 = self + 0x1F8.

// 0x089405AC (a0, a1, a2 passed on): 0x0894052C(a0, a1, a2), 0x08940328(a0, a1, a2), 0x08940290(a0, a1), then
// 0x08940218(a0, a1, 1) as a tail call.

// 0x08961310 (a0 = a list's sentinel): every node before the sentinel hands its object at +8 to that object's virtual +0x10
// (called with the object), then 0x08BBC0A0(sentinel) runs and the sentinel is made an empty list.

// 0x08974E9C (a0 = object): vtable word 0x08CCCF88, second vtable word 0x08CCD174 at +0x38, 0x08BE5BC0(word +0xA8, word +0xAC,
// &local), the word at +0xA8 released by 0x08B35254 when it is set, then 0x089D8D30(self).

// Two functions (a0 = a destination slot): 0x0898E170 / 0x08A354EC fills a local, whose object (assert 0x08CA3CB8 / 0x08CACF04
// when null) is assigned into the destination unless the destination is the local itself, and the local is released.
void assign_from_local(Runtime &rt, AllegrexContext &ctx, u32 fill, u32 assert_text, u32 offset) {
    const u32 destination = ctx.gpr[4];
    SavedRegisters saved(ctx, 3u);  // s0, s1
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = destination;
    call(rt, ctx, fill, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {assert_text});
    if (destination != object + offset)
        call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, object + offset)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
void func_0898E41C(Runtime &rt, AllegrexContext &ctx) { assign_from_local(rt, ctx, 0x0898E170u, 0x08CA3CB8u, 0x12Cu); }

// 0x0899315C (a0 = this): destructor - vtable word 0x08CCC098, second vtable word 0x08CCC2F0 at +0x38, the members at +0x130
// and +0x12C released by 0x08A5B930 when set, then 0x08A0DD40(self) as a tail call.

// 0x08A23F00 (a0 = this): vtable word 0x08CD06F8, the base setup 0x08A23A2C(self), the helper held at +0x18 (with the word at
// +0x14) released through its first virtual and both words cleared, then 0x08A780B0(self) as a tail call.

// 0x08A6538C (a0 = this, a2 passed on): the class word 7 is stored at +4 and the table word 0x08CD29A8 at +0, then the members at
// +8 (0x08A6972C) and +0xC (0x08A75D04 with a2) are set up and 0x08A5D438(self + 0x18) is the tail call.

// 0x08A78D20 (a0 = a destination slot, a1 = a slot holding the object): the object at word(a1) - assert 0x08CB0E38 when null -
// goes to 0x08A77444(&local, object); the destination receives the local's word unless it is the local itself, and the local is
// released.

// 0x08AA5D2C (a0 = holder, a1 and a2 passed on): the object at word(holder) - assert 0x08CB2EB8 when null - answers its virtual
// +0x10C, which is the tail call with (object, a1, a2); v0 = the virtual's address, as the `jr $t9` leaves it.

// 0x08AC4398: the block at 0x08CFFCB0 is created once: when it is unset, 0x08B62344(8) answers a block, 0x08AC42FC(block) runs
// and the block is kept, then 0x08AC3308(block) is the tail call. A block already there answers the caller's v0 untouched.

} // namespace
} // namespace new_batch_13_p9
} // namespace gt::game

#define NEW13(address, name, kind) GT_DECOMP(address, gt::game::new_batch_13_p9::name, gt::ReturnKind::kind)
NEW13(0x08C572C8u, func_08C572C8, Word);
NEW13(0x08829DF8u, func_08829DF8, Word);
NEW13(0x08805C0Cu, func_08805C0C, Word);
NEW13(0x08885EB0u, func_08885EB0, Word);
NEW13(0x0898E41Cu, func_0898E41C, Word);
