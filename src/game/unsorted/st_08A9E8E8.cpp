// Structured rewrites of functions from 08A9E8E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08C93.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A9E8E8 {

using namespace gt::game::structured;

namespace {

// The stream's vtable: +0x08 int getInt, +0x0C long long getLong, +0x14 double getDouble, +0x18 getString(string *),
// +0x1C int putChar(int), +0x24 int write(const char *, int). Flags: '-' 1, '+' 2, '0' 4, ' ' 8, '#' 0x10, 'g' 0x40.
// Conversions: c s d i u o x X p t (decimal with `precision` implied decimals) e E f g G; others go to putChar.
constexpr u32 kParseNumber = 0x08A9E880u;      // (const char **cursor): the decimal number there, cursor advanced
constexpr u32 kDecimalDigits = 0x08B29070u;    // (lo, hi): floor(log10(value)) of a 64-bit integer
constexpr u32 kDigitOfMantissa = 0x08C3029Cu;  // (u64 *value, ., lo, hi): quotient 0..15, *value = remainder
constexpr u32 kDivideSmall = 0x08C303C4u;      // (int *value, divisor): quotient, *value = remainder
constexpr u32 kStringAssignText = 0x08B8A4C0u; // std::string::assign(const char *, size_t)
constexpr u32 kStringAssign = 0x08B855E0u;     // std::string::operator=
constexpr u32 kExchangeAndAdd = 0x08B60804u;   // __exchange_and_add(int *, int)
constexpr u32 kStringRepDestroy = 0x08B8542Cu; // _Rep::_M_destroy(rep *, const allocator &)
constexpr u32 kStringUnshare = 0x08B88FF8u;    // std::string::_M_leak

constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
constexpr u32 kEmptyStringChars = &g_empty_string_table;
constexpr u32 kZeros16 = data_08C8FA70;          // "0000000000000000"
constexpr u32 kSpaces16 = data_08C8FA80;         // sixteen spaces
constexpr u32 kDigitsLower = data_08C8FA90;      // "0123456789abcdef"
constexpr u32 kDigitsUpper = data_08C8FAA0;      // "0123456789ABCDEF"
constexpr u32 kPowersOfTen = data_08C93940;      // 64-bit 10^0 .. 10^18
constexpr u32 kPowerDoubles = data_08C93D10;     // the doubles 10^-324 .. 10^308 (entry 0x144 is 1.0)

// The stream object's fields and virtual slots.
constexpr u32 kWriteStart = 0x4u;
constexpr u32 kSearchFrom = 0x8u;
constexpr u32 kFlagsField = 0xCu;
constexpr u32 kWidthField = 0x10u;
constexpr u32 kPrecisionField = 0x14u;
constexpr u32 kLengthField = 0x18u;
constexpr u32 kCountField = 0x1Cu;
constexpr u32 kSlotGetInt = 0x8u;
constexpr u32 kSlotGetLong = 0xCu;
constexpr u32 kSlotGetDouble = 0x14u;
constexpr u32 kSlotGetString = 0x18u;
constexpr u32 kSlotPutChar = 0x1Cu;
constexpr u32 kSlotWrite = 0x24u;

// Frame slots.
constexpr u32 kCursor = 0x8u;
constexpr u32 kText = 0xCu;
constexpr u32 kTemporary = 0x4u;
constexpr u32 kExponentInt = 0x10u;
constexpr u32 kValue = 0x18u;
constexpr u32 kMantissa = 0x20u;
constexpr u32 kPrefix = 0x28u;
constexpr u32 kFloatDigits = 0x38u;
constexpr u32 kIntegerEnd = 0x2B2u;

// The original's spills. The callees see the frame, and the strlen() of the integer digits can run on into it, so each
// one is stored where the original stores it.
constexpr u32 kSignSlot = 0x2C0u;
constexpr u32 kEmittedSlot = 0x2C4u;
constexpr u32 kPointSlot = 0x2C8u;
constexpr u32 kExponentSlot = 0x2CCu;
constexpr u32 kNotationSlot = 0x2D0u;
constexpr u32 kPrefixWordSlot = 0x2D4u;
constexpr u32 kTrailingSlot = 0x2D8u;
constexpr u32 kPrecisionSlot = 0x2DCu;
constexpr u32 kFlagsSlot = 0x2E0u;

constexpr u32 kFlagLeft = 1u;
constexpr u32 kFlagPlus = 2u;
constexpr u32 kFlagZero = 4u;
constexpr u32 kFlagSpace = 8u;
constexpr u32 kFlagAlternate = 0x10u;
constexpr u32 kFlagGeneral = 0x40u;

struct Printer_r2262 {
    Game &game;
    Frame &frame;
    u32 stream;

