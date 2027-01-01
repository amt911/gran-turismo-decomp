// Functions from 08B70000 on, in address order.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Unsigned 64-bit division, libgcc's udivmoddi4 shape (normalising through the leading-zero table at 0x08C966C8, two 16-bit quotient digits per word).
// A zero divisor takes its `d0 = 1 / d0` step, which the Allegrex divu answers with 0xFFFFFFFF, so the dividend is then divided by 0xFFFFFFFF.
GT_FUNCTION(0x08B702B4u, divide_unsigned_int64, DoubleWord, (Game &, u32 dividend_low, u32 dividend_high, u32 divisor_low, u32 divisor_high)) {
    const u64 dividend = (u64{dividend_high} << 32) | dividend_low;
    const u64 divisor = (u64{divisor_high} << 32) | divisor_low;
    const u64 quotient = dividend / (divisor != 0u ? divisor : 0xFFFFFFFFu);
    return pair(static_cast<u32>(quotient), static_cast<u32>(quotient >> 32));
}

// modulo_unsigned_int64: u64 remainder of two numbers given as low and high words; returns the low word, then the high one.
GT_FUNCTION(0x08B708C4u, modulo_unsigned_int64, DoubleWord, (Game &game, u32 dividend_low, u32 dividend_high, u32 divisor_low, u32 divisor_high)) {
    GT_FRAME(0x10u);
    const u64 dividend = (static_cast<u64>(dividend_high) << 32) | dividend_low;
    const u64 divisor = (static_cast<u64>(divisor_high) << 32) | divisor_low;
    const u64 remainder = dividend % divisor;
    return pair(static_cast<u32>(remainder), static_cast<u32>(remainder >> 32));
}

// unpack_float(&input, &parts) fills four words from the float `value` (kept on the stack); pack_double_from_fields gets the first three, 0, and the fourth shifted
// left by 30 and right by 2.
// Returns its 64-bit result (callers read the high word).
GT_FUNCTION(0x08B70F28u, float_to_double, DoubleWord, (Game &game, float value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B71F2C, input, 0u);
    GT_LOCAL(Object_08B71F2C_1, parts, 4u);
    input.bits = std::bit_cast<u32>(value);
    (void)unpack_float(game, &input, &parts);
    const u32 fourth = parts.mantissa;
    const u32 first = parts.f0;
    const u32 second = parts.sign;
    const u32 third = parts.exponent;
    const u64 packed = pack_double_from_fields(game, first, second, third, 0u, fourth << 30, fourth >> 2);
    return pair(static_cast<u32>(packed), static_cast<u32>(packed >> 32));
}

