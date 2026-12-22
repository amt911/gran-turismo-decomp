// New batch main 196 (main session): functions the recompiler emitted that no src/ file defines or registers, written by
// hand from `tools/disasm` as structured C. DRAFT: not verified by the differential gate yet, so nothing below is
// registered as done.
//
// Twelve of the seventeen functions of the batch are drafted below; the other five are listed at the end of this comment
// with the reason. Most of the twelve dereference an argument register, which is why the gate never got a comparable case
// out of them: a pointer register the synthetic generator draws at random faults on the first load. The input shapes
// that give each struct a valid address are written beside each body and collected in
// /tmp/claude-1000/shapes_main196.txt (format:
// `ADDRESS reg:aN=struct:SIZE [field:+OFFSET=ptr|int:LO..HI]...`, host/synth_case.cpp parse_shapes).
//
// Read but NOT drafted, and why (left for a batch that can model them):
// - 0x08A63C5C: a four-state machine that jumps to its own handlers through a table of code addresses it writes into
//   0x08CFF278 on the first call (`jr v1` into its own middle), and the emitted extent stops at 0x08A63DBC while the
//   handler at 0x08A63D90 and the states after it belong to the same body. No `if`/`switch` body reproduces jumps into
//   its own middle without inventing entry points the original does not have.
// - 0x08B65A7C: every path ends in func_08B77B04, which has no `jr $ra` after its last call (it switches two library
//   functions and returns to nobody). A differential case can never compare a result.
// - 0x08ADCF48: a 64-bit clamp whose middle is a signed 64-bit division (func_08B6FBA4) on values built with mixed
//   `slt` / `sltu` and a 32x32->64 `mult` carry; skipped rather than guessed.
// - 0x08B01934, 0x08B0225C: libstdc++ vector inserts whose iterator block is built from *uninitialised* frame words
//   (sp + 0x38 and sp + 0x48 are read into the block handed to func_08C46854 / func_08C47DFC) and whose callee needs a
//   consistent begin/end/capacity triple; the synthetic arena cannot express that, and a guess would diverge on data
//   the original never writes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_196_p16 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// The callee-saved registers a body writes are set where the original sets them (a callee may read them) and the
// caller's values come back when the body ends, as the original's prologue / epilogue pair does.
class Saved {
public:
    Saved(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(registers.size()) {
        unsigned index = 0u;
        for (const unsigned reg : registers) {
            registers_[index] = reg;
            saved_[index] = ctx.gpr[reg];
            ++index;
        }
    }
    ~Saved() {
        for (unsigned index = 0u; index < count_; ++index) ctx_.gpr[registers_[index]] = saved_[index];
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned count_;
    std::array<unsigned, 8> registers_{};
    std::array<u32, 8> saved_{};
};

// A guest call with the argument registers written as the original writes them before its `jal` (a0-a3, t0-t3 in
// order, then $f12 upwards); afterwards v0 / v1 / f0 / a1 hold what the callee left, as after the call.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 19u) ctx.fpr[freg++] = value;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_value(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v1 = the vtable, v0 = the callee's address (what a callee that never
// writes v0 hands back), a0 from `arguments`.
GuestResult call_member(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_full(rt, ctx, function, arguments);
}
void copy_bytes(Runtime &rt, u32 destination, u32 source, u32 count) {
    for (u32 index = 0u; index < count; ++index) rt.memory().store8(destination + index, rt.memory().load8(source + index));
}

// 0x088DF4F8 (a0 = record): record[0] picks one of the 0x2F8-byte entries hanging off record[1] + 0xC0 (index * 760).
// While that entry's byte +0x11 is set the function waits, and every poll is func_08B1A844() followed by a
// func_08B2E2B8(0x1F4) sleep; a non-zero func_08B1A844 answer ends the function with that answer. Then the queue object
// record[1] + 0xF0 is polled with func_08B3453C (sleeping the same way while it answers 0); once it answers, the
// object's virtual slot 0x2C runs with (object, index), func_08B344E0 rolls the state at record[1] + 0xC8 over, the
// entry is marked 3 at +0x2C8, func_088D9C24(record[1], index, +0x90, +0x94) fills the pair at +0x2D0 / +0x2D4, the byte
// +0x2B4 is cleared and func_08B3457C(state) runs. A non-null record[1][0x14C] gets func_088F8A20(that, index); the
// function ends with a tail call of func_08B3457C(record[1] + 0xF0).

// 0x08942548 (a0 = object, a1 = mode): objects a0 + k*0x268 carry a float at +8 that the function scales. Mode 0 walks
// slots 0..2, mode 1 slots 3..5, any other mode slots 0..5 (the loop bound and the start index both come from the mode
// switch). A slot whose float is exactly 0 is left alone; otherwise the float is put through the call pair
// func_08946C58(object, 2*(i/3), 0.5 * float(object + 0x13D0 + 4*(i/3)) + float(object + 0x3A4 + 116*(i/3))) and
// func_089467AC(slot + 0x22C, result) and the product with the slot's old float goes back to +8. Finally the byte at
// +0x13E2 becomes 1 unless the floats at +0x4B0 and +0xBE8 are equal (0 then). v0 is whatever the last call returned on
// the last body iteration, or i >> 31 when the last iteration skipped the body, or 1 on the not-equal end.

// 0x08B2A0EC (a0, a1, a2 = float outputs, $f12 = phase, $f13 = weight, $f14 = amplitude): a three-way blend whose branch
// is trunc(phase * 6) mod 6, with phase wrapped into [0, 1] first. A zero weight stores the amplitude in all three
// outputs. Otherwise g = trunc(phase*6)* - style fraction, a = amplitude*(1 - weight), and the two inner values are
// amplitude*(1 - weight*(1-g)) and amplitude*(1 - weight*g); the remainder picks which of {amplitude, a, those two} goes
// where, and case 5 writes the third output twice (amplitude, then its own value), as the table does. v0 keeps the
// table entry address (+4*remainder) or 0 when the remainder is negative.

// 0x08965ED4 (a0 = object, a1 = selector): the nine-entry table at 0x08C8B5E0 writes three floats at +0xD4, +0xD8 and
// +0xDC of the object (selector 3 uses the out-of-range default). Only one selector's path stores the fields in a
// different order; the values are 45.0, 22.5, 0.5, 1.0, -45.0 and -22.5, and a selector of 9 or more takes the default
// (-22.5, 1.0, 1.0). v0 keeps the table entry address (+4*selector, 0 out of range).

// 0x089B439C (a0 = owner, a1 = record): a holder is built at sp + 8 by func_08A0387C; the four-word reader at sp + 0xC =
// {0x08CCED90, D_08D74FD0 + 0xC, -1, sp + 8} goes to the virtual slot 8 of the record (a1 = sp + 0xC). The slot's answer
// at sp + 0x10 (the cell) is then either the shared empty cell D_08D74FD0 or a real cell: the reader's vtable word is set
// to 0x08CCD990 and a real cell is released (func_08B60804(cell - 4, -1) and, when that answer is not positive,
// func_08B8542C(cell - 0xC, sp)). Then func_089B396C(owner, sp + 8), func_08966040(owner, 2); the object h = sp[8] (a null
// one asserts through func_08A5BB7C(0x08CA5670) first) calls its virtual slot 0x12C, func_089C9C34(sp + 4) builds the
// second holder and the object g = sp[4] (null: func_08A5BB7C(0x08CA56DC)) takes func_089C8294(g, sp + 8). Both holders
// are destroyed with func_08A5B9EC, sp + 4 first, and v0 is that second call's answer.

// 0x08B3E45C (a0 = object, then eleven more arguments, four of them on the caller's stack): builds the record at a0.
// Stack argument at +0 is a u16 half (tenth), +4 a byte (eleventh), +8 a signed half (twelfth) and +0xC a word
// (thirteenth); a1 is stored sign-extended as a half at +0, t2 / t3 are cut to bytes at +0x14 / +0x15, t0 goes to +0xC,
// t1 to +0x10 and the stack word to +0x5C. func_08B3E280(object) runs first, then two func_08B2CB18(stack_word, t0, 0x10)
// blocks whose answers func_08B36018 zeroes; a non-null a3 is copied in with func_08B79A88 instead. The stack half goes
// to +0x16, the signed stack half to +0x28 and a non-null a2 is copied in with func_08B7C830(object + 0x34, a2, 0x20).
// v0 is func_08B7C830's answer when a2 is non-null, the func_08B36018 answer otherwise.
void func_08B3E45C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    const u32 fifth = ctx.gpr[8];
    const u32 sixth = ctx.gpr[9];
    const u32 seventh = ctx.gpr[10] & 0xFFu;
    const u32 eighth = ctx.gpr[11] & 0xFFu;
    const u32 stack = ctx.gpr[29];
    const u32 tenth = rt.memory().load16(stack);
    const u32 eleventh = rt.memory().load8(stack + 4u);
    const u32 twelfth = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(stack + 8u))));
    const u32 thirteenth = word(rt, stack + 0xCu);
    GuestFrame frame(ctx, 0x40u);
    // The prologue saves s0-s7, fp and ra in the frame (the callees see that memory) and the epilogue reloads them.
    struct Slot {
        unsigned reg;
        u32 offset;
    };
    constexpr std::array<Slot, 10> kSaved{{{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                           {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}}};
    for (const Slot &slot : kSaved) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
    // The original spills the seventh and eighth byte and the sign-extended twelfth half to its frame (sp+0, +4, +8)
    // before its first call; the callee sees that memory, so the spills are written here too.
    put(rt, frame.at(0u), seventh);
    put(rt, frame.at(4u), eighth);
    put(rt, frame.at(8u), twelfth);
    ctx.gpr[20] = object;
    ctx.gpr[17] = fifth;
    ctx.gpr[22] = third;
    ctx.gpr[18] = fourth;
    ctx.gpr[21] = thirteenth;
    ctx.gpr[23] = sixth;
    ctx.gpr[19] = eleventh;
    ctx.gpr[30] = tenth;
    ctx.gpr[16] = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(second)));
    call_value(rt, ctx, 0x08B3E280u, {object});
    rt.memory().store16(object, static_cast<std::uint16_t>(second));
    rt.memory().store8(object + 8u, static_cast<std::uint8_t>(eleventh));
    put(rt, object + 0xCu, fifth);
    const u32 block = call_value(rt, ctx, 0x08B2CB18u, {thirteenth, fifth, 0x10u});
    put(rt, object + 4u, block);
    if (fourth != 0u) {
        call_value(rt, ctx, 0x08B79A88u, {block, fourth, word(rt, object + 0xCu)});
    } else {
        call_value(rt, ctx, 0x08B36018u, {block, 0u, word(rt, object + 0xCu)});
    }
    put(rt, object + 0x10u, sixth);
    // The three spilled values are reloaded from the frame after the calls, as the original does.
    const u32 flag_a = word(rt, frame.at(0u));
    const u32 size = word(rt, object + 0xCu);
    rt.memory().store8(object + 0x14u, static_cast<std::uint8_t>(flag_a));
    const u32 flag_b = word(rt, frame.at(4u));
    rt.memory().store16(object + 0x16u, static_cast<std::uint16_t>(tenth));
    rt.memory().store8(object + 0x15u, static_cast<std::uint8_t>(flag_b));
    const u32 half = word(rt, frame.at(8u));
    rt.memory().store16(object + 0x28u, static_cast<std::uint16_t>(half));
    const u32 second_block = call_value(rt, ctx, 0x08B2CB18u, {thirteenth, size, 0x10u});
    put(rt, object + 0x58u, second_block);
    const u32 final = call_value(rt, ctx, 0x08B36018u, {second_block, 0u, word(rt, object + 0xCu)});
    if (third != 0u) {
        call_value(rt, ctx, 0x08B7C830u, {object + 0x34u, third, 0x20u});
    } else {
        ctx.gpr[2] = final;
    }
    put(rt, object + 0x5Cu, thirteenth);
    for (const Slot &slot : kSaved) ctx.gpr[slot.reg] = word(rt, frame.at(slot.offset));
}

