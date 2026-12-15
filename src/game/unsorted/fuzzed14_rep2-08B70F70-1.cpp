// New batch main-236 (main-session draft, unverified): functions the gate could not reach with useful inputs, written by
// hand from `tools.disasm` as structured C. Their synthetic input shapes are the batch's shapes file (to be merged into
// config/synth_shapes.txt): a0 is an object for func_0893CBCC, a normal soft-double record for func_08B70F70, an empty
// vector for the two fill-inserts and the stream object for func_08B28768.
// `tools.frame_audit`: 0 wrong. `tools.literal_check`: 0 missing with three --allow entries (0x0FFFFFFF of func_08B70F70
// and 0x38E38E39 / 0xB6DB6DB7 of the two fill-inserts are built by a `lui` / `ori` pair whose destination register
// differs, so the tool does not resolve them). `tools.sp_loads`: none. `tools.arg_reads`: one, func_08B27E80's `t1`, which
// the callee itself sets to 0xFFF0 in the branch delay slot before it first reads it.
// Skipped, with the reason:
//   0x089EB244: a container refresh that builds four shared-handle temporaries on the frame (constructors 08A76AA0 /
//     08A76AAC, release 08A5B9EC / 08A5BAD8, list insert 08A85B1C) and asks a1 through three counters before it publishes
//     them. Every block depends on the state left by the previous one, and a wrong temporary's release changes a heap
//     object the cases never compare — not written without a route that reaches it.
//   0x088C9C08: the sprite-batch builder (the sibling of func_088C8130, hot_batch_319) — read and understood, but its two
//     nested record loops (self[0x28] blocks x 2 passes x 20 records) cost 20 guest calls per record, so a synthetic case
//     would take minutes; left for a route that reaches it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_236_f14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call with the argument registers the original sets before the jal (a0-a3, t0-t3 in order): what the callee
// does not take keeps the value the caller had.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call(rt, ctx, address, arguments);
}
// The same with float argument registers (f12-f15).
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_guest(rt, ctx, address, arguments, float_arguments);
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (call_indirect's rule).
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call_indirect(rt, ctx, target, arguments);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }
void copy_words(Runtime &rt, u32 to, u32 from, u32 words) {
    for (u32 index = 0u; index != words; ++index) put(rt, to + 4u * index, word(rt, from + 4u * index));
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// 0x0893CBCC (a0 = self): one grip/slip update step. state = self[8], q = self[0xC]. Nothing happens when state[0x69C] is
// zero or func_089557BC(self) answers non-zero. Otherwise func_089547A0(self), func_0893CA3C(self; f12 = state[0x6A8]) and
// state[0x69C] = func_0893C870(self, state[0x69C] << 4) & 0xFF run; with a non-zero low nibble of that byte: for i = 0..3
// d_i = q[0x364 + 116 * (i >> 1)] - func_08955300(self, i)[0xC8] (0 when negative) fill sp[0..0xC]; with a = d0, b = d1,
// c = d2, e = d3, rate = q[0x20]: x = a + (c - a) * rate, y = b + (e - b) * rate, u = (a + b) / 2, w = (c + e) / 2. The
// smaller of x / y (when they differ) goes through func_08B4A430(x - y; f13 = q[0x1C]) whose answer is added to
// state[0x700], and half of it accumulates; the same with u / w (f13 = q[0x18]) into state[0x6FC]. The sum goes into
// state[0x18] (the whole block is skipped when x and y are both zero, and the u / w half when u and w are both zero).
// Then func_0893C3E4(state + 0x1C, + 0x28, + 0x34, + 0x6FC, + 0x700, + 0x704), and v = state[0x54] * sum_j
// state[0x6CC + 4j] * state[0x4C + 4j] + state[0x60] * sum_j state[0x6CC + 4j] * state[0x58 + 4j] (j = 0..2) is clamped to
// at most 0 and kept in state[0x6D4] when it is above the old value. v0 = state + 0xC (the loop's leftover pointer) on
// every path that reaches the tail; the two early exits leave 0 and the first call's answer.

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// 0x08BF1298 (a0 = vector, a1 = position, a2 = count, a3 = value): the libstdc++ vector<36-byte element>::_M_fill_insert
// (nothing for count 0). vector is {begin, end, capacity}. With room (spare elements from end to capacity >= count) the
// value is copied to a 36-byte frame temporary (sp + 0xC); when count is below the elements after `position` the last
// `count` elements are constructed past the end (func_08BF0F5C), the middle is copied backwards one element at a time and
// func_08BF0E34 fills the gap; else the surplus copies of the value are constructed at the end (func_08BF0FB4), the tail
// moved there (func_08BF100C) and the old range filled. Full: a block of size + max(size, count) elements
// (func_08A5BC20, the length check func_08B5ADDC(0x08CA43C8) beyond 0x071C71C7) receives the prefix (func_08BF0E8C),
// count copies of the value (func_08BF0EF0) and the tail, the old range is destroyed (func_08BF0F4C) and freed
// (func_08A5BC54) and begin / end / capacity updated. v0 = the last call's answer, or block + bytes on the full path.

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// 0x08C4C0A0 (a0 = vector, a1 = position, a2 = count, a3 = value): the same fill-insert for 112-byte elements
// (0xB6DB6DB7 after an arithmetic >> 4, so element = 0x70). Detailed shape as func_08BF1298: room path (the value to the
// frame temporary at +0xC, func_08C4AD04 constructing the last `count` elements past the end, the backwards element copy,
// func_08C4B078 filling) or the tail path (func_08C4AE48, func_08C4B0D0, func_08C4B078), and the full path
// (func_08B35DA0 allocation with func_08B5ADDC(0x08CB4AFC) beyond 0x2492492, func_08C4B3C0 prefix and tail,
// func_08C4B35C copies, func_08C498B4 destruction, func_08B35254 free). v0 = block + bytes on the full path, the last
// call's answer otherwise, and the caller's own v0 when count is 0.

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// 0x08B70F70 (a0 = lhs, a1 = rhs, a2 = out): the soft-float double add over the library's records of 0x18 bytes
// {class, sign, exponent, -, mantissa low at +0x10, mantissa high at +0x14}, where class 0 and 1 are the NaNs, 2 zero,
// 3 normal and 4 infinity (func_08B72314's unpacking). v0 is a pointer: the NaN operand itself for a class below 2, the
// infinity of either operand, the NaN record 0x08C966B0 when two infinities of different signs meet, the zero operand
// unless both are zero (then `out` with class 2 and the sign the two share), and `out` for two normals. There the
// exponents are compared: an absolute distance of 64 or more drops the smaller mantissa (the answer takes the larger
// exponent), otherwise the smaller mantissa is shifted right by the distance, keeping the bits it drops in bit 0 of the low
// word. Equal signs add the two 64-bit mantissas, different signs subtract the smaller from the larger (a.sign 1: rhs -
// lhs, else lhs - rhs) and negate a negative difference; the result is stored with its sign and the larger exponent. A
// subtraction is then normalized to the left while the high word of (value - 1) is below 0x0FFFFFFF, and class 3 goes to
// out[0] on every path; one right shift with the dropped bit kept runs when the high word is above 0x1FFFFFFF.
void func_08B70F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 lhs = ctx.gpr[4];
    const u32 rhs = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    const u32 lhs_class = word(rt, lhs);
    if (lhs_class < 2u) {
        ctx.gpr[2] = lhs;
        return;
    }
    const u32 rhs_class = word(rt, rhs);
    if (rhs_class < 2u) {
        ctx.gpr[2] = rhs;
        return;
    }
    if (lhs_class == 4u) {
        if (rhs_class != 4u) {
            ctx.gpr[2] = lhs;
            return;
        }
        ctx.gpr[2] = word(rt, lhs + 4u) == word(rt, rhs + 4u) ? lhs : 0x08C966B0u;
        return;
    }
    if (rhs_class == 4u) {
        ctx.gpr[2] = rhs;
        return;
    }
    if (rhs_class == 2u) {
        if (lhs_class != 2u) {
            ctx.gpr[2] = lhs;
            return;
        }
        // Both zero: the fields of lhs, class 2 and the sign both share. The asm loads lhs's fields first, stores them
        // in its order (out+4 first), and only then reads the sign of lhs and rhs again: rhs may alias out.
        const u32 lhs_f4 = word(rt, lhs + 0x4u);
        const u32 lhs_f8 = word(rt, lhs + 0x8u);
        const u32 lhs_fc = word(rt, lhs + 0xCu);
        const u32 lhs_f10 = word(rt, lhs + 0x10u);
        const u32 lhs_f14 = word(rt, lhs + 0x14u);
        put(rt, out + 0x4u, lhs_f4);
        put(rt, out + 0x0u, 2u);
        put(rt, out + 0x8u, lhs_f8);
        put(rt, out + 0xCu, lhs_fc);
        put(rt, out + 0x10u, lhs_f10);
        put(rt, out + 0x14u, lhs_f14);
        put(rt, out + 0x4u, word(rt, lhs + 0x4u) & word(rt, rhs + 0x4u));
        ctx.gpr[2] = out;
        return;
    }
    if (lhs_class == 2u) {
        ctx.gpr[2] = rhs;
        return;
    }
    u32 exponent = word(rt, lhs + 8u);  // t9: the larger exponent afterwards
    u32 lhs_low = word(rt, lhs + 0x10u);
    u32 lhs_high = word(rt, lhs + 0x14u);
    u32 rhs_low = word(rt, rhs + 0x10u);
    u32 rhs_high = word(rt, rhs + 0x14u);
    const u32 distance = exponent - word(rt, rhs + 8u);
    const s32 signed_distance = signed_of(distance);
    const s32 magnitude = signed_distance > -signed_distance ? signed_distance : -signed_distance;
    if (magnitude < 0x40) {
        if (signed_of(word(rt, rhs + 8u)) < signed_of(exponent)) {
            // The rhs mantissa is shifted right by the distance.
            u32 count = 0u;
            do {
                const u32 from_high = rhs_high << 31u;
                const u32 shifted_low = rhs_low >> 1u;
                const u32 keep = rhs_low & 1u;
                const u32 shifted_high = rhs_high >> 1u;
                ++count;
                rhs_low = keep | (from_high | shifted_low);
                rhs_high = shifted_high;
            } while (distance != count);  // the rhs exponent joins the lhs one; the result keeps the lhs exponent
        } else if (signed_of(exponent) < signed_of(word(rt, rhs + 8u))) {
            // The lhs mantissa is shifted right by the distance.
            const u32 shift = word(rt, rhs + 8u) - exponent;
            u32 count = 0u;
            do {
                const u32 from_high = lhs_high << 31u;
                const u32 shifted_low = lhs_low >> 1u;
                const u32 keep = lhs_low & 1u;
                const u32 shifted_high = lhs_high >> 1u;
                ++count;
                lhs_low = keep | (from_high | shifted_low);
                lhs_high = shifted_high;
            } while (shift != count);
            exponent += count;
        }
    } else if (!(signed_of(word(rt, rhs + 8u)) < signed_of(exponent))) {
        // The rhs exponent is the larger one: the lhs mantissa is dropped.
        exponent = word(rt, rhs + 8u);
        lhs_low = 0u;
        lhs_high = 0u;
    } else {
        rhs_low = 0u;
        rhs_high = 0u;
    }
    // Both signs are read before any store (the asm never reads rhs again after its first store).
    const u32 lhs_sign = word(rt, lhs + 4u);
    const u32 rhs_sign = word(rt, rhs + 4u);
    u32 low = 0u;
    u32 high = 0u;
    u32 sign = 0u;
    if (lhs_sign == rhs_sign) {
        low = lhs_low + rhs_low;
        high = lhs_high + rhs_high + (low < lhs_low ? 1u : 0u);
        sign = lhs_sign;
    } else if (lhs_sign == 0u) {
        // rhs is the negative one: lhs - rhs.
        low = lhs_low - rhs_low;
        high = (lhs_high - rhs_high) - (lhs_low < rhs_low ? 1u : 0u);
        sign = 0u;
        if (signed_of(high) < 0) {
            const u32 borrow = low != 0u ? 1u : 0u;
            low = 0u - low;
            high = (0u - high) - borrow;
            sign = 1u;
        }
    } else {
        // lhs is the negative one: rhs - lhs.
        low = rhs_low - lhs_low;
        high = (rhs_high - lhs_high) - (rhs_low < lhs_low ? 1u : 0u);
        sign = 0u;
        if (signed_of(high) < 0) {
            const u32 borrow = low != 0u ? 1u : 0u;
            low = 0u - low;
            high = (0u - high) - borrow;
            sign = 1u;
        }
    }
    put(rt, out + 8u, exponent);
    put(rt, out + 0x10u, low);
    put(rt, out + 0x14u, high);
    put(rt, out + 4u, sign);
    // Only a subtraction normalizes to the left (the asm's tail at 0x08B71030); the same-sign add jumps straight to the
    // right-shift test. The high word of (value - 1) is taken with the borrow (low != 0) added back, as the asm does.
    // The carry of each further shift is the top bit of the low word: the asm's a0 holds low - 1 only until the loop
    // test, and its `srl a0` in the bne delay slot overwrites it on every path.
    constexpr u32 kLimit = 0x0FFFFFFFu;
    if (lhs_sign != rhs_sign) {
        u32 carry = 0u;
        bool normalize_left = true;
        const u32 before_shift = (high - 1u) + (low != 0u ? 1u : 0u);
        if (kLimit < before_shift) normalize_left = false;
        else if (before_shift == kLimit && low == 0u) normalize_left = false;
        if (normalize_left) {
            carry = low >> 31u;
            for (;;) {
                high = (high << 1u) | carry;
                const u32 next_low = low << 1u;
                const u32 borrow = next_low != 0u ? 1u : 0u;
                low = next_low;
                const u32 test = (high - 1u) + borrow;
                --exponent;
                if (kLimit < test) break;
                if (test == kLimit && low == 0u) break;
                carry = low >> 31u;
            }
        }
    }
    put(rt, out + 0x0u, 3u);
    if (0x1FFFFFFFu < high) {
        const u32 keep = low & 1u;
        const u32 shifted_low = (high << 31u) | (low >> 1u);
        high = high >> 1u;
        low = keep | shifted_low;
        ++exponent;
    }
    put(rt, out + 8u, exponent);
    put(rt, out + 0x10u, low);
    put(rt, out + 0x14u, high);
    ctx.gpr[2] = out;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// 0x08B28768 (a0 = self): one read step of the platform's binary stream reader. self[0x98] is cleared and, with the
// pending flag self[0x56] set, the virtual self[0][8] runs and func_08B272A0(self). Then self[0x30] = the mode table
// 0x08C93798[self[4]], s2 = self[0x88] (the buffer), end = s2 + self[0x8C], consumed = self[0x68], left = self[0x6C]. With
// the pending flag still set the state self[8] selects a record read into the buffer: 1 needs 0xA bytes (func_08B28704
// with self[0xC]), 2 needs 2 (func_08B27E00), 3 needs 8 (func_08B286BC), each advancing the buffer; a short buffer runs the
// virtual self[0][0xC] and answers 0. The credit loop (self[0x60], clamped to 0xFFFF, against `left`) stores the progress
// in self[0x5C..0x7C], asks func_08B28524(self) and walks the buffer by each credit until `left` is used up, summing into
// self[0x70]; self[0x58] says whether a record was completed (self[0x57] and the credit test decide). A completed record
// then runs func_08B27874(self, 0) and func_08B2797C(self), and the state 1 (func_08B29E88) / 2 (func_08B27E80) answer is
// stored at self[0xA0] / self[0x9C] and written big-endian into the buffer when self[0x58] is set (8 and 4 bytes, the
// second block 4 bytes of self[0x70] / the first 4 are not). The virtual self[0][0xC] runs once more when a record was
// written, then self[0x98] = 1, self[0x94] = the bytes written since self[0x88] and v0 = 1; the failure paths answer 0.

} // namespace
} // namespace new_batch_main_236_f14
} // namespace gt::game

#define NEW236(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_236_f14::name, gt::ReturnKind::kind)
NEW236(0x08B70F70u, func_08B70F70, Word);