// libgcc's soft-float double multiply. The two doubles (low and high words) are unpacked by unpack_double into {class, sign,
// exponent, fraction} records; special classes are packed back at once, else the 64 x 64-bit product is normalised, rounded and packed.
GT_FUNCTION(0x08B71394u, multiply_doubles, DoubleWord, (Game &game, u32 first_low, u32 first_high, u32 second_low, u32 second_high)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    GT_LOCAL(Object_08B72314, local_8, 8u);
    GT_LOCAL(Object_08B70F70, a, 0x10u);
    GT_LOCAL(Object_08B70F70, b, 0x28u);
    GT_LOCAL(Object_08B70F70, result, 0x40u);
    local_0.low_word = first_low;
    local_0.high_word = first_high;
    local_8.low_word = second_low;
    local_8.high_word = second_high;
    unpack_double(game, &local_0, pointer_cast<Object_08B72314_1>(&a));
    unpack_double(game, &local_8, pointer_cast<Object_08B72314_1>(&b));
    const u32 class_a = a.f0;
    const u32 class_b = b.f0;
    // The returned record takes the sign "the signs differ".
    const auto sign_of_product = [&](Ptr<Object_08B70F70> record) {
        record->sign = a.sign != b.sign ? 1u : 0u;
        return pack_double(game, record);
    };
    if (class_a < 2u) return sign_of_product(&a);
    if (class_b < 2u) return sign_of_product(&b);
    if (class_a == 4u) {
        if (class_b == 2u) return pack_double(game, &g_double_fallback_result);
        return sign_of_product(&a);
    }
    if (class_b == 4u) {
        if (class_a == 2u) return pack_double(game, &g_double_fallback_result);
        return sign_of_product(&b);
    }
    if (class_a == 2u) return sign_of_product(&a);
    if (class_b == 2u) return sign_of_product(&b);
    const u32 a_low = a.low;
    const u32 a_high = a.high;
    const u32 b_low = b.low;
    const u32 b_high = b.high;
    const u64 cross_one = static_cast<u64>(b_low) * a_high;
    const u64 cross_two = static_cast<u64>(a_low) * b_high;
    const u64 top = static_cast<u64>(b_high) * a_high;
    const u64 bottom = static_cast<u64>(b_low) * a_low;
    const u32 one_low = static_cast<u32>(cross_one);
    const u32 one_high = static_cast<u32>(cross_one >> 32);
    const u32 two_low = static_cast<u32>(cross_two);
    const u32 two_high = static_cast<u32>(cross_two >> 32);
    const u32 top_low = static_cast<u32>(top);
    const u32 top_high = static_cast<u32>(top >> 32);
    const u32 bottom_low = static_cast<u32>(bottom);
    const u32 bottom_high = static_cast<u32>(bottom >> 32);
    const u32 middle_low = two_low + one_low;
    const u32 middle_sum = two_high + one_high;
    const u32 middle_high = (middle_low < two_low ? 1u : 0u) + middle_sum;
    // Carry out of the 64-bit middle sum (it is worth 2^32 in the high product).
    u32 carry_count_low = 0u;
    u32 carry_count_high = 0u;
    if (middle_high < two_high || (middle_high == two_high && middle_low < two_low)) carry_count_high = 1u;
    u32 low_low = bottom_low;
    u32 low_high = bottom_high + middle_low;
    if (low_high < bottom_high) {
        const u32 incremented = carry_count_low + 1u;
        carry_count_high = (incremented < carry_count_low ? 1u : 0u) + carry_count_high;
        carry_count_low = incremented;
    }
    const u32 partial = top_low + middle_high;
    u32 high_low = carry_count_low + partial;
    u32 high_high = carry_count_high + (top_high + (partial < top_low ? 1u : 0u));
    high_high = (high_low < carry_count_low ? 1u : 0u) + high_high;
    u32 exponent = a.exponent + b.exponent + 4u;
    result.sign = (a.sign ^ b.sign) != 0u ? 1u : 0u;
    result.exponent = exponent;
    if (0x1FFFFFFFu < high_high) {
        bool again;
        do {
            const u32 dropped = high_low & 1u;
            const u32 shifted_low = (high_high << 31) | (high_low >> 1);
            const u32 shifted_high = high_high >> 1;
            again = 0x1FFFFFFFu < shifted_high;
            const u32 carried = low_high << 31;
            high_low = shifted_low;
            high_high = shifted_high;
            ++exponent;
            if (dropped != 0u) {
                low_low = carried | (low_low >> 1);
                low_high = 0x80000000u | (low_high >> 1);
            }
        } while (again);
        result.exponent = exponent;
    }
    if (!(0x0FFFFFFFu < high_high)) {
        exponent = result.exponent;
        bool again;
        do {
            const u32 from_high_low = high_low >> 31;
            const u32 from_low_low = low_low >> 31;
            const u32 new_high = (high_high << 1) | from_high_low;
            const u32 new_low_high = (low_high << 1) | from_low_low;
            u32 new_low = high_low << 1;
            const u32 new_low_low = low_low << 1;
            --exponent;
            if (signed_of(low_high) < 0) new_low |= 1u;
            high_low = new_low;
            high_high = new_high;
            again = !(0x0FFFFFFFu < high_high);
            low_low = new_low_low;
            low_high = new_low_high;
        } while (again);
        result.exponent = exponent;
    }
    if ((high_low & 0xFFu) == 0x80u && (high_low & 0x100u) == 0u && (low_low | low_high) != 0u) {
        const u32 sum = high_low + 0x80u;
        high_high = (sum < high_low ? 1u : 0u) + high_high;
        high_low = sum & ~0xFFu;
    }
    result.low = high_low;
    result.high = high_high;
    result.f0 = 3u;
    return pack_double(game, &result);
}

// divide_doubles(a, b, c, d): the soft-float divide on two unpacked values: the four argument words go to frame +0..+0xC,
// unpack_double(frame, x) and unpack_double(frame + 8, y) unpack them into 0x18-byte records at +0x10 (x) / +0x28 (y)
// {class, sign, exponent, -, low, high}; the packed result is made by pack_double(record). Class below 2 returns that
// operand; class 4 / 2 of x gives x (or the constant at 0x08C966B0 when y has the same class); y of class 4 gives a zero
// record; y of class 2 turns x into class 4. Otherwise the signs are xored, the exponents subtracted and the 64-bit
// mantissas divided by 0x3C shift-and-subtract steps, with the round-to-even fix on the low byte (0x80) at the end.
GT_FUNCTION(0x08B71720u, divide_doubles, DoubleWord, (Game &game, u32 first_low, u32 first_high, u32 second_low, u32 second_high)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    GT_LOCAL(Object_08B72314, local_8, 8u);
    GT_LOCAL(Object_08B70F70, x, 0x10u);
    GT_LOCAL(Object_08B70F70, y, 0x28u);
    local_0.low_word = first_low;
    local_0.high_word = first_high;
    local_8.low_word = second_low;
    local_8.high_word = second_high;
    unpack_double(game, &local_0, pointer_cast<Object_08B72314_1>(&x));
    unpack_double(game, &local_8, pointer_cast<Object_08B72314_1>(&y));
    const u32 x_class = x.f0;
    if (x_class < 2u) {
        return pack_double(game, &x);
    }
    const u32 y_class = y.f0;
    if (y_class < 2u) {
        return pack_double(game, &y);
    }
    x.sign = x.sign ^ y.sign;
    if (x_class == 4u || x_class == 2u) {
        if (y_class != x_class) return pack_double(game, &x);
        else return pack_double(game, &g_double_fallback_result);
    }
    if (y_class == 4u) {
        x.low = 0u;
        x.high = 0u;
        x.exponent = 0u;
        return pack_double(game, &x);
    }
    if (y_class == 2u) {
        x.f0 = 4u;
        return pack_double(game, &x);
    }
    u32 exponent = x.exponent - y.exponent;
    u32 high = x.high;
    u32 low = x.low;
    const u32 divisor_high = y.high;
    const u32 divisor_low = y.low;
    x.exponent = exponent;
    bool below = high < divisor_high;
    bool shift_first = below;
    if (!below && high == divisor_high) shift_first = low < divisor_low;
    if (shift_first) {
        high = (low >> 31) | (high << 1);
        low <<= 1;
        x.exponent = exponent - 1u;
        below = high < divisor_high;
    }
    // long division, one quotient bit for each step, from the highest down
    u32 bit_low = 0u;
    u32 bit_high = 0x10000000u;
    u32 quotient_low = 0u;
    u32 quotient_high = 0u;
    for (u32 steps = 0x3Du - 1u;; --steps) {
        if (!below) {
            const u32 next_low = low - divisor_low;
            const u32 borrow = low < next_low ? 1u : 0u;
            const u32 next_high = high - divisor_high - borrow;
            if (!(high == divisor_high && low < divisor_low)) {
                quotient_low |= bit_low;
                quotient_high |= bit_high;
                low = next_low;
                high = next_high;
            }
        }
        const u32 new_bit_low = (bit_low >> 1) | (bit_high << 31);
        const u32 new_bit_high = bit_high >> 1;
        high = (high << 1) | (low >> 31);
        low <<= 1;
        bit_low = new_bit_low;
        bit_high = new_bit_high;
        if (steps == 0u) break;
        below = high < divisor_high;
    }
    // round to even
    if ((quotient_low & 0xFFu) == 0x80u && (quotient_low & 0x100u) == 0u && (low | high) != 0u) {
        const u32 sum = quotient_low + 0x80u;
        quotient_high += sum < quotient_low ? 1u : 0u;
        quotient_low = sum & ~0xFFu;
    }
    x.low = quotient_low;
    x.high = quotient_high;
    return pack_double(game, &x);
}

