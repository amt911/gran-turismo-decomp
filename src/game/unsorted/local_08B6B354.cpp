// Functions that share the helpers of this file.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kMagnitude = 0x7FFFFFFFu;
constexpr u32 kOne = data_08CB640C;
constexpr u32 kThreshold128 = data_08CB645C;
constexpr u32 kHuge = data_08CB6458;
constexpr u32 kTiny = data_08CB6460;
constexpr u32 kExpLowA = data_08CB646C;
constexpr u32 kExpLow = data_08CB6468;
constexpr u32 kExpHigh = data_08CB6464;
constexpr u32 kExpP1 = data_08CB6470;
constexpr u32 kExpP2 = data_08CB6474;
constexpr u32 kExpP3 = data_08CB6478;
constexpr u32 kExpP4 = data_08CB647C;
constexpr u32 kExpP5 = data_08CB6480;
constexpr u32 kTwo = data_08CB6484;
constexpr u32 kInfinity = data_08CB6410;
constexpr u32 kMinusQuarter = data_08CB641C;
constexpr u32 kThird = data_08CB6420;
constexpr u32 kHalf = data_08CB6424;
constexpr u32 kLg2Low = data_08CB6418;
constexpr u32 kLg2High = data_08CB6414;
constexpr u32 kMinusLg2 = data_08CB6428;
constexpr u32 kTwo24 = data_08CB642C;
constexpr u32 kBp = data_08C96230;
constexpr u32 kL6 = data_08CB6430;
constexpr u32 kL5 = data_08CB6434;
constexpr u32 kL4 = data_08CB6438;
constexpr u32 kL3 = data_08CB643C;
constexpr u32 kL2 = data_08CB6440;
constexpr u32 kThree = data_08CB6444;
constexpr u32 kLogLowA = data_08CB644C;
constexpr u32 kLogLowB = data_08CB6450;
constexpr u32 kDpLow = data_08C96228;
constexpr u32 kLogHigh = data_08CB6448;
constexpr u32 kDpHigh = data_08C96220;
constexpr u32 kLow12 = 0xFFFFF000u;
constexpr u32 kMinusOne = data_08CB6454;

float truncate12(float value) { return float_of(bits_of(value) & kLow12); }

// On a PC the first operand decides which "not a number" comes out of two, and the compiler is free to swap them: the instruction is written out. Elsewhere, the sum itself.
#if defined(__x86_64__)
#define GT_IN_ORDER(instruction, to, sign, from) asm(#instruction " %1, %0" : "+x"(to) : "x"(from))
#else
#define GT_IN_ORDER(instruction, to, sign, from) to = to sign from
#endif

inline float add_float(float a, float b) {
    GT_IN_ORDER(addss, a, +, b);
    return a;
}
inline float sub_float(float a, float b) {
    GT_IN_ORDER(subss, a, -, b);
    return a;
}
inline float div_float(float a, float b) {
    GT_IN_ORDER(divss, a, /, b);
    return a;
}
inline float mul_float(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return float_of(0x7FC00000u);
    GT_IN_ORDER(mulss, a, *, b);
    return a;
}
inline float add_first(float a, float b) {
    GT_IN_ORDER(addss, b, +, a);
    return b;
}
inline float mul_first(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return float_of(0x7FC00000u);
    GT_IN_ORDER(mulss, b, *, a);
    return b;
}
#undef GT_IN_ORDER

} // namespace

