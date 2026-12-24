// Structured rewrites of functions from 08B7CABC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7CABC {

using namespace gt::game::structured;

namespace {

// Doubles travel as 64-bit values here (low word in v0, high word in v1); the library's soft-float and big integer routines.
static constexpr u32 add_r2196 = 0x08B71328u, subtract_r2196 = 0x08B712B0u, multiply_r2196 = 0x08B71394u;
static constexpr u32 divide_r2196 = 0x08B71720u, from_int_r2196 = 0x08B71CE0u, to_int_r2196 = 0x08B71DC8u;
static constexpr u32 is_nonzero_r2196 = 0x08B71A08u, ulp_r2196 = 0x08B81D1Cu, free_big_r2196 = 0x08B82318u;
static constexpr u32 powers_of_ten_r2196 = 0x08C97640u, big_powers_r2196 = 0x08C97618u, tiny_powers_r2196 = 0x08C975F0u;
static constexpr u32 one_r2196 = 0x08CB6960u, half_r2196 = 0x08CB6968u, two_to_32_r2196 = 0x08CB6950u;

// The frame of strtod. The original reloads these slots after its calls, so they are the variables themselves.
static constexpr u32 start_r2196 = 0x10u, delta_r2196 = 0x18u, scale_r2196 = 0x1Cu, original_r2196 = 0x20u;
static constexpr u32 decimal_r2196 = 0x24u, binary_r2196 = 0x28u, cursor_r2196 = 0x2Cu, exponent_r2196 = 0x30u;
static constexpr u32 sign_r2196 = 0x34u, value_r2196 = 0x38u, end_r2196 = 0x40u, digits_of_original_r2196 = 0x44u;

static u32 low_r2196(u64 value) { return static_cast<u32>(value); }
static u32 high_r2196(u64 value) { return static_cast<u32>(value >> 32); }
static u64 double_of_r2196(u32 low, u32 high) { return static_cast<u64>(high) << 32 | low; }
static u64 negated_r2196(u64 value) { return value ^ 0x8000000000000000ull; }
static u64 double_at_r2196(Runtime &rt, u32 address) {
    const u32 low = word(rt, address);
    return double_of_r2196(low, word(rt, address + 4u));
}
static void put_double_r2196(Runtime &rt, u32 address, u64 value) {
    put(rt, address, low_r2196(value));
    put(rt, address + 4u, high_r2196(value));
}
// The double at 8 bytes from `base` indexed by `index`.
static u64 table_double_r2196(Runtime &rt, u32 base, u32 index) { return double_at_r2196(rt, base + index * 8u); }
static u64 math_r2196(Runtime &rt, AllegrexContext &ctx, u32 routine, u64 a, u64 b) {
    return call_wide(rt, ctx, routine, {low_r2196(a), high_r2196(a), low_r2196(b), high_r2196(b)});
}
static s32 compare_r2196(Runtime &rt, AllegrexContext &ctx, u32 routine, u64 a, u64 b) {
    return signed_of(call(rt, ctx, routine, {low_r2196(a), high_r2196(a), low_r2196(b), high_r2196(b)}));
}
static u64 from_unsigned_r2196(Runtime &rt, AllegrexContext &ctx, u32 number) {
    u64 value = call_wide(rt, ctx, from_int_r2196, {number});
    if (signed_of(number) < 0) value = math_r2196(rt, ctx, add_r2196, value, double_at_r2196(rt, two_to_32_r2196));
    return value;
}
static u64 whole_part_r2196(Runtime &rt, AllegrexContext &ctx, u64 value) {
    const u32 whole = call(rt, ctx, to_int_r2196, {low_r2196(value), high_r2196(value)});
    return call_wide(rt, ctx, from_int_r2196, {whole});
}
// ERANGE in the reentrancy structure, with infinity as the value.
static void overflow_r2196(Runtime &rt, u32 frame, u32 reent) {
    const u32 high = word(rt, 0x08C96694u);
    const u32 low = word(rt, 0x08C96690u);
    put(rt, frame + value_r2196 + 4u, high);
    put(rt, reent, 0x22u);
    put(rt, frame + value_r2196, low);
}
// ERANGE in the reentrancy structure, with zero as the value.
static void underflow_r2196(Runtime &rt, u32 frame, u32 reent) {
    put(rt, frame + value_r2196 + 4u, 0u);
    put(rt, reent, 0x22u);
    put(rt, frame + value_r2196, 0u);
}
// The next double below a power of two.
static void step_below_power_r2196(Runtime &rt, u32 frame) {
    const u32 high = word(rt, frame + value_r2196 + 4u);
    put(rt, frame + value_r2196 + 4u, ((high & 0x7FF00000u) + 0xFFF00000u) | 0xFFFFFu);
    put(rt, frame + value_r2196, 0xFFFFFFFFu);
}
static void free_slot_r2196(Runtime &rt, AllegrexContext &ctx, u32 reent, u32 slot) {
    call(rt, ctx, free_big_r2196, {reent, word(rt, slot)});
}

// Refines the estimate with big integers until it is the double nearest to the decimal digits.
static void correct_r2196(Runtime &rt, AllegrexContext &ctx, u32 frame, u32 reent) {
    const u32 value_slot = frame + value_r2196, binary_slot = frame + binary_r2196, decimal_slot = frame + decimal_r2196;
    const u32 scale_slot = frame + scale_r2196, delta_slot = frame + delta_r2196;
    for (;;) {
        const u32 source = word(rt, frame + original_r2196);
        put_double_r2196(rt, frame + start_r2196, double_at_r2196(rt, value_slot));
        const u32 copy = call(rt, ctx, 0x08B82260u, {reent, word(rt, source + 4u)});
        put(rt, decimal_slot, copy);
        const u32 size = word(rt, word(rt, frame + original_r2196) + 0x10u) * 4u + 8u;
        call(rt, ctx, guest::memcpy, {copy + 0xCu, word(rt, frame + digits_of_original_r2196), size});
        const u64 estimate = double_at_r2196(rt, frame + start_r2196);
        put(rt, binary_slot,
            call(rt, ctx, 0x08B81F40u, {reent, 0u, low_r2196(estimate), high_r2196(estimate), frame, frame + 4u}));
        put(rt, scale_slot, call(rt, ctx, 0x08B815FCu, {reent, 1u}));

        const s32 exponent = s32_at(rt, frame + exponent_r2196);
        s32 decimal_fives = exponent >= 0 ? exponent : 0;
        s32 binary_fives = exponent >= 0 ? 0 : signed_of(0u - static_cast<u32>(exponent));
        s32 decimal_twos = decimal_fives;
        s32 binary_twos = binary_fives;
        const s32 binary_exponent = s32_at(rt, frame);
        if (binary_exponent < 0) decimal_twos -= binary_exponent;
        else binary_twos += binary_exponent;
        const s32 bit_count = s32_at(rt, frame + 4u);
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
            const u32 power = call(rt, ctx, 0x08B81874u, {reent, word(rt, scale_slot), static_cast<u32>(binary_fives)});
            const u32 binary = word(rt, binary_slot);
            put(rt, scale_slot, power);
            const u32 product = call(rt, ctx, 0x08B81630u, {reent, power, binary});
            free_slot_r2196(rt, ctx, reent, binary_slot);
            put(rt, binary_slot, product);
        }
        const auto grow = [&](u32 routine, u32 slot, s32 amount) {
            if (amount > 0) put(rt, slot, call(rt, ctx, routine, {reent, word(rt, slot), static_cast<u32>(amount)}));
        };
        grow(0x08B819B4u, binary_slot, binary_twos);
        grow(0x08B81874u, decimal_slot, decimal_fives);
        grow(0x08B819B4u, decimal_slot, decimal_twos);
        grow(0x08B819B4u, scale_slot, scale_twos);

        const u32 difference = call(rt, ctx, 0x08B81B70u, {reent, word(rt, binary_slot), word(rt, decimal_slot)});
        const u32 scale = word(rt, scale_slot);
        const u32 delta_sign = word(rt, difference + 0xCu);
        put(rt, difference + 0xCu, 0u);
        put(rt, delta_slot, difference);
        const s32 order = signed_of(call(rt, ctx, 0x08B81B0Cu, {difference, scale}));

        bool again = false;
        bool out_of_range = false;
        if (order < 0) {
            if (delta_sign == 0u && word(rt, value_slot) == 0u && (word(rt, value_slot + 4u) & 0xFFFFFu) == 0u) {
                const u32 doubled = call(rt, ctx, 0x08B819B4u, {reent, word(rt, delta_slot), 1u});
                put(rt, delta_slot, doubled);
                if (signed_of(call(rt, ctx, 0x08B81B0Cu, {doubled, word(rt, scale_slot)})) > 0) step_below_power_r2196(rt, frame);
            }
        } else if (order == 0) {
            const u32 high = word(rt, value_slot + 4u);
            if (delta_sign == 0u && (high & 0xFFFFFu) == 0u && word(rt, value_slot) == 0u) {
                step_below_power_r2196(rt, frame);
            } else if (delta_sign != 0u && (high & 0xFFFFFu) == 0xFFFFFu && word(rt, value_slot) == 0xFFFFFFFFu) {
                put(rt, value_slot + 4u, (high & 0x7FF00000u) + 0x00100000u);
                put(rt, value_slot, 0u);
            } else if ((word(rt, value_slot) & 1u) != 0u) {
                const u64 start = double_at_r2196(rt, frame + start_r2196);
                const u64 unit = call_wide(rt, ctx, ulp_r2196, {low_r2196(start), high_r2196(start)});
                const u64 reread = double_at_r2196(rt, frame + start_r2196);
                if (delta_sign != 0u) {
                    put_double_r2196(rt, value_slot, math_r2196(rt, ctx, add_r2196, unit, reread));
                } else {
                    const u64 lower = math_r2196(rt, ctx, subtract_r2196, reread, unit);
                    put_double_r2196(rt, value_slot, lower);
                    if (compare_r2196(rt, ctx, is_nonzero_r2196, lower, 0u) == 0) {
                        underflow_r2196(rt, frame, reent);
                        out_of_range = true;
                    }
                }
            }
        } else {
            const u64 ratio = call_wide(rt, ctx, 0x08B820E0u, {word(rt, delta_slot), word(rt, scale_slot)});
            u64 step = 0u;
            u64 adjustment = 0u;
            if (compare_r2196(rt, ctx, 0x08B71C58u, ratio, double_at_r2196(rt, 0x08CB6958u)) > 0) {
                step = math_r2196(rt, ctx, multiply_r2196, ratio, double_at_r2196(rt, half_r2196));
                adjustment = delta_sign != 0u ? step : negated_r2196(step);
            } else if (delta_sign != 0u) {
                step = double_at_r2196(rt, one_r2196);
                adjustment = step;
            } else if (word(rt, value_slot) == 1u && word(rt, value_slot + 4u) == 0u) {
                underflow_r2196(rt, frame, reent);
                out_of_range = true;
            } else if (word(rt, value_slot) != 0u || (word(rt, value_slot + 4u) & 0xFFFFFu) != 0u) {
                adjustment = double_at_r2196(rt, 0x08CB6978u);
                step = double_at_r2196(rt, one_r2196);
            } else if (compare_r2196(rt, ctx, 0x08B71BD0u, ratio, double_at_r2196(rt, one_r2196)) < 0) {
                adjustment = double_at_r2196(rt, 0x08CB6970u);
                step = double_at_r2196(rt, half_r2196);
            } else {
                step = math_r2196(rt, ctx, multiply_r2196, ratio, double_at_r2196(rt, half_r2196));
                adjustment = negated_r2196(step);
            }

            if (!out_of_range) {
                const u32 old_exponent = word(rt, value_slot + 4u) & 0x7FF00000u;
                bool check_fraction = false;
                if (old_exponent == 0x7FE00000u) {
                    // Next to the largest double: work 53 binary places lower.
                    put(rt, value_slot + 4u, word(rt, value_slot + 4u) + 0xFCB00000u);
                    const u64 lowered = double_at_r2196(rt, value_slot);
                    const u64 unit = call_wide(rt, ctx, ulp_r2196, {low_r2196(lowered), high_r2196(lowered)});
                    const u64 change = math_r2196(rt, ctx, multiply_r2196, adjustment, unit);
                    put_double_r2196(rt, value_slot, math_r2196(rt, ctx, add_r2196, lowered, change));
                    const u32 high = word(rt, value_slot + 4u);
                    if (!(0x7C9FFFFFu < (high & 0x7FF00000u))) {
                        put(rt, value_slot + 4u, high + 0x03500000u);
                        check_fraction = old_exponent == (word(rt, value_slot + 4u) & 0x7FF00000u);
                        again = !check_fraction;
                    } else if (word(rt, frame + start_r2196 + 4u) == 0x7FEFFFFFu && word(rt, frame + start_r2196) == 0xFFFFFFFFu) {
                        overflow_r2196(rt, frame, reent);
                        out_of_range = true;
                    } else {
                        const u32 largest_high = word(rt, 0x08CB65CCu);
                        put(rt, value_slot, 0xFFFFFFFFu);
                        put(rt, value_slot + 4u, largest_high);
                        again = true;
                    }
                } else {
                    if (!(0x03400000u < old_exponent) &&
                        !(compare_r2196(rt, ctx, 0x08B71B30u, step, double_at_r2196(rt, one_r2196)) < 0)) {
                        const u64 biased = math_r2196(rt, ctx, add_r2196, step, double_at_r2196(rt, half_r2196));
                        const u64 rounded = whole_part_r2196(rt, ctx, biased);
                        adjustment = delta_sign != 0u ? rounded : negated_r2196(rounded);
                    }
                    const u64 start = double_at_r2196(rt, frame + start_r2196);
                    const u64 unit = call_wide(rt, ctx, ulp_r2196, {low_r2196(start), high_r2196(start)});
                    const u64 change = math_r2196(rt, ctx, multiply_r2196, adjustment, unit);
                    put_double_r2196(rt, value_slot,
                                     math_r2196(rt, ctx, add_r2196, change, double_at_r2196(rt, frame + start_r2196)));
                    check_fraction = old_exponent == (word(rt, value_slot + 4u) & 0x7FF00000u);
                    again = !check_fraction;
                }
                if (check_fraction) {
                    const u32 high = word(rt, value_slot + 4u);
                    const u64 integral = whole_part_r2196(rt, ctx, step);
                    const u64 fraction = math_r2196(rt, ctx, subtract_r2196, step, integral);
                    if (delta_sign == 0u && word(rt, value_slot) == 0u && (high & 0xFFFFFu) == 0u) {
                        again = compare_r2196(rt, ctx, 0x08B71BD0u, fraction, double_at_r2196(rt, 0x08CB6990u)) >= 0;
                    } else {
                        again = !(compare_r2196(rt, ctx, 0x08B71BD0u, fraction, double_at_r2196(rt, 0x08CB6980u)) < 0) &&
                                compare_r2196(rt, ctx, 0x08B71A90u, fraction, double_at_r2196(rt, 0x08CB6988u)) <= 0;
                    }
                }
            }
        }

        if (out_of_range && word(rt, frame + original_r2196) == 0u) return;
        free_slot_r2196(rt, ctx, reent, binary_slot);
        free_slot_r2196(rt, ctx, reent, decimal_slot);
        free_slot_r2196(rt, ctx, reent, scale_slot);
        if (!again) {
            free_slot_r2196(rt, ctx, reent, frame + original_r2196);
            free_slot_r2196(rt, ctx, reent, delta_slot);
            return;
        }
        free_slot_r2196(rt, ctx, reent, delta_slot);
    }
}

} // namespace