// compares two soft-float doubles, each given as low and high words; 1 when either one is a NaN
GT_FUNCTION(0x08B71980u, compare_doubles_for_power, Word, (Game &game, u32 first_low, u32 first_high, u32 second_low, u32 second_high)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    GT_LOCAL(Object_08B72314, local_8, 8u);
    GT_LOCAL(Object_08B72314_1, first, 0x10u);
    GT_LOCAL(Object_08B72314_1, second, 0x28u);
    local_0.low_word = first_low;
    local_0.high_word = first_high;
    local_8.low_word = second_low;
    local_8.high_word = second_high;
    unpack_double(game, &local_0, &first);
    unpack_double(game, &local_8, &second);
    u32 answer = 1u;
    if (first.value_class >= 2u && second.value_class >= 2u) answer = compare_unpacked_numbers(game, pointer_cast<Object_08B72440>(&first), pointer_cast<Object_08B72440_1>(&second));
    return answer;
}

// compares two soft-float doubles, each given as low and high words; 1 when either one is a NaN
GT_FUNCTION(0x08B71A08u, compare_double_zero_for_bool, Word, (Game &game, u32 first_low, u32 first_high, u32 second_low, u32 second_high)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    GT_LOCAL(Object_08B72314, local_8, 8u);
    GT_LOCAL(Object_08B72314_1, first, 0x10u);
    GT_LOCAL(Object_08B72314_1, second, 0x28u);
    local_0.low_word = first_low;
    local_0.high_word = first_high;
    local_8.low_word = second_low;
    local_8.high_word = second_high;
    unpack_double(game, &local_0, &first);
    unpack_double(game, &local_8, &second);
    u32 answer = 1u;
    if (first.value_class >= 2u && second.value_class >= 2u) answer = compare_unpacked_numbers(game, pointer_cast<Object_08B72440>(&first), pointer_cast<Object_08B72440_1>(&second));
    return answer;
}

// compares two soft-float doubles, each given as low and high words; 1 when either one is a NaN
GT_FUNCTION(0x08B71BD0u, compare_double_sign_or_threshold, Word, (Game &game, u32 first_low, u32 first_high, u32 second_low, u32 second_high)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    GT_LOCAL(Object_08B72314, local_8, 8u);
    GT_LOCAL(Object_08B72314_1, first, 0x10u);
    GT_LOCAL(Object_08B72314_1, second, 0x28u);
    local_0.low_word = first_low;
    local_0.high_word = first_high;
    local_8.low_word = second_low;
    local_8.high_word = second_high;
    unpack_double(game, &local_0, &first);
    unpack_double(game, &local_8, &second);
    u32 answer = 1u;
    if (first.value_class >= 2u && second.value_class >= 2u) answer = compare_unpacked_numbers(game, pointer_cast<Object_08B72440>(&first), pointer_cast<Object_08B72440_1>(&second));
    return answer;
}

// compares two soft-float doubles, each given as low and high words; 1 when either one is a NaN
GT_FUNCTION(0x08B71C58u, compare_double_for_hdouble_bool, Word, (Game &game, Ptr<u32> first_low, u32 first_high, u32 second_low, u32 second_high)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    GT_LOCAL(Object_08B72314, local_8, 8u);
    GT_LOCAL(Object_08B72314_1, first, 0x10u);
    GT_LOCAL(Object_08B72314_1, second, 0x28u);
    local_0.low_word = first_low;
    local_0.high_word = first_high;
    local_8.low_word = second_low;
    local_8.high_word = second_high;
    unpack_double(game, &local_0, &first);
    unpack_double(game, &local_8, &second);
    u32 answer = 1u;
    if (first.value_class >= 2u && second.value_class >= 2u) answer = compare_unpacked_numbers(game, pointer_cast<Object_08B72440>(&first), pointer_cast<Object_08B72440_1>(&second));
    return answer;
}

