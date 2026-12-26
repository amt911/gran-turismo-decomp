// Functions that share the helpers of this file.
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kNullString = 0x08CB5530u;       // "(null)"
constexpr u32 kPowerOfTen = 0x08C93940u;       // 64-bit 10^k, k = 0..18, then all ones
constexpr u32 kDoublePowers = 0x08C93D10u;     // doubles 10^k, k = -324..309 (entry k + 324)
constexpr u32 kLowerDigits = 0x08C93BD0u;      // "0123456789abcdef"
constexpr u32 kUpperDigits = 0x08C93BE0u;      // "0123456789ABCDEF"
constexpr u32 kZeroBlock = 0x08C93BB0u;        // sixteen '0'
constexpr u32 kSpaceBlock = 0x08C93BC0u;       // sixteen ' '


// A write through the sink's write virtual (vtable slot +0x10): the bytes at `data`, `length` long.
// The count written is added to the sink's running total, which the original reads after the call.
// false = a write answered -1 (the output did not fit); the formatter then ends with -1.
// `leftover`, where given, is what the original still holds in a3 at the call (the callee can see it).
bool sink_write(Game &game, u32 sink, u32 data, u32 length, const u32 *leftover = nullptr) {
    const u32 slot = word(game, word(game, sink) + 0x10u);
    const u32 written = leftover != nullptr ? call_pointer(game, slot, {sink, data, length, *leftover}).v0
                                            : call_pointer(game, slot, {sink, data, length}).v0;
    if (written == 0xFFFFFFFFu) return false;
    put(game, sink + 0x1Cu, written + word(game, sink + 0x1Cu));
    return true;
}

// A padding run: `count` bytes of the sixteen-byte block at `block`, written in chunks of at most
// sixteen through the write virtual (the shape every padding run of the formatter has).
bool write_block(Game &game, u32 sink, u32 count, u32 block, const u32 *leftover = nullptr) {
    u32 remaining = count;
    while (remaining != 0u) {
        // `min` is signed: a negative count goes out whole, as the length of a single write.
        const u32 chunk = static_cast<s32>(remaining) < 16 ? remaining : 16u;
        if (!sink_write(game, sink, block, chunk, leftover)) return false;
        remaining -= chunk;
    }
    return true;
}

// The bit a flag character sets in the parsed flags word (the jump table at 0x08C93BF0 is keyed by
// the character minus ' ' over ' '..'0'): ' ' 8, '#' 0x10, '+' 2, '-' 1, '0' 4; 0 for any other.
u32 flag_bit(s32 character) {
    switch (character) {
    case 0x20: return 8u;
    case 0x23: return 0x10u;
    case 0x2B: return 2u;
    case 0x2D: return 1u;
    case 0x30: return 4u;
    default: return 0u;
    }
}

// The state one conversion was parsed into.
struct Spec {
    u32 flags;
    u32 width;
    s32 precision;  // -1 when the format gave none
    u32 length;     // 0 none, 1 'h', 2 'l', 3 'll' or 'L'
};

enum class Base { Octal, Decimal, Hex };

