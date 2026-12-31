// Functions that share the helpers of this file.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/types/08B6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct Dbl {
    u32 lo;
    u32 hi;
};

} // namespace

// x to the power of y, in double precision done by calls
GT_FUNCTION(0x08B685B0u, compute_power_2, DoubleWord, (Game &game, u32 x_low, u32 x_high, u32 y_low, u32 y_high)) {
    const u32 x_magnitude = x_high & 0x7FFFFFFFu;
    const u32 y_magnitude = y_high & 0x7FFFFFFFu;
    const Dbl x{x_low, x_high};
    const Dbl y{y_low, y_high};
    Dbl answer{};
    bool to_sqrt = false;
    {
        GT_FRAME(0x90u);
        const auto load = [&](Ptr<Object_08B685B0_address_load> address) { return Dbl{address->f0, address->f4}; };
        const auto op2 = [&](u32 target, const Dbl &a, const Dbl &b) {
            const GuestResult result = call_address(game, target, {a.lo, a.hi, b.lo, b.hi});
            return Dbl{result.v0, result.v1};
        };
        const auto add = [&](const Dbl &a, const Dbl &b) { return op2(0x08B71328u, a, b); };
        const auto sub = [&](const Dbl &a, const Dbl &b) { return op2(0x08B712B0u, a, b); };
        const auto mul = [&](const Dbl &a, const Dbl &b) { return op2(0x08B71394u, a, b); };
        const auto divd = [&](const Dbl &a, const Dbl &b) { return op2(0x08B71720u, a, b); };
        const auto absd = [&](const Dbl &a) {
            const u64 result = func_08B6E268(game, a.lo, a.hi);
            return Dbl{static_cast<u32>(result), static_cast<u32>(result >> 32)};
        };
        const auto from_int = [&](s32 value) {
            const u64 result = convert_int_to_double(game, static_cast<u32>(value));
            return Dbl{static_cast<u32>(result), static_cast<u32>(result >> 32)};
        };
        const auto compare = [&](u32 target, const Dbl &a, const Dbl &b) {
            return static_cast<s32>(call_address(game, target, {a.lo, a.hi, b.lo, b.hi}).v0);
        };
        const auto scalbn = [&](const Dbl &a, s32 exponent) {
            const u64 result = scale_double_by_exponent(game, a.lo, a.hi, static_cast<u32>(exponent));
            return Dbl{static_cast<u32>(result), static_cast<u32>(result >> 32)};
        };
        const auto negated = [](const Dbl &a) { return Dbl{a.lo, a.hi ^ 0x80000000u}; };

        const Dbl one = load(&g_power_one);
        const Dbl inf = load(&g_power_inf);
        const Dbl ivln2_h = load(&g_power_ivln2_high);
        const Dbl ivln2_l = load(&g_power_ivln2_low);
        const Dbl neg_quarter = load(&g_power_neg_quarter);
        const Dbl third = load(&g_power_third);
        const Dbl half = load(&g_power_half);
        const Dbl neg_ivln2 = load(&g_power_neg_ivln2);
        const Dbl two53 = load(&g_power_two53);
        const Dbl L6 = load(&g_power_l6);
        const Dbl L5 = load(&g_power_l5);
        const Dbl L4 = load(&g_power_l4);
        const Dbl L3 = load(&g_power_l3);
        const Dbl L2 = load(&g_power_l2);
        const Dbl L1 = load(&g_power_l1);
        const Dbl three = load(&g_power_three);
        const Dbl cp_h = load(&g_power_cp_h);
        const Dbl cp_l = load(&g_power_cp_l);
        const Dbl cp = load(&g_power_cp);
        const Dbl neg_one = load(&g_power_neg_one);
        const Dbl huge = load(&g_power_huge);
        const Dbl ovt = load(&g_power_ovt);
        const Dbl tiny = load(&g_power_tiny);
        const Dbl lg2_h = load(&g_power_lg2_h);
        const Dbl lg2 = load(&g_power_lg2);
        const Dbl lg2_l = load(&g_power_lg2_l);
        const Dbl P5 = load(&g_power_p5);
        const Dbl P4_abs = load(&g_power_p4_abs);  // the table holds |P4|; the original subtracts it
        const Dbl P3 = load(&g_power_p3);
        const Dbl P2_abs = load(&g_power_p2_abs);  // and |P2| likewise
        const Dbl P1 = load(&g_power_p1);
        const Dbl two = load(&g_power_two);
        const Dbl zero{0u, 0u};

        u32 yisint = 0;

        // The tail every non-early answer goes through: (log_high + log_low) as the log2 of |x|, times y, then 2 to that.
        // log_high is passed with its low word already cleared, as the original does before its first use.
        const auto finish = [&](const Dbl &log_high, const Dbl &log_low) -> Dbl {
            // (-1)**y is -1 for an odd integer y and x < 0; the original packs that test into one word.
            const u32 sign_word = (x_high >> 31) - 1u;  // 0 when x < 0, all ones otherwise
            const Dbl sign = ((sign_word | (yisint - 1u)) != 0u) ? one : neg_one;
            const Dbl y_top{0u, y_high};  // y with its low word cleared
            const Dbl product_low = add(mul(log_high, sub(y, y_top)), mul(log_low, y));
            const Dbl product_high = mul(log_high, y_top);
            const Dbl product = add(product_low, product_high);
            if (static_cast<s32>(product.hi) > 0x408FFFFF) {  // product >= 1024: overflow
                if (((product.hi - 0x40900000u) | product.lo) != 0u) return mul(mul(sign, huge), huge);
                if (compare(0x08B71A90u, add(product_low, ovt), sub(product, product_high)) > 0) return mul(mul(sign, huge), huge);
            } else if ((product.hi & 0x7FFFFFFFu) >= 0x4090CC00u) {  // product <= -1075: underflow
                if (((product.hi - 0xC090CC00u) | product.lo) != 0u) return mul(mul(sign, tiny), tiny);
                if (compare(0x08B71C58u, product_low, sub(product, product_high)) <= 0) return mul(mul(sign, tiny), tiny);
            }
            // 2**(product_high+product_low) with |product| > 0.5 folded into the exponent.
            const u32 magnitude = product.hi & 0x7FFFFFFFu;
            s32 power = 0;
            Dbl high_left = product_high;
            if (magnitude > 0x3FE00000u) {
                const u32 rounded = product.hi + (0x00100000u >> ((magnitude >> 20) - 0x3FFu + 1u));
                const u32 exponent = ((rounded & 0x7FFFFFFFu) >> 20) - 0x3FFu;
                const Dbl whole{0u, rounded & ~(0x000FFFFFu >> exponent)};
                power = static_cast<s32>(((rounded & 0x000FFFFFu) | 0x00100000u) >> (20u - exponent));
                if (static_cast<s32>(product.hi) < 0) power = -power;
                high_left = sub(high_left, whole);
            }
            const Dbl rest = add(product_low, high_left);
            const Dbl rest_top{0u, rest.hi};
            const Dbl high_term = mul(rest_top, lg2_h);
            const Dbl low_term = add(mul(sub(product_low, sub(rest_top, high_left)), lg2), mul(rest_top, lg2_l));
            const Dbl reduced = add(high_term, low_term);
            const Dbl correction = sub(low_term, sub(reduced, high_term));
            const Dbl square = mul(reduced, reduced);
            Dbl series = sub(mul(square, P5), P4_abs);
            series = add(mul(square, series), P3);
            series = sub(mul(square, series), P2_abs);
            series = add(mul(square, series), P1);
            const Dbl core = sub(reduced, mul(square, series));
            const Dbl remainder = sub(divd(mul(reduced, core), sub(core, two)), add(correction, mul(reduced, correction)));
            const Dbl mantissa = sub(one, sub(remainder, reduced));
            // Multiply by 2**power by adding it to the exponent word, or through the scaling helper when the exponent
            // would leave the format.
            const u32 scaled_high = (static_cast<u32>(power) << 20) + mantissa.hi;
            if ((static_cast<s32>(scaled_high) >> 20) <= 0) return mul(scalbn(mantissa, power), sign);
            return mul(Dbl{mantissa.lo, scaled_high}, sign);
        };

        if ((y_magnitude | y_low) == 0u) {
            answer = one;  // x**0 = 1
        } else if (x_magnitude > 0x7FF00000u || (x_magnitude == 0x7FF00000u && x_low != 0u) || y_magnitude > 0x7FF00000u ||
                   (y_magnitude == 0x7FF00000u && y_low != 0u)) {
            answer = add(y, x);  // NaN in either operand answers x+y
        } else {
            // yisint: 0 when y is no integer, 1 an odd one, 2 an even one (only x < 0 cares).
            if ((x_high & 0x80000000u) != 0u) {
                if (y_magnitude >= 0x43400000u) {
                    yisint = 2u;
                } else if (y_magnitude >= 0x3FF00000u) {
                    const u32 e = (y_magnitude >> 20) - 0x3FFu;
                    if (e > 20u) {
                        const u32 integer_bits = y_low >> (52u - e);
                        if ((integer_bits << (52u - e)) == y_low) yisint = 2u - (integer_bits & 1u);
                    } else if (y_low == 0u) {
                        const u32 integer_bits = y_magnitude >> (20u - e);
                        if ((integer_bits << (20u - e)) == y_magnitude) yisint = 2u - (integer_bits & 1u);
                    }
                }
            }
            bool answered = false;
            if (y_low == 0u) {
                if (y_magnitude == 0x7FF00000u) {  // y is +-inf
                    if (((x_magnitude - 0x3FF00000u) | x_low) == 0u) {
                        answer = sub(y, y);  // the original's answer for x = +-1
                    } else if (x_magnitude > 0x3FF00000u) {
                        answer = (y_high & 0x80000000u) == 0u ? y : zero;
                    } else {
                        answer = (y_high & 0x80000000u) != 0u ? negated(y) : zero;
                    }
                    answered = true;
                } else if (y_magnitude == 0x3FF00000u) {  // y is +-1
                    answer = (y_high & 0x80000000u) != 0u ? divd(one, x) : x;
                    answered = true;
                } else if (y_high == 0x40000000u) {  // y is 2
                    answer = mul(x, x);
                    answered = true;
                } else if (y_high == 0x3FE00000u && (x_high & 0x80000000u) == 0u) {  // y is 0.5, x >= +0
                    to_sqrt = true;
                    answered = true;
                }
            }
            Dbl ax{};  // |x|, computed once the answers that do not need it are gone (08B6875C)
            if (!answered) {
                ax = absd(x);
                if (x_low == 0u) {
                    if (x_magnitude == 0x7FF00000u || x_magnitude == 0u || x_magnitude == 0x3FF00000u) {
                        // x is +-0, +-inf or +-1: the answer is 1/|x| raised to the sign of the answer of |x|**y.
                        Dbl result = ax;
                        if ((y_high & 0x80000000u) != 0u) result = divd(one, result);
                        if ((x_high & 0x80000000u) != 0u) {
                            if (((x_magnitude - 0x3FF00000u) | yisint) == 0u) {
                                const Dbl difference = sub(result, result);
                                result = divd(difference, difference);  // (-1)**non-integer is NaN
                            } else if (yisint == 1u) {
                                result = negated(result);
                            }
                        }
                        answer = result;
                        answered = true;
                    }
                }
            }
            if (!answered) {
                if ((x_high & 0x80000000u) != 0u && yisint == 0u) {
                    const Dbl difference = sub(x, x);
                    answer = divd(difference, difference);  // negative**(non-integer) is NaN
                    answered = true;
                }
            }
            if (!answered && y_magnitude > 0x41E00000u) {  // |y| > 2**31
                if (y_magnitude > 0x43F00000u) {           // |y| > 2**64 must overflow or underflow
                    if (x_magnitude <= 0x3FEFFFFFu) {
                        answer = (y_high & 0x80000000u) != 0u ? inf : zero;
                        answered = true;
                    } else if (x_magnitude >= 0x3FF00000u) {
                        answer = (y_high & 0x80000000u) != 0u ? zero : inf;
                        answered = true;
                    }
                }
                if (!answered) {
                    if (x_magnitude < 0x3FEFFFFFu) {
                        answer = (y_high & 0x80000000u) != 0u ? inf : zero;
                        answered = true;
                    } else if (x_magnitude > 0x3FF00000u) {
                        answer = (y_high & 0x80000000u) != 0u ? zero : inf;
                        answered = true;
                    }
                }
            }
            if (!answered) {
                if (y_magnitude > 0x41E00000u) {
                    // |1-x| <= 2**-20: log(x) by x-x^2/2+x^3/3-x^4/4, and x has 20 trailing zero bits.
                    const Dbl off_one = sub(ax, one);
                    const Dbl high_term = mul(off_one, ivln2_h);
                    const Dbl low_product = mul(off_one, ivln2_l);
                    const Dbl square = mul(off_one, off_one);
                    const Dbl tail = mul(square, sub(half, mul(off_one, add(mul(off_one, neg_quarter), third))));
                    const Dbl low_term = add(low_product, mul(tail, neg_ivln2));
                    const Dbl sum = add(high_term, low_term);
                    const Dbl sum_top{0u, sum.hi};
                    answer = finish(sum_top, sub(low_term, sub(sum_top, high_term)));
                } else {
                    // The general path: quotient = (|x|-1)/(|x|+1) or (|x|-1.5)/(|x|+1.5), log2 by it and a polynomial.
                    Dbl scaled = ax;
                    u32 scaled_high = ax.hi;
                    s32 exponent = 0;
                    if (x_magnitude <= 0x000FFFFFu) {  // subnormal: scale up and remember it in the exponent
                        scaled = mul(scaled, two53);
                        scaled_high = scaled.hi;
                        exponent = -53;
                    }
                    exponent += static_cast<s32>(scaled_high >> 20) - 0x3FF;
                    const u32 fraction = scaled_high & 0x000FFFFFu;
                    u32 interval = fraction | 0x3FF00000u;
                    u32 index = 0;
                    u32 index_bits = 0;
                    if (fraction > 0x3988Eu) {
                        if (fraction <= 0xBB679u) {
                            index = 1u;
                            index_bits = 0x00040000u;
                        } else {
                            exponent += 1;
                            interval -= 0x00100000u;
                        }
                    }
                    const Dbl normalized{scaled.lo, interval};
                    const Dbl base = load(data_power_base_values + 8u * index);
                    const Dbl numerator = sub(normalized, base);
                    const Dbl reciprocal = divd(one, add(normalized, base));
                    const Dbl quotient = mul(numerator, reciprocal);
                    const Dbl quotient_high{0u, quotient.hi};
                    const Dbl divisor_high{0u, ((interval >> 1) | 0x20000000u) + 0x00080000u + index_bits};
                    const Dbl divisor_low = sub(normalized, sub(divisor_high, base));
                    const Dbl quotient_low =
                        mul(reciprocal, sub(sub(numerator, mul(quotient_high, divisor_high)), mul(quotient_high, divisor_low)));
                    const Dbl square = mul(quotient, quotient);
                    Dbl series = add(mul(square, L6), L5);
                    series = add(mul(square, series), L4);
                    series = add(mul(square, series), L3);
                    series = add(mul(square, series), L2);
                    series = add(mul(square, series), L1);
                    Dbl tail = mul(mul(square, square), series);
                    tail = add(tail, mul(quotient_low, add(quotient, quotient_high)));
                    const Dbl quotient_high_squared = mul(quotient_high, quotient_high);
                    const Dbl lead = add(tail, add(quotient_high_squared, three));
                    const Dbl lead_top{0u, lead.hi};
                    const Dbl lead_rest = sub(tail, sub(sub(lead_top, three), quotient_high_squared));
                    const Dbl high_product = mul(quotient_high, lead_top);
                    const Dbl low_product = add(mul(quotient_low, lead_top), mul(quotient, lead_rest));
                    const Dbl sum = add(high_product, low_product);
                    const Dbl sum_top{0u, sum.hi};
                    const Dbl scaled_sum_high = mul(cp_h, sum_top);
                    const Dbl sum_rest = sub(low_product, sub(sum_top, high_product));
                    const Dbl base_log_high = load(data_power_base_log_high + 8u * index);
                    const Dbl scaled_sum_low = add(add(mul(cp_l, sum_top), mul(sum_rest, cp)), load(data_power_scaled_sum_low + 8u * index));
                    const Dbl exponent_as_double = from_int(exponent);
                    const Dbl log = add(add(add(scaled_sum_high, scaled_sum_low), base_log_high), exponent_as_double);
                    const Dbl log_top{0u, log.hi};
                    answer = finish(log_top, sub(scaled_sum_low, sub(sub(sub(log_top, exponent_as_double), base_log_high), scaled_sum_high)));
                }
            }
        }
    }
    if (to_sqrt) {  // y == 0.5 and x >= +0: the original pops its frame and jumps into the square root
        return compute_double_square_root(game, x_low, x_high);
    }
    return pair(answer.lo, answer.hi);
}

} // namespace gt::game
