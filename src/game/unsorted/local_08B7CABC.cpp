// Functions that share the helpers of this file.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08C97.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// A double as its two words.
struct Double {
    u32 low;
    u32 high;
};
Double as_double(u64 value) { return {static_cast<u32>(value), static_cast<u32>(value >> 32)}; }
Double constant_at(Game &game, u32 address) { return {word(game, address), word(game, address + 4u)}; }
Double add(Game &game, Double a, Double b) { return as_double(double_add(game, a.low, a.high, b.low, b.high)); }
Double subtract(Game &game, Double a, Double b) { return as_double(subtract_doubles(game, a.low, a.high, b.low, b.high)); }
Double multiply(Game &game, Double a, Double b) { return as_double(multiply_doubles(game, a.low, a.high, b.low, b.high)); }
Double divide(Game &game, Double a, Double b) { return as_double(divide_doubles(game, a.low, a.high, b.low, b.high)); }
Double to_double(Game &game, u32 value) { return as_double(convert_int_to_double(game, value)); }
Double unit_in_last_place(Game &game, Double a) { return as_double(compute_double_ulp(game, a.low, a.high)); }
// The word as an unsigned number: the conversion is of a signed one, so 2^32 is added to a negative result.
Double unsigned_to_double(Game &game, u32 value) {
    Double result = to_double(game, value);
    if (static_cast<s32>(value) < 0) result = add(game, result, constant_at(game, data_08CB6950));
    return result;
}
// The original keeps the estimate, and its big numbers, in its frame.
// The original keeps the estimate and everything about its big numbers in its frame, and reads it back after every call.
void keep(Game &game, u32 stack, Double value) {
    put(game, stack + 0x38u, value.low);
    put(game, stack + 0x3Cu, value.high);
}
Double kept_value(Game &game, u32 stack) { return constant_at(game, stack + 0x38u); }
bool equals_zero_test(Game &game, Double a) { return compare_double_zero_for_bool(game, a.low, a.high, 0u, 0u) != 0u; }
void out_of_range(Game &game, u32 context, u32 stack) {
    const u32 high = g_math_constant_high;
    const u32 low = g_math_constant_low;
    put(game, stack + 0x3Cu, high);
    put(game, context, 0x22u);
    put(game, stack + 0x38u, low);
}
void vanished(Game &game, u32 context, u32 stack) {
    put(game, stack + 0x3Cu, 0u);
    put(game, context, 0x22u);
    put(game, stack + 0x38u, 0u);
}
void release(Game &game, u32 context, u32 stack, u32 offset) { free_block_2(game, context, word(game, stack + offset)); }

// What the text of a number holds: its sign, its digits (the first nine in `first`, the next seven in `second`), the exponent
// and where the reading stopped.
struct Decimal {
    u32 end = 0u;
    u32 sign = 0u;
    u32 digits = 0u;           // address of the first significant digit
    u32 integer_count = 0u;    // digits before the point
    u32 total_count = 0u;
    u32 fraction_count = 0u;
    u32 trailing_zeros = 0u;
    u32 first = 0u;
    u32 second = 0u;
    s32 exponent = 0;
    bool has_value = false;    // false: the result is zero, nothing to convert
};

// Reads "e[+-]digits" at `mark`.
void read_exponent(Game &game, u32 mark, Decimal &number) {
    s32 next = s8_at(game, mark + 1u);
    u32 cursor = mark + 1u;
    bool negative = false;
    if (next == '+') {
        next = s8_at(game, mark + 2u);
        cursor = mark + 2u;
    } else if (next == '-') {
        next = s8_at(game, mark + 2u);
        negative = true;
        cursor = mark + 2u;
    }
    number.exponent = 0;
    if (static_cast<u32>(next - '0') >= 10u) {
        number.end = mark;
        return;
    }
    while (s8_at(game, cursor) == '0') cursor += 1u;
    next = s8_at(game, cursor);
    if (static_cast<u32>(next - '1') >= 9u) {
        number.end = cursor;
        return;
    }
    s32 character = s8_at(game, cursor + 1u);
    u32 position = cursor + 1u;
    u32 magnitude = static_cast<u32>(next - '0');
    while (character >= '0' && character <= '9') {
        magnitude = 10u * magnitude + static_cast<u32>(character) - '0';
        position += 1u;
        character = s8_at(game, position);
    }
    if (static_cast<s32>(position - cursor) >= 9) magnitude = 0x98967Fu;
    number.end = position;
    number.exponent = static_cast<s32>(negative ? 0u - magnitude : magnitude);
}

