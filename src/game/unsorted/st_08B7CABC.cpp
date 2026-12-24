// Structured rewrites of functions from 08B7CABC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7CABC {

using namespace gt::game::structured;

namespace {

// Doubles travel as 64-bit values here (low word in v0, high word in v1); the library's soft-float routines.
static constexpr u32 add_545 = 0x08B71328u, subtract_545 = 0x08B712B0u, multiply_545 = 0x08B71394u, divide_545 = 0x08B71720u;
static constexpr u32 from_int_545 = 0x08B71CE0u, to_int_545 = 0x08B71DC8u, ulp_545 = 0x08B81D1Cu, free_big_545 = 0x08B82318u;
static constexpr u32 powers_of_ten_545 = 0x08C97640u, big_powers_545 = 0x08C97618u, tiny_powers_545 = 0x08C975F0u;
static constexpr u32 one_545 = 0x08CB6960u, half_545 = 0x08CB6968u, two_to_32_545 = 0x08CB6950u;

static u32 low_545(u64 value) { return static_cast<u32>(value); }
static u32 high_545(u64 value) { return static_cast<u32>(value >> 32); }
static u64 double_of_545(u32 low, u32 high) { return static_cast<u64>(high) << 32 | low; }
static u64 negated_545(u64 value) { return value ^ 0x8000000000000000ull; }
static u64 double_at_545(Runtime &rt, u32 address) {
    const u32 low = word(rt, address);
    return double_of_545(low, word(rt, address + 4u));
}
static u64 math_545(Runtime &rt, AllegrexContext &ctx, u32 routine, u64 a, u64 b) {
    return call_wide(rt, ctx, routine, {low_545(a), high_545(a), low_545(b), high_545(b)});
}
static s32 compare_545(Runtime &rt, AllegrexContext &ctx, u32 routine, u64 a, u64 b) {
    return signed_of(call(rt, ctx, routine, {low_545(a), high_545(a), low_545(b), high_545(b)}));
}
static u64 from_unsigned_545(Runtime &rt, AllegrexContext &ctx, u32 number) {
    u64 value = call_wide(rt, ctx, from_int_545, {number});
    if (signed_of(number) < 0) value = math_545(rt, ctx, add_545, value, double_at_545(rt, two_to_32_545));
    return value;
}
// ERANGE in the reentrancy structure, with infinity as the result.
static u64 overflowed_545(Runtime &rt, u32 reent) {
    const u64 infinity = double_at_545(rt, 0x08C96690u);
    put(rt, reent, 0x22u);
    return infinity;
}
// ERANGE in the reentrancy structure, with zero as the result.
static u64 underflowed_545(Runtime &rt, u32 reent) {
    put(rt, reent, 0x22u);
    return 0u;
}
// The next double below a power of two.
static u64 below_power_545(u64 value) {
    return double_of_545(0xFFFFFFFFu, ((high_545(value) & 0x7FF00000u) + 0xFFF00000u) | 0xFFFFFu);
}
// The double at 8 bytes from `base` indexed by `index`.
static u64 table_double_545(Runtime &rt, u32 base, u32 index) { return double_at_545(rt, base + index * 8u); }

// Refines the estimate with big integers until it is the double nearest to the decimal digits.
// `value` is the current estimate, `original` the big integer of the digits, `exponent` the decimal exponent.
static u64 correct_545(Runtime &rt, AllegrexContext &ctx, u32 reent, u64 value, u32 original, s32 exponent,
                       u32 binary_exponent_slot, u32 bit_count_slot) {
    for (;;) {
        const u64 start = value;
        u32 decimal = call(rt, ctx, 0x08B82260u, {reent, word(rt, original + 4u)});
        call(rt, ctx, guest::memcpy, {decimal + 0xCu, original + 0xCu, (word(rt, original + 0x10u) << 2) + 8u});
        u32 binary = call(rt, ctx, 0x08B81F40u,
                          {reent, 0u, low_545(start), high_545(start), binary_exponent_slot, bit_count_slot});
        const u32 one = call(rt, ctx, 0x08B815FCu, {reent, 1u});
        u32 scale = one;

        const s32 binary_exponent = s32_at(rt, binary_exponent_slot);
        const s32 bit_count = s32_at(rt, bit_count_slot);
        s32 decimal_fives = exponent >= 0 ? exponent : 0;
        s32 decimal_twos = decimal_fives;
        s32 binary_fives = exponent >= 0 ? 0 : -exponent;
        s32 binary_twos = binary_fives;
        if (binary_exponent < 0) decimal_twos -= binary_exponent;
        else binary_twos += binary_exponent;
        s32 shift = binary_exponent + 0x433;
        if (!(binary_exponent + bit_count - 1 < -0x3FE)) shift = 0x36 - bit_count;
        decimal_twos += shift;
        s32 scale_twos = binary_twos;
        binary_twos += shift;
        s32 common = binary_twos < decimal_twos ? binary_twos : decimal_twos;
        if (common > scale_twos) common = scale_twos;
        if (common > 0) {
            scale_twos -= common;
            binary_twos -= common;
            decimal_twos -= common;
        }

        if (binary_fives > 0) {
            // The power of five is made from the big integer `1` (slot 0x1C), not from `scale`.
            scale = call(rt, ctx, 0x08B81874u, {reent, one, static_cast<u32>(binary_fives)});
            const u32 product = call(rt, ctx, 0x08B81630u, {reent, scale, binary});
            call(rt, ctx, free_big_545, {reent, binary});
            binary = product;
        }
        if (binary_twos > 0) binary = call(rt, ctx, 0x08B819B4u, {reent, binary, static_cast<u32>(binary_twos)});
        if (decimal_fives > 0) decimal = call(rt, ctx, 0x08B81874u, {reent, decimal, static_cast<u32>(decimal_fives)});
        if (decimal_twos > 0) decimal = call(rt, ctx, 0x08B819B4u, {reent, decimal, static_cast<u32>(decimal_twos)});
        if (scale_twos > 0) scale = call(rt, ctx, 0x08B819B4u, {reent, scale, static_cast<u32>(scale_twos)});

        u32 delta = call(rt, ctx, 0x08B81B70u, {reent, binary, decimal});
        const u32 delta_sign = word(rt, delta + 0xCu);
        put(rt, delta + 0xCu, 0u);
        const s32 order = signed_of(call(rt, ctx, 0x08B81B0Cu, {delta, scale}));

        bool again = false;
        bool out_of_range = false;
        if (order < 0) {
            if (delta_sign == 0u && low_545(value) == 0u && (high_545(value) & 0xFFFFFu) == 0u) {
                delta = call(rt, ctx, 0x08B819B4u, {reent, delta, 1u});
                if (signed_of(call(rt, ctx, 0x08B81B0Cu, {delta, scale})) > 0) value = below_power_545(value);
            }
        } else if (order == 0) {
            const u32 low = low_545(value), high = high_545(value);
            if (delta_sign == 0u && (high & 0xFFFFFu) == 0u && low == 0u) {
                value = below_power_545(value);
            } else if (delta_sign != 0u && (high & 0xFFFFFu) == 0xFFFFFu && low == 0xFFFFFFFFu) {
                value = double_of_545(0u, (high & 0x7FF00000u) + 0x00100000u);
            } else if ((low & 1u) != 0u) {
                const u64 unit = call_wide(rt, ctx, ulp_545, {low_545(start), high_545(start)});
                if (delta_sign != 0u) {
                    value = math_545(rt, ctx, add_545, unit, start);
                } else {
                    value = math_545(rt, ctx, subtract_545, start, unit);
                    if (compare_545(rt, ctx, 0x08B71A08u, value, 0u) == 0) {
                        value = underflowed_545(rt, reent);
                        out_of_range = true;
                    }
                }
            }
        } else {
            const u64 ratio = call_wide(rt, ctx, 0x08B820E0u, {delta, scale});
            u64 step = 0u;
            u64 adjustment = 0u;
            if (compare_545(rt, ctx, 0x08B71C58u, ratio, double_at_545(rt, 0x08CB6958u)) > 0) {
                step = math_545(rt, ctx, multiply_545, ratio, double_at_545(rt, half_545));
                adjustment = delta_sign != 0u ? step : negated_545(step);
            } else if (delta_sign != 0u) {
                step = double_at_545(rt, one_545);
                adjustment = step;
            } else if (low_545(value) == 1u && high_545(value) == 0u) {
                value = underflowed_545(rt, reent);
                out_of_range = true;
            } else if (low_545(value) != 0u || (high_545(value) & 0xFFFFFu) != 0u) {
                adjustment = double_at_545(rt, 0x08CB6978u);
                step = double_at_545(rt, one_545);
            } else if (compare_545(rt, ctx, 0x08B71BD0u, ratio, double_at_545(rt, one_545)) < 0) {
                adjustment = double_at_545(rt, 0x08CB6970u);
                step = double_at_545(rt, half_545);
            } else {
                step = math_545(rt, ctx, multiply_545, ratio, double_at_545(rt, half_545));
                adjustment = negated_545(step);
            }

            if (!out_of_range) {
                const u32 old_exponent = high_545(value) & 0x7FF00000u;
                bool check_fraction = false;
                if (old_exponent == 0x7FE00000u) {
                    // Next to the largest double: work 53 binary places lower.
                    value = double_of_545(low_545(value), high_545(value) + 0xFCB00000u);
                    const u64 unit = call_wide(rt, ctx, ulp_545, {low_545(value), high_545(value)});
                    const u64 change = math_545(rt, ctx, multiply_545, adjustment, unit);
                    value = math_545(rt, ctx, add_545, value, change);
                    if (!(0x7C9FFFFFu < (high_545(value) & 0x7FF00000u))) {
                        value = double_of_545(low_545(value), high_545(value) + 0x03500000u);
                        check_fraction = old_exponent == (high_545(value) & 0x7FF00000u);
                        again = !check_fraction;
                    } else if (high_545(start) == 0x7FEFFFFFu && low_545(start) == 0xFFFFFFFFu) {
                        value = overflowed_545(rt, reent);
                        out_of_range = true;
                    } else {
                        value = double_of_545(0xFFFFFFFFu, word(rt, 0x08CB65CCu));
                        again = true;
                    }
                } else {
                    if (!(0x03400000u < old_exponent) &&
                        !(compare_545(rt, ctx, 0x08B71B30u, step, double_at_545(rt, one_545)) < 0)) {
                        const u64 biased = math_545(rt, ctx, add_545, step, double_at_545(rt, half_545));
                        const u32 whole = call(rt, ctx, to_int_545, {low_545(biased), high_545(biased)});
                        const u64 rounded = call_wide(rt, ctx, from_int_545, {whole});
                        adjustment = delta_sign != 0u ? rounded : negated_545(rounded);
                    }
                    const u64 unit = call_wide(rt, ctx, ulp_545, {low_545(start), high_545(start)});
                    const u64 change = math_545(rt, ctx, multiply_545, adjustment, unit);
                    value = math_545(rt, ctx, add_545, change, start);
                    check_fraction = old_exponent == (high_545(value) & 0x7FF00000u);
                    again = !check_fraction;
                }
                if (check_fraction) {
                    const u32 whole = call(rt, ctx, to_int_545, {low_545(step), high_545(step)});
                    const u64 integral = call_wide(rt, ctx, from_int_545, {whole});
                    const u64 fraction = math_545(rt, ctx, subtract_545, step, integral);
                    if (delta_sign == 0u && low_545(value) == 0u && (high_545(value) & 0xFFFFFu) == 0u) {
                        again = compare_545(rt, ctx, 0x08B71BD0u, fraction, double_at_545(rt, 0x08CB6990u)) >= 0;
                    } else {
                        again = !(compare_545(rt, ctx, 0x08B71BD0u, fraction, double_at_545(rt, 0x08CB6980u)) < 0) &&
                                compare_545(rt, ctx, 0x08B71A90u, fraction, double_at_545(rt, 0x08CB6988u)) <= 0;
                    }
                }
            }
        }

        if (out_of_range && original == 0u) return value;
        call(rt, ctx, free_big_545, {reent, binary});
        call(rt, ctx, free_big_545, {reent, decimal});
        call(rt, ctx, free_big_545, {reent, scale});
        if (!again) {
            call(rt, ctx, free_big_545, {reent, original});
            call(rt, ctx, free_big_545, {reent, delta});
            return value;
        }
        call(rt, ctx, free_big_545, {reent, delta});
    }
}

} // namespace