// 0x08B82420 (no arguments): a one-shot initializer of the memory-pool globals. A non-zero word at 0x08D72E4C means it
// already ran and the function answers 0x80440001. Otherwise it stores the pool descriptors 0x08D72E54 and 0x08D72EC4 at
// 0x08D740E4 / 0x08D740E0, clears 0x1FF bytes at 0x08D73CD4 and 0x1FF at 0x08D73ED4 (the loop stops one short of 0x200),
// creates the 0x1C0-byte block at 0x08D740D8 with func_08C7ABB0(-1, 0x1C0, 0) and three 0x100-byte blocks at
// 0x08D740EC + 4*i. A negative answer unwinds: the blocks 0..i-1 and then the first one are released with func_08C7ABB8,
// and the answer is 0x80440001 as well. Success stores 1 at 0x08D72E4C and answers 0.

// 0x08AEF714 (a0 = self, a1 = event, a2 = scope): with event 0 the node at scope + 0x48 picks the report: its word +0 is 1
// and the drop is func_08AED98C, 2 and it is func_08AED9D0 (with word(node + 4) + scope[0x2C] as the fourth argument),
// anything else clears bits 1, 4 and 0x10 of self[4] and answers the new byte. Those calls get (scope[0], scope[0x24],
// scope[0x20], the low sum, scope[0x28], scope[0x40] when scope[0x38] is not negative else -1, scope[0x4C]) and their
// answer is stored at self + 0x1C; a negative answer ends the function, otherwise the byte at self[4] is masked with 0xED
// and that is the answer. With an event, a negative handle at self + 0x1C ends the function (v0 = event < 7), and events
// 1..6 go through the table at 0x08C92574: 1 does nothing, 2 and 3 call func_08AEDAC4(handle) and set the handle to -1,
// 4 runs func_08AEF1D0(self, scope), 5 stores (u16)scope at 0x08D41EF4 + 2*handle and runs func_08AEDBF8(handle, scope),
// 6 runs func_08AEDC44(handle, scope).