    u32 at(u32 offset) const { return frame.at(offset); }

    u32 call(u32 target, std::initializer_list<u32> arguments) { return call_address(game, target, arguments).v0; }

    u32 virtual_call(u32 slot, std::initializer_list<u32> arguments) {
        return call_virtual(game, stream, slot, arguments).v0;
    }

    // write(buffer, length); false when the sink answered -1, else the count grows.
    bool wrote(u32 written) {
        if (written == 0xFFFFFFFFu) return false;
        put(game, stream + kCountField, written + word(game, stream + kCountField));
        return true;
    }
    bool emit(u32 buffer, u32 length) { return wrote(virtual_call(kSlotWrite, {stream, buffer, length})); }

    // `text` repeated in chunks of 16 until `total` is written; the caller checked total != 0 (a negative total
    // is one call with that length).
    bool emit_run(u32 text, s32 total) {
        do {
            const s32 chunk = std::min<s32>(total, 16);
            if (!emit(text, static_cast<u32>(chunk))) return false;
            total -= chunk;
        } while (total != 0);
        return true;
    }

    // Drops a std::string: the count of the shared rep goes down and the last owner destroys it.
    void release_string(u32 string, u32 allocator) {
        const u32 chars = word(game, string);
        const u32 rep = chars - 0xCu;
        if (rep == kEmptyStringRep) return;
        if (signed_of(call(kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu})) > 0) return;
        call(kStringRepDestroy, {rep, allocator});
    }
};

// What every conversion hands the common writer.
struct Field_r2262 {
    u32 sign = 0;          // the sign byte, 0 for none
    u32 prefix_word = 0;   // count in the low byte, the prefix characters above it
    s32 length = 0;        // the characters of the text string to write
    s32 zeros = 0;         // zeros between the prefix and the text
};

// Pad, then sign and prefix, zeros, the text from the string at frame 0xC, trailing pad.
static bool emit_field_r2262(Printer_r2262 &p, u32 flags, s32 width, Field_r2262 field) {
    Game &game = p.game;
    const u32 prefix_count = field.prefix_word & 0xFFu;
    const s32 total = field.length + (field.zeros + (static_cast<s32>(field.sign != 0u) + static_cast<s32>(prefix_count)));
    s32 trailing = 0;
    put(game, p.at(kTrailingSlot), 0u);
    if (total < width) {
        const s32 pad = width - total;
        if (flags & kFlagZero) {
            field.zeros += pad;
        } else {
            put(game, p.at(kTrailingSlot), static_cast<u32>(pad));
            if (flags & kFlagLeft) {
                trailing = pad;
            } else {
                if (!p.emit_run(kSpaces16, pad)) return false;
                put(game, p.at(kTrailingSlot), 0u);
            }
        }
    }
    u32 count = 0u;
    if (field.sign != 0u) { put8(game, p.at(kPrefix), field.sign); count = 1u; }
    if (prefix_count != 0u) {
        put8(game, p.at(kPrefix) + count, field.prefix_word >> 8);
        ++count;
        if (prefix_count - 1u != 0u) {
            put8(game, p.at(kPrefix) + count, field.prefix_word >> 16);
            ++count;
        }
    }
    if (!p.emit(p.at(kPrefix), count)) return false;
    if (field.zeros != 0 && !p.emit_run(kZeros16, field.zeros)) return false;
    if (field.length != 0) {
        const u32 table = word(game, p.stream);
        const u32 target = word(game, table + kSlotWrite);  // read before the string is unshared
        u32 chars = word(game, p.at(kText));
        const u32 references = word(game, chars - 4u);
        give_pair(game.ctx, table, references);
        if (signed_of(references) >= 0) {
            p.call(kStringUnshare, {p.at(kText)});
            chars = word(game, p.at(kText));
        }
        if (!p.wrote(p.call(target, {p.stream, chars, static_cast<u32>(field.length)}))) return false;
    }
    if (trailing != 0 && !p.emit_run(kSpaces16, trailing)) return false;
    return true;
}