// double_to_float(double_low, double_high): unpack_double unpacks the two words into a record, and pack_float_from_fields(class, sign, exponent, mantissa)
// packs it as a float; the lowest bit of the mantissa says whether any of the low 30 bits of the record's low word was set. The float comes back
// in $f0 (pack_float ends every path with `mtc1 $a2, $f0`), so callers (double_to_float(func_08B77BF4(text)) in hot_batch_94) read f0, not v0.
GT_FUNCTION(0x08B71EC8u, double_to_float, Float, (Game &game, u32 double_low, u32 double_high)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    GT_LOCAL(Object_08B72314_1, local_8, 8u);
    local_0.low_word = double_low;
    local_0.high_word = double_high;
    (void)unpack_double(game, &local_0, &local_8);
    const u32 mantissa_low = local_8.mantissa_low;
    const u32 mantissa_high = local_8.mantissa_high;
    const u32 value_class = local_8.value_class;
    const u32 sign = local_8.sign;
    const u32 exponent = local_8.exponent;
    // the mantissa cut to one word, with any bit dropped kept in the lowest one
    const u32 sticky = (mantissa_low & 0x3FFFFFFFu) != 0u ? 1u : 0u;
    const u32 mantissa = sticky | ((mantissa_high << 2) | (mantissa_low >> 30));
    const float packed = pack_float_from_fields(game, value_class, sign, exponent, mantissa);
    return packed;
}

// 0x08B72314 (a0 = a double split into two little-endian words, a1 = the 0x18-byte unpacking): the sign goes to +0x4, a
// kind code to +0x0 (2 zero, 3 normal, 4 infinity, 1 a signalling NaN, 0 a quiet NaN), the exponent to +0x8 and the 53-bit
// mantissa to +0x10/+0x14; a denormal is shifted left until its top bit is set, one exponent step per shift.
GT_FUNCTION(0x08B72314u, unpack_double, Void, (Game &game, Ptr<Object_08B72314> source, Ptr<Object_08B72314_1> destination)) {
    const u32 low = source->low_word;
    const u32 high = source->high_word;
    const u32 exponent = (high >> 20) & 0x7FFu;
    const u32 high_mantissa = high & 0xFFFFFu;
    destination->sign = high >> 31;
    if (exponent == 0x7FFu) {
        if ((low | high_mantissa) == 0u) {
            destination->value_class = 4u;
            return;
        }
        const u32 quiet = high_mantissa & 0x80000u;
        destination->value_class = quiet == 0u ? 1u : 0u;
        destination->mantissa_low = low;
        destination->mantissa_high = high_mantissa;
        return;
    }
    if (exponent == 0u) {
        if ((low | high_mantissa) == 0u) {
            destination->value_class = 2u;
            return;
        }
        u32 mantissa_high = (high_mantissa << 8) | (low >> 24);
        u32 mantissa_low = low << 8;
        u32 exponent_out = 0xFFFFFC02u;
        if (mantissa_high <= 0x0FFFFFFFu) {
            do {
                const u32 carry = mantissa_low >> 31;
                const u32 shifted = (mantissa_high << 1) | carry;
                mantissa_low <<= 1;
                mantissa_high = shifted;
                --exponent_out;
            } while (0x0FFFFFFFu >= mantissa_high);
        }
        destination->value_class = 3u;
        destination->exponent = exponent_out;
        destination->mantissa_low = mantissa_low;
        destination->mantissa_high = mantissa_high;
        return;
    }
    destination->value_class = 3u;
    destination->exponent = exponent - 0x3FFu;
    destination->mantissa_low = low << 8;
    destination->mantissa_high = ((high_mantissa << 8) | (low >> 24)) | 0x10000000u;
}

GT_FUNCTION(0x08B726ECu, func_08B726EC, Word, (Game &game, Ptr<Object_08B63574_1> self)) {
    return self->frame_record.f0;
}

GT_FUNCTION(0x08B726F4u, func_08B726F4, Word, (Game &game, Ptr<Object_08B63574_1> self)) {
    return self->frame_record.f4;
}

GT_FUNCTION(0x08B726FCu, func_08B726FC, Word, (Game &game, Ptr<Object_08B63574_1> self)) {
    return self->f4E0;
}

// 0x08B72704 (code_word = code, a1 = argument): dispatch on the low byte / 0x70 group; 0 for 0xFF, 0x50 and
// the 0 / 0x10 groups, a tail call for 0x20 / 0x40 / 0x30, and a 0x08B77B04 tick before the 0x60 /
// 0x70 default (which tail-calls 0x08B726FC).
GT_FUNCTION(0x08B72704u, get_encoded_value_base_2, Word, (Game &game, u32 code_word, Ptr<Object_08B63574_1> argument_value)) {
    GT_FRAME(0x10u);
    const u32 code = code_word & 0xFFu;
    if (code == 0xFFu) { return 0u;  }
    const u32 group = code & 0x70u;
    if (group == 0x20u) { frame.close();
                          return func_08B726EC(game, argument_value);  }
    if (group < 0x21u) { return 0u;  }
    if (group == 0x40u) { frame.close();
                          return func_08B726FC(game, argument_value);  }
    if (group == 0x50u) { return 0u;  }
    if (group == 0x30u) { frame.close();
                          return func_08B726F4(game, argument_value);  }
    func_08B77B04(game);
    if (group == 0x10u) { return 0u;  }
    func_08B77B04(game);
    frame.close();
    return func_08B726FC(game, argument_value);
}