// 0x08B36A24..0x08B36BF4: the field of the integer and %s conversions. The sign and the prefix go
// out as one run from sp+0x18, then the zero padding (`pad`, from the precision or the '0' flag),
// the text, and the trailing space padding of the '-' flag (or, with no flag, the width padding was
// already written as spaces before). false = a write answered -1.
bool write_integer_field(Game &game, Frame &frame, u32 sink, const Spec &spec,
                         u32 text_length, u32 pad, u32 sign, u32 prefix) {
    const u32 sign_length = sign != 0u ? 1u : 0u;
    const u32 prefix_length = prefix & 0xFFu;
    const u32 total = pad + sign_length + prefix_length;
    u32 trailing = 0u;
    const u32 length = text_length + total;
    if (static_cast<s32>(length) < static_cast<s32>(spec.width)) {
        const u32 extra = spec.width - length;
        if ((spec.flags & 4u) != 0u) {
            pad += extra;
        } else if ((spec.flags & 1u) != 0u) {
            trailing = extra;
        } else {
            put(game, frame.at(0x2D0), prefix);
            if (!write_block(game, sink, extra, kSpaceBlock)) return false;
            prefix = word(game, frame.at(0x2D0));
        }
    }
    const u32 buffer = frame.at(0x18);
    u32 out = buffer;
    if (sign != 0u) {
        put8(game, out, sign);
        ++out;
    }
    if (prefix_length != 0u) {
        put8(game, out, prefix >> 8);
        ++out;
        if (prefix_length != 1u) {
            put8(game, out, prefix >> 16);
            ++out;
        }
    }
    // The original writes this run even when it is empty (a zero-length write reaches the sink).
    if (!sink_write(game, sink, buffer, out - buffer)) return false;
    if (!write_block(game, sink, pad, kZeroBlock)) return false;
    const u32 text = word(game, frame.at(0x2C4));
    if (text_length != 0u && !sink_write(game, sink, text, text_length)) return false;
    if (!write_block(game, sink, trailing, kSpaceBlock)) return false;
    return true;
}

// 0x08B36774..0x08B369E4: the argument of an integer conversion, per the length modifier, as a
// 64-bit value at sp+8 (the digit producers take its address); the sign is applied in place.
// Returns false only through write_integer_field.
bool integer_field(Game &game, Frame &frame, u32 sink, u32 &va, Spec spec,
                   Base base, bool signed_value, u32 prefix, bool point_scale, u32 conversion) {
    // magnitude_low/magnitude_high are the registers the sign step reads: the value and its sign word. The stack pair at sp+8 / sp+0xC holds
    // the value the digit producers read: a 32-bit argument has a zero high word there (0x08B36780: `v1 = 0` is stored,
    // the sign only lives in magnitude_high), and 'h' masks the low word but negates the unmasked magnitude_low when the sign is negative.
    u32 magnitude_low = 0u;
    u32 magnitude_high = 0u;
    if (spec.length == 0u) {
        const u32 value = word(game, va);
        va += 4u;
        magnitude_low = value;
        magnitude_high = static_cast<u32>(static_cast<s32>(value) >> 31);
        put(game, frame.at(8), value);
        put(game, frame.at(0xC), 0u);
    } else if (spec.length - 2u < 2u) {
        const u32 aligned = (va + 7u) & ~7u;
        magnitude_low = word(game, aligned);
        magnitude_high = word(game, aligned + 4u);
        put(game, frame.at(8), magnitude_low);
        put(game, frame.at(0xC), magnitude_high);
        va = aligned + 8u;
    } else if (spec.length == 1u) {
        const u32 value = word(game, va);
        va += 4u;
        magnitude_low = value;
        magnitude_high = static_cast<u32>(static_cast<s32>(value) >> 31);
        put(game, frame.at(8), value & 0xFFFFu);
        put(game, frame.at(0xC), 0u);
    } else {
        put(game, frame.at(8), 0u);
        put(game, frame.at(0xC), 0u);
    }

    put(game, frame.at(0x2C8), va);

    // 0x08B36818: the '+'/' ' flags answer for a non-negative value; a negative one is negated in
    // place (two's complement, with the borrow) and always gets '-'.
    u32 sign = 0u;
    if (signed_value) {
        sign = (spec.flags & 8u) != 0u ? 0x20u : 0u;
        if ((spec.flags & 2u) != 0u) sign = 0x2Bu;
        if (static_cast<s32>(magnitude_high) < 0) {
            const u32 low = 0u - magnitude_low;
            put(game, frame.at(8), low);
            put(game, frame.at(0xC), (0u - magnitude_high) - (low != 0u ? 1u : 0u));
            sign = 0x2Du;
        }
    }

    u32 precision = spec.precision;
    u32 text = 0u;
    u32 text_length = 0u;
    if (base == Base::Decimal) {
        // 0x08B36914: the decimal digit count, then one digit per power of ten, high to low, with the
        // implied decimal point of %t dropped in where the precision puts it.
        put(game, frame.at(0x2D0), prefix);
        put(game, frame.at(0x2D4), precision);
        put(game, frame.at(0x2D8), spec.flags);
        put(game, frame.at(0x2B8), 0u);
        const u32 digits = func_08B29070(game, word(game, frame.at(8)), word(game, frame.at(0xC))) + 1u;
        prefix = word(game, frame.at(0x2D0));
        precision = word(game, frame.at(0x2D4));
        spec.flags = word(game, frame.at(0x2D8));
        u32 chars = digits;
        if (point_scale) {
            if (static_cast<s32>(precision) >= static_cast<s32>(chars)) chars = precision + 1u;
            put(game, frame.at(0x2B8), frame.at(0x2A2) - precision - 1u);
            ++chars;
            precision = 0xFFFFFFFFu;
        }
        const u32 places = chars - (point_scale ? 1u : 0u);
        u32 position = frame.at(0x2A2) - chars;
        text = position;
        text_length = chars;
        if (static_cast<s32>(places) > 0) {
            u32 entry = kPowerOfTen + ((places - 1u) << 3);
            for (u32 index = 0u; index != places; ++index, entry -= 8u) {
                put(game, frame.at(0x2D0), prefix);
                put(game, frame.at(0x2D4), precision);
                put(game, frame.at(0x2D8), spec.flags);
                const u32 digit = func_08C3029C(game, frame.at(8), frame.at(0x2A2), word(game, entry), word(game, entry + 4u));
                prefix = word(game, frame.at(0x2D0));
                precision = word(game, frame.at(0x2D4));
                spec.flags = word(game, frame.at(0x2D8));
                if (word(game, frame.at(0x2B8)) == position) {
                    put8(game, position, '.');
                    ++position;
                }
                put8(game, position, digit + 0x30u);
                ++position;
            }
        }
    } else {
        // 0x08B368B0: the digits backwards from sp+0x2A1, `shift` bits at a time out of the 64-bit value.
        const u32 table = conversion == 0x58u ? kUpperDigits : kLowerDigits;  // 'X' only differs for hex
        const u32 shift = base == Base::Hex ? 4u : 3u;
        const u32 mask = (1u << shift) - 1u;
        u64 value = (static_cast<u64>(word(game, frame.at(0xC))) << 32) | word(game, frame.at(8));
        u32 position = frame.at(0x2A1);
        do {
            put8(game, position, u8_at(game, table + static_cast<u32>(value & mask)));
            --position;
            value >>= shift;
        } while (value != 0u);
        put(game, frame.at(8), 0u);  // the original shifts the value down in place
        put(game, frame.at(0xC), 0u);
        text_length = frame.at(0x2A1) - position;
        text = position + 1u;
    }

    put(game, frame.at(0x2C4), text);

    // 0x08B369E4: the precision pads the number with zeros up to its digit count.
    u32 pad = 0u;
    if (static_cast<s32>(text_length) < static_cast<s32>(precision)) {
        pad = precision - text_length;
    }
    return write_integer_field(game, frame, sink, spec, text_length, pad, sign, prefix);
}

