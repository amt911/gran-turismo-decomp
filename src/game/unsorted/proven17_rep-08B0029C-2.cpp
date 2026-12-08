// New batch main 200: twelve functions of 116-124 instructions, written by hand from `tools/disasm` (the old drafts of
// 2026-11-20/21 where one existed, re-read against the asm and corrected). Every step is the original's, in the
// original's order: a delay slot runs before its branch / call (a branch-likely delay slot only when the branch is
// taken), `lui [HI]` immediates are the relocated high half of the printed `[LO]` address, callee-saved registers are
// set where the asm sets them and put back at the end, and v0 ends as the asm leaves it on every exit path. No names:
// none has evidence.
//
// The element-count idioms are the original's own arithmetic, not a rewrite: `(end - begin) >> 2` times 0x2FA0BE83
// (43's inverse modulo 2^32: 0xAC-byte records) and `(node - base) >> 4` times 0xEEEEEEEF (15's inverse: 0xF0-byte
// records) both take the low product word, so a non-multiple pointer difference gives the original's own answer.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_200_p17 {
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

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose v0 / v1 / f0 stay in the registers like the original's.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers written as the original writes them before its `jal` (a0-a3, t0-t3 in
// order); a register the call does not name keeps what an earlier step left there.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
// The same for a callee whose v1 the original reads afterwards.
GuestResult call_both(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments);
}
// A virtual call the way the compiler issues it: v1 = vtable (object[0]), v0 = the slot's function, then `jalr v0`.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }
u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<s8>(value))); }
u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<s16>(value))); }
// The high half a relocated `lui` leaves in its register (a `lw` through it is the [LO] the disassembly prints): the
// value a callee that never writes v0 hands back when the original calls through another register.
u32 address_high(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

// s0-s7 and fp are callee-saved: the body sets them where the original sets them and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};
// f20 is callee-saved too.
class SavedFloat20 {
public:
    explicit SavedFloat20(AllegrexContext &ctx) : ctx_(ctx), f20_(ctx.fpr[20]) {}
    ~SavedFloat20() { ctx_.fpr[20] = f20_; }
    SavedFloat20(const SavedFloat20 &) = delete;
    SavedFloat20 &operator=(const SavedFloat20 &) = delete;

private:
    AllegrexContext &ctx_;
    float f20_;
};

// --- 0x08A5159C ---------------------------------------------------------------------------------------------------
// (self = a0): under the lock 0x08CF6D34 (func_08B344E0 / func_08B3457C) byte self + 0x5C cleared, then the entries of
// the ring self + 0x10 (halfword each) / self + 0x28 (flag byte) are walked from index (word +0x24) down to that index
// plus one modulo the halfword count +0x1C inclusive: a flag byte whose bit 0 is clear and a non-zero entry halfword
// pick the object (word self, or word self + 4 when bits 1-2 of the flag are 3), which is asked through
// func_08C7ACB0(object, entry, frame + 0x18) and then gets func_08C7ACA8(object, entry again, a record built at frame
// +0: word +0x20 of the answer shifted 6, the byte +9 / byte +0xB difference shifted 6, the byte +8 / +9 / (+8 >> 1)
// halves, zero, and word self + 0xC plus index * halfword self + 0x1E). The flag byte then gets bit 0 and self + 0x24
// steps down (wrapping to count - 1). func_08B28C44(self + 0x30) follows the unlock; the whole round repeats while
// byte self + 0x5C stays clear. v0 = that byte (non-zero on the exit), v1 untouched.

// --- 0x088E6250 ---------------------------------------------------------------------------------------------------
// (self = a0): runs the state machine of the two objects word self and word self + 4 in turn. Per object: with the word
// at +0x50C equal to 1 the lock word at +0x508 is taken when it is zero (an `ll`/`sc` test-and-set), then on the word
// at +0x530: 0 stores 0 back; 1 asks the virtual at vtable +0x90 with 1 (only for the first object, and only when its
// word +0x534 is not 1) or 0; 2..5 ask the virtuals at vtable +0x94 / +0x98 / +0x9C / +0xA0 with no argument; 6 (and
// every value above 6) first calls func_088E60B4(self) and func_088EE660(object) when the first object's second word
// holds an object whose state is 6, and asks the virtual at vtable +0x8C if that answered non-zero. The answer goes
// back to +0x530: non-zero calls func_088ECAC8(object), zero clears the byte at +0x525. The lock word is then set back
// to zero when it reads 1. v0 = 2 on the normal exit.

// --- 0x089A9E58 ---------------------------------------------------------------------------------------------------
// (self = a0, pairs = a1, extra = a2, f12 = a scale): builds two point pairs and hands them to the virtual at vtable
// +0x10C of self. With a positive scale: the direction from pairs[0]/pairs[1] to pairs[2]/pairs[3] times the scale
// halved and divided by its length gives (step_x, step_y), and two steps along pairs (8 bytes each, two points per
// step: (x + step_y, y - step_x) then (x - step_y, y + step_x)) fill frame +0..+0x1F while extra's 16-byte records
// fill frame +0x20..+0x3F; the call gets (self, word 0x08C8CC14, 4, frame, extra ? frame + 0x20 : 0). Otherwise the
// frame gets extra's first and second records around pairs' two points and the call gets (self, word 0x08C8CC24, 2,
// frame + 0x20, extra ? frame : 0). v0 = that answer. The register spins before each block only spend time.

// --- 0x0888A2A8 ---------------------------------------------------------------------------------------------------
// (self = a0, other = a1): with other null, func_088BA... the pair of words self + 0x40 (begin / end of a vector of
// 0xAC-byte records) is emptied first: a non-empty one through func_08BAAD9C(begin, end), an empty one through
// func_08BAB0A0(end, 0, frame + 0xAC), and a local {vtable 0x08CC3528, 0} at frame +0x150 is turned into {0x08CC1AA8, 0}
// (the same local at frame +0xA4 is built on the way). func_088CD73C(self, other) then runs, other's virtual at vtable
// +8 answers a count: below the vector's size the records from begin + count * 0xAC to end move down through
// func_08BAAD9C, otherwise count - size records are appended through func_08BAB0A0(end, count - size, frame). Then for
// every record (begin + i * 0xAC): other's virtual at vtable +0x18 is asked, and a non-zero answer gets
// func_088CD9C8(record, that answer, other's virtual at vtable +0x3C). v0 = 0.

// --- 0x089C8818 ---------------------------------------------------------------------------------------------------
// (out = a0, first = a1, second = a2): *first / *second are std::string-like: the word before the data pointer holds
// the length. func_08B88F44(frame + 0xC, first) builds a temporary first. When *first is shorter than *second the
// empty representation 0x08D74FD0 takes first's place and the compare flag comes from the caller's s5, which this path
// never writes. Otherwise func_08B8D96C(frame + 8, first, len(*first) - len(*second), len(*second)) slices *first,
// func_08B36170(*second, that slice, the smaller length, that length's slot) compares them, and the slice is released
// (unless it is the empty representation 0x08D74FD0, and unless func_08B60804(slice - 4, -1) answers above zero:
// func_08B8542C(slice - 0xC, frame + 2)). func_08B89054(frame + 0xC, second) runs when the compare answered non-zero
// or the lengths were equal. Unless func_08AA43CC(frame + 0xC) answers non-zero: func_08A5CC40(out),
// func_08B89124(frame + 4, it, frame + 0xC), func_08B855E0(frame + 0xC, frame + 4) and the release of frame + 4.
// func_08AA58D4(out, frame + 0xC) and the release of frame + 0xC finish. v0 = out, except on the last release path,
// whose call's answer is what the asm leaves in v0.

// --- 0x08B0029C ---------------------------------------------------------------------------------------------------
// (self = a0, record = a1, pair = a2, quad = a3, triple = t0, triple_b = t1, flag_a = t2, flag_b = t3, then the
// caller's stack words at +0, +4, +8): quad's four floats go to self + 0..+0xC, pair's three to self + 0x20, triple's
// three to self + 0x38 (three zeros when triple is null), self + 0x80 / +0x8C are zeroed and the halfword +0xE2 gets
// flag_a | (flag_b ? 0x10 : 0) | (stack byte +0 ? 0x20 : 0) | (stack byte +8 ? 0 : 0x80); +0xE0 gets the stack word +4's
// low half, +0xEA / +0xEC / +0xD0 become -1, +0xD8 the record, +0xD4 / +0xDC zero. func_08BAE278(self, frame + 0x14:
// the record's +0x24, +0x28, +0x2C) forwards (self, frame + 0x14), and its v0 / v1 pairs go to frame +0 / +4 and
// frame +0x30 / +0x34 before func_08BAC284(frame + 0x20, v0, v1); func_08C46508(self + 0x20, frame + 0x20), +0xE6
// becomes 0x7FFF, func_08AFEA88(self), func_08AFEB98(self, frame + 8: triple_b's three floats or zeros),
// func_08B055EC(self + 0xB0) and func_08AFFCF4(self) follow. v0 = its answer.
void func_08B0029C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 pair = ctx.gpr[6];
    const u32 quad = ctx.gpr[7];
    const u32 triple = ctx.gpr[8];
    const u32 triple_b = ctx.gpr[9];
    const u32 flag_a = ctx.gpr[10] & 0xFFu;
    const u32 flag_b = ctx.gpr[11] & 0xFFu;
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[19] = self + 0x20u;
    ctx.gpr[18] = triple_b;
    ctx.gpr[17] = self;
    ctx.gpr[12] = record;  // t4 = a1 (`addu t4, a1, zero` at 0x2A4)
    // The caller's stack bytes are loaded between the quad stores, as the asm does (they may alias self).
    put_float(rt, self, float_at(rt, quad));
    put_float(rt, self + 4u, float_at(rt, quad + 4u));
    const auto quad_z = float_at(rt, quad + 8u);
    const u32 stack_first = byte_u(rt, frame.at(0x60u));
    put_float(rt, self + 8u, quad_z);
    const auto quad_w = float_at(rt, quad + 0xCu);
    const u32 stack_third = byte_u(rt, frame.at(0x68u));
    put_float(rt, self + 0xCu, quad_w);
    const u32 member = record + 0x24u;
    put_float(rt, self + 0x20u, float_at(rt, pair));
    put_float(rt, self + 0x24u, float_at(rt, pair + 4u));
    put_float(rt, self + 0x28u, float_at(rt, pair + 8u));
    if (triple != 0u) {
        put_float(rt, self + 0x38u, float_at(rt, triple));
        put_float(rt, self + 0x3Cu, float_at(rt, triple + 4u));
        put_float(rt, self + 0x40u, float_at(rt, triple + 8u));
    } else {
        put(rt, self + 0x38u, 0u);
        put(rt, self + 0x40u, 0u);
        put(rt, self + 0x3Cu, 0u);
    }
    put(rt, self + 0x80u, 0u);
    put(rt, self + 0x88u, 0u);
    put(rt, self + 0x84u, 0u);
    put(rt, self + 0x8Cu, 0u);
    put(rt, self + 0x94u, 0u);
    put(rt, self + 0x90u, 0u);
    u32 flags = flag_a | (flag_b != 0u ? 0x10u : 0u);
    flags |= stack_first != 0u ? 0x20u : 0u;
    flags |= stack_third != 0u ? 0u : 0x80u;
    const u32 stack_second = word(rt, frame.at(0x64u));  // loaded before the member stores below
    put(rt, self + 0xD8u, record);
    put16(rt, self + 0xE2u, flags);
    put16(rt, self + 0xECu, 0xFFFFFFFFu);
    put(rt, self + 0xD0u, 0xFFFFFFFFu);
    put16(rt, self + 0xEAu, 0xFFFFFFFFu);
    put16(rt, self + 0xE0u, stack_second & 0xFFFFu);
    put(rt, self + 0xD4u, 0u);
    put(rt, self + 0xDCu, 0u);
    const auto member_x = float_at(rt, member);
    const auto member_z = float_at(rt, member + 8u);
    const auto member_y = float_at(rt, member + 4u);
    put_float(rt, frame.at(0x14u), member_x);
    put_float(rt, frame.at(0x18u), member_y);
    put_float(rt, frame.at(0x1Cu), member_z);
    // The registers the asm leaves live at the calls below: a3 is the stack byte loaded at 0x2F0 (no later write),
    // t2 / t3 the andi'd flags, s0 = sp + 0x20 (`addiu s0` at 0x3AC, before the first call).
    ctx.gpr[7] = stack_third;
    ctx.gpr[10] = flag_a;
    ctx.gpr[11] = flag_b;
    ctx.gpr[16] = frame.at(0x20u);
    const GuestResult forwarded = call_both(rt, ctx, 0x08BAE278u, {self, frame.at(0x14u), 0xFFFFFFFFu});
    put(rt, frame.at(0u), forwarded.v0);
    put(rt, frame.at(4u), forwarded.v1);
    put(rt, frame.at(0x30u), forwarded.v0);
    put(rt, frame.at(0x34u), forwarded.v1);
    call(rt, ctx, 0x08BAC284u, {frame.at(0x20u), forwarded.v0, forwarded.v1});
    call(rt, ctx, 0x08C46508u, {self + 0x20u, frame.at(0x20u)});
    put16(rt, self + 0xE6u, 0x7FFFu);
    call(rt, ctx, 0x08AFEA88u, {self});
    if (triple_b != 0u) {
        const auto third_z = float_at(rt, triple_b + 8u);
        const auto third_x = float_at(rt, triple_b);
        const auto third_y = float_at(rt, triple_b + 4u);
        put_float(rt, frame.at(0x10u), third_z);
        put_float(rt, frame.at(8u), third_x);
        put_float(rt, frame.at(0xCu), third_y);
    } else {
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), 0u);
        put(rt, frame.at(0x10u), 0u);
    }
    call(rt, ctx, 0x08AFEB98u, {self, frame.at(8u)});
    call(rt, ctx, 0x08B055ECu, {self + 0xB0u});
    call(rt, ctx, 0x08AFFCF4u, {self});
}