Decimal read_decimal(Game &game, u32 text) {
    Decimal number;
    number.end = text;
    u32 position = text;
    u32 byte = 0u;
    for (;;) {
        byte = u8_at(game, position);
        const s32 character = static_cast<s8>(byte);
        if (static_cast<u32>(character) >= 0x2Eu) break;
        if (character == 0) return number;
        if ((character >= 9 && character <= 13) || character == ' ') {
            position += 1u;
            continue;
        }
        if (character == '+' || character == '-') {
            number.sign = character == '-' ? 1u : 0u;
            position += 1u;
            byte = u8_at(game, position);
            if (byte == 0u) return number;
        }
        break;
    }
    bool leading_zero = false;
    if (static_cast<s8>(byte) == '0') {
        do {
            position += 1u;
            byte = u8_at(game, position);
        } while (static_cast<s8>(byte) == '0');
        if (byte == 0u) {
            number.end = position;
            return number;
        }
        leading_zero = true;
    }
    s32 character = static_cast<s8>(byte);
    u32 cursor = position;
    u32 integer_count = 0u;
    u32 first = 0u;
    u32 second = 0u;
    if (character >= '0' && character <= '9') {
        first = static_cast<u32>(character) - '0';
        for (;;) {
            cursor += 1u;
            character = s8_at(game, cursor);
            integer_count += 1u;
            if (character < '0' || character > '9') break;
            if (static_cast<s32>(integer_count) < 9) {
                first = first * 10u + static_cast<u32>(character) - '0';
            } else if (static_cast<s32>(integer_count) < 16) {
                second = second * 10u + static_cast<u32>(character) - '0';
            }
        }
    }
    u32 digits = position;
    u32 total = integer_count;
    u32 zeros = 0u;
    u32 fraction = 0u;
    if (character == '.') {
        cursor += 1u;
        character = s8_at(game, cursor);
        bool significant = true;
        if (integer_count == 0u) {
            if (character == '0') {
                u32 after = cursor;
                do {
                    after += 1u;
                    character = s8_at(game, after);
                } while (character == '0');
                zeros = after - cursor;
                cursor = after;
            }
            significant = static_cast<u32>(character - '1') < 9u;
            if (significant) {
                fraction = zeros;
                zeros = 0u;
                digits = cursor;
            }
        }
        while (significant) {
            const u32 digit = static_cast<u32>(character) - '0';
            if (digit >= 10u) break;
            zeros += 1u;
            if (digit != 0u) {
                fraction += zeros;
                u32 count = total;
                for (u32 i = 1u; zeros >= 2u && i != zeros; ++i) {
                    count += 1u;
                    if (static_cast<s32>(count - 1u) < 9) {
                        first = first * 10u;
                    } else if (static_cast<s32>(count) < 17) {
                        second = second * 10u;
                    }
                }
                total = count + 1u;
                if (static_cast<s32>(count) < 9) {
                    first = first * 10u + digit;
                } else if (static_cast<s32>(total) < 17) {
                    second = second * 10u + digit;
                }
                zeros = 0u;
            }
            cursor += 1u;
            character = s8_at(game, cursor);
        }
    }
    number.digits = digits;
    number.integer_count = integer_count;
    number.total_count = total;
    number.fraction_count = fraction;
    number.trailing_zeros = zeros;
    number.first = first;
    number.second = second;
    number.end = cursor;
    if (character == 'e' || character == 'E') {
        if ((zeros | total | (leading_zero ? 1u : 0u)) == 0u) {
            number.end = text;
            return number;
        }
        read_exponent(game, cursor, number);
    }
    if (total == 0u) {
        if ((zeros | (leading_zero ? 1u : 0u)) == 0u) number.end = text;
        return number;
    }
    number.has_value = true;
    return number;
}

Double ten_to(Game &game, u32 table, u32 index) { return constant_at(game, table + 8u * index); }