enum class Base_r2262 { Octal = 0, Decimal = 1, Hex = 2 };

// 0x08A9ED94..0x08A9F034 (d i u t o x X p): fetch the integer by the length modifier, convert, copy to the string.
// `sign_marker` is true for the signed conversions; `point_digits` is 1 for 't' with a precision.
static bool convert_integer_r2262(Printer_r2262 &p, u32 ch, u32 flags, s32 width, s32 precision, u32 length_modifier, Base_r2262 base,
                                bool sign_marker, u32 prefix_word, u32 point_digits) {
    Game &game = p.game;
    u32 low = 0u;
    u32 high = 0u;  // the value the sign test reads
    put(game, p.at(kPrefixWordSlot), prefix_word);
    if (length_modifier == 0u) {
        low = p.virtual_call(kSlotGetInt, {p.stream});
        high = static_cast<u32>(static_cast<s32>(low) >> 31);
        put(game, p.at(kValue), low);
        put(game, p.at(kValue + 4u), 0u);
    } else if (length_modifier - 2u < 2u) {
        low = p.virtual_call(kSlotGetLong, {p.stream});
        high = given_high(game.ctx);
        put(game, p.at(kValue), low);
        put(game, p.at(kValue + 4u), high);
    } else {  // length_modifier == 1: 'h'
        low = p.virtual_call(kSlotGetInt, {p.stream});
        high = static_cast<u32>(static_cast<s32>(low) >> 31);
        put(game, p.at(kValue), low & 0xFFFFu);
        put(game, p.at(kValue + 4u), 0u);
    }
    Field_r2262 field;
    field.prefix_word = prefix_word;
    if (sign_marker) {
        field.sign = (flags & kFlagSpace) ? 0x20u : 0u;
        if (flags & kFlagPlus) field.sign = 0x2Bu;
        if (static_cast<s32>(high) < 0) {
            const u32 negated_low = 0u - low;
            const u32 negated_high = 0u - high - (negated_low != 0u ? 1u : 0u);
            put(game, p.at(kValue), negated_low);
            put(game, p.at(kValue + 4u), negated_high);
            field.sign = 0x2Du;
        }
    }

    u32 digits = 0u;
    if (base == Base_r2262::Decimal) {
        const u32 value_low = word(game, p.at(kValue));
        const u32 value_high = word(game, p.at(kValue + 4u));
        put(game, p.at(kPointSlot), 0u);
        digits = p.call(kDecimalDigits, {value_low, value_high}) + 1u;
        u32 point = 0u;  // where the decimal point goes
        if (point_digits != 0u) {
            point = p.at(kIntegerEnd) - static_cast<u32>(precision) - 1u;
            if (!(precision < static_cast<s32>(digits))) digits = static_cast<u32>(precision) + 1u;
            precision = -1;
            put(game, p.at(kPointSlot), point);
            put(game, p.at(kPrecisionSlot), 0xFFFFFFFFu);
            digits += 1u;
        }
        const s32 count = static_cast<s32>(digits) - static_cast<s32>(point_digits);
        if (count - 1 >= 0) {
            u32 cursor = p.at(kIntegerEnd) - digits;
            u32 entry = kPowersOfTen + static_cast<u32>(count - 1) * 8u;
            s32 done = 0;
            do {
                const u32 digit = p.call(kDigitOfMantissa, {p.at(kValue), 0u, word(game, entry), word(game, entry + 4u)});
                if (point == cursor) {
                    put8(game, cursor, '.');
                    ++cursor;
                }
                ++done;
                put8(game, cursor, digit + '0');
                entry -= 8u;
                ++cursor;
            } while (count != done);
        }
    } else {
        const u32 table = (base == Base_r2262::Hex && ch == 'X') ? kDigitsUpper : kDigitsLower;
        const u32 shift = base == Base_r2262::Octal ? 3u : 4u;
        const u32 mask = base == Base_r2262::Octal ? 7u : 0xFu;
        u64 value = static_cast<u64>(word(game, p.at(kValue))) | (static_cast<u64>(word(game, p.at(kValue + 4u))) << 32);
        const u32 end = p.at(kIntegerEnd) - 1u;
        u32 out = end;
        do {
            put8(game, out, u8_at(game, table + (static_cast<u32>(value) & mask)));
            --out;
            value >>= shift;
            put(game, p.at(kValue), static_cast<u32>(value));
            put(game, p.at(kValue + 4u), static_cast<u32>(value >> 32));
        } while (value != 0u);
        digits = end - out;
    }
    // The text goes to the std::string through strlen of the bytes just written (the original's, not `digits`).
    const u32 start = p.at(kIntegerEnd) - digits;
    const u32 length = p.call(guest::strlen, {start});
    p.call(kStringAssignText, {p.at(kText), start, length});
    field.length = static_cast<s32>(digits);
    field.zeros = static_cast<s32>(digits) < precision ? precision - static_cast<s32>(digits) : 0;
    return emit_field_r2262(p, flags, width, field);
}