// --- 0x08C48CDC ---------------------------------------------------------------------------------------------------
// (self = a0, first = a1, second = a2): the iterator records *first (frame + 0x10: its words at +0, +4, +8, +0xC) and
// *second (frame + 0: the same) are copied to the frame and nothing else happens when first[2] equals second[2]. With
// self + 0xC set, its entry's index ((first[2] - word(word(self + 4))) >> 4 times 0xEEEEEEEF, truncated to a halfword)
// goes to func_08C46DAC(self + 0xC, index, self, second[1]). func_08C46D74(first[2], frame + 0x10, first[2]) then
// answers a slot whose sign-extended halfword times 0xF0, added to word(first[4]), is the next position (zero when the
// halfword is non-negative); the loop repeats while that position is not second[2], each round calling
// func_08C46DAC(previous position, its index, self, it) and func_08C46D74(it, frame + 0x10, it) and keeping the position
// in frame +0x18 / +0x1C. At the end func_08C46DAC(position, the index of self's word +8, self, position) runs.
// v0 = its answer, or word(first) on the early exit.

// --- 0x08902F00 ---------------------------------------------------------------------------------------------------
// (out = a0, self = a1, other = a2, f12 = a position): with a position at or below zero, or above self's word +0x14,
// *other's 12 bytes are copied to frame + 0x14, its +4 float raised by 0.5, frame +0x50 / +0x54 set to 0 / -1 and
// func_08902554(self, frame + 0x20, frame + 0x14) run; func_0890265C(self, frame + 0x14, {frame + 0x50, frame + 0x54})
// then answers the value that is used as the position (zero when it is not positive); a negative one writes 0 to out
// and -1.0 to out + 4. func_08900F94(self) is asked with that position, and with a positive count at self + 0x54 the
// records at word(self + 0x58) (+ i * 0x28) are tried in a zig-zag walk over the indices (i & 1 ? sum : difference,
// wrapped into [0, count) by the count): func_08902C00(frame + 0xC, self, other, record, the next record or the first)
// writes a float at frame + 0x10, and the walk ends when it is at least zero (out + 4 = it, out = frame + 0xC). An
// exhausted walk writes out + 4 = -1.0 and out = 0. v0 = out.