GT_FUNCTION(0x08B727D8u, read_signed_varint_2, Word, (Game &game, u32 source, Ptr<Object_08B727D8_1> object)) {
    u32 value = 0u;
    u32 shift = 0u;
    u32 byte;
    do {
        byte = *Ptr<u8>{source};
        ++source;
        value |= (byte & 0x7Fu) << (shift & 31u);
        shift += 7u;
    } while (static_cast<s32>(static_cast<s8>(byte)) < 0);
    if (shift < 0x20u && (byte & 0x40u) != 0u) value |= 0xFFFFFFFFu << (shift & 31u);
    const u32 result = source;
    object->f0 = value;
    return result;
}

// Getter: returns the word at +0x4CC of a0.
GT_FUNCTION(0x08B729BCu, func_08B729BC, Word, (Game &game, Ptr<Object_08B729BC> self)) {
    return self->f4CC;
}

GT_FUNCTION(0x08B72A14u, func_08B72A14, Word, (Game &game, Ptr<Object_08B72A14> self)) {
    return self->f4D0;
}

GT_FUNCTION(0x08B72A1Cu, func_08B72A1C, Void, (Game &game, Ptr<Object_08B72A1C> self, u32 value)) {
    self->f4D0 = value;
}

GT_FUNCTION(0x08B72A24u, func_08B72A24, Word, (Game &game, Ptr<Object_08B72A24> self)) {
    return self->f4D4;
}

// 0x08B72A2C: 0x08B7721C(self - 1, &out) fills the word at sp + 8; the function returns 0 when that call returned 0
// and the filled word otherwise (the asm's `movz v1, zero, v0`).
GT_FUNCTION(0x08B72A2Cu, find_enclosing_function, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const u32 found = find_frame_record(game, self - 1u, frame.at(0x0u));
    const u32 out = word(game, frame.at(0x8u));
    return found == 0u ? 0u : out;
}

// 0x08B72A58: no arguments. The 306 byte stores (one `sb` per byte, the value 4 loaded once into v0) fill the global block
// 0x08D72BB4 .. 0x08D72CE5 with 4; the last delay slot store is the final instruction, so v0 = 4 on the only exit.
GT_FUNCTION(0x08B72A58u, fill_table_with_fours, Void, (Game &game)) {
    const u32 value = 4u;
    for (u32 i = 0; i < 306u; ++i) {
        table_bytecode_kinds[i] = static_cast<u8>(value);
    }
}

// Command parser: clears the 0x9C8-byte `out`, takes record (index - 1) of `self`, reads the varints after its text, runs the
// L / R / P command loop and applies the result. Returns 0, or 3 / 5 on the early outs.
GT_FUNCTION(0x08B7394Cu, build_frame_state, Word, (Game &game, Ptr<Object_08B63574_1> self, Ptr<Object_08B73410_3> out)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    gt_libc_memset(game, pointer_cast<u8>(out), 0u, 0x9C8u);
    const u32 index = self->index;
    self->f4E4 = 0u;
    self->f4D4 = 0u;
    if (index == 0u) return 5u;
    const Ptr<Object_08B7394C_record> record = find_frame_record(game, index - 1u, address_of(self->frame_record));
    if (record == 0u) return 5u;
    const Ptr<Object_08B7394C_base> base = (record + 4u) - record->base_offset;
    out->clock = self->f4E0;
    Ptr<u8> cursor = address_of(base->f9);
    Ptr<u8> scan = cursor + gt_libc_strlen(game, cursor);
    if (base->f9 == 0x65u && cursor[1u] == 0x68u) {  // "eh": a word follows the text
        out->f9C4 = unaligned_word(game, scan + 1u);
        cursor = address_of(base->fB);
        scan += 5u;
    } else {
        ++scan;
    }
    const Ptr<u8> after_first = read_unsigned_varint_2(game, scan, out + 0x9B8u);
    const Ptr<Object_08B7394C_second> second = read_signed_varint_2(game, after_first, address_of(out->operand));
    u32 data;
    if (base->f8 == 1u) {
        out->f9BC = second->f0;
        data = second + 1u;
    } else {
        data = read_unsigned_varint_2(game, address_of(second->f0), out + 0x9BCu);
    }
    out->f9C1 = 0xFFu;
    // The command loop: a leading 'z' reads a varint and sets the fallback position; L / R store one byte; P applies a
    // command; a zero ends it, anything else ends it at the fallback position.
    Ptr<u8> fallback = 0u;
    u32 command = *cursor;
    if (command == 0x7Au) {  // 'z'
        data = read_unsigned_varint_2(game, data, address_of(local_0));
        out->f9C2 = 1u;
        ++cursor;
        const u32 amount = local_0;
        command = *cursor;
        fallback = address_of(Ptr<u8>{data}[amount]);
    }
    while (command != 0u) {
        if (command == 0x4Cu) {  // 'L'
            out->f9C1 = *Ptr<u8>{data};
            ++cursor;
            data += 1u;
            command = *cursor;
        } else if (command == 0x52u) {  // 'R'
            out->mode = *Ptr<u8>{data};
            ++cursor;
            data += 1u;
            command = *cursor;
        } else if (command == 0x50u) {  // 'P'
            const u32 code = *Ptr<u8>{data};
            ++cursor;
            const u32 handler = get_encoded_value_base_2(game, code, self);
            data = read_encoded_value_2(game, code, handler, address_of(Ptr<u8>{data}[1u]), out + 0x9B0u);
            command = *cursor;
        } else {
            data = fallback;
            break;
        }
    }
    if (fallback != 0u) data = fallback;
    if (data == 0u) return 3u;
    run_timed_bytecode(game, pointer_cast<Object_08B73410>(Ptr<u8>(data)), base->bytecode_offset + base + 4u, self, out);
    // The mode byte chooses the length of the block at record + 8.
    const u32 mode = out->mode;
    u32 size;
    if (mode == 0xFFu) {
        size = 0u;
    } else if ((mode & 7u) == 2u) {
        size = 4u;
    } else if ((mode & 7u) == 0u || (mode & 7u) == 3u) {
        size = 8u;
    } else if ((mode & 7u) == 4u) {
        size = 0x10u;
    } else {
        return static_cast<u32>(func_08B77B04(game));  // traps, never returns in the original
    }
    Ptr<u8> position = record + 8u + size;
    u32 jump = 0u;
    if (out->f9C2 != 0u) {
        position = read_unsigned_varint_2(game, position, address_of(local_0));
        jump = position + local_0;
    }
    const u32 selector = out->f9C1;
    if (selector != 0xFFu) {
        const u32 handler = get_encoded_value_base_2(game, selector, self);
        position = read_encoded_value_2(game, selector, handler, position, self + 0x4D4u);
    }
    run_timed_bytecode(game, jump != 0u ? Ptr<Object_08B73410>(jump) : pointer_cast<Object_08B73410>(position), record->bytecode_offset + record + 4u, self, out);
    return 0u;
}

