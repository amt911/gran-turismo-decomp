// Functions from 08B6C000 on, in address order.
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x08B6C020 (f12 = the value): integer square root. |x| above the largest finite float goes through x + x * x; zero
// returns x; a negative one is (x - x) / (x - x), which the PSP answers as the negative quiet NaN 0xFFC00000. The
// normal / subnormal paths normalise the mantissa, halve the exponent and run 25 restoring-division steps, then build
// the result from the mantissa (rounded by its lowest bit when the remainder is non-zero) and half the exponent.
GT_FUNCTION(0x08B6C020u, func_08B6C020, Float, (Game &, float value)) {
    const u32 bits = std::bit_cast<u32>(value);
    const u32 magnitude = bits & ~(1u << 31u);
    if (magnitude > 0x7F7FFFFFu) {
        const float next_f0 = value + hot::psp_mul(value, value);
        return next_f0;
    }
    if (magnitude == 0u) {
        return value;
    }
    if (static_cast<s32>(bits) < 0) {
        const float next_f0_2 = std::bit_cast<float>(0xFFC00000u);
        return next_f0_2;
    }
    u32 exponent = bits >> 23;
    u32 mantissa = bits;
    if (magnitude <= 0x007FFFFFu) {
        u32 shifts = 0u;
        if ((bits & 0x00800000u) == 0u) {
            do {
                mantissa = mantissa << 1;
                ++shifts;
            } while ((mantissa & 0x00800000u) == 0u);
        }
        exponent = (exponent - shifts) + 1u;
    }
    mantissa &= 0x007FFFFFu;
    u32 root = (mantissa | 0x00800000u);
    const u32 biased = exponent - 0x7Fu;
    if ((biased & 1u) != 0u) root = root << 1;
    u32 remainder = root << 1;
    const u32 half = static_cast<u32>(static_cast<s32>(biased) >> 1);
    u32 trial = 0u;
    u32 answer = 0u;
    u32 bit = 0x01000000u;
    for (u32 steps = 0x19u; steps != 0u; steps = steps - 1u) {
        const u32 next = trial + bit;
        if (!(static_cast<s32>(remainder) < static_cast<s32>(next))) {
            remainder = remainder - next;
            answer = answer + bit;
            trial = next + bit;
        }
        remainder = remainder << 1;
        bit = bit >> 1;
    }
    if (remainder != 0u) answer = answer + (answer & 1u);
    const u32 result = (static_cast<u32>(static_cast<s32>(answer) >> 1) + 0x3F000000u) + (half << 23);
    const float next_f0_3 = std::bit_cast<float>(result);
    return next_f0_3;
}

// func_08B6D564(f12 = x, f13 = tail; f0 result): a cosine-style polynomial in x * x from the constants at 0x08CB64C0..0x08CB64E4 (0x08CB64C0 is the value returned for a tiny x). a = |x| as integer bits. When a <= 0x31FFFFFF and trunc(x) == 0 the answer is the float at 0x08CB64C0. Otherwise p = ((((C4 * x^2 + C8) * x^2 - CC) * x^2 + D0) * x^2 - D4) * x^2 + D8, r = x^2 * p (the original multiplies in this order):
// a <= 0x3E999999: C0 - (DC * x^2 - (x^2 * r - x * tail)); a above that: the bits a + 0xFF000000 are read as a float h (an exponent step down by two); a > 0x3F480000: E4 - ((DC * x^2 - E0) - (x^2 * r - x * tail)); otherwise (C0 - h) - ((DC * x^2 - h) - (x^2 * r - x * tail)). Products use the PSP multiply.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (!above_tiny && ctx.fpu_float_to_word_ct<1u>(x) == 0u) {`; `if (above_high) {`.
GT_FUNCTION(0x08B6D564u, func_08B6D564, Float, (Game &game, float x, float tail)) {
    u32 a0 = std::bit_cast<u32>(x) & 0x7FFFFFFFu;
    const bool above_tiny = signed_of(a0) > 0x31FFFFFF;
    const bool above_mid = signed_of(a0) > 0x3E999999;
    const bool above_high = signed_of(a0) > 0x3F480000;
    if (!above_tiny && truncated_word(x) == 0u) {
        return float_at(game, 0x08CB64C0u);
    }
    const float f3 = hot::psp_mul(x, x);
    float f0 = hot::psp_mul(f3, float_at(game, 0x08CB64C4u));
    f0 = f0 + float_at(game, 0x08CB64C8u);
    f0 = hot::psp_mul(f3, f0);
    f0 = f0 - float_at(game, 0x08CB64CCu);
    f0 = hot::psp_mul(f3, f0);
    f0 = f0 + float_at(game, 0x08CB64D0u);
    f0 = hot::psp_mul(f3, f0);
    f0 = f0 - float_at(game, 0x08CB64D4u);
    f0 = hot::psp_mul(f3, f0);
    f0 = f0 + float_at(game, 0x08CB64D8u);
    float f1 = hot::psp_mul(f3, f0);
    if (!above_mid) {
        f0 = hot::psp_mul(x, tail);
        f1 = hot::psp_mul(f3, f1);
        f1 = f1 - f0;
        f0 = float_at(game, 0x08CB64DCu);
        f0 = hot::psp_mul(f3, f0);
        f0 = f0 - f1;
        return float_at(game, 0x08CB64C0u) - f0;
    }
    a0 += 0xFF000000u;
    float f4 = std::bit_cast<float>(a0);
    if (above_high) {
        f4 = float_at(game, 0x08CB64E0u);
        f0 = float_at(game, 0x08CB64DCu);
        f1 = hot::psp_mul(f3, f1);
        const float f2 = hot::psp_mul(x, tail);
        f0 = hot::psp_mul(f3, f0);
        const float f5 = float_at(game, 0x08CB64E4u);
        f1 = f1 - f2;
        f0 = f0 - f4;
        f0 = f0 - f1;
        return f5 - f0;
    }
    f0 = float_at(game, 0x08CB64C0u);
    f1 = hot::psp_mul(f3, f1);
    const float f5 = f0 - f4;
    f0 = float_at(game, 0x08CB64DCu);
    const float f2 = hot::psp_mul(x, tail);
    f0 = hot::psp_mul(f3, f0);
    f1 = f1 - f2;
    f0 = f0 - f4;
    f0 = f0 - f1;
    return f5 - f0;
}