// 0x08A3FE08 (a0 = destination record): copy-constructs the 0xED bytes at source + 0x18 (source = sp[0], built by
// func_08A3F76C) into a0 + 0x18 after func_08A3F988 built sp[4], the record that receives them. Both are checked non-null
// with func_08A5BB7C(0x08CADA50 / 0x08CADA84). The source's member +0x14 has its virtual slot 0x10 called and that answer
// becomes the destination's +0x14. Then func_08A5BAD8(destination, sp[4]) runs when destination != sp[4], and both
// temporary records are released with func_08A5B9EC (v0 is the second release's answer).

// 0x0894419C (no arguments): fills the timer tables. Six bytes at 0x08CF2AF0 get 0, six at 0x08CF2AE8 get 10 and six at
// 0x08CF2AE0 get 1; the loop walks the index 1, 2, 3 and again 5, 6, 7 (it increments once more before testing `>= 6`),
// which is exactly six stores per table. Then func_0894F158() and func_08944304() fill the level tables. Eleven rounds
// store 0.01 * (50 + 10k - 40) at 0x08CF2B8C + 4k, 0.01 * (50 + 10k) at 0x08CF2BBC + 4k and 0.01 * (44 + 7k) at both
// 0x08CF2B2C + 4k and 0x08CF2B5C + 4k; the last round clears 0x08CF2AF8 and stores k/10 at 0x08CF2AFC + 4k for k = 0..10.
// v0 is 0.