// '%s' (0x08A9EC58): the string the stream's getString slot returns, cut to the precision.
static bool convert_string_r2262(Printer_r2262 &p, u32 flags, s32 width, s32 precision) {
    Game &game = p.game;
    const u32 temporary = p.at(kTemporary);
    const u32 table = word(game, p.stream);
    const u32 target = word(game, table + kSlotGetString);
    give_pair(game.ctx, table, target);
    p.call(target, {temporary, p.stream});
    p.call(kStringAssign, {p.at(kText), temporary});
    p.release_string(temporary, p.at(1u));
    const u32 chars = word(game, p.at(kText));
    s32 length = static_cast<s32>(word(game, chars - 0xCu));
    if (precision >= 0 && precision < length) length = precision;
    Field_r2262 field;
    field.length = length;
    put(game, p.at(kPrefixWordSlot), 0u);
    return emit_field_r2262(p, flags, width, field);
}

// e E f g G: the double through the table of powers of ten.
static bool convert_float_r2262(Printer_r2262 &p, u32 ch, u32 flags, s32 width, s32 precision) {
    Game &game = p.game;
    s32 exponent_char;  // 'e'/'E' for exponent notation, 0 for fixed, -1 while 'g' has to choose
    if (ch == 'f' || ch == 'e' || ch == 'E') {
        exponent_char = ch == 'f' ? 0 : static_cast<s32>(ch);
        put(game, p.at(kNotationSlot), static_cast<u32>(exponent_char));
        if (precision < 0) {
            precision = 6;
            put(game, p.at(kPrecisionSlot), 6u);
        }
    } else {  // g, G
        flags |= kFlagGeneral;
        put(game, p.at(kFlagsSlot), flags);
        exponent_char = -1;
        put(game, p.at(kNotationSlot), 0xFFFFFFFFu);
        if (!(precision > 0)) {
            precision = 6;
            put(game, p.at(kPrecisionSlot), 6u);
        }
    }
    u32 sign = 0x20u;
    put(game, p.at(kSignSlot), sign);
    // getDouble starts with v0 = the vtable and v1 = the sign just set up: one that leaves v1 alone returns it as the high word.
    const u32 table = word(game, p.stream);
    const u32 target = word(game, table + kSlotGetDouble);
    give_pair(game.ctx, table, sign);
    const u32 low = p.call(target, {p.stream, target});
    u32 high = given_high(game.ctx);
    if (!(flags & kFlagSpace)) sign = 0u;
    if (flags & kFlagPlus) sign = 0x2Bu;
    put(game, p.at(kSignSlot), sign);
    put(game, p.at(kValue), low);
    put(game, p.at(kValue + 4u), high);
    if (static_cast<s32>(high) < 0) {
        high &= 0x7FFFFFFFu;
        put(game, p.at(kValue + 4u), high);  // the low word is unchanged
        sign = 0x2Du;
        put(game, p.at(kSignSlot), sign);
    }
    const u32 value_low = word(game, p.at(kValue));
    const u32 value_high = word(game, p.at(kValue + 4u));

    // The largest table entry not above the value: its index - 0x144 is the decimal exponent.
    s32 exponent = 0;
    put(game, p.at(kExponentSlot), 0u);
    if ((value_low | value_high) != 0u) {
        s32 lo = 0, hi = 0x279;
        for (;;) {
            const s32 mid = (lo + hi) >> 1;
            const u32 entry_low = word(game, kPowerDoubles + static_cast<u32>(mid) * 8u);
            const u32 entry_high = word(game, kPowerDoubles + static_cast<u32>(mid) * 8u + 4u);
            if (entry_low == value_low && entry_high == value_high) { exponent = mid - 0x144; break; }
            if (lo == mid) { exponent = lo - 0x144; break; }
            if (value_high < entry_high) hi = mid;
            else if (value_high != entry_high) lo = mid;
            else if (value_low < entry_low) hi = mid;
            else lo = mid;
        }
        put(game, p.at(kExponentSlot), static_cast<u32>(exponent));
    }
    if (exponent_char < 0) {  // 'g': exponent notation when the exponent is below -4 or not below the precision
        if (exponent < -4) {
            exponent_char = static_cast<s32>(ch) - 2;
        } else {
            exponent_char = 0;
            if (!(exponent < precision)) exponent_char = static_cast<s32>(ch) - 2;
        }
        put(game, p.at(kNotationSlot), static_cast<u32>(exponent_char));
    }

    s32 digit_count = precision + 1;
    s32 point_at = 1;                 // digits before the decimal point
    s32 table_index = exponent + 0x144;
    if (exponent_char == 0) {
        point_at = exponent + 1;
        if (!(exponent >= 0)) {
            exponent = 0;
            put(game, p.at(kExponentSlot), 0u);
            point_at = 1;
            table_index = 0x144;
        }
        digit_count += exponent;
    }
    // The mantissa of the value with its implicit bit (denormals have none).
    s32 value_exponent = static_cast<s32>((value_high >> 20) & 0x7FFu);
    u32 mantissa_high = value_high & 0xFFFFFu;
    if (value_exponent != 0) mantissa_high |= 0x100000u;
    digit_count = std::min(digit_count, table_index);
    put(game, p.at(kMantissa), value_low);
    put(game, p.at(kMantissa + 4u), mantissa_high);
    s32 emitted = 0;  // characters of the digit buffer to write
    put(game, p.at(kEmittedSlot), 0u);
    if (digit_count > 0) {
        u32 entry = kPowerDoubles + static_cast<u32>(table_index) * 8u;
        s32 out = 0, done = 0;
        do {
            const u32 power_low = word(game, entry);
            const u32 power_high = word(game, entry + 4u);
            const s32 power_exponent = static_cast<s32>((power_high >> 20) & 0x7FFu);
            u32 power_mantissa_high = power_high & 0xFFFFFu;
            if (power_exponent != 0) power_mantissa_high |= 0x100000u;
            const s32 shift = value_exponent - power_exponent;
            u32 digit = 0u;
            s32 digit_signed = 0;
            if (shift >= 0) {
                u64 mantissa = static_cast<u64>(word(game, p.at(kMantissa))) | (static_cast<u64>(word(game, p.at(kMantissa + 4u))) << 32);
                mantissa <<= (static_cast<u32>(shift) & 63u);
                value_exponent = power_exponent;
                put(game, p.at(kMantissa), static_cast<u32>(mantissa));
                put(game, p.at(kMantissa + 4u), static_cast<u32>(mantissa >> 32));
                digit = p.call(kDigitOfMantissa, {p.at(kMantissa), static_cast<u32>(shift) & 0x20u, power_low, power_mantissa_high});
                digit_signed = static_cast<std::int8_t>(digit);
                u32 rest_low = word(game, p.at(kMantissa));
                u32 rest_high = word(game, p.at(kMantissa + 4u));
                if ((rest_low | rest_high) != 0u && !(0xFFFFFu < rest_high)) {
                    do {  // shift the remainder up until its high word is above 0xFFFFF
                        rest_high = (rest_high << 1) | (rest_low >> 31);
                        rest_low <<= 1;
                        --value_exponent;
                    } while (!(0xFFFFFu < rest_high));
                    put(game, p.at(kMantissa), rest_low);
                    put(game, p.at(kMantissa + 4u), rest_high);
                }
            }
            if (out == point_at) {
                put8(game, p.at(kFloatDigits) + static_cast<u32>(point_at), '.');
                out = point_at + 1;
                emitted = point_at;
            }
            put8(game, p.at(kFloatDigits) + static_cast<u32>(out), static_cast<u32>(digit_signed) + '0');
            ++out;
            ++done;
            if (digit != 0u) emitted = out;
            put(game, p.at(kEmittedSlot), static_cast<u32>(emitted));
            entry -= 8u;
        } while (digit_count != done);
    }

    const bool has_sign = sign != 0u;
    s32 zeros_after;
    s32 suffix_length = 0;
    if (exponent_char == 0) {
        if (precision != 0 || (flags & kFlagAlternate)) {
            if (point_at == emitted) emitted += 1;
            put(game, p.at(kEmittedSlot), static_cast<u32>(emitted));
        }
        zeros_after = precision + exponent + 2 - emitted;
    } else {
        zeros_after = precision + 2 - emitted;
        if (flags & kFlagGeneral) {
            zeros_after = 0;
            if ((flags & kFlagAlternate) && emitted == 1) {
                emitted = 2;
                put(game, p.at(kEmittedSlot), 2u);
            }
        }
        suffix_length = (static_cast<u32>(exponent + 0x63) < 0xC7u) ? 4 : 5;
    }
    const s32 total = suffix_length + zeros_after + static_cast<s32>(has_sign) + emitted;
    s32 zero_pad = 0, space_after = 0;
    if (total < width) {
        const s32 pad = width - total;
        if (flags & kFlagZero) {
            zero_pad = pad;
        } else if (flags & kFlagLeft) {
            space_after = pad;
        } else if (pad != 0) {
            if (!p.emit_run(kSpaces16, pad)) return false;
        }
    }
    if (has_sign) {
        put8(game, p.at(kPrefix), sign);
        if (!p.emit(p.at(kPrefix), 1u)) return false;
    }
    if (zero_pad != 0 && !p.emit_run(kZeros16, zero_pad)) return false;
    if (emitted != 0 && !p.emit(p.at(kFloatDigits), static_cast<u32>(emitted))) return false;
    if (zeros_after != 0 && !p.emit_run(kZeros16, zeros_after)) return false;
    if (exponent_char != 0) {
        put8(game, p.at(kPrefix), static_cast<u32>(exponent_char));
        put(game, p.at(kExponentInt), static_cast<u32>(exponent));
        u32 sign_char = '+';
        if (exponent < 0) {
            put(game, p.at(kExponentInt), static_cast<u32>(-exponent));
            sign_char = '-';
        }
        put8(game, p.at(kPrefix + 1u), sign_char);
        const u32 hundreds = p.call(kDivideSmall, {p.at(kExponentInt), 100u});
        u32 at = p.at(kPrefix + 2u);
        if (hundreds != 0u) {
            put8(game, at, hundreds + '0');
            at = p.at(kPrefix + 3u);
        }
        const u32 tens = p.call(kDivideSmall, {p.at(kExponentInt), 10u});
        put8(game, at, tens + '0');
        put8(game, at + 1u, word(game, p.at(kExponentInt)) + '0');
        if (!p.emit(p.at(kPrefix), at + 2u - p.at(kPrefix))) return false;
    }
    if (space_after != 0 && !p.emit_run(kSpaces16, space_after)) return false;
    return true;
}