// func_08B6DEF8(approximate = a0, x = f12, y = f13): the kernel of a sine / cosine on a small angle. |x| below 2^-27 (and truncating to 0) answers x. Otherwise z = x * x, p = the polynomial of
// the constants at 0x08CB6504..0x08CB6514 evaluated on z, q = x * z; with a0 == 0 the result is x + q * (z * p - c6), else x - (z * (y * c7 - q * p) - y + q * c6).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none that matter: below 2^-27 the truncation is always 0 (answers x), and both that arm and the polynomial arm (a0 == 0 and a0 != 0) are taken.
GT_FUNCTION(0x08B6DEF8u, func_08B6DEF8, Float, (Game &game, u32 a0, float x, float y)) {
    const bool full = a0 != 0u;
    const u32 magnitude = bits_of(x) & 0x7FFFFFFFu;
    if (!(static_cast<s32>(0x31FFFFFFu) < static_cast<s32>(magnitude)) && truncated_word(x) == 0u) {
        return x;
    }
    const float z = hot::psp_mul(x, x);
    float p = hot::psp_mul(z, float_at(game, 0x08CB6504u));
    const float q = hot::psp_mul(x, z);
    p = p - float_at(game, 0x08CB6508u);
    p = hot::psp_mul(z, p);
    p = p + float_at(game, 0x08CB650Cu);
    p = hot::psp_mul(z, p);
    p = p - float_at(game, 0x08CB6510u);
    p = hot::psp_mul(z, p);
    p = p + float_at(game, 0x08CB6514u);
    if (full) {
        const float f2 = hot::psp_mul(q, p);
        float f0 = float_at(game, 0x08CB651Cu);
        const float f1 = float_at(game, 0x08CB6518u);
        f0 = hot::psp_mul(y, f0);
        const float f1b = hot::psp_mul(q, f1);
        f0 = f0 - f2;
        f0 = hot::psp_mul(z, f0);
        f0 = f0 - y;
        f0 = f0 + f1b;
        x = x - f0;
    } else {
        float f0 = hot::psp_mul(z, p);
        f0 = f0 - float_at(game, 0x08CB6518u);
        f0 = hot::psp_mul(q, f0);
        x = x + f0;
    }
    return x;
}

GT_FUNCTION(0x08B6E524u, func_08B6E524, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B6EC94u, func_08B6EC94, Word, (Game &, float f0)) {
    return (std::bit_cast<u32>(f0) & 0x7FFFFFFFu) > 0x7F7FFFFFu ? 0u : 1u;
}