// --- 0x08B6B354: the power core. ---
// Returns x raised to the power y (float base and exponent), with the original's special cases for zero, infinities,
// NaNs, negative bases and the logarithm/exponentiation kernels.
GT_FUNCTION(0x08B6B354u, raise_to_power, Float, (Game &game, float x, float y)) {
    GT_FRAME(0x30u);
    const u32 x_bits = bits_of(x);
    const u32 y_bits = bits_of(y);
    const u32 ax = x_bits & kMagnitude;
    const u32 ay = y_bits & kMagnitude;

    if (ay == 0u) {  // y is +-0: 1.0, even for a NaN base
        return float_at(game, kOne);
    }
    if (0x7F800000u < ax || 0x7F800000u < ay) {  // a NaN operand: the original adds them
        return add_float(y, x);
    }

    const bool x_negative = static_cast<s32>(x_bits) < 0;
    const bool y_negative = static_cast<s32>(y_bits) < 0;
    // 0 = y is not an integer, 1 = an odd integer, 2 = an even integer (every |y| >= 2^26 counts as even).
    u32 y_class = 0u;
    if (x_negative && 0x3F7FFFFFu < ay) {
        if (0x4B7FFFFFu < ay) {
            y_class = 2u;
        } else {  // |y| <= 0x4B7FFFFF (below 2^24), so the mantissa holds every bit of the integer part
            const s32 shift = 0x96 - (static_cast<s32>(ay) >> 23);
            const u32 integer = static_cast<u32>(static_cast<s32>(ay) >> shift);
            if (ay == (integer << shift)) y_class = 2u - (integer & 1u);
        }
    }

    if (ay == 0x7F800000u) {  // y is +-infinite
        if (ax == 0x3F800000u) {  // (-1)**+-inf: the original's y - y
            return sub_float(y, y);
        }
        if (0x3F800000u < ax) {  // |x| > 1: inf for y = +inf, 0 for y = -inf
            return y_negative ? 0.0f : y;
        }
        return y_negative ? -y : 0.0f;  // |x| < 1
    }
    if (ay == 0x3F800000u) {  // y = +-1: x, or its reciprocal
        return y_negative ? div_float(float_at(game, kOne), x) : x;
    }
    if (y_bits == 0x40000000u) {  // y = 2
        return mul_float(x, x);
    }
    if (y_bits == 0x3F000000u && !x_negative) {  // y = +0.5 of a non-negative base: the square root, as a tail call
        frame.close();
        return compute_square_root(game, x);
    }

    const float magnitude = func_08B663A4(game, x);  // fabsf(x), the `jal` at 0x08B6B414
    if (ax == 0x7F800000u || ax == 0u || ax == 0x3F800000u) {  // |x| is inf, 0 or 1: 1/|x| for a negative y
        const float reciprocal = div_float(float_at(game, kOne), magnitude);
        const float base = y_negative ? reciprocal : magnitude;
        if (!x_negative) {
            return base;
        }
        if (ax == 0x3F800000u && y_class == 0u) {  // (-1)**non-integer
            const float zero = sub_float(base, base);
            return div_float(zero, zero);
        }
        return y_class == 1u ? -base : base;  // a negative base to an odd integer keeps the sign
    }

    if (x_negative && y_class == 0u) {  // a negative base with a non-integer exponent: the original's (x-x)/(x-x)
        const float zero = sub_float(x, x);
        return div_float(zero, zero);
    }

    // The tail every logarithm path shares: 2**(y*(p_high + p_low)) with the sign of a negative base.
    const auto exponentiate = [&](float p_high, float p_low) -> float {
        const float one = float_at(game, kOne);
        const float sign = x_negative && y_class == 1u ? float_at(game, kMinusOne) : one;
        const float y_truncated = truncate12(y);
        const float low_term = mul_float(p_low, y);
        const float high_term = mul_float(p_high, y_truncated);
        const float partial = add_float(mul_first(p_high, sub_float(y, y_truncated)), low_term);
        const float product = add_float(partial, high_term);
        const u32 product_bits = bits_of(product);
        const u32 magnitude_bits = product_bits & kMagnitude;

        // The result magnitude over- or underflows (the 128 / 150 binade tests).
        bool overflow = false;
        bool underflow = false;
        if (static_cast<s32>(product_bits) > 0) {
            if (0x43000000u < magnitude_bits) {
                overflow = true;
            } else if (magnitude_bits == 0x43000000u) {
                const float below = sub_float(product, high_term);
                const float above = add_first(partial, float_at(game, kThreshold128));
                if (below < above) overflow = true;
            }
        } else {
            if (0x43160000u < magnitude_bits) {
                underflow = true;
            } else if (magnitude_bits == 0x43160000u) {
                const float below = sub_float(product, high_term);
                if (partial <= below) underflow = true;
            }
        }
        if (overflow) {
            const float scaled = mul_float(sign, float_at(game, kHuge));
            return mul_float(scaled, float_at(game, kHuge));
        }
        if (underflow) {
            const float scaled = mul_float(sign, float_at(game, kTiny));
            return mul_float(scaled, float_at(game, kTiny));
        }

        // The rounding correction of a magnitude above 0.5.
        u32 biased = product_bits;
        u32 addend = 0u;
        s32 scale = 0;
        float carry = high_term;
        if (0x3F000000u < magnitude_bits) {
            const u32 shift = ((magnitude_bits >> 23) - 0x7Eu) & 31u;
            biased = product_bits + (0x00800000u >> shift);
            const s32 binade = static_cast<s32>(static_cast<std::uint8_t>(biased >> 23)) - 0x7F;
            const u32 masked = static_cast<u32>(~((0x007FFFFFu) >> (static_cast<u32>(binade) & 31u)));
            carry = sub_float(carry, float_of(biased & masked));
            const u32 mantissa = (biased & 0x007FFFFFu) | 0x00800000u;
            scale = static_cast<s32>(mantissa >> ((0x17u - static_cast<u32>(binade)) & 31u));
            if (static_cast<s32>(product_bits) < 0) scale = -scale;
            addend = static_cast<u32>(scale) << 23;
        }
        // The exponent argument, truncated to its 12 high mantissa bits.
        const float high = 0x3F000000u < magnitude_bits ? truncate12(add_first(partial, carry)) : truncate12(product);

        // 2**high by the polynomial (the exp2 kernel).
        float low = mul_float(high, float_at(game, kExpLowA));
        float remainder = sub_float(partial, sub_float(high, carry));
        remainder = mul_float(remainder, float_at(game, kExpLow));
        remainder = add_float(remainder, low);
        const float rest = mul_float(high, float_at(game, kExpHigh));
        const float sum = add_first(rest, remainder);
        float square = mul_float(sum, sum);
        const float difference = sub_float(sum, rest);
        float polynomial = mul_float(square, float_at(game, kExpP1));
        float tail = sub_float(remainder, difference);
        polynomial = sub_float(polynomial, float_at(game, kExpP2));
        const float cross = mul_float(sum, tail);
        polynomial = mul_float(square, polynomial);
        tail = add_float(tail, cross);
        polynomial = add_float(polynomial, float_at(game, kExpP3));
        polynomial = mul_float(square, polynomial);
        polynomial = sub_float(polynomial, float_at(game, kExpP4));
        polynomial = mul_float(square, polynomial);
        polynomial = add_float(polynomial, float_at(game, kExpP5));
        square = mul_first(square, polynomial);
        square = sub_float(sum, square);
        const float divisor = sub_float(square, float_at(game, kTwo));
        square = mul_float(sum, square);
        square = div_float(square, divisor);
        square = sub_float(square, tail);
        square = sub_float(square, sum);
        const float result = sub_float(one, square);

        const u32 biased_result = addend + bits_of(result);
        if (static_cast<s32>(biased_result) >> 23 <= 0) {  // subnormal: the original calls scalbnf(result, scale)
            return mul_first(scale_by_power_of_two(game, static_cast<u32>(scale), result), sign);
        }
        return mul_float(float_of(biased_result), sign);
    };

    if (0x4D000000u < ay) {  // |y| >= 2^26: over- or underflows unless |x| is within 2^-20 of 1
        if (ax <= 0x3F7FFFF7u) {
            return y_negative ? float_at(game, kInfinity) : 0.0f;
        }
        if (0x3F800000u + 7u < ax) {  // the asm's 0x3F800000 | 7
            return y_negative ? 0.0f : float_at(game, kInfinity);
        }
        // log(1 + t) for the tiny t = |x| - 1, then the shared exponent block.
        const float t = sub_float(magnitude, float_at(game, kOne));
        const float square = mul_float(t, t);
        float polynomial = add_float(mul_float(t, float_at(game, kMinusQuarter)), float_at(game, kThird));
        polynomial = mul_float(t, polynomial);
        const float half_term = sub_float(float_at(game, kHalf), polynomial);
        float cubic = mul_float(t, float_at(game, kLg2Low));
        const float linear = mul_float(t, float_at(game, kLg2High));
        cubic = add_first(cubic, mul_float(mul_float(square, half_term), float_at(game, kMinusLg2)));
        const float high = truncate12(add_first(linear, cubic));
        return exponentiate(high, sub_float(cubic, sub_float(high, linear)));
    }

    // log2|x|: scale a subnormal base up by 2^24, then reduce the mantissa to an interval around 1.
    float scaled_base = magnitude;
    u32 base_bits = ax;
    s32 adjust = 0;
    if (ax <= 0x007FFFFFu) {
        scaled_base = mul_float(magnitude, float_at(game, kTwo24));
        base_bits = bits_of(scaled_base);
        adjust = -0x18;
    }
    const s32 exponent = static_cast<s32>(base_bits) >> 23;
    const u32 mantissa = base_bits & 0x007FFFFFu;
    s32 unbiased = adjust + exponent - 0x7Fu;
    u32 base_pattern = mantissa | 0x3F800000u;
    u32 index = 0u;
    u32 high_addend = 0u;
    if (0x001CC471u < mantissa) {
        if (mantissa <= 0x005DB3D6u) {
            index = 1u;                   // sqrt(3/2) <= |x| < sqrt(3): the 1.5 interval, dp_h/dp_l[1]
            high_addend = 0x00200000u;
        } else {
            base_pattern -= 0x00800000u;  // |x| >= sqrt(3): the interval below sqrt(2), one binade up
            unbiased += 1;
        }
    }
    const float reference = float_at(game, kBp + 4u * index);
    const float base = float_of(base_pattern);
    const float difference = sub_float(base, reference);
    const float reciprocal = div_float(float_at(game, kOne), add_float(base, reference));
    const u32 high_pattern = ((base_pattern >> 1) | 0x20000000u) + high_addend + 0x00040000u;
    const float high_base = float_of(high_pattern);
    const float low_base = sub_float(base, sub_float(high_base, reference));
    const float quotient = mul_float(difference, reciprocal);
    const float square = mul_float(quotient, quotient);
    const float high_quotient = truncate12(quotient);
    const float high_base_term = mul_float(high_quotient, high_base);
    const float low_base_term = mul_float(high_quotient, low_base);
    const float residual = sub_float(sub_float(difference, high_base_term), low_base_term);
    const float low_quotient = mul_float(reciprocal, residual);

    float polynomial = mul_float(square, float_at(game, kL6));
    polynomial = add_float(polynomial, float_at(game, kL5));
    polynomial = mul_float(square, polynomial);
    polynomial = add_float(polynomial, float_at(game, kL4));
    polynomial = mul_first(square, polynomial);
    polynomial = add_first(polynomial, float_at(game, kThird));
    polynomial = mul_float(square, polynomial);
    polynomial = add_float(polynomial, float_at(game, kL3));
    polynomial = mul_first(square, polynomial);
    polynomial = add_first(polynomial, float_at(game, kL2));
    float remainder = add_float(mul_first(mul_float(square, square), polynomial), mul_float(low_quotient, add_float(quotient, high_quotient)));

    float level = truncate12(add_float(remainder, add_float(mul_float(high_quotient, high_quotient), float_at(game, kThree))));
    float correction = sub_float(level, float_at(game, kThree));
    const float scaled_quotient = mul_float(low_quotient, level);
    const float scaled_high = mul_float(high_quotient, level);
    correction = sub_float(correction, mul_float(high_quotient, high_quotient));
    remainder = sub_float(remainder, correction);
    remainder = add_first(scaled_quotient, mul_first(quotient, remainder));
    level = truncate12(add_first(scaled_high, remainder));
    const float tail = sub_float(level, scaled_high);
    remainder = sub_float(remainder, tail);
    const float log_a = add_first(mul_float(level, float_at(game, kLogLowA)),
                                  mul_float(remainder, float_at(game, kLogLowB)));
    const float low_sum = add_float(log_a, float_at(game, kDpLow + 4u * index));
    const float high_part = add_first(mul_float(level, float_at(game, kLogHigh)), low_sum);
    const float dp_high = float_at(game, kDpHigh + 4u * index);
    const float log_high = truncate12(add_first(static_cast<float>(unbiased), add_float(high_part, dp_high)));
    const float log_top = sub_float(sub_float(sub_float(log_high, static_cast<float>(unbiased)), dp_high),
                                    mul_float(level, float_at(game, kLogHigh)));
    const float log_low = sub_float(low_sum, log_top);
    return exponentiate(log_high, log_low);
}

} // namespace gt::game