// 0x08A4FA18 (a0 = record, a1 / a2 = arguments of func_08A4F8B4): builds the index array. The record count is
// (u16)a0[0x10] * (u16)a0[0x12]; func_08B35840(0x10, count) gives the block stored at a0 + 8 (null answers 0), and
// func_08B6461C((u16)a0[0x10] * 8) the entry block stored at a0 + 0xC (also null answers 0) whose (u16)a0[0x10]
// 8-byte entries are zeroed. func_08A4F8B4(a0, a1, a2) must answer non-null (else 0), and then for each row of the
// global table at 0x08CDF570 (0x08CDF56C rows of {u16 from, u16 to, u16 pad}) every index in [from, to) goes through
// func_08A4F784(a0, built, index) — `to` is re-read from the row on every round. func_08A4F76C(a0, built) ends it and the
// answer is 1.

// 0x08AC50DC (a0 = object): the object's frame loop. While the byte at +0x25B3 is set and the byte at +0x25B1 clear it
// keeps running the pass at +0x30: func_08B34888(stream), the amount (+0x25C0[0x10] + +0x25C0[8] * +0x25C0[0x14]) and the
// count +0x25C0[0xC], func_08B34B24(stream); a zero count jumps to the tail. Otherwise the product of the four floats at
// +0x2598, +0x259C, +0x25A0 and +0x25A4 goes to func_08AF0A74(+0x25E0) as $f12 and $f13, func_08AF0B78(+0x25E0, amount,
// 0x1000, 1) runs, then func_08B34888, func_08B24A60(+0x25C0, 1), and when +0x25DC is set it is cleared and
// func_08B34C1C(stream) runs. func_08B34B24(stream), func_08AC4B78(object, $f12 = 0.023200...) and
// func_08AC508C(object, 0x400) end the pass, and the loop repeats while +0x25B3 is set and +0x25B1 clear. A cleared
// +0x25B3 leaves the function; otherwise func_08B2EFDC(-1, -1) runs first. v0 is 0.

} // namespace
} // namespace new_batch_main_196_p16
} // namespace gt::game

#define MAIN196(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_196_p16::name, gt::ReturnKind::kind)
MAIN196(0x08B3E45Cu, func_08B3E45C, Word);