// strtod with a reentrancy structure (a0): converts the text at a1 to a double and, if a2 is not null, stores there where
// the number ended. Out of range values set the error number (ERANGE) at a0. The result is returned in v0 and v1.
void func_08B7CABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 reent = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 end_pointer = argument(ctx, 2);
    GuestFrame frame(ctx, 0x80u);
    Saved saved(rt, ctx, frame,
                {{16u, 0x50u}, {17u, 0x54u}, {18u, 0x58u}, {19u, 0x5Cu}, {20u, 0x60u},
                 {21u, 0x64u}, {22u, 0x68u}, {23u, 0x6Cu}, {30u, 0x70u}, {31u, 0x74u}});
    const u32 slots = frame.at(0u);
    const u32 value_slot = frame.at(value_r2196);
    const auto store_cursor = [&](u32 value) { put(rt, frame.at(cursor_r2196), value); };
    const auto value = [&]() { return double_at_r2196(rt, value_slot); };
    const auto store_value = [&](u64 result) { put_double_r2196(rt, value_slot, result); };
    const auto exponent_now = [&]() { return s32_at(rt, frame.at(exponent_r2196)); };
    const auto power_of_ten = [&](s32 power) { return table_double_r2196(rt, powers_of_ten_r2196, static_cast<u32>(power)); };
    // Every way out: the end of the number goes to the end pointer and the sign is applied, also to zero.
    const auto finish = [&]() {
        const u32 target = word(rt, frame.at(end_r2196));
        if (target != 0u) put(rt, target, word(rt, frame.at(cursor_r2196)));
        const bool negative = word(rt, frame.at(sign_r2196)) != 0u;
        const u64 result = negative ? negated_r2196(value()) : value();
        give_pair(ctx, low_r2196(result), high_r2196(result));
    };
    const auto nothing_read = [&]() {
        store_cursor(text);
        finish();
    };

    put(rt, frame.at(end_r2196), end_pointer);
    store_value(0u);
    store_cursor(text);
    u32 cursor = text;

    // Leading blanks, then at most one sign.
    for (;;) {
        const s32 letter = s8_at(rt, cursor);
        if (letter == 0) {
            store_cursor(text);
            put(rt, frame.at(sign_r2196), 0u);  // the jump-table entry for 0 falls into the sign store
            finish();
            return;
        }
        if ((letter >= 9 && letter <= 13) || letter == ' ') {
            ++cursor;
            store_cursor(cursor);
            continue;
        }
        if (letter == '+' || letter == '-') {
            put(rt, frame.at(sign_r2196), letter == '-' ? 1u : 0u);
            ++cursor;
            store_cursor(cursor);
            if (u8_at(rt, cursor) == 0u) {
                nothing_read();
                return;
            }
        } else {
            put(rt, frame.at(sign_r2196), 0u);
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
            finish();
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

    s32 parsed_exponent = 0;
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
                parsed_exponent = signed_of(negative_exponent ? 0u - number : number);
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
        if (zeros == 0u && leading_zero == 0u) store_cursor(text);
        finish();
        return;
    }

    put(rt, frame.at(exponent_r2196), static_cast<u32>(parsed_exponent) - fraction_digits);
    const s32 all_digits = integer_digits != 0 ? integer_digits : digits;
    const s32 kept = digits < 16 ? digits : 16;
    const u64 leading = from_unsigned_r2196(rt, ctx, head);
    store_value(leading);
    if (!(kept < 10)) {
        const u64 shifted = math_r2196(rt, ctx, multiply_r2196, leading, power_of_ten(kept - 9));
        const u64 rest = from_unsigned_r2196(rt, ctx, tail);
        store_value(math_r2196(rt, ctx, add_r2196, shifted, rest));
    }

    // Few digits and a small exponent: one or two exact operations.
    if (digits < 16) {
        const s32 exponent = exponent_now();
        if (exponent == 0) {
            finish();
            return;
        }
        if (exponent > 0) {
            if (exponent < 23) {
                const u64 power = power_of_ten(exponent);
                store_value(math_r2196(rt, ctx, multiply_r2196, power, value()));
                finish();
                return;
            }
            const s32 spare = 15 - digits;
            if (!(spare + 22 < exponent_now())) {
                const u64 power = power_of_ten(spare);
                const u64 widened = math_r2196(rt, ctx, multiply_r2196, power, value());
                const u64 remaining = power_of_ten(exponent_now() - spare);
                store_value(math_r2196(rt, ctx, multiply_r2196, widened, remaining));
                finish();
                return;
            }
        } else if (!(exponent < -22)) {
            const u64 power = power_of_ten(-exponent);
            store_value(math_r2196(rt, ctx, divide_r2196, value(), power));
            finish();
            return;
        }
    }

    // Otherwise scale by the powers of ten, then correct the estimate.
    const s32 scale = signed_of(static_cast<u32>(exponent_now()) + static_cast<u32>(digits - kept));
    if (scale > 0) {
        if ((scale & 15) != 0) {
            const u64 power = power_of_ten(scale & 15);
            store_value(math_r2196(rt, ctx, multiply_r2196, power, value()));
        }
        const s32 sixteens = scale & ~15;
        if (sixteens != 0) {
            if (!(sixteens < 0x135)) {
                put(rt, frame.at(original_r2196), 0u);
                overflow_r2196(rt, slots, reent);
                finish();
                return;
            }
            s32 bits = sixteens >> 4;
            u32 index = 0u;
            if (bits >= 2) {
                u64 product = value();
                for (; bits >= 2; bits >>= 1, ++index) {
                    if ((bits & 1) != 0) {
                        product = math_r2196(rt, ctx, multiply_r2196, product, table_double_r2196(rt, big_powers_r2196, index));
                    }
                }
                store_value(product);
            }
            put(rt, value_slot + 4u, word(rt, value_slot + 4u) + 0xFCB00000u);
            const u64 power = table_double_r2196(rt, big_powers_r2196, index);
            store_value(math_r2196(rt, ctx, multiply_r2196, power, value()));
            const u32 high = word(rt, value_slot + 4u);
            const u32 binary_range = high & 0x7FF00000u;
            if (0x7CA00000u < binary_range) {
                put(rt, frame.at(original_r2196), 0u);
                overflow_r2196(rt, slots, reent);
                finish();
                return;
            }
            if (0x7C900000u < binary_range) {
                put(rt, value_slot + 4u, 0x7FEFFFFFu);
                put(rt, value_slot, 0xFFFFFFFFu);
            } else {
                put(rt, value_slot + 4u, high + 0x03500000u);
            }
        }
    } else if (scale < 0) {
        const s32 down = signed_of(0u - static_cast<u32>(scale));
        if ((down & 15) != 0) {
            const u64 power = power_of_ten(down & 15);
            store_value(math_r2196(rt, ctx, divide_r2196, value(), power));
        }
        const s32 sixteens = down & ~15;
        if (sixteens != 0) {
            s32 bits = sixteens >> 4;
            if (!(bits < 0x20)) {
                put(rt, frame.at(original_r2196), 0u);
                underflow_r2196(rt, slots, reent);
                finish();
                return;
            }
            u32 index = 0u;
            if (bits >= 2) {
                u64 product = value();
                for (; bits >= 2; bits >>= 1, ++index) {
                    if ((bits & 1) != 0) {
                        product = math_r2196(rt, ctx, multiply_r2196, product, table_double_r2196(rt, tiny_powers_r2196, index));
                    }
                }
                store_value(product);
            }
            const u64 tiny = table_double_r2196(rt, tiny_powers_r2196, index);
            const u64 before = value();
            u64 result = math_r2196(rt, ctx, multiply_r2196, before, tiny);
            store_value(result);
            if (compare_r2196(rt, ctx, is_nonzero_r2196, result, 0u) == 0) {
                // Rounded to zero: try again with twice the value.
                const u64 twice = math_r2196(rt, ctx, add_r2196, before, before);
                result = math_r2196(rt, ctx, multiply_r2196, tiny, twice);
                store_value(result);
                const s32 nonzero = compare_r2196(rt, ctx, is_nonzero_r2196, result, 0u);
                // The smallest double, still to be corrected.
                put(rt, value_slot + 4u, 0u);
                put(rt, value_slot, 1u);
                if (nonzero == 0) {
                    put(rt, frame.at(original_r2196), 0u);
                    underflow_r2196(rt, slots, reent);
                    finish();
                    return;
                }
            }
        }
    }

    const u32 original = call(rt, ctx, 0x08B81488u,
                              {reent, digits_start, static_cast<u32>(all_digits), static_cast<u32>(digits), head});
    put(rt, frame.at(original_r2196), original);
    put(rt, frame.at(digits_of_original_r2196), original + 0xCu);
    correct_r2196(rt, ctx, slots, reent);
    finish();
}

} // namespace st_08B7CABC
} // namespace gt::game

GT_DECOMP(0x08B7CABCu, gt::game::st_08B7CABC::func_08B7CABC, gt::ReturnKind::DoubleWord);