// The script engine's bytecode evaluator: runs the program [program, end) on a stack of 64 words that starts holding `initial`;
// `table` holds the records an operand names (type byte 4 at 0x08D72BB4: the record's first word is its value). Returns the stack's top.
GT_FUNCTION(0x08B73ED0u, evaluate_bytecode, Word, (Game &game, Ptr<Object_08B73D9C> program, Ptr<Object_08B73D9C_1> end, Ptr<u32> table, u32 initial)) {
    Frame frame(game, 0x140u);
    Ptr<Object_08B73D9C> pc = program;
    s32 depth = 1;
    put(game, frame.at(0x14u), initial);
    const u32 value_address = frame.at(0u);
    const u32 parse_a = frame.at(4u);
    const u32 parse_b = frame.at(8u);
    const u32 parse_c = frame.at(0xCu);
    const u32 parse_d = frame.at(0x10u);
    const auto stack_at = [&frame](s32 index) { return frame.at(0x14u + 4u * static_cast<u32>(index)); };
    const auto signed_operand = [&game](Ptr<Object_08B73D9C> address) {
        return static_cast<s32>(static_cast<s16>(u8_at(game, address) | u8_at(game, address + 1u) << 8u));
    };
    // The engine's error report.
    const auto report = [&game] { func_08B77B04(game); };
    // The value a table index stands for; an index past 306 or an entry whose type byte is not 4 is the report path.
    const auto record = [&game, table](s32 index, u32 &out) {
        if (index < 0 || index >= 0x133) return false;
        if (u8_at(game, table_bytecode_kinds + static_cast<u32>(index)) != 4u) return false;
        out = word(game, table[index]);
        return true;
    };
    for (;;) {
        if (pc >= end) break;
        const u32 opcode = u8_at(game, pc);
        Ptr<Object_08B73D9C> next = pc + 1u;
        u32 value = 0u;
        bool pushes = true;
        bool invalid = false;
        switch (opcode) {
        case 0x03u /* PushWord */:
        case 0x0Cu /* PushWord2 */:
        case 0x0Du /* PushWord3 */:  // 0x08B73F74: the 4-byte word after the opcode
            value = unaligned_word(game, pc + 1u);
            next = pc + 5u;
            break;
        case 0x06u /* LoadWord */: {  // 0x08B74468: the top is an address; the word there replaces it
            if (depth - 1 < 0) { invalid = true; break; }
            --depth;
            value = unaligned_word(game, word(game, stack_at(depth)));
            break;
        }
        case 0x08u /* PushByte */:  // 0x08B73FCC: an unsigned byte
            value = u8_at(game, pc + 1u);
            next = pc + 2u;
            break;
        case 0x09u /* PushSignedByte */:  // 0x08B740CC: a signed byte
            value = static_cast<u32>(static_cast<s8>(u8_at(game, pc + 1u)));
            next = pc + 2u;
            break;
        case 0x0Au /* PushHalf */:  // 0x08B73FFC: an unsigned 16-bit operand
            value = static_cast<u32>(u8_at(game, pc + 1u)) | static_cast<u32>(u8_at(game, pc + 2u)) << 8u;
            next = pc + 3u;
            break;
        case 0x0Bu /* PushSignedHalf */:  // 0x08B73FDC: a signed 16-bit operand
            value = static_cast<u32>(signed_operand(pc + 1u));
            next = pc + 3u;
            break;
        case 0x0Eu /* PushWideWord */:
        case 0x0Fu /* PushWideWord2 */:  // 0x08B73FB4: the first word of an 8-byte operand
            value = unaligned_word(game, pc + 1u);
            next = pc + 9u;
            break;
        case 0x10u /* PushVarint */:  // 0x08B740F8: an unsigned varint, which is also the next cursor
            next = read_unsigned_varint_2(game, pc + 1u, value_address);
            value = word(game, value_address);
            break;
        case 0x11u /* PushSignedVarint */:  // 0x08B740DC: a signed varint, which is also the next cursor
            next = read_signed_varint_2(game, pc + 1u, parse_d);
            value = word(game, parse_d);
            break;
        case 0x12u /* Dup */:  // 0x08B7416C: duplicate the top
            if (depth <= 0) { invalid = true; break; }
            value = word(game, stack_at(depth - 1));
            break;
        case 0x13u /* Drop */:  // 0x08B74158: drop the top
            --depth;
            if (depth < 0) { invalid = true; break; }
            pushes = false;
            break;
        case 0x14u /* Over */:  // 0x08B7413C: push a copy of the word below the top
            if (depth < 2) { invalid = true; break; }
            value = word(game, stack_at(depth - 2));
            break;
        case 0x15u /* Pick */: {  // 0x08B7410C: push a copy of the word the operand counts down to
            const u32 pick = u8_at(game, pc + 1u);
            next = pc + 2u;
            if (static_cast<s32>(pick) >= depth - 1) { invalid = true; break; }
            value = word(game, stack_at(depth - static_cast<s32>(pick) - 1));
            break;
        }
        case 0x17u /* Rotate */: {  // 0x08B742C4: x y z -> y z x
            if (depth < 3) { invalid = true; break; }
            const u32 top = word(game, stack_at(depth - 1));
            const u32 middle = word(game, stack_at(depth - 2));
            put(game, stack_at(depth - 1), middle);
            put(game, stack_at(depth - 2), word(game, stack_at(depth - 3)));
            put(game, stack_at(depth - 3), top);
            pushes = false;
            break;
        }
        case 0x19u /* Abs */: {  // 0x08B74058: the absolute value of the top
            if (depth - 1 < 0) { invalid = true; break; }
            --depth;
            const u32 top = word(game, stack_at(depth));
            value = static_cast<s32>(top) < 0 ? 0u - top : top;
            break;
        }
        case 0x1Fu /* Negate */: {  // 0x08B74060: -top
            if (depth - 1 < 0) { invalid = true; break; }
            --depth;
            value = 0u - word(game, stack_at(depth));
            break;
        }
        case 0x20u /* Complement */: {  // 0x08B7445C: ~top
            if (depth - 1 < 0) { invalid = true; break; }
            --depth;
            value = ~word(game, stack_at(depth));
            break;
        }
        case 0x23u /* AddVarint */: {  // 0x08B74478: the top plus the unsigned varint after the opcode
            if (depth - 1 < 0) { invalid = true; break; }
            --depth;
            next = read_unsigned_varint_2(game, pc + 1u, parse_b);
            value = word(game, stack_at(depth)) + word(game, parse_b);
            break;
        }
        // 0x08B74240: the binary opcodes; the older word is at depth-2, the top at depth-1.
        case 0x1Au /* And */:
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = word(game, stack_at(depth)) & word(game, stack_at(depth + 1));
            break;
        case 0x1Bu /* Div */: {  // a zero divisor raises the PSP's break, modelled as the older word here
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            const s32 left = static_cast<s32>(word(game, stack_at(depth)));
            const s32 right = static_cast<s32>(word(game, stack_at(depth + 1)));
            value = right == 0 ? static_cast<u32>(left) : static_cast<u32>(quotient(left, right));
            break;
        }
        case 0x1Cu /* Sub */:
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = word(game, stack_at(depth)) - word(game, stack_at(depth + 1));
            break;
        case 0x1Du /* Mod */: {  // the zero divisor as in div
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            const s32 left = static_cast<s32>(word(game, stack_at(depth)));
            const s32 right = static_cast<s32>(word(game, stack_at(depth + 1)));
            value = static_cast<u32>(remainder(left, right));
            break;
        }
        case 0x1Eu /* Mul */: {  // mult + mflo: the low 32 bits of the signed product
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            const s64 product = static_cast<s64>(static_cast<s32>(word(game, stack_at(depth)))) *
                                         static_cast<s64>(static_cast<s32>(word(game, stack_at(depth + 1))));
            value = static_cast<u32>(product);
            break;
        }
        case 0x21u /* Or */:
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = word(game, stack_at(depth)) | word(game, stack_at(depth + 1));
            break;
        case 0x22u /* Add */:
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = word(game, stack_at(depth)) + word(game, stack_at(depth + 1));
            break;
        case 0x24u /* Shl */:  // sllv: the low five bits of the top
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = word(game, stack_at(depth)) << (word(game, stack_at(depth + 1)) & 31u);
            break;
        case 0x25u /* Shr */:  // srlv
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = word(game, stack_at(depth)) >> (word(game, stack_at(depth + 1)) & 31u);
            break;
        case 0x26u /* Sar */:  // srav
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = static_cast<u32>(static_cast<s32>(word(game, stack_at(depth))) >>
                                     (word(game, stack_at(depth + 1)) & 31u));
            break;
        case 0x27u /* Xor */:
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = word(game, stack_at(depth)) ^ word(game, stack_at(depth + 1));
            break;
        case 0x28u /* JumpIfZero */: {  // 0x08B74288: drop the top; a zero sends execution past the 16-bit operand
            --depth;
            if (depth < 0) { invalid = true; break; }
            const s32 offset = signed_operand(pc + 1u);
            next = word(game, stack_at(depth)) == 0u ? pc + 3u + static_cast<u32>(offset) : pc + 3u;
            pushes = false;
            break;
        }
        case 0x29u /* Eq */:
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = word(game, stack_at(depth)) == word(game, stack_at(depth + 1)) ? 1u : 0u;
            break;
        case 0x2Au /* Le */:  // !(top < older): the older one is less than or equal, signed
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = static_cast<s32>(word(game, stack_at(depth + 1))) < static_cast<s32>(word(game, stack_at(depth))) ? 0u : 1u;
            break;
        case 0x2Bu /* Lt */:
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = static_cast<s32>(word(game, stack_at(depth))) < static_cast<s32>(word(game, stack_at(depth + 1))) ? 1u : 0u;
            break;
        case 0x2Cu /* Ge */:  // !(older < top)
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = static_cast<s32>(word(game, stack_at(depth))) < static_cast<s32>(word(game, stack_at(depth + 1))) ? 0u : 1u;
            break;
        case 0x2Du /* Gt */:  // top < older
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = static_cast<s32>(word(game, stack_at(depth + 1))) < static_cast<s32>(word(game, stack_at(depth))) ? 1u : 0u;
            break;
        case 0x2Eu /* Ne */:
            if (depth < 2) { invalid = true; break; }
            depth -= 2;
            value = word(game, stack_at(depth)) != word(game, stack_at(depth + 1)) ? 1u : 0u;
            break;
        case 0x2Fu /* Jump */: {  // 0x08B7421C: jump by the 16-bit operand
            const s32 offset = signed_operand(pc + 1u);
            next = pc + 3u + static_cast<u32>(offset);
            pushes = false;
            break;
        }
        case 0x90u /* Record */: {  // 0x08B74184: record[an unsigned varint].first
            next = read_unsigned_varint_2(game, pc + 1u, parse_a);
            if (!record(static_cast<s32>(word(game, parse_a)), value)) invalid = true;
            break;
        }
        case 0x92u /* RecordPlus */: {  // 0x08B7406C: record[an unsigned varint].first + the signed varint after it
            next = read_unsigned_varint_2(game, pc + 1u, parse_a);
            const Ptr<Object_08B73D9C> second = read_signed_varint_2(game, next, parse_c);
            if (!record(static_cast<s32>(word(game, parse_a)), value)) {
                invalid = true;
                break;
            }
            value += word(game, parse_c);
            next = second;
            break;
        }
        case 0x94u /* LoadSized */: {  // 0x08B7449C: the top is an address; a load of the size after the opcode replaces it
            if (depth - 1 < 0) { invalid = true; break; }
            const u32 size = u8_at(game, pc + 1u);
            const Ptr<Object_08B73ED0_address> address = word(game, stack_at(depth - 1));
            next = pc + 2u;
            switch (size) {
            case 1u: value = address->f0; break;
            case 2u:
                value = static_cast<u32>(address->f0) |
                        static_cast<u32>(address->f1) << 8u;
                break;
            case 4u:
            case 8u:  // an 8-byte field: the same first word
                value = unaligned_word(game, address);
                break;
            default: invalid = true; break;
            }
            if (invalid) break;
            --depth;
            break;
        }
        case 0x96u /* Nop */:  // 0x08B73FA0: nothing at all
            pushes = false;
            break;
        default:
            if (opcode >= 0x30u && opcode <= 0x4Fu) {  // 0x08B74210: the opcode's own small value
                value = opcode - 0x30u;
            } else if (opcode >= 0x50u && opcode <= 0x6Fu) {  // 0x08B741F8
                if (!record(static_cast<s32>(opcode - 0x50u), value)) invalid = true;
            } else if (opcode >= 0x70u && opcode <= 0x8Fu) {  // 0x08B741D0
                next = read_signed_varint_2(game, pc + 1u, parse_c);
                if (!record(static_cast<s32>(opcode - 0x70u), value)) {
                    invalid = true;
                } else {
                    value += word(game, parse_c);
                }
            } else {
                invalid = true;
                pushes = false;
            }
            break;
        }
        if (invalid) {
            report();  // 0x08B73F1C: report and then end like a normal run (0x08B77B04 does not return)
            break;
        }
        if (pushes) {
            if (depth >= 0x40) {  // 0x08B73F88: the push path reports a full stack too
                report();
                break;
            }
            put(game, stack_at(depth), value);
            ++depth;
        }
        pc = next;
    }
    --depth;
    if (depth < 0) {
        // The asm loops back into the report while the depth is negative; 0x08B77B04 does not return.
        report();
    }
    return word(game, stack_at(depth));
}

} // namespace gt::game