// --- 0x08A4D0E8 ---------------------------------------------------------------------------------------------------
// (self = a0, text = a1, a2 = the draw selector, a3 = the number of lines, t0 = a flag byte, t1 = a second flag byte,
// f12 = f20 the line step): lays out `a3` lines of text (the prologue stores a3 and t1's byte at frame +0 / +4): each
// round cuts the line at the cursor up to '\n' or the terminator (the length is the characters after the first, so a
// line starting with '\n' or a terminator is empty), allocates 0x1E + length + 1 bytes rounded down to a 16-byte
// multiple on the guest stack, copies the line there through func_08B7C830 and terminates it, stores a zero float at
// self + 0x28 and calls func_08A4CFCC(self, copy, a2, t0's byte, 1). Then self + 0x34 rises to self + 0x28 when it was
// lower, and self + 0x28 becomes (self + 0x50 - self + 0x48) - self + 0x28, halved when the low two bits of the byte
// self + 0x58 are 1 (left alone for 0 and 3). When the second flag byte is set, func_08A4CFCC(self, copy, a2, t0's
// byte, 0) runs again, then func_08A4CF24(self) ends the round; the next line starts after the '\n'. v0 = the line
// count the loop's last test loads (the a3 argument).

// --- 0x08B5A018 ---------------------------------------------------------------------------------------------------
// (self = a0, want = a1): the pool of 0xFF 16-byte entries at self (heads at self + 0x200 / +0x204, the spare index at
// +0x206, the used count at +0x208). With the used count below want the list at self + 0x204 is walked: each round
// func_08B59BC0(self, self + 0x204, entry) publishes and func_08B59D6C(self, entry) collects the entry, the round
// repeats while the count is still short (an exhausted list answers 0xFF). From the list at self + 0x200 the first
// entry whose count (halfword +6) reaches want is taken, keeping the largest count seen (short ones are walked through
// the byte +3 links), the tail of that chain raises the used count and stores it at self + 0x208; an entry whose count
// is exactly want is published with func_08B59BC0(self, self + 0x200, it) and answers that entry. Otherwise the spare
// entry at index (signed) byte self + 0x206 takes the remainder: its byte +3 moves to self + 0x206, +5 = the found
// entry, +4 = the found entry's +4, +6 = want, +8 = the found entry's +8; the previous entry's +5 is re-linked, the
// found entry keeps count - want with its +8 advanced by want * 0x2000, and its +4 becomes the spare index's low byte.
// v0 = the spare index (signed) or 0xFF.