// Multiplies the estimate by 10^power for a positive power; false when it overflows.
bool scale_up(Game &game, u32 stack, u32 power) {
    if ((power & 0xFu) != 0u) keep(game, stack, multiply(game, ten_to(game, data_power_of_ten_entries, power & 0xFu), kept_value(game, stack)));
    const u32 rest = power & ~0xFu;
    if (rest == 0u) return true;
    if (static_cast<s32>(rest) >= 0x135) return false;
    s32 groups = static_cast<s32>(rest) >> 4;
    if (groups == 0) return true;
    u32 index = 0u;
    if (groups >= 2) {
        Double product = kept_value(game, stack);
        do {
            if ((groups & 1) != 0) product = multiply(game, product, ten_to(game, data_08C97618, index));
            groups >>= 1;
            index += 1u;
        } while (groups >= 2);
        keep(game, stack, product);
    }
    put(game, stack + 0x3Cu, word(game, stack + 0x3Cu) + 0xFCB00000u);
    keep(game, stack, multiply(game, ten_to(game, data_08C97618, index), kept_value(game, stack)));
    const u32 high = word(game, stack + 0x3Cu);
    const u32 exponent_bits = high & 0x7FF00000u;
    if (0x7CA00000u < exponent_bits) return false;
    if (0x7C900000u < exponent_bits) {
        keep(game, stack, {0xFFFFFFFFu, 0x7FEFFFFFu});
    } else {
        put(game, stack + 0x3Cu, high + 0x03500000u);
    }
    return true;
}

// Divides the estimate by 10^power; false when it underflows to zero.
bool scale_down(Game &game, u32 stack, u32 power) {
    if ((power & 0xFu) != 0u) keep(game, stack, divide(game, kept_value(game, stack), ten_to(game, data_power_of_ten_entries, power & 0xFu)));
    const u32 rest = power & ~0xFu;
    if (rest == 0u) return true;
    s32 groups = static_cast<s32>(rest) >> 4;
    if (groups >= 0x20) return false;
    u32 index = 0u;
    if (groups >= 2) {
        Double product = kept_value(game, stack);
        do {
            if ((groups & 1) != 0) product = multiply(game, product, ten_to(game, data_08C975F0, index));
            groups >>= 1;
            index += 1u;
        } while (groups >= 2);
        keep(game, stack, product);
    }
    const Double tiny = ten_to(game, data_08C975F0, index);
    const Double before = kept_value(game, stack);
    const Double scaled = multiply(game, before, tiny);
    keep(game, stack, scaled);
    if (equals_zero_test(game, scaled)) return true;
    const Double doubled = add(game, before, before);
    const Double again = multiply(game, tiny, doubled);
    keep(game, stack, again);
    const bool kept = equals_zero_test(game, again);
    keep(game, stack, {1u, 0u});
    return kept;
}

enum class Step { again, done, range_error };

void step_below_power_of_two(Game &game, u32 stack, u32 high) {
    put(game, stack + 0x3Cu, ((high & 0x7FF00000u) + 0xFFF00000u) | 0xFFFFFu);
    put(game, stack + 0x38u, 0xFFFFFFFFu);
}