// strtod with a reentrancy structure (a0): converts the text at a1 to a double and, if a2 is not null, stores there where
// the number ended. Out of range values set the error number (ERANGE) at a0. The frame slots at 0x00/0x04 are outputs of the
// soft-float routine and at 0x2C/0x34/0x38/0x3C/0x40 the original's spills; they are written as the original writes them.
void func_08B7CABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 reent = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 end_pointer = argument(ctx, 2);
    GuestFrame frame(ctx, 0x80u);
    // The original's stack spills: the scan cursor, the minus sign, the exponent, the 64-bit value, the end pointer.
    const auto store_cursor = [&](u32 value) { put(rt, frame.at(0x2Cu), value); };
    const auto store_value = [&](u64 value) {
        put(rt, frame.at(0x38u), low_545(value));
        put(rt, frame.at(0x3Cu), high_545(value));
    };
    put(rt, frame.at(0x40u), end_pointer);
    store_value(0u);
    store_cursor(text);
    u32 cursor = text;
    bool negative = false;
    // Every way out: the end of the number goes to the end pointer and the sign is applied, also to zero.
    const auto finish = [&](u64 value) {
        if (end_pointer != 0u) put(rt, end_pointer, cursor);
        const u64 result = negative ? negated_545(value) : value;
        give_pair(ctx, low_545(result), high_545(result));
    };
    const auto nothing_read = [&]() {
        cursor = text;
        store_cursor(text);
        finish(0u);
    };

    // Leading blanks, then at most one sign.
    for (;;) {
        const s32 letter = s8_at(rt, cursor);
        if (letter == 0) {
            nothing_read();
            return;
        }
        if ((letter >= 9 && letter <= 13) || letter == ' ') {
            ++cursor;
            store_cursor(cursor);
            continue;
        }
        if (letter == '+' || letter == '-') {
            negative = letter == '-';
            put(rt, frame.at(0x34u), negative ? 1u : 0u);
            ++cursor;
            store_cursor(cursor);
            if (u8_at(rt, cursor) == 0u) {
                nothing_read();
                return;
            }
        } else {
            put(rt, frame.at(0x34u), 0u);
        }
        break;
    }

    u32 leading_zero = 0u;
    if (s8_at(rt, cursor) == '0') {
        do {
            ++cursor;
            store_cursor(cursor);
        } while (s8_at(rt, cursor) == '0');
        if (s8_at(rt, cursor) == 0) {
            finish(0u);
            return;
        }
        leading_zero = 1u;
    }

    // The first 9 significant digits and the next 7 are kept as two integers.
    u32 head = 0u, tail = 0u;
    s32 digits = 0;
    const auto add_digit = [&](u32 digit) {
        if (digits < 9) head = head * 10u + digit;
        else if (digits < 16) tail = tail * 10u + digit;
        ++digits;
    };

    u32 scan = cursor;
    s32 letter = s8_at(rt, scan);
    while (letter >= '0' && letter <= '9') {
        add_digit(static_cast<u32>(letter - '0'));
        letter = s8_at(rt, ++scan);
    }
    const s32 integer_digits = digits;
    u32 digits_start = cursor;
    u32 zeros = 0u;
    u32 fraction_digits = 0u;
    if (letter == '.') {
        letter = s8_at(rt, ++scan);
        if (integer_digits == 0) {
            while (letter == '0') {
                ++zeros;
                letter = s8_at(rt, ++scan);
            }
            if (letter >= '1' && letter <= '9') {
                // Zeros ahead of the first significant digit only move the point.
                fraction_digits = zeros;
                zeros = 0u;
                digits_start = scan;
            }
        }
        while (letter >= '0' && letter <= '9') {
            const u32 digit = static_cast<u32>(letter - '0');
            ++zeros;
            if (digit != 0u) {
                fraction_digits += zeros;
                for (u32 i = 1u; i < zeros; ++i) add_digit(0u);
                add_digit(digit);
                zeros = 0u;
            }
            letter = s8_at(rt, ++scan);
        }
    }

    s32 exponent = 0;
    if (letter == 'e' || letter == 'E') {
        if (digits == 0 && zeros == 0u && leading_zero == 0u) {
            nothing_read();
            return;
        }
        s32 next = s8_at(rt, scan + 1u);
        u32 first = scan + 1u;
        bool negative_exponent = false;
        if (next == '+' || next == '-') {
            negative_exponent = next == '-';
            next = s8_at(rt, scan + 2u);
            first = scan + 2u;
        }
        if (static_cast<u32>(next - '0') < 10u) {
            while (s8_at(rt, first) == '0') ++first;
            const s32 lead = s8_at(rt, first);
            if (lead >= '1' && lead <= '9') {
                s32 figure = s8_at(rt, first + 1u);
                cursor = first + 1u;
                store_cursor(cursor);
                u32 number = static_cast<u32>(lead - '0');
                while (figure >= '0' && figure <= '9') {
                    number = number * 10u + static_cast<u32>(figure - '0');
                    ++cursor;
                    store_cursor(cursor);
                    figure = s8_at(rt, cursor);
                }
                if (!(signed_of(cursor - first) < 9)) number = 0x98967Fu;
                exponent = signed_of(negative_exponent ? 0u - number : number);
            } else {
                cursor = first;
                store_cursor(cursor);
            }
        } else {
            cursor = scan;
            store_cursor(cursor);
        }
    } else {
        cursor = scan;
        store_cursor(cursor);
    }

    if (digits == 0) {
        if (zeros == 0u && leading_zero == 0u) cursor = text;
        store_cursor(cursor);
        finish(0u);
        return;
    }

    exponent = signed_of(static_cast<u32>(exponent) - fraction_digits);
    const s32 all_digits = integer_digits != 0 ? integer_digits : digits;
    const s32 kept = digits < 16 ? digits : 16;
    put(rt, frame.at(0x30u), static_cast<u32>(exponent));
    u64 value = from_unsigned_545(rt, ctx, head);
    store_value(value);
    if (!(kept < 10)) {
        const u64 shifted = math_545(rt, ctx, multiply_545, value,
                                     table_double_545(rt, powers_of_ten_545, static_cast<u32>(kept - 9)));
        const u64 rest = from_unsigned_545(rt, ctx, tail);
        value = math_545(rt, ctx, add_545, shifted, rest);
        store_value(value);
    }

    // Few digits and a small exponent: one or two exact operations.
    bool done = false;
    if (digits < 16) {
        if (exponent == 0) {
            done = true;
        } else if (exponent > 0) {
            if (exponent < 23) {
                value = math_545(rt, ctx, multiply_545,
                                 table_double_545(rt, powers_of_ten_545, static_cast<u32>(exponent)), value);
                store_value(value);
                done = true;
            } else {
                const s32 spare = 15 - digits;
                if (!(spare + 22 < exponent)) {
                    value = math_545(rt, ctx, multiply_545,
                                     table_double_545(rt, powers_of_ten_545, static_cast<u32>(spare)), value);
                    value = math_545(rt, ctx, multiply_545, value,
                                     table_double_545(rt, powers_of_ten_545, static_cast<u32>(exponent - spare)));
                    store_value(value);
                    done = true;
                }
            }
        } else if (!(exponent < -22)) {
            value = math_545(rt, ctx, divide_545, value,
                             table_double_545(rt, powers_of_ten_545, static_cast<u32>(-exponent)));
            store_value(value);
            done = true;
        }
    }

    // Otherwise scale by the powers of ten, then correct the estimate.
    if (!done) {
        const s32 scale = exponent + (digits - kept);
        if (scale > 0) {
            if ((scale & 15) != 0) {
                value = math_545(rt, ctx, multiply_545,
                                 table_double_545(rt, powers_of_ten_545, static_cast<u32>(scale & 15)), value);
                store_value(value);
            }
            const s32 sixteens = scale & ~15;
            if (sixteens != 0) {
                if (!(sixteens < 0x135)) {
                    value = overflowed_545(rt, reent);
                    store_value(value);
                    done = true;
                } else {
                    s32 bits = sixteens >> 4;
                    u32 index = 0u;
                    for (; bits >= 2; bits >>= 1, ++index) {
                        if ((bits & 1) != 0) {
                            value = math_545(rt, ctx, multiply_545, value, table_double_545(rt, big_powers_545, index));
                        }
                    }
                    store_value(value);
                    value = double_of_545(low_545(value), high_545(value) + 0xFCB00000u);
                    store_value(value);
                    value = math_545(rt, ctx, multiply_545, table_double_545(rt, big_powers_545, index), value);
                    store_value(value);
                    const u32 binary_range = high_545(value) & 0x7FF00000u;
                    if (0x7CA00000u < binary_range) {
                        value = overflowed_545(rt, reent);
                        store_value(value);
                        done = true;
                    } else {
                        if (0x7C900000u < binary_range) value = double_of_545(0xFFFFFFFFu, 0x7FEFFFFFu);
                        else value = double_of_545(low_545(value), high_545(value) + 0x03500000u);
                        store_value(value);
                    }
                }
            }
        } else if (scale < 0) {
            const s32 down = -scale;
            if ((down & 15) != 0) {
                value = math_545(rt, ctx, divide_545, value,
                                 table_double_545(rt, powers_of_ten_545, static_cast<u32>(down & 15)));
                store_value(value);
            }
            const s32 sixteens = down & ~15;
            if (sixteens != 0) {
                s32 bits = sixteens >> 4;
                if (!(bits < 0x20)) {
                    value = underflowed_545(rt, reent);
                    store_value(value);
                    done = true;
                } else {
                    u32 index = 0u;
                    for (; bits >= 2; bits >>= 1, ++index) {
                        if ((bits & 1) != 0) {
                            value = math_545(rt, ctx, multiply_545, value, table_double_545(rt, tiny_powers_545, index));
                        }
                    }
                    store_value(value);
                    const u64 tiny = table_double_545(rt, tiny_powers_545, index);
                    const u64 before = value;
                    value = math_545(rt, ctx, multiply_545, value, tiny);
                    store_value(value);
                    if (compare_545(rt, ctx, 0x08B71A08u, value, 0u) == 0) {
                        // Rounded to zero: try again with twice the value.
                        const u64 twice = math_545(rt, ctx, add_545, before, before);
                        value = math_545(rt, ctx, multiply_545, tiny, twice);
                        store_value(value);
                        if (compare_545(rt, ctx, 0x08B71A08u, value, 0u) == 0) {
                            value = underflowed_545(rt, reent);
                            store_value(value);
                            done = true;
                        } else {
                            // The smallest double, still to be corrected.
                            value = double_of_545(1u, 0u);
                            store_value(value);
                        }
                    }
                }
            }
        }
    }

    if (!done) {
        const u32 original = call(rt, ctx, 0x08B81488u,
                                  {reent, digits_start, static_cast<u32>(all_digits), static_cast<u32>(digits), head});
        value = correct_545(rt, ctx, reent, value, original, exponent, frame.at(0u), frame.at(4u));
        store_value(value);
    }

    finish(value);
}

} // namespace st_08B7CABC
} // namespace gt::game

GT_DECOMP(0x08B7CABCu, gt::game::st_08B7CABC::func_08B7CABC, gt::ReturnKind::DoubleWord);