// --- 0x08C55DF0 ---------------------------------------------------------------------------------------------------
// (out = a0, text = a1, flag = a2's low byte): *out cleared, the record at text + word(word(text) - 0xC) inspected.
// When its word +0x14 is zero the object at +0x70 (when set) is asked through func_08C70238 and the record reloaded;
// with `flag` set, or with bit 0x1000 of its word +0xC clear, the flags step follows. Otherwise the record's word +0x78
// is a byte cursor (words +8 / +0xC; exhausted asks the virtual +0x24, advancing asks +0x28) and the record's word
// +0x7C a table whose byte +0x18 array (sign-extended) tests bit 8 of the character and of each following one, the
// cursor advancing; -1 or a character without bit 8 ends the run. The flags step reloads the record: a non-zero word
// +0x14 ends the function with a tail call to func_08C54CFC(record, that word | 4); otherwise *out becomes 1 and v0 = 1.

// --- 0x08B01D1C ---------------------------------------------------------------------------------------------------
// (a0 = a pointer to the container, a1 = where the result goes, a2..a3, t0..t3 and the caller's stack words +0x40,
// +0x44, +0x48, +0x4C complete the element description): the element is looked up, or inserted. With *out null,
// func_08B01804(container, a3, t3) is asked and its answer stored at *out; zero asks func_08B01934(container, a3, t3)
// the same way, and an answer there moves the base entry's halfword +0xEC into the new element's +6 and the element's
// index ((*out - container[0x44]) >> 3) into the base's +0xEC. An existing element whose halfword 0 has bit 0 clear
// goes through func_08B01154(element, container). func_08B011F0(element, container, a2, t0, t1, stack +0x40,
// stack +0x44, t3) then looks it up; zero asks func_08B01B2C(container, a2, t0, t1, stack +0x40, stack +0x44) to build
// one, which also gets the previous entry's halfword +4 into its +0x52 and its own index ((element - container[0x60]) >>
// 2 times 0x3CF3CF3D) into that halfword. The element's byte +0x51 becomes 1 and the three descriptors (t2's, stack
// +0x48's and stack +0x4C's first three words) land at +0x0C / +0x14, +0x18 / +0x20 and +0x00 / +0x08. v0 = the
// element, or 0 when neither call made one.

} // namespace
} // namespace new_batch_main_200_p17
} // namespace gt::game

#define MAIN200(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_200_p17::name, gt::ReturnKind::kind)
MAIN200(0x08B0029Cu, func_08B0029C, Word);