// Compares the estimate with the digits and corrects it. Frame: exponent words +0 and +4, original estimate +0x10, difference +0x18,
// half unit +0x1C, digits as read +0x20 (and their words +0x44), scaled digits +0x24, scaled estimate +0x28.
Step correct(Game &game, u32 context, u32 stack) {
    const Double start = kept_value(game, stack);
    const u32 size_class = word(game, word(game, stack + 0x20u) + 4u);
    put(game, stack + 0x10u, start.low);
    put(game, stack + 0x14u, start.high);
    const u32 copy = allocate_block_of_class(game, context, size_class);
    const u32 source = word(game, stack + 0x20u);
    const u32 words_of_digits = word(game, stack + 0x44u);
    put(game, stack + 0x24u, copy);
    gt_libc_memcpy(game, copy + 0xCu, words_of_digits, (word(game, source + 0x10u) << 2) + 8u);
    const u32 estimate = convert_double_to_big_integer(game, context, 0u, word(game, stack + 0x10u), word(game, stack + 0x14u), stack, stack + 4u);
    put(game, stack + 0x28u, estimate);
    put(game, stack + 0x1Cu, create_big_integer(game, context, 1u));

    const s32 exponent = static_cast<s32>(word(game, stack + 0x30u));
    s32 digits_fives = exponent >= 0 ? exponent : 0;
    s32 digits_twos = digits_fives;
    s32 value_fives = exponent >= 0 ? 0 : static_cast<s32>(0u - static_cast<u32>(exponent));
    s32 value_twos = value_fives;
    const u32 binary_exponent = word(game, stack);
    if (static_cast<s32>(binary_exponent) < 0) {
        digits_twos = static_cast<s32>(static_cast<u32>(digits_twos) - binary_exponent);
    } else {
        value_twos = static_cast<s32>(static_cast<u32>(value_twos) + binary_exponent);
    }
    const u32 bit_count = word(game, stack + 4u);
    u32 shift = binary_exponent + 0x433u;
    if (static_cast<s32>(binary_exponent + bit_count - 1u) >= -0x3FE) shift = 0x36u - bit_count;
    digits_twos = static_cast<s32>(static_cast<u32>(digits_twos) + shift);
    s32 unit_twos = value_twos;
    value_twos = static_cast<s32>(static_cast<u32>(value_twos) + shift);
    s32 common = value_twos < digits_twos ? value_twos : digits_twos;
    if (common > unit_twos) common = unit_twos;
    if (common > 0) {
        unit_twos = static_cast<s32>(static_cast<u32>(unit_twos) - static_cast<u32>(common));
        value_twos = static_cast<s32>(static_cast<u32>(value_twos) - static_cast<u32>(common));
        digits_twos = static_cast<s32>(static_cast<u32>(digits_twos) - static_cast<u32>(common));
    }
    if (value_fives > 0) {
        const u32 power = multiply_by_power_of_five(game, context, word(game, stack + 0x1Cu), static_cast<u32>(value_fives));
        const u32 factor = word(game, stack + 0x28u);
        put(game, stack + 0x1Cu, power);
        const u32 product = multiply_big_integers(game, context, power, factor);
        release(game, context, stack, 0x28u);
        put(game, stack + 0x28u, product);
    }
    if (value_twos > 0) {
        put(game, stack + 0x28u, shift_big_integer_left(game, context, word(game, stack + 0x28u), static_cast<u32>(value_twos)));
    }
    if (digits_fives > 0) {
        put(game, stack + 0x24u, multiply_by_power_of_five(game, context, word(game, stack + 0x24u), static_cast<u32>(digits_fives)));
    }
    if (digits_twos > 0) {
        put(game, stack + 0x24u, shift_big_integer_left(game, context, word(game, stack + 0x24u), static_cast<u32>(digits_twos)));
    }
    if (unit_twos > 0) {
        put(game, stack + 0x1Cu, shift_big_integer_left(game, context, word(game, stack + 0x1Cu), static_cast<u32>(unit_twos)));
    }
    const u32 delta = subtract_big_integers(game, context, word(game, stack + 0x28u), word(game, stack + 0x24u));
    const u32 half_unit = word(game, stack + 0x1Cu);
    const u32 delta_sign = word(game, delta + 0xCu);
    put(game, delta + 0xCu, 0u);
    put(game, stack + 0x18u, delta);
    const s32 order = static_cast<s32>(compare_big_integers(game, delta, half_unit));

    if (order < 0) {
        const u32 unit_word = word(game, stack + 0x18u);
        if (delta_sign != 0u || word(game, stack + 0x38u) != 0u || (word(game, stack + 0x3Cu) & 0xFFFFFu) != 0u) return Step::done;
        const u32 doubled = shift_big_integer_left(game, context, unit_word, 1u);
        const u32 unit = word(game, stack + 0x1Cu);
        put(game, stack + 0x18u, doubled);
        if (static_cast<s32>(compare_big_integers(game, doubled, unit)) > 0) step_below_power_of_two(game, stack, word(game, stack + 0x3Cu));
        return Step::done;
    }
    if (order == 0) {
        const u32 high = word(game, stack + 0x3Cu);
        if (delta_sign == 0u) {
            if ((high & 0xFFFFFu) == 0u && word(game, stack + 0x38u) == 0u) {
                step_below_power_of_two(game, stack, word(game, stack + 0x3Cu));
                return Step::done;
            }
        } else if ((high & 0xFFFFFu) == 0xFFFFFu && word(game, stack + 0x38u) == 0xFFFFFFFFu) {
            keep(game, stack, {0u, (high & 0x7FF00000u) + 0x00100000u});
            return Step::done;
        }
        if ((word(game, stack + 0x38u) & 1u) == 0u) return Step::done;
        const Double unit = unit_in_last_place(game, constant_at(game, stack + 0x10u));
        if (delta_sign != 0u) {
            keep(game, stack, add(game, unit, constant_at(game, stack + 0x10u)));
            return Step::done;
        }
        const Double lowered = subtract(game, constant_at(game, stack + 0x10u), unit);
        keep(game, stack, lowered);
        if (equals_zero_test(game, lowered)) return Step::done;
        vanished(game, context, stack);
        return Step::range_error;
    }

    const Double ratio = as_double(divide_big_integers_as_double(game, word(game, stack + 0x18u), word(game, stack + 0x1Cu)));
    const Double limit = constant_at(game, data_08CB6958);
    Double adjustment;
    Double signed_adjustment;
    if (static_cast<s32>(compare_double_for_hdouble_bool(game, ratio.low, ratio.high, limit.low, limit.high)) > 0) {
        adjustment = multiply(game, ratio, constant_at(game, data_08CB6968));
        signed_adjustment = adjustment;
        if (delta_sign == 0u) signed_adjustment.high = 0x80000000u ^ adjustment.high;
    } else if (delta_sign != 0u) {
        adjustment = constant_at(game, data_08CB6960);
        signed_adjustment = adjustment;
    } else if (const u32 low = word(game, stack + 0x38u); low != 0u) {
        if (low == 1u && word(game, stack + 0x3Cu) == 0u) {
            vanished(game, context, stack);
            return Step::range_error;
        }
        signed_adjustment = constant_at(game, data_08CB6978);
        adjustment = constant_at(game, data_08CB6960);
    } else if ((word(game, stack + 0x3Cu) & 0xFFFFFu) != 0u) {
        signed_adjustment = constant_at(game, data_08CB6978);
        adjustment = constant_at(game, data_08CB6960);
    } else {
        const Double one = constant_at(game, data_08CB6960);
        if (static_cast<s32>(compare_double_sign_or_threshold(game, ratio.low, ratio.high, one.low, one.high)) < 0) {
            signed_adjustment = constant_at(game, data_08CB6970);
            adjustment = constant_at(game, data_08CB6968);
        } else {
            adjustment = multiply(game, ratio, constant_at(game, data_08CB6968));
            signed_adjustment = {adjustment.low, 0x80000000u ^ adjustment.high};
        }
    }

    const u32 exponent_bits = word(game, stack + 0x3Cu) & 0x7FF00000u;
    u32 high = 0u;
    if (exponent_bits == 0x7FE00000u) {
        put(game, stack + 0x3Cu, word(game, stack + 0x3Cu) + 0xFCB00000u);
        const Double lowered = kept_value(game, stack);
        const Double unit = unit_in_last_place(game, lowered);
        const Double change = multiply(game, signed_adjustment, unit);
        keep(game, stack, add(game, lowered, change));
        high = word(game, stack + 0x3Cu);
        if (0x7C9FFFFFu < (high & 0x7FF00000u)) {
            if (word(game, stack + 0x14u) == 0x7FEFFFFFu && word(game, stack + 0x10u) == 0xFFFFFFFFu) {
                out_of_range(game, context, stack);
                return Step::range_error;
            }
            const u32 huge_high = g_08CB65CC;
            keep(game, stack, {0xFFFFFFFFu, huge_high});
            return Step::again;
        }
        put(game, stack + 0x3Cu, high + 0x03500000u);
    } else {
        if (exponent_bits <= 0x03400000u) {
            const Double one = constant_at(game, data_08CB6960);
            if (static_cast<s32>(compare_doubles_2(game, adjustment.low, adjustment.high, one.low, one.high)) >= 0) {
                const Double raised = add(game, adjustment, constant_at(game, data_08CB6968));
                signed_adjustment = to_double(game, convert_double_to_int(game, raised.low, raised.high));
                if (delta_sign == 0u) signed_adjustment.high = 0x80000000u ^ signed_adjustment.high;
            }
        }
        const Double unit = unit_in_last_place(game, constant_at(game, stack + 0x10u));
        const Double change = multiply(game, signed_adjustment, unit);
        keep(game, stack, add(game, change, constant_at(game, stack + 0x10u)));
    }
    high = word(game, stack + 0x3Cu);
    if (exponent_bits != (high & 0x7FF00000u)) return Step::again;

    const Double whole = to_double(game, convert_double_to_int(game, adjustment.low, adjustment.high));
    const Double fraction = subtract(game, adjustment, whole);
    if (delta_sign == 0u && word(game, stack + 0x38u) == 0u && (high & 0xFFFFFu) == 0u) {
        const Double bound = constant_at(game, data_08CB6990);
        if (static_cast<s32>(compare_double_sign_or_threshold(game, fraction.low, fraction.high, bound.low, bound.high)) >= 0) return Step::again;
        return Step::done;
    }
    const Double lower = constant_at(game, data_08CB6980);
    if (static_cast<s32>(compare_double_sign_or_threshold(game, fraction.low, fraction.high, lower.low, lower.high)) < 0) return Step::done;
    const Double upper = constant_at(game, data_08CB6988);
    if (static_cast<s32>(compare_doubles(game, fraction.low, fraction.high, upper.low, upper.high)) <= 0) return Step::again;
    return Step::done;
}