// 0x08B36680..0x08B366D0 and the shared field: the string, "(null)" for a null pointer, cut at the
// precision.
bool string_field(Game &game, Frame &frame, u32 sink, u32 &va, Spec spec) {
    u32 text = word(game, va);
    va += 4u;
    if (text == 0u) text = kNullString;
    put(game, frame.at(0x2C8), va);
    put(game, frame.at(0x2C4), text);
    put(game, frame.at(0x2D4), static_cast<u32>(spec.precision));
    put(game, frame.at(0x2D8), spec.flags);
    u32 text_length = gt_libc_strlen(game, text);
    spec.precision = static_cast<s32>(word(game, frame.at(0x2D4)));
    spec.flags = word(game, frame.at(0x2D8));
    if (spec.precision >= 0 && spec.precision < static_cast<s32>(text_length)) {
        text_length = static_cast<u32>(spec.precision);
    }
    return write_integer_field(game, frame, sink, spec, text_length, 0u, 0u, 0u);
}

// 0x08B36BF8..0x08B37254: the floating conversions. The double goes to digits one at a time: the
// leading power of ten comes from a binary search over the doubles 10^k at 0x08C93D10 (the bit
// patterns of positive doubles compare in value order), and each step divides the shifted mantissa
// by that power's mantissa. Kind: 0 fixed (%f), 'e'/'E' exponent form, -1 %g (decided from the
// exponent). false = a write answered -1.
bool float_field(Game &game, Frame &frame, u32 sink, u32 &va, const Spec &spec,
                 u32 conversion) {
    s32 kind = 0;
    s32 precision = spec.precision;
    u32 flags = spec.flags;
    if (conversion == 0x66u) {                                    // 'f'
        kind = 0;
        if (precision < 0) precision = 6;
    } else if (conversion == 0x67u || conversion == 0x47u) {       // 'g' / 'G'
        kind = -1;
        flags |= 0x40u;
        if (precision <= 0) precision = 1;
    } else {                                                      // 'e' / 'E'
        kind = static_cast<s32>(conversion);
        if (precision < 0) precision = 6;
    }
    put(game, frame.at(0x2C0), static_cast<u32>(kind));

    // 0x08B36C24: the double, eight-byte aligned in the va_list; the sign is taken from the bit
    // pattern and the magnitude written back with the sign bit cleared.
    const u32 aligned = (va + 7u) & ~7u;
    const u32 low = word(game, aligned);
    const u32 high = word(game, aligned + 4u);
    va = aligned + 8u;
    put(game, frame.at(0x2C8), va);
    u32 sign = (flags & 8u) != 0u ? 0x20u : 0u;
    if ((flags & 2u) != 0u) sign = 0x2Bu;
    put(game, frame.at(0x2B0), sign);
    put(game, frame.at(8), low);
    put(game, frame.at(0xC), high);
    if (static_cast<s32>(high) < 0) {
        put(game, frame.at(0xC), high & 0x7FFFFFFFu);
        put(game, frame.at(0x2B0), 0x2Du);
        sign = 0x2Du;
    }

    // 0x08B36C90: floor(log10(value)) by a binary search over the doubles 10^k. The value's bit
    // pattern (an unsigned integer) orders exactly as the value does.
    u32 exponent = 0u;
    if ((word(game, frame.at(8)) | word(game, frame.at(0xC))) == 0u) {
        put(game, frame.at(0x2BC), 0u);
    } else {
        const u32 value_low = word(game, frame.at(8));
        const u32 value_high = word(game, frame.at(0xC));
        u32 first = 0u;
        u32 limit = 0x279u;
        for (;;) {
            const u32 mid = (first + limit) >> 1;
            const u32 entry = kDoublePowers + (mid << 3);
            const u32 entry_low = word(game, entry);
            const u32 entry_high = word(game, entry + 4u);
            if (entry_low == value_low && entry_high == value_high) {
                exponent = mid - 0x144u;
                break;
            }
            if (first == mid) {
                exponent = first - 0x144u;
                break;
            }
            if (value_high < entry_high) {
                limit = mid;
            } else if (value_high != entry_high) {
                first = mid;
            } else if (value_low >= entry_low) {
                first = mid;
            } else {
                limit = mid;
            }
        }
        put(game, frame.at(0x2BC), exponent);
    }

    // 0x08B36D14: %g picks between the two forms from the exponent.
    if (kind < 0) {
        const s32 decimal_exponent = static_cast<s32>(exponent);
        if (decimal_exponent < -4) {
            kind = static_cast<s32>(conversion) - 2;              // 'g' -> 'e', 'G' -> 'E'
        } else if (precision > decimal_exponent) {
            kind = 0;
        } else {
            kind = static_cast<s32>(conversion) - 2;
        }
        put(game, frame.at(0x2C0), static_cast<u32>(kind));
    }

    // 0x08B36D4C: the number of digits to produce and where the leading one sits in the table.
    u32 field_digits = static_cast<u32>(precision) + 1u;
    u32 table_index = exponent + 0x144u;
    u32 integer_digits = 1u;
    if (kind == 0) {
        if (static_cast<s32>(exponent) >= 0) {
            integer_digits = exponent + 1u;
        } else {
            exponent = 0u;
            put(game, frame.at(0x2BC), 0u);
            table_index = 0x144u;
        }
        field_digits += exponent;
    }

    // 0x08B36D78: the magnitude's mantissa and binary exponent.
    u32 mantissa_high = word(game, frame.at(0xC)) & 0x000FFFFFu;
    const u32 binary_exponent = (word(game, frame.at(0xC)) >> 20) & 0x7FFu;
    if (binary_exponent != 0u) mantissa_high |= 0x100000u;
    put(game, frame.at(0x2B4), 0u);
    put(game, frame.at(0x10), word(game, frame.at(8)));
    put(game, frame.at(0x14), mantissa_high);
    u32 leftover = mantissa_high;  // a3 of the original up to its next call

    if (static_cast<s32>(field_digits) > static_cast<s32>(table_index)) field_digits = table_index;
    if (static_cast<s32>(field_digits) > 0) {
        u32 entry = kDoublePowers + (table_index << 3);
        u32 index = 0u;
        u32 produced = 0u;
        s32 running_exponent = static_cast<s32>(binary_exponent);
        do {
            // 0x08B36DD0: the power of ten's exponent and mantissa (the implicit bit when normal).
            const u32 divisor_raw_high = word(game, entry + 4u);
            const u32 divisor_low = word(game, entry);
            const u32 divisor_exponent = (divisor_raw_high >> 20) & 0x7FFu;
            u32 divisor_high = divisor_raw_high & 0x000FFFFFu;
            if (divisor_exponent != 0u) divisor_high |= 0x100000u;
            u32 digit = 0u;
            leftover = 0u;
            if (running_exponent >= static_cast<s32>(divisor_exponent)) {
                // 0x08B36E00: align the running mantissa to the power's exponent (a 64-bit left
                // shift built from two word shifts), then divide; the remainder stays at sp+0x10.
                const u32 shift = static_cast<u32>(running_exponent - static_cast<s32>(divisor_exponent));
                const u32 mantissa_low = word(game, frame.at(0x10));
                const u32 mantissa_high_now = word(game, frame.at(0x14));
                const u32 crossed = (mantissa_low >> 1u) >> ((~shift) & 31u);
                u32 new_high = crossed | (mantissa_high_now << (shift & 31u));
                u32 new_low = mantissa_low << (shift & 31u);
                if ((shift & 0x20u) != 0u) {
                    new_high = new_low;
                    new_low = 0u;
                }
                put(game, frame.at(0x10), new_low);
                put(game, frame.at(0x14), new_high);
                running_exponent = static_cast<s32>(divisor_exponent);
                put(game, frame.at(0x2D4), static_cast<u32>(precision));
                put(game, frame.at(0x2D8), flags);
                digit = func_08C3029C(game, frame.at(0x10), shift & 0x20u, divisor_low, divisor_high);
                leftover = digit;
                precision = static_cast<s32>(word(game, frame.at(0x2D4)));
                flags = word(game, frame.at(0x2D8));
                // 0x08B36E78 / 0x08B3728C: while the remainder is small, shift it up one bit at a
                // time (the running exponent follows) so the next division is comparable.
                u32 remainder_low = word(game, frame.at(0x10));
                u32 remainder_high = word(game, frame.at(0x14));
                if ((remainder_low | remainder_high) != 0u) {
                    while (remainder_high <= 0x000FFFFFu) {
                        const u32 carry = remainder_low >> 31;
                        remainder_low <<= 1;
                        remainder_high = (remainder_high << 1) | carry;
                        --running_exponent;
                    }
                }
                put(game, frame.at(0x10), remainder_low);
                put(game, frame.at(0x14), remainder_high);
            }
            // 0x08B36EC8: the digit, with the decimal point before the integer digits it follows.
            u32 out = frame.at(0x28) + index;
            if (index == integer_digits) {
                put8(game, frame.at(0x28) + integer_digits, '.');
                index = integer_digits + 1u;
                put(game, frame.at(0x2B4), integer_digits);
                out = frame.at(0x28) + index;
            }
            put8(game, out, digit + 0x30u);
            ++index;
            ++produced;
            if (digit != 0u) put(game, frame.at(0x2B4), index);
            entry -= 8u;
        } while (produced != field_digits);
    }

    // 0x08B36F0C: how many characters of the digit run are trailing zeros to drop ('%g' drops them
    // all; '#' keeps the decimal point).
    sign = word(game, frame.at(0x2B0));
    kind = static_cast<s32>(word(game, frame.at(0x2C0)));
    exponent = word(game, frame.at(0x2BC));
    u32 last = word(game, frame.at(0x2B4));
    u32 trailing = 0u;
    if (kind == 0) {
        if (precision != 0 || (flags & 0x10u) != 0u) {
            if (last == integer_digits) ++last;
            put(game, frame.at(0x2B4), last);
        }
        trailing = static_cast<u32>(precision) + exponent + 2u - word(game, frame.at(0x2B4));
    } else {
        trailing = static_cast<u32>(precision) + 2u - last;
        if ((flags & 0x40u) != 0u) {
            // 0x08B36F7C: the `s3 = 0` sits in the delay slot of the '#' test, so %g always drops the zeros.
            trailing = 0u;
            if ((flags & 0x10u) != 0u && last == 1u) {
                last = 2u;
                put(game, frame.at(0x2B4), 2u);
            }
        }
    }
    const u32 text_length = word(game, frame.at(0x2B4));
    const u32 suffix = kind == 0 ? 0u : ((static_cast<u32>(exponent) + 0x63u) < 0xC7u ? 4u : 5u);  // 0x08B36F4C: a0 = 0 for %f

    // 0x08B36FB0: the width padding: '0' before the digits, '-' after the text, spaces before
    // otherwise.
    u32 zero_pad = 0u;
    u32 space_pad = 0u;
    const u32 total = (sign != 0u ? 1u : 0u) + text_length + trailing + suffix;
    if (static_cast<s32>(total) < static_cast<s32>(spec.width)) {
        const u32 extra = spec.width - total;
        if ((flags & 4u) != 0u) {
            zero_pad = extra;
        } else if ((flags & 1u) != 0u) {
            space_pad = extra;
        } else if (!write_block(game, sink, extra, kSpaceBlock, &leftover)) {
            return false;
        }
    }

    // 0x08B37044: sign, zero padding, digits, the dropped zeros, the exponent and the trailing spaces.
    const u32 buffer = frame.at(0x18);
    if (sign != 0u) {
        put8(game, buffer, word(game, frame.at(0x2B0)));
        if (!sink_write(game, sink, buffer, 1u, &leftover)) return false;
    }
    if (!write_block(game, sink, zero_pad, kZeroBlock, &leftover)) return false;
    const u32 digit_count = word(game, frame.at(0x2B4));
    if (digit_count != 0u && !sink_write(game, sink, frame.at(0x28), digit_count, &leftover)) return false;
    if (!write_block(game, sink, trailing, kZeroBlock, &leftover)) return false;
    kind = static_cast<s32>(word(game, frame.at(0x2C0)));
    if (kind != 0) {
        exponent = word(game, frame.at(0x2BC));
        // 0x08B37168: the exponent as e/E, its sign and at least two digits, hundreds when needed.
        put8(game, buffer, kind);
        u32 magnitude = exponent;
        u32 exponent_sign = 0x2Bu;
        if (static_cast<s32>(exponent) < 0) {
            magnitude = 0u - magnitude;
            exponent_sign = 0x2Du;
        }
        put(game, frame.at(4), magnitude);
        put8(game, buffer + 1u, exponent_sign);
        u32 out = buffer + 2u;
        const u32 hundreds = func_08C303C4(game, frame.at(4), 100u);
        if (hundreds != 0u) {
            put8(game, out, hundreds + 0x30u);
            ++out;
        }
        const u32 tens = func_08C303C4(game, frame.at(4), 10u);
        put8(game, out, tens + 0x30u);
        put8(game, out + 1u, word(game, frame.at(4)) + 0x30u);
        if (!sink_write(game, sink, buffer, (out + 2u) - buffer)) return false;
    }
    if (!write_block(game, sink, space_pad, kSpaceBlock)) return false;
    return true;
}

} // namespace