// The whole format; returns the count written, or -1.
static s32 format_stream_r2262(Game &game, Frame &frame, u32 stream, u32 format) {
    Printer_r2262 p{game, frame, stream};
    put(game, stream + kSearchFrom, format);
    put(game, stream + kWriteStart, format);
    put(game, stream + kCountField, 0u);
    for (;;) {
        const u32 found = p.call(guest::strchrnul, {word(game, stream + kSearchFrom), '%'});
        put(game, frame.at(kCursor), found);
        const u32 literal = word(game, stream + kWriteStart);
        if (found != literal && !p.emit(literal, found - literal)) return -1;
        const u32 percent = word(game, frame.at(kCursor));
        put(game, frame.at(kCursor), percent + 1u);
        if (s8_at(game, percent) != '%') return static_cast<s32>(word(game, stream + kCountField));
        if (s8_at(game, percent + 1u) == '%') {  // "%%": the second '%' starts the next literal
            put(game, stream + kWriteStart, percent + 1u);
            put(game, stream + kSearchFrom, percent + 2u);
            put(game, frame.at(kCursor), percent + 2u);
            continue;
        }
        put(game, stream + kSearchFrom, percent + 1u);

        // Flags.
        u32 flags = 0u;
        put(game, frame.at(kFlagsSlot), flags);
        u32 cursor = percent + 1u;
        s32 ch = s8_at(game, cursor);
        for (;;) {
            u32 bit = 0u;
            switch (ch) {
            case ' ': bit = kFlagSpace; break;
            case '#': bit = kFlagAlternate; break;
            case '+': bit = kFlagPlus; break;
            case '-': bit = kFlagLeft; break;
            case '0': bit = kFlagZero; break;
            default: break;
            }
            if (bit == 0u) break;
            flags |= bit;
            put(game, frame.at(kFlagsSlot), flags);
            ++cursor;
            put(game, frame.at(kCursor), cursor);
            ch = s8_at(game, cursor);
        }
        put(game, stream + kFlagsField, flags);

        // Width.
        s32 width = 0;
        if (static_cast<u32>(ch - '0') < 10u) {
            width = static_cast<s32>(p.call(kParseNumber, {frame.at(kCursor)}));
            cursor = word(game, frame.at(kCursor));
            ch = s8_at(game, cursor);
        } else if (ch == '*') {
            width = static_cast<s32>(p.virtual_call(kSlotGetInt, {stream}));
            if (width < 0) {
                width = -width;
                flags |= kFlagPlus;  // sic: the original sets 2, not 1
                put(game, frame.at(kFlagsSlot), flags);
            }
            cursor = word(game, frame.at(kCursor)) + 1u;
            put(game, frame.at(kCursor), cursor);
            ch = s8_at(game, cursor);
        }
        put(game, stream + kWidthField, static_cast<u32>(width));

        // Precision.
        s32 precision = -1;
        put(game, frame.at(kPrecisionSlot), 0xFFFFFFFFu);
        if (ch == '.') {
            const u32 dot = cursor;
            put(game, frame.at(kCursor), dot + 1u);
            const s32 next = s8_at(game, dot + 1u);
            if (static_cast<u32>(next - '0') < 10u || next == '*') {
                if (next == '*') {
                    put(game, frame.at(kCursor), dot + 2u);
                    precision = static_cast<s32>(p.virtual_call(kSlotGetInt, {stream}));
                } else {
                    precision = static_cast<s32>(p.call(kParseNumber, {frame.at(kCursor)}));
                }
                put(game, frame.at(kPrecisionSlot), static_cast<u32>(precision));
                if (precision < 0) {
                    precision = 0;
                    put(game, frame.at(kPrecisionSlot), 0u);
                }
            } else {
                precision = 0;
                put(game, frame.at(kPrecisionSlot), 0u);
            }
            cursor = word(game, frame.at(kCursor));
            ch = s8_at(game, cursor);
        }
        put(game, stream + kPrecisionField, static_cast<u32>(precision));

        // Length modifier: 0 none, 1 h, 2 l, 3 L or ll.
        u32 length_modifier = 0u;
        if (ch == 'L') {
            ++cursor;
            put(game, frame.at(kCursor), cursor);
            length_modifier = 3u;
            ch = s8_at(game, cursor);
        } else if (ch == 'h') {
            ++cursor;
            put(game, frame.at(kCursor), cursor);
            length_modifier = 1u;
            ch = s8_at(game, cursor);
        } else if (ch == 'l') {
            ++cursor;
            put(game, frame.at(kCursor), cursor);
            length_modifier = 2u;
            ch = s8_at(game, cursor);
            if (ch == 'l') {
                ++cursor;
                put(game, frame.at(kCursor), cursor);
                length_modifier = 3u;
                ch = s8_at(game, cursor);
            }
        }
        put(game, stream + kWriteStart, cursor + 1u);
        put(game, frame.at(kText), kEmptyStringChars);
        put(game, frame.at(kCursor), cursor + 1u);
        put(game, stream + kLengthField, length_modifier);

        bool ok = true;
        switch (ch) {
        case 'u':
            ok = convert_integer_r2262(p, ch, flags, width, precision, length_modifier, Base_r2262::Decimal, false, 0u, 0u);
            break;
        case 'c': {
            const u32 character = p.virtual_call(kSlotGetInt, {stream});
            put8(game, frame.at(kPrefix), character);
            ok = p.emit(frame.at(kPrefix), 1u);
            break;
        }
        case 'f':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            ok = convert_float_r2262(p, static_cast<u32>(ch), flags, width, precision);
            break;
        case 's':
            ok = convert_string_r2262(p, flags, width, precision);
            break;
        case 'o':
            ok = convert_integer_r2262(p, ch, flags, width, precision, length_modifier, Base_r2262::Octal, false,
                                     (flags & kFlagAlternate) ? 0x3001u : 0u, 0u);
            break;
        case 'p':
            flags |= kFlagAlternate;
            put(game, frame.at(kFlagsSlot), flags);
            ok = convert_integer_r2262(p, 'x', flags, width, precision, 0u, Base_r2262::Hex, false,
                                     (static_cast<u32>('x') << 16) | 0x3002u, 0u);
            break;
        case 'x':
        case 'X':
            ok = convert_integer_r2262(p, ch, flags, width, precision, length_modifier, Base_r2262::Hex, false,
                                     (flags & kFlagAlternate) ? ((static_cast<u32>(ch) << 16) | 0x3002u) : 0u, 0u);
            break;
        case 't':
            ok = convert_integer_r2262(p, ch, flags, width, precision, length_modifier, Base_r2262::Decimal, true, 0u,
                                     precision > 0 ? 1u : 0u);
            break;
        case 'd':
        case 'i':
            ok = convert_integer_r2262(p, ch, flags, width, precision, length_modifier, Base_r2262::Decimal, true, 0u, 0u);
            break;
        default:
            ok = p.virtual_call(kSlotPutChar, {stream, static_cast<u32>(ch)}) != 0xFFFFFFFFu;
            break;
        }
        const bool failed = !ok;
        p.release_string(frame.at(kText), frame.at(0u));
        if (failed) return -1;
    }
}

} // namespace

} // namespace st_08A9E8E8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A9E8E8;

// printf of the game's output stream: a0 = the stream object (its virtual methods supply the arguments and take the
// text; +4..+0x1C hold the printf state), a1 = the format. Returns the number of bytes written, -1 when a write failed.
GT_FUNCTION(0x08A9E8E8u, print_formatted, Word, (Game &game, u32 stream, Ptr<Object_08838DA8_1> format)) {
    Frame frame(game, 0x320u);
    // The prologue's register slots (s0-s7, fp, ra): later code reads these stack words.
    const Saved saved(game, frame,
                      {{16u, 0x2F0u}, {17u, 0x2F4u}, {18u, 0x2F8u}, {19u, 0x2FCu}, {20u, 0x300u},
                       {21u, 0x304u}, {22u, 0x308u}, {23u, 0x30Cu}, {30u, 0x310u}, {31u, 0x314u}});
    return static_cast<u32>(format_stream_r2262(game, frame, stream, format));
}

} // namespace gt::game