// Leaves the converted value in the frame.
void convert_decimal(Game &game, u32 context, const Decimal &number, u32 stack) {
    put(game, stack + 0x30u, static_cast<u32>(number.exponent) - number.fraction_count);
    const s32 total = static_cast<s32>(number.total_count);
    const u32 leading = number.integer_count != 0u ? number.integer_count : number.total_count;
    const s32 kept = total < 16 ? total : 16;
    const Double first = unsigned_to_double(game, number.first);
    keep(game, stack, first);
    if (kept >= 10) {
        const Double shifted = multiply(game, first, ten_to(game, data_power_of_ten_entries, static_cast<u32>(kept) - 9u));
        const Double low_digits = unsigned_to_double(game, number.second);
        keep(game, stack, add(game, shifted, low_digits));
    }
    s32 exponent = static_cast<s32>(word(game, stack + 0x30u));
    if (total < 16) {
        if (exponent == 0) return;
        if (exponent > 0) {
            if (exponent < 0x17) {
                keep(game, stack, multiply(game, ten_to(game, data_power_of_ten_entries, static_cast<u32>(exponent)), kept_value(game, stack)));
                return;
            }
            const s32 spare = 15 - total;
            if (spare + 0x16 >= exponent) {
                const Double raised = multiply(game, ten_to(game, data_power_of_ten_entries, static_cast<u32>(spare)), kept_value(game, stack));
                const u32 rest = word(game, stack + 0x30u) - static_cast<u32>(spare);
                keep(game, stack, multiply(game, raised, ten_to(game, data_power_of_ten_entries, rest)));
                return;
            }
        } else if (exponent >= -0x16) {
            const u32 index = static_cast<u32>(-exponent);
            keep(game, stack, divide(game, kept_value(game, stack), ten_to(game, data_power_of_ten_entries, index)));
            return;
        }
    }
    const s32 power = static_cast<s32>(static_cast<u32>(exponent) + static_cast<u32>(total - kept));
    if (power > 0) {
        if (!scale_up(game, stack, static_cast<u32>(power))) {
            put(game, stack + 0x20u, 0u);
            out_of_range(game, context, stack);
            return;
        }
    } else if (power < 0) {
        if (!scale_down(game, stack, 0u - static_cast<u32>(power))) {
            put(game, stack + 0x20u, 0u);
            vanished(game, context, stack);
            return;
        }
    }
    const u32 digits_number = convert_decimal_to_big_integer(game, context, number.digits, static_cast<s32>(leading), total, number.first);
    put(game, stack + 0x20u, digits_number);
    put(game, stack + 0x44u, digits_number + 0xCu);
    for (;;) {
        const Step step = correct(game, context, stack);
        if (step == Step::again) {
            release(game, context, stack, 0x28u);
            release(game, context, stack, 0x24u);
            release(game, context, stack, 0x1Cu);
            release(game, context, stack, 0x18u);
            continue;
        }
        if (step == Step::done || word(game, stack + 0x20u) != 0u) {
            release(game, context, stack, 0x28u);
            release(game, context, stack, 0x24u);
            release(game, context, stack, 0x1Cu);
            release(game, context, stack, 0x20u);
            release(game, context, stack, 0x18u);
        }
        return;
    }
}

} // namespace

// strtod: converts the decimal text to a double, correctly rounded with big numbers. `context` receives the error code (0x22 when
// out of range) and owns the big numbers; `end_out`, if not null, receives where the reading stopped.
GT_FUNCTION(0x08B7CABCu, parse_double, DoubleWord, (Game &game, Ptr<Object_08B35E30> context, Ptr<u8> text, u32 end_out)) {
    GT_FRAME(0x80u);
    const Decimal number = read_decimal(game, text);
    put(game, frame.at(0x2Cu), number.end);
    put(game, frame.at(0x34u), number.sign);
    keep(game, frame.at(0u), {0u, 0u});
    put(game, frame.at(0x40u), end_out);
    if (number.has_value) convert_decimal(game, context, number, frame.at(0u));
    const Ptr<u32> out = word(game, frame.at(0x40u));
    if (out != 0u) *out = word(game, frame.at(0x2Cu));
    const u32 sign = word(game, frame.at(0x34u));
    const Double value = kept_value(game, frame.at(0u));
    return pair(value.low, sign != 0u ? (value.high ^ 0x80000000u) : value.high);
}

} // namespace gt::game
