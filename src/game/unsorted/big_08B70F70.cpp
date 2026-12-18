// Big function 0x08B70F70 (a0 = lhs, a1 = rhs, a2 = out): the soft-float double add of the library's 0x18-byte records.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace big_08B70F70 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

s32 signed_of(u32 value) { return static_cast<s32>(value); }

// 0x08B70F70 (a0 = lhs, a1 = rhs, a2 = out): the soft-float double add over the library's records of 0x18 bytes
// {class, sign, exponent, -, mantissa low at +0x10, mantissa high at +0x14}, where class 0 and 1 are the NaNs, 2 zero,
// 3 normal and 4 infinity (func_08B72314's unpacking). v0 is a pointer: the NaN operand itself for a class below 2, the
// infinity of either operand, the NaN record 0x08C966B0 when two infinities of different signs meet, the zero operand
// unless both are zero (then `out` with class 2 and the sign the two share), and `out` for two normals. There the
// exponents are compared: an absolute distance of 64 or more drops the smaller mantissa (the answer takes the larger
// exponent), otherwise the smaller mantissa is shifted right by the distance, keeping the bits it drops in bit 0 of the low
// word. Equal signs add the two 64-bit mantissas, different signs subtract the smaller from the larger (a.sign 1: rhs -
// lhs, else lhs - rhs) and negate a negative difference; the result is stored with its sign and the larger exponent, then
// normalized: class 3 goes to out[0], a difference (not a sum: the add jumps past it) has the mantissa shifted left
// (exponent down) while the high word minus one plus one when the low word is non-zero is below 0x0FFFFFFF, and one right shift with the dropped bit kept runs when the high
// word is above 0x1FFFFFFF.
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
        // Both zero: the fields of lhs, class 2 and the sign both share.
        put(rt, out + 0x0u, 2u);
        put(rt, out + 0x4u, word(rt, lhs + 4u) & word(rt, rhs + 4u));
        put(rt, out + 0x8u, word(rt, lhs + 8u));
        put(rt, out + 0xCu, word(rt, lhs + 0xCu));
        put(rt, out + 0x10u, word(rt, lhs + 0x10u));
        put(rt, out + 0x14u, word(rt, lhs + 0x14u));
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
    const u32 lhs_sign = word(rt, lhs + 4u);
    u32 low = 0u;
    u32 high = 0u;
    u32 sign = 0u;
    // Only a difference needs the left normalization (0x08B71048); a sum of two normal mantissas jumps to 0x08B710DC.
    const bool subtract = lhs_sign != word(rt, rhs + 4u);
    if (!subtract) {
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
    // The left normalization, the compiler's blocks: the loop runs while the high word minus the borrow of the low word is
    // below 0x0FFFFFFF; a value of exactly the limit with a non-zero low word shifts once more.
    constexpr u32 kLimit = 0x0FFFFFFFu;
    u32 carry = 0u;
    bool normalize_left = subtract;
    const u32 before_shift = (high - 1u) + (low != 0u ? 1u : 0u);
    if (!subtract || kLimit < before_shift) normalize_left = false;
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
            // At the limit the loop goes on only while the low word is non-zero. The branch's delay slot (0x08B710D0,
            // `srl a0, t2, 31`) runs on every pass, so the carry is the low word's top bit in each case.
            if (test == kLimit && low == 0u) break;
            carry = low >> 31u;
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

} // namespace
} // namespace big_08B70F70
} // namespace gt::game

GT_DECOMP(0x08B70F70u, gt::game::big_08B70F70::func_08B70F70, gt::ReturnKind::Word);