// The printf engine: formats `format` with the arguments at `va` into `sink` (vtable +8 takes one character, +0x10 writes a run;
// the parse state and the running count live in the sink). Gives the count written, or -1 when a write reported -1.
GT_FUNCTION(0x08B36358u, func_08B36358, Word, (Game &game, u32 sink, u32 format, u32 va)) {
    Frame frame(game, 0x310u);
    put(game, frame.at(0x2C8), va);
    put(game, sink + 8u, format);
    put(game, sink + 4u, format);
    put(game, sink + 0x1Cu, 0u);

    for (;;) {
        // 0x08B36398: the literal run up to the next '%' goes straight to the sink.
        const u32 percent = static_cast<u32>(gt_libc_strchrnul(game, word(game, sink + 8u), 0x25u));
        put(game, frame.at(0), percent);
        const u32 segment = word(game, sink + 4u);
        const u32 run = percent - segment;
        if (run != 0u && !sink_write(game, sink, segment, run)) {
            return 0xFFFFFFFFu;
        }

        // 0x08B363E0: the end of the format, "%%", or a conversion.
        u32 cursor = word(game, frame.at(0));  // the original reads it back: the write may have changed it
        const s32 first = s8_at(game, cursor);
        ++cursor;
        put(game, frame.at(0), cursor);
        if (first != 0x25) {
            // 0x08B363F8: only the stack copy of the cursor is stored here, not sink+8.
            return word(game, sink + 0x1Cu);
        }
        if (s8_at(game, cursor) == 0x25) {
            // The second '%' joins the literal run, which the next pass writes out.
            put(game, sink + 4u, cursor);
            ++cursor;
            put(game, sink + 8u, cursor);
            put(game, frame.at(0), cursor);
            continue;
        }
        put(game, sink + 8u, cursor);  // 0x08B36404 (delay slot of the bnel): only when the next char is not '%'

        // 0x08B3641C: the flags.
        u32 flags = 0u;
        s32 character = s8_at(game, cursor);
        for (;;) {
            const u32 bit = flag_bit(character);
            if (bit == 0u) break;
            flags |= bit;
            ++cursor;
            put(game, frame.at(0), cursor);
            character = s8_at(game, cursor);
        }
        put(game, sink + 0xCu, flags);

        // 0x08B36484: the width: digits, '*' (a negative one negates and sets the '+' bit, as the
        // original does), or none.
        u32 width = 0u;
        if (static_cast<u32>(character - 0x30) < 10u) {
            put(game, frame.at(0), cursor);
            put(game, frame.at(0x2D8), flags);
            width = gt_libc_parse_decimal(game, frame.at(0));
            flags = word(game, frame.at(0x2D8));
            cursor = word(game, frame.at(0));
            character = s8_at(game, cursor);
        } else if (character == 0x2A) {
            width = word(game, va);
            va += 4u;
            if (static_cast<s32>(width) < 0) {
                width = 0u - width;
                flags |= 2u;
            }
            ++cursor;
            put(game, frame.at(0), cursor);
            put(game, frame.at(0x2C8), va);
            character = s8_at(game, cursor);
        }
        put(game, sink + 0x10u, width);

        // 0x08B364E8: the precision: digits, '*' (clamped at zero), or none (-1).
        va = word(game, frame.at(0x2C8));
        s32 precision = -1;
        if (character == 0x2E) {
            ++cursor;
            put(game, frame.at(0), cursor);
            const s32 after = s8_at(game, cursor);
            if (static_cast<u32>(after - 0x30) < 10u) {
                put(game, frame.at(0x2D8), flags);
                precision = static_cast<s32>(gt_libc_parse_decimal(game, frame.at(0)));
                va = word(game, frame.at(0x2C8));
                flags = word(game, frame.at(0x2D8));
                cursor = word(game, frame.at(0));
                character = s8_at(game, cursor);
            } else if (after == 0x2A) {
                ++cursor;
                put(game, frame.at(0), cursor);
                precision = static_cast<s32>(word(game, va));
                va += 4u;
                character = s8_at(game, cursor);
            } else {
                precision = 0;
                character = s8_at(game, cursor);
            }
            if (precision < 0) precision = 0;
        }
        put(game, sink + 0x14u, static_cast<u32>(precision));

        // 0x08B36568: the length modifier: 'L' and 'll' are 3 (64-bit), 'l' 2, 'h' 1.
        u32 length = 0u;
        if (character == 0x4C) {
            ++cursor;
            put(game, frame.at(0), cursor);
            length = 3u;
            character = s8_at(game, cursor);
        } else if (character == 0x68) {
            ++cursor;
            put(game, frame.at(0), cursor);
            length = 1u;
            character = s8_at(game, cursor);
        } else if (character == 0x6C) {
            ++cursor;
            put(game, frame.at(0), cursor);
            character = s8_at(game, cursor);
            if (character == 0x6C) {
                ++cursor;
                put(game, frame.at(0), cursor);
                length = 3u;
                character = s8_at(game, cursor);
            } else {
                length = 2u;
            }
        }
        put(game, sink + 4u, cursor + 1u);
        put(game, frame.at(0), cursor + 1u);
        put(game, sink + 0x18u, length);

        // 0x08B365E0: the conversion itself; anything the original's table does not name goes to the
        // sink's putc-like slot (+8) and keeps the count untouched, as there.
        const Spec spec{flags, width, precision, length};
        bool failed = false;
        switch (character) {
        case 0x63: {  // 'c': the argument's low byte as a one-character run
            put8(game, frame.at(0x18), word(game, va));
            va += 4u;
            put(game, frame.at(0x2C8), va);
            failed = !sink_write(game, sink, frame.at(0x18), 1u);
            break;
        }
        case 0x73:  // 's'
            failed = !string_field(game, frame, sink, va, spec);
            break;
        case 0x64:  // 'd'
        case 0x69:  // 'i'
            failed = !integer_field(game, frame, sink, va, spec, Base::Decimal, true, 0u, false, character);
            break;
        case 0x74:  // 't': decimal with the precision's implied decimal point (only with a precision)
            failed = !integer_field(game, frame, sink, va, spec, Base::Decimal, true, 0u, precision > 0,
                                    character);
            break;
        case 0x75:  // 'u'
            failed = !integer_field(game, frame, sink, va, spec, Base::Decimal, false, 0u, false, character);
            break;
        case 0x6F:  // 'o': '#' adds the leading zero of the alternate form
            failed = !integer_field(game, frame, sink, va, spec, Base::Octal, false,
                                    (flags & 0x10u) != 0u ? 0x3001u : 0u, false, character);
            break;
        case 0x78:  // 'x'
        case 0x58:  // 'X': '#' adds "0x" / "0X"
            failed = !integer_field(game, frame, sink, va, spec, Base::Hex, false,
                                    (flags & 0x10u) != 0u ? ((character << 16) | 0x3002u) : 0u, false, character);
            break;
        case 0x70: {  // 'p': always 32-bit, always the "0x" prefix, lowercase digits
            Spec pointer = spec;
            pointer.length = 0u;
            failed = !integer_field(game, frame, sink, va, pointer, Base::Hex, false, (0x78u << 16) | 0x3002u,
                                    false, 0x78u);
            break;
        }
        case 0x65:  // 'e'
        case 0x45:  // 'E'
        case 0x66:  // 'f'
        case 0x67:  // 'g'
        case 0x47:  // 'G'
            failed = !float_field(game, frame, sink, va, spec, static_cast<u32>(character));
            break;
        default: {
            const u32 slot = word(game, word(game, sink) + 8u);
            // a2 still holds the address of the conversion character, and the callee sees it.
            failed = call_pointer(game, slot, {sink, static_cast<u32>(character), cursor}).v0 == 0xFFFFFFFFu;
            if (!failed) put(game, frame.at(0x2C8), va);
            break;
        }
        }
        if (failed) {
            return 0xFFFFFFFFu;
        }
    }
}

} // namespace gt::game