// func_08B6ECB0(x) -> whether x is a NaN; func_08B6EC94(x) -> whether it is finite (the absolute bits against 0x7F800000).
GT_FUNCTION(0x08B6ECB0u, func_08B6ECB0, Word, (Game &, float f0)) {
    return (std::bit_cast<u32>(f0) & 0x7FFFFFFFu) > 0x7F800000u ? 1u : 0u;
}

GT_FUNCTION(0x08B6EE30u, func_08B6EE30, Float, (Game &, float f0, float f1)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = bits_of(f0) & 0x7FFFFFFFu;
    kept_v1 = bits_of(f1) & 0x80000000u;
    answer_2 = answer | (kept_v1);
    return std::bit_cast<float>(answer_2);
}

// func_08B6EE4C(a, b) -> 0, 1 or 2 as the 64-bit a (a1:a0) is less than, equal to or greater than b (a3:a2): signed high words, unsigned low words.
GT_FUNCTION(0x08B6EE4Cu, func_08B6EE4C, Word, (Game &, u32 low_a, u32 a1, u32 low_b, u32 a3)) {
    const auto high_a = static_cast<s32>(a1), high_b = static_cast<s32>(a3);
    if (high_a < high_b) return 0u;
    else if (high_b < high_a) return 2u;
    else if (low_a < low_b) return 0u;
    else return low_b < low_a ? 2u : 1u;
}

// func_08B6EF68(low, high) -> f0: libgcc's 64-bit integer to float through doubles: (double) high x 2^32 (the double at
// 0x08CB6908) plus (double) low (as unsigned: + 2^32 when negative) with the soft-float helpers func_08B71CE0 (int to
// double), func_08B71394 (multiply), func_08B71328 (add) and func_08B71EC8 (to float). Values beyond 2^53 first get the
// low 11 bits folded into a sticky bit (0x800) so the double rounds like the float would.
GT_FUNCTION(0x08B6EF68u, func_08B6EF68, Float, (Game &game, u32 low, u32 high)) {
    u64 both_4 = 0u;
    Frame frame(game, 0x20u);
    const u32 biased_low = low - 1u;
    const u32 biased_high = high + 0x1FFFFFu + (biased_low < low ? 1u : 0u);
    const bool large = 0x3FFFFFu < biased_high || (biased_high == 0x3FFFFFu && !(biased_low < 0xFFFFFFFFu));
    if (large && (low & 0x7FFu) != 0u) low = (low & ~0x7FFu) | 0x800u;
    const u32 two32_low = word(game, 0x08CB6908u);
    const u32 two32_high = word(game, 0x08CB690Cu);
    const u64 both = func_08B71CE0(game, high);
    const u32 h_low = static_cast<u32>(both);
    const u64 both_2 = func_08B71394(game, h_low, static_cast<u32>(both >> 32), two32_low, two32_high);
    const u32 scaled_low = static_cast<u32>(both_2);
    const u32 scaled_high = static_cast<u32>(both_2 >> 32);
    const u64 both_3 = func_08B71CE0(game, low);
    u32 l_low = static_cast<u32>(both_3);
    u32 l_high = static_cast<u32>(both_3 >> 32);
    if (signed_of(low) < 0) {
        l_low = static_cast<u32>(both_4 = func_08B71328(game, l_low, l_high, two32_low, two32_high));
        l_high = static_cast<u32>(both_4 >> 32);
    }
    const u64 both_5 = func_08B71328(game, scaled_low, scaled_high, l_low, l_high);
    const u32 sum_low = static_cast<u32>(both_5);
    return func_08B71EC8(game, sum_low, static_cast<u32>(both_5 >> 32));
}

// func_08B6F518(a0:a1 = n, a2:a3 = d) -> v0:v1: signed 64-bit division, libgcc's divdi3 shape over the same unsigned
// core as func_08B702B4: the magnitudes are divided and the quotient negated when exactly one sign is negative; a zero
// divisor takes the core's `d0 = 1 / d0` step, which the Allegrex divu answers with 0xFFFFFFFF.
GT_FUNCTION(0x08B6F518u, func_08B6F518, DoubleWord, (Game &, u32 a0, u32 a1, u32 a2, u32 a3)) {
    u64 n = (u64{a1} << 32) | a0;
    u64 d = (u64{a3} << 32) | a2;
    bool negative = false;
    if (signed_of(a1) < 0) {
        negative = !negative;
        n = 0u - n;
    }
    if (signed_of(a3) < 0) {
        negative = !negative;
        d = 0u - d;
    }
    u64 q = n / (d != 0u ? d : 0xFFFFFFFFu);
    if (negative) q = 0u - q;
    return pair(static_cast<u32>(q), static_cast<u32>(q >> 32));
}

} // namespace gt::game
