// 0x08A9E8E8 (4324 bytes, 1081 instructions, frame 0x320): the printf of the game's output stream class.
// Written by hand from `tools/disasm` as structured C; verified by the synthetic gate (config/synth_corpus/08A9E8E8.txt).
//
// a0 is the stream object, a1 the format string. The object's virtual methods are the output sink and the
// argument source (slots in its vtable):
//   +0x08 int getInt()                      +0x0C long long getLong() -> v0:v1
//   +0x14 double getDouble() -> v0:v1       +0x18 void getString(std::string *out)
//   +0x1C int putChar(int)                  +0x24 int write(const char *, int)   (-1 = failure)
// and its fields are the printf state: +4 start of the literal text still to write, +8 where the next '%' is looked
// for, +0xC flags, +0x10 width, +0x14 precision, +0x18 length modifier (0 none, 1 h, 2 l, 3 L / ll), +0x1C the
// number of bytes written (the return value, or -1 when a write failed).
//
// Flags (the table at 0x08C8FAB0): '-' 1, '+' 2, '0' 4, ' ' 8, '#' 0x10 ('g' adds 0x40). Conversions (the table at
// 0x08C8FAF4): c s d i u o x X p t (t = decimal with `precision` implied decimals), e E f g G; any other character
// is passed to putChar. Width and precision may be '*' (a getInt call). Doubles are formatted without the FPU: the
// binary search in the table of powers of ten at 0x08C93D10 (633 doubles, 10^-324 .. 10^308) gives the decimal
// exponent, then digits are produced by integer division of the mantissa by the power's mantissa (0x08C3029C).
//
// The frame keeps what callees are handed the address of: the cursor (0x8), the std::string of the converted text
// (0xC), the temporary string of '%s' (0x4), the exponent's int (0x10), the 64-bit integer / double value (0x18),
// the working mantissa (0x20), the sign and prefix bytes (0x28), the float digits (0x38) and the integer digits
// (down from 0x2B1: the original takes strlen() of them, which reads the unwritten byte at 0x2B2, so the same
// frame addresses are kept).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A9E8E8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;

constexpr u32 kStrchrnul = 0x08B35ED0u;        // (text, ch): the first ch, or the terminator
constexpr u32 kStrlen = 0x08B35F60u;
constexpr u32 kParseNumber = 0x08A9E880u;      // (const char **cursor): the decimal number there, cursor advanced
constexpr u32 kDecimalDigits = 0x08B29070u;    // (lo, hi): floor(log10(value)) of a 64-bit integer
constexpr u32 kDigitOfMantissa = 0x08C3029Cu;  // (u64 *value, ., lo, hi): quotient 0..15, *value = remainder
constexpr u32 kDivideSmall = 0x08C303C4u;      // (int *value, divisor): quotient, *value = remainder
constexpr u32 kStringAssignText = 0x08B8A4C0u; // std::string::assign(const char *, size_t)
constexpr u32 kStringAssign = 0x08B855E0u;     // std::string::operator=
constexpr u32 kExchangeAndAdd = 0x08B60804u;   // __exchange_and_add(int *, int)
constexpr u32 kStringRepDestroy = 0x08B8542Cu; // _Rep::_M_destroy(rep *, const allocator &)
constexpr u32 kStringUnshare = 0x08B88FF8u;    // std::string::_M_leak

constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kEmptyStringChars = 0x08D74FDCu;
constexpr u32 kZeros16 = 0x08C8FA70u;          // "0000000000000000"
constexpr u32 kSpaces16 = 0x08C8FA80u;         // sixteen spaces
constexpr u32 kDigitsLower = 0x08C8FA90u;      // "0123456789abcdef"
constexpr u32 kDigitsUpper = 0x08C8FAA0u;      // "0123456789ABCDEF"
constexpr u32 kPowersOfTen = 0x08C93940u;      // 64-bit 10^0 .. 10^18
constexpr u32 kPowerDoubles = 0x08C93D10u;     // the doubles 10^-324 .. 10^308 (entry 0x144 is 1.0)

// The stream object's fields and virtual slots.
constexpr u32 kWriteStart = 0x4u, kSearchFrom = 0x8u, kFlagsField = 0xCu, kWidthField = 0x10u, kPrecisionField = 0x14u,
              kLengthField = 0x18u, kCountField = 0x1Cu;
constexpr u32 kSlotGetInt = 0x8u, kSlotGetLong = 0xCu, kSlotGetDouble = 0x14u, kSlotGetString = 0x18u,
              kSlotPutChar = 0x1Cu, kSlotWrite = 0x24u;

// Frame slots.
constexpr u32 kCursor = 0x8u, kText = 0xCu, kTemporary = 0x4u, kExponentInt = 0x10u, kValue = 0x18u, kMantissa = 0x20u,
              kPrefix = 0x28u, kFloatDigits = 0x38u, kIntegerEnd = 0x2B2u;

// The original keeps these conversion locals in its frame (the integer text is measured with strlen, which runs on
// into them): the sign byte, the characters of the float text, the point position, the decimal exponent, the exponent
// character, the prefix word, the trailing pad, the precision and the flags.
constexpr u32 kSignSlot = 0x2C0u, kEmittedSlot = 0x2C4u, kPointSlot = 0x2C8u, kExponentSlot = 0x2CCu,
              kExponentCharSlot = 0x2D0u, kPrefixWordSlot = 0x2D4u, kTrailingSlot = 0x2D8u, kPrecisionSlot = 0x2DCu,
              kFlagsSlot = 0x2E0u;

constexpr u32 kFlagLeft = 1u, kFlagPlus = 2u, kFlagZero = 4u, kFlagSpace = 8u, kFlagAlternate = 0x10u, kFlagGeneral = 0x40u;

s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

struct Printer {
    Runtime &rt;
    AllegrexContext &ctx;
    GuestFrame &frame;
    u32 stream;

    u32 at(u32 offset) const { return frame.at(offset); }

    // A plain call: v0 is the callee's, as after the `jal`.
    u32 call(u32 target, std::initializer_list<u32> arguments) {
        ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
        return ctx.gpr[2];
    }

    // `lw v1, 0(s2); lw v0, slot(v1); jalr v0`: the callee starts with v0 = its own address, v1 = the vtable.
    u32 virtual_call(u32 slot, std::initializer_list<u32> arguments) {
        const u32 vtable = word(rt, stream);
        ctx.gpr[3] = vtable;
        return call_indirect(rt, ctx, word(rt, vtable + slot), arguments);
    }

    // getLong: the pair in v0:v1.
    GuestResult virtual_call_pair(u32 slot) {
        const u32 vtable = word(rt, stream);
        ctx.gpr[3] = vtable;
        return call_indirect(rt, ctx, word(rt, vtable + slot), {stream}, {});
    }

    // getDouble goes through `lw a1, 0x14(v0)` with v0 = the vtable and v1 = 0x20 (the sign character set up just
    // before): a callee that leaves v1 alone returns that as the high word.
    GuestResult get_double() {
        const u32 vtable = word(rt, stream);
        const u32 target = word(rt, vtable + kSlotGetDouble);
        ctx.gpr[2] = vtable;
        ctx.gpr[3] = 0x20u;
        ctx.gpr[5] = target;
        const GuestResult result = call_guest(rt, ctx, target, {stream}, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
        return result;
    }

    // write(buffer, length) through slot 0x24; false when the sink answered -1, else the count grows.
    bool emit(u32 buffer, u32 length) {
        const u32 written = virtual_call(kSlotWrite, {stream, buffer, length});
        if (written == 0xFFFFFFFFu) return false;
        put(rt, stream + kCountField, written + word(rt, stream + kCountField));
        return true;
    }

    // `text` repeated in chunks of 16 until `total` is written; the caller checked total != 0 (a negative total
    // is one call with that length, as in the original).
    bool emit_run(u32 text, s32 total) {
        do {
            const s32 chunk = std::min<s32>(total, 16);
            if (!emit(text, static_cast<u32>(chunk))) return false;
            total -= chunk;
        } while (total != 0);
        return true;
    }

    // The std::string at frame 0xC is dropped: the count of the shared rep goes down and the last owner destroys it.
    void release_text() {
        const u32 chars = word(rt, at(kText));
        const u32 rep = chars - 0xCu;
        if (rep == kEmptyStringRep) return;
        if (static_cast<s32>(call(kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu})) > 0) return;
        (void)call(kStringRepDestroy, {rep, at(0u)});
    }
};

// What every conversion hands the common writer.
struct Field {
    u32 sign = 0;          // s7: the sign byte, 0 for none
    u32 prefix_word = 0;   // 2D4: count in the low byte, the prefix characters above it
    s32 length = 0;        // s4: the characters of the text string to write
    s32 zeros = 0;         // s5: zeros between the prefix and the text
};

// 0x08A9F044..0x08A9F238: pad, then sign and prefix, zeros, the text from the string at frame 0xC, trailing pad.
bool emit_field(Printer &p, u32 flags, s32 width, Field field) {
    Runtime &rt = p.rt;
    const u32 prefix_count = field.prefix_word & 0xFFu;
    const s32 total = field.length + (field.zeros + (static_cast<s32>(field.sign != 0u) + static_cast<s32>(prefix_count)));
    s32 trailing = 0;
    put(rt, p.at(kTrailingSlot), 0u);
    if (total < width) {
        const s32 pad = width - total;
        if (flags & kFlagZero) {
            field.zeros += pad;
        } else {
            put(rt, p.at(kTrailingSlot), static_cast<u32>(pad));
            if (flags & kFlagLeft) {
                trailing = pad;
            } else if (pad != 0) {
                if (!p.emit_run(kSpaces16, pad)) return false;
                put(rt, p.at(kTrailingSlot), 0u);
            } else {
                put(rt, p.at(kTrailingSlot), 0u);
            }
        }
    }
    u32 count = 0u;
    if (field.sign != 0u) { put_byte(rt, p.at(kPrefix), field.sign); count = 1u; }
    if (prefix_count != 0u) {
        put_byte(rt, p.at(kPrefix) + count, field.prefix_word >> 8);
        ++count;
        if (prefix_count - 1u != 0u) {
            put_byte(rt, p.at(kPrefix) + count, field.prefix_word >> 16);
            ++count;
        }
    }
    if (!p.emit(p.at(kPrefix), count)) return false;
    if (field.zeros != 0 && !p.emit_run(kZeros16, field.zeros)) return false;
    if (field.length != 0) {
        const u32 target = word(rt, word(rt, p.stream) + kSlotWrite);  // read before the string is unshared
        u32 chars = word(rt, p.at(kText));
        if (static_cast<s32>(word(rt, chars - 4u)) >= 0) {
            (void)p.call(kStringUnshare, {p.at(kText)});
            chars = word(rt, p.at(kText));
        }
        p.ctx.gpr[2] = target;
        p.ctx.gpr[2] = call_indirect(rt, p.ctx, target, {p.stream, chars, static_cast<u32>(field.length)});
        const u32 written = p.ctx.gpr[2];
        if (written == 0xFFFFFFFFu) return false;
        put(rt, p.stream + kCountField, written + word(rt, p.stream + kCountField));
    }
    if (trailing != 0 && !p.emit_run(kSpaces16, trailing)) return false;
    return true;
}

enum class Base { Octal = 0, Decimal = 1, Hex = 2 };

// 0x08A9ED94..0x08A9F034 (d i u t o x X p): fetch the integer by the length modifier, convert, copy to the string.
// `sign_marker` is true for the signed conversions; `point_digits` is 1 for 't' with a precision.
bool convert_integer(Printer &p, u32 ch, u32 flags, s32 width, s32 precision, u32 length_modifier, Base base,
                     bool sign_marker, u32 prefix_word, u32 point_digits) {
    Runtime &rt = p.rt;
    put(rt, p.at(kPrefixWordSlot), prefix_word);
    u32 low = 0u, high_register = 0u;  // a2:a3, the registers the sign test reads
    if (length_modifier == 0u) {
        low = p.virtual_call(kSlotGetInt, {p.stream});
        high_register = static_cast<u32>(static_cast<s32>(low) >> 31);
        put(rt, p.at(kValue), low);
        put(rt, p.at(kValue + 4u), 0u);
    } else if (length_modifier - 2u < 2u) {
        const GuestResult pair = p.virtual_call_pair(kSlotGetLong);
        p.ctx.gpr[2] = pair.v0;
        p.ctx.gpr[3] = pair.v1;
        low = pair.v0;
        high_register = pair.v1;
        put(rt, p.at(kValue), pair.v0);
        put(rt, p.at(kValue + 4u), pair.v1);
    } else {  // length_modifier == 1: 'h'
        low = p.virtual_call(kSlotGetInt, {p.stream});
        high_register = static_cast<u32>(static_cast<s32>(low) >> 31);
        put(rt, p.at(kValue), low & 0xFFFFu);
        put(rt, p.at(kValue + 4u), 0u);
    }
    Field field;
    field.prefix_word = prefix_word;
    if (sign_marker) {
        field.sign = (flags & kFlagSpace) ? 0x20u : 0u;
        if (flags & kFlagPlus) field.sign = 0x2Bu;
        if (static_cast<s32>(high_register) < 0) {
            const u32 negated_low = 0u - low;
            const u32 negated_high = 0u - high_register - (negated_low != 0u ? 1u : 0u);
            put(rt, p.at(kValue), negated_low);
            put(rt, p.at(kValue + 4u), negated_high);
            field.sign = 0x2Du;
        }
    }

    u32 digits = 0u;  // s4
    if (base == Base::Decimal) {
        const u32 value_low = word(rt, p.at(kValue)), value_high = word(rt, p.at(kValue + 4u));
        digits = p.call(kDecimalDigits, {value_low, value_high}) + 1u;
        u32 point = 0u;  // 2C8: where the decimal point goes
        put(rt, p.at(kPointSlot), 0u);
        if (point_digits != 0u) {
            point = p.at(kIntegerEnd) - static_cast<u32>(precision) - 1u;
            if (!(precision < static_cast<s32>(digits))) digits = static_cast<u32>(precision) + 1u;
            precision = -1;
            put(rt, p.at(kPointSlot), point);
            put(rt, p.at(kPrecisionSlot), 0xFFFFFFFFu);
            digits += 1u;
        }
        const s32 count = static_cast<s32>(digits) - static_cast<s32>(point_digits);  // s5
        if (count - 1 >= 0) {
            u32 cursor = p.at(kIntegerEnd) - digits;
            u32 entry = kPowersOfTen + static_cast<u32>(count - 1) * 8u;
            s32 done = 0;
            do {
                const u32 digit = p.call(kDigitOfMantissa, {p.at(kValue), 0u, word(rt, entry), word(rt, entry + 4u)});
                if (point == cursor) {
                    put_byte(rt, cursor, '.');
                    ++cursor;
                }
                ++done;
                put_byte(rt, cursor, digit + '0');
                entry -= 8u;
                ++cursor;
            } while (count != done);
        }
    } else {
        const u32 table = (base == Base::Hex && ch == 'X') ? kDigitsUpper : kDigitsLower;
        const u32 shift = base == Base::Octal ? 3u : 4u;
        const u32 mask = base == Base::Octal ? 7u : 0xFu;
        u64 value = static_cast<u64>(word(rt, p.at(kValue))) | (static_cast<u64>(word(rt, p.at(kValue + 4u))) << 32);
        const u32 end = p.at(kIntegerEnd) - 1u;
        u32 out = end;
        do {
            put_byte(rt, out, static_cast<u32>(signed_byte(rt, table + (static_cast<u32>(value) & mask))));
            --out;
            value >>= shift;
            put(rt, p.at(kValue), static_cast<u32>(value));
            put(rt, p.at(kValue + 4u), static_cast<u32>(value >> 32));
        } while (value != 0u);
        digits = end - out;
    }
    // The text goes to the std::string through strlen of the bytes just written (the original's, not `digits`).
    const u32 start = p.at(kIntegerEnd) - digits;
    const u32 length = p.call(kStrlen, {start});
    (void)p.call(kStringAssignText, {p.at(kText), start, length});
    field.length = static_cast<s32>(digits);
    field.zeros = static_cast<s32>(digits) < precision ? precision - static_cast<s32>(digits) : 0;
    return emit_field(p, flags, width, field);
}

// '%s' (0x08A9EC58): the string the stream's getString slot returns, cut to the precision.
bool convert_string(Printer &p, u32 flags, s32 width, s32 precision) {
    Runtime &rt = p.rt;
    const u32 temporary = p.at(kTemporary);
    {
        const u32 vtable = word(rt, p.stream);
        const u32 target = word(rt, vtable + kSlotGetString);
        p.ctx.gpr[2] = vtable;
        p.ctx.gpr[3] = target;
        const GuestResult result = call_guest(rt, p.ctx, target, {temporary, p.stream}, {});
        p.ctx.gpr[2] = result.v0;
        p.ctx.gpr[3] = result.v1;
    }
    (void)p.call(kStringAssign, {p.at(kText), temporary});
    {
        const u32 chars = word(rt, temporary);
        const u32 rep = chars - 0xCu;
        if (rep != kEmptyStringRep) {
            if (!(static_cast<s32>(p.call(kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu})) > 0))
                (void)p.call(kStringRepDestroy, {rep, p.at(1u)});
        }
    }
    const u32 chars = word(rt, p.at(kText));
    s32 length = static_cast<s32>(word(rt, chars - 0xCu));
    if (precision >= 0 && precision < length) length = precision;
    put(rt, p.at(kPrefixWordSlot), 0u);
    Field field;
    field.length = length;
    return emit_field(p, flags, width, field);
}

// e E f g G (0x08A9F240..0x08A9F900): the double through the table of powers of ten.
bool convert_float(Printer &p, u32 ch, u32 flags, s32 width, s32 precision) {
    Runtime &rt = p.rt;
    s32 exponent_char;  // 2D0: 'e'/'E' for exponent notation, 0 for fixed, -1 while 'g' has to choose
    if (ch == 'f') {
        exponent_char = 0;
        if (precision < 0) precision = 6;
    } else if (ch == 'e' || ch == 'E') {
        exponent_char = static_cast<s32>(ch);
        if (precision < 0) precision = 6;
    } else {  // g, G
        flags |= kFlagGeneral;
        exponent_char = -1;
        if (!(precision > 0)) precision = 6;
    }
    put(rt, p.at(kFlagsSlot), flags);
    put(rt, p.at(kExponentCharSlot), static_cast<u32>(exponent_char));
    put(rt, p.at(kPrecisionSlot), static_cast<u32>(precision));
    u32 sign = 0x20u;  // 2C0
    put(rt, p.at(kSignSlot), sign);
    const GuestResult value = p.get_double();
    if (!(flags & kFlagSpace)) sign = 0u;
    if (flags & kFlagPlus) sign = 0x2Bu;
    put(rt, p.at(kSignSlot), sign);
    const u32 low = value.v0;
    u32 high = value.v1;
    put(rt, p.at(kValue), low);
    put(rt, p.at(kValue + 4u), high);
    if (static_cast<s32>(high) < 0) {
        high &= 0x7FFFFFFFu;
        put(rt, p.at(kValue + 4u), high);  // the low word is unchanged
        sign = 0x2Du;
        put(rt, p.at(kSignSlot), sign);
    }
    const u32 value_low = word(rt, p.at(kValue)), value_high = word(rt, p.at(kValue + 4u));

    // The largest table entry not above the value: its index - 0x144 is the decimal exponent.
    s32 exponent = 0;  // 2CC
    put(rt, p.at(kExponentSlot), 0u);
    if ((value_low | value_high) != 0u) {
        s32 lo = 0, hi = 0x279;
        for (;;) {
            const s32 mid = (lo + hi) >> 1;
            const u32 entry_low = word(rt, kPowerDoubles + static_cast<u32>(mid) * 8u);
            const u32 entry_high = word(rt, kPowerDoubles + static_cast<u32>(mid) * 8u + 4u);
            if (entry_low == value_low && entry_high == value_high) { exponent = mid - 0x144; break; }
            if (lo == mid) { exponent = lo - 0x144; break; }
            if (value_high < entry_high) hi = mid;
            else if (value_high != entry_high) lo = mid;
            else if (value_low < entry_low) hi = mid;
            else lo = mid;
        }
    }
    put(rt, p.at(kExponentSlot), static_cast<u32>(exponent));
    if (exponent_char < 0) {  // 'g': exponent notation when the exponent is below -4 or not below the precision
        if (exponent < -4) {
            exponent_char = static_cast<s32>(ch) - 2;
        } else {
            exponent_char = 0;
            if (!(exponent < precision)) exponent_char = static_cast<s32>(ch) - 2;
        }
        put(rt, p.at(kExponentCharSlot), static_cast<u32>(exponent_char));
    }

    s32 digit_count = precision + 1;  // s6
    s32 point_at = 1;                 // s7: digits before the decimal point
    s32 table_index = exponent + 0x144;
    if (exponent_char == 0) {
        point_at = exponent + 1;
        if (!(exponent >= 0)) {
            exponent = 0;
            put(rt, p.at(kExponentSlot), 0u);
            point_at = 1;
            table_index = 0x144;
        }
        digit_count += exponent;
    }
    // The mantissa of the value with its implicit bit (denormals have none).
    s32 value_exponent = static_cast<s32>((value_high >> 20) & 0x7FFu);  // s0
    u32 mantissa_high = value_high & 0xFFFFFu;
    if (value_exponent != 0) mantissa_high |= 0x100000u;
    digit_count = std::min(digit_count, table_index);
    put(rt, p.at(kMantissa), value_low);
    put(rt, p.at(kMantissa + 4u), mantissa_high);
    s32 emitted = 0;  // 2C4: characters of the digit buffer to write
    put(rt, p.at(kEmittedSlot), 0u);
    if (digit_count > 0) {
        u32 entry = kPowerDoubles + static_cast<u32>(table_index) * 8u;
        s32 out = 0, done = 0;
        do {
            const u32 power_low = word(rt, entry), power_high = word(rt, entry + 4u);
            const s32 power_exponent = static_cast<s32>((power_high >> 20) & 0x7FFu);
            u32 power_mantissa_high = power_high & 0xFFFFFu;
            if (power_exponent != 0) power_mantissa_high |= 0x100000u;
            const s32 shift = value_exponent - power_exponent;
            u32 digit = 0u;
            s32 digit_signed = 0;
            if (shift >= 0) {
                u64 mantissa = static_cast<u64>(word(rt, p.at(kMantissa))) | (static_cast<u64>(word(rt, p.at(kMantissa + 4u))) << 32);
                mantissa <<= (static_cast<u32>(shift) & 63u);
                value_exponent = power_exponent;
                put(rt, p.at(kMantissa), static_cast<u32>(mantissa));
                put(rt, p.at(kMantissa + 4u), static_cast<u32>(mantissa >> 32));
                digit = p.call(kDigitOfMantissa, {p.at(kMantissa), 0u, power_low, power_mantissa_high});
                digit_signed = static_cast<std::int8_t>(digit);
                u32 rest_low = word(rt, p.at(kMantissa)), rest_high = word(rt, p.at(kMantissa + 4u));
                if ((rest_low | rest_high) != 0u && !(0xFFFFFu < rest_high)) {
                    do {  // shift the remainder up until its high word is above 0xFFFFF
                        rest_high = (rest_high << 1) | (rest_low >> 31);
                        rest_low <<= 1;
                        --value_exponent;
                    } while (!(0xFFFFFu < rest_high));
                    put(rt, p.at(kMantissa), rest_low);
                    put(rt, p.at(kMantissa + 4u), rest_high);
                }
            }
            if (out == point_at) {
                put_byte(rt, p.at(kFloatDigits) + static_cast<u32>(point_at), '.');
                out = point_at + 1;
                emitted = point_at;
                put(rt, p.at(kEmittedSlot), static_cast<u32>(emitted));
            }
            put_byte(rt, p.at(kFloatDigits) + static_cast<u32>(out), static_cast<u32>(digit_signed) + '0');
            ++out;
            ++done;
            if (digit != 0u) emitted = out;
            put(rt, p.at(kEmittedSlot), static_cast<u32>(emitted));
            entry -= 8u;
        } while (digit_count != done);
    }

    const bool has_sign = sign != 0u;
    s32 zeros_after;      // s4
    s32 suffix_length = 0;  // a0
    if (exponent_char == 0) {
        if (precision != 0 || (flags & kFlagAlternate)) {
            if (point_at == emitted) emitted += 1;
        }
        put(rt, p.at(kEmittedSlot), static_cast<u32>(emitted));
        zeros_after = precision + exponent + 2 - emitted;
    } else {
        zeros_after = precision + 2 - emitted;
        if (flags & kFlagGeneral) {
            zeros_after = 0;
            if ((flags & kFlagAlternate) && emitted == 1) {
                emitted = 2;
                put(rt, p.at(kEmittedSlot), 2u);
            }
        }
        suffix_length = (static_cast<u32>(exponent + 0x63) < 0xC7u) ? 4 : 5;
    }
    const s32 total = suffix_length + zeros_after + static_cast<s32>(has_sign) + emitted;
    s32 zero_pad = 0, space_after = 0;  // s0, s7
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
        put_byte(rt, p.at(kPrefix), sign);
        if (!p.emit(p.at(kPrefix), 1u)) return false;
    }
    if (zero_pad != 0 && !p.emit_run(kZeros16, zero_pad)) return false;
    if (emitted != 0 && !p.emit(p.at(kFloatDigits), static_cast<u32>(emitted))) return false;
    if (zeros_after != 0 && !p.emit_run(kZeros16, zeros_after)) return false;
    if (exponent_char != 0) {
        put_byte(rt, p.at(kPrefix), static_cast<u32>(exponent_char));
        put(rt, p.at(kExponentInt), static_cast<u32>(exponent));
        u32 sign_char = '+';
        if (exponent < 0) {
            put(rt, p.at(kExponentInt), static_cast<u32>(-exponent));
            sign_char = '-';
        }
        put_byte(rt, p.at(kPrefix + 1u), sign_char);
        const u32 hundreds = p.call(kDivideSmall, {p.at(kExponentInt), 100u});
        u32 at = p.at(kPrefix + 2u);
        if (hundreds != 0u) {
            put_byte(rt, at, hundreds + '0');
            at = p.at(kPrefix + 3u);
        }
        const u32 tens = p.call(kDivideSmall, {p.at(kExponentInt), 10u});
        put_byte(rt, at, tens + '0');
        put_byte(rt, at + 1u, word(rt, p.at(kExponentInt)) + '0');
        if (!p.emit(p.at(kPrefix), at + 2u - p.at(kPrefix))) return false;
    }
    if (space_after != 0 && !p.emit_run(kSpaces16, space_after)) return false;
    return true;
}

// The body of the original, up to the epilogue; returns v0 (the count written, or -1).
s32 format_stream(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 stream, u32 format) {
    Printer p{rt, ctx, frame, stream};
    put(rt, stream + kSearchFrom, format);
    put(rt, stream + kWriteStart, format);
    put(rt, stream + kCountField, 0u);
    for (;;) {
        const u32 found = p.call(kStrchrnul, {word(rt, stream + kSearchFrom), '%'});
        put(rt, frame.at(kCursor), found);
        const u32 literal = word(rt, stream + kWriteStart);
        if (found != literal && !p.emit(literal, found - literal)) return -1;
        const u32 percent = word(rt, frame.at(kCursor));
        put(rt, frame.at(kCursor), percent + 1u);
        if (signed_byte(rt, percent) != '%') return static_cast<s32>(word(rt, stream + kCountField));
        if (signed_byte(rt, percent + 1u) == '%') {  // "%%": the second '%' starts the next literal
            put(rt, stream + kWriteStart, percent + 1u);
            put(rt, stream + kSearchFrom, percent + 2u);
            put(rt, frame.at(kCursor), percent + 2u);
            continue;
        }
        put(rt, stream + kSearchFrom, percent + 1u);

        // Flags.
        u32 flags = 0u;
        put(rt, frame.at(kFlagsSlot), 0u);
        u32 cursor = percent + 1u;
        s32 ch = signed_byte(rt, cursor);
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
            put(rt, frame.at(kFlagsSlot), flags);
            ++cursor;
            put(rt, frame.at(kCursor), cursor);
            ch = signed_byte(rt, cursor);
        }
        put(rt, stream + kFlagsField, flags);

        // Width.
        s32 width = 0;
        if (static_cast<u32>(ch - '0') < 10u) {
            width = static_cast<s32>(p.call(kParseNumber, {frame.at(kCursor)}));
            cursor = word(rt, frame.at(kCursor));
            ch = signed_byte(rt, cursor);
        } else if (ch == '*') {
            width = static_cast<s32>(p.virtual_call(kSlotGetInt, {stream}));
            if (width < 0) {
                width = -width;
                flags |= kFlagPlus;  // sic: the original sets 2, not 1
                put(rt, frame.at(kFlagsSlot), flags);
            }
            cursor = word(rt, frame.at(kCursor)) + 1u;
            put(rt, frame.at(kCursor), cursor);
            ch = signed_byte(rt, cursor);
        }
        put(rt, stream + kWidthField, static_cast<u32>(width));

        // Precision.
        s32 precision = -1;
        put(rt, frame.at(kPrecisionSlot), 0xFFFFFFFFu);
        if (ch == '.') {
            const u32 dot = cursor;
            put(rt, frame.at(kCursor), dot + 1u);
            const s32 next = signed_byte(rt, dot + 1u);
            bool check_sign = true;
            if (static_cast<u32>(next - '0') < 10u) {
                precision = static_cast<s32>(p.call(kParseNumber, {frame.at(kCursor)}));
            } else if (next == '*') {
                put(rt, frame.at(kCursor), dot + 2u);
                precision = static_cast<s32>(p.virtual_call(kSlotGetInt, {stream}));
            } else {
                precision = 0;
                check_sign = false;
            }
            if (check_sign && precision < 0) precision = 0;
            cursor = word(rt, frame.at(kCursor));
            ch = signed_byte(rt, cursor);
        }
        put(rt, frame.at(kPrecisionSlot), static_cast<u32>(precision));
        put(rt, stream + kPrecisionField, static_cast<u32>(precision));

        // Length modifier: 0 none, 1 h, 2 l, 3 L or ll.
        u32 length_modifier = 0u;
        if (ch == 'L') {
            ++cursor;
            put(rt, frame.at(kCursor), cursor);
            length_modifier = 3u;
            ch = signed_byte(rt, cursor);
        } else if (ch == 'h') {
            ++cursor;
            put(rt, frame.at(kCursor), cursor);
            length_modifier = 1u;
            ch = signed_byte(rt, cursor);
        } else if (ch == 'l') {
            ++cursor;
            put(rt, frame.at(kCursor), cursor);
            length_modifier = 2u;
            ch = signed_byte(rt, cursor);
            if (ch == 'l') {
                ++cursor;
                put(rt, frame.at(kCursor), cursor);
                length_modifier = 3u;
                ch = signed_byte(rt, cursor);
            }
        }
        put(rt, stream + kWriteStart, cursor + 1u);
        put(rt, frame.at(kText), kEmptyStringChars);
        put(rt, frame.at(kCursor), cursor + 1u);
        put(rt, stream + kLengthField, length_modifier);

        bool ok = true;
        switch (ch) {
        case 'u':
            ok = convert_integer(p, ch, flags, width, precision, length_modifier, Base::Decimal, false, 0u, 0u);
            break;
        case 'c': {
            const u32 character = p.virtual_call(kSlotGetInt, {stream});
            put_byte(rt, frame.at(kPrefix), character);
            ok = p.emit(frame.at(kPrefix), 1u);
            break;
        }
        case 'f':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            ok = convert_float(p, static_cast<u32>(ch), flags, width, precision);
            break;
        case 's':
            ok = convert_string(p, flags, width, precision);
            break;
        case 'o':
            ok = convert_integer(p, ch, flags, width, precision, length_modifier, Base::Octal, false,
                                 (flags & kFlagAlternate) ? 0x3001u : 0u, 0u);
            break;
        case 'p':
            flags |= kFlagAlternate;
            put(rt, frame.at(kFlagsSlot), flags);
            ok = convert_integer(p, 'x', flags, width, precision, 0u, Base::Hex, false,
                                 (static_cast<u32>('x') << 16) | 0x3002u, 0u);
            break;
        case 'x':
        case 'X':
            ok = convert_integer(p, ch, flags, width, precision, length_modifier, Base::Hex, false,
                                 (flags & kFlagAlternate) ? ((static_cast<u32>(ch) << 16) | 0x3002u) : 0u, 0u);
            break;
        case 't':
            ok = convert_integer(p, ch, flags, width, precision, length_modifier, Base::Decimal, true, 0u,
                                 precision > 0 ? 1u : 0u);
            break;
        case 'd':
        case 'i':
            ok = convert_integer(p, ch, flags, width, precision, length_modifier, Base::Decimal, true, 0u, 0u);
            break;
        default:
            ok = p.virtual_call(kSlotPutChar, {stream, static_cast<u32>(ch)}) != 0xFFFFFFFFu;
            break;
        }
        const bool failed = !ok;
        p.release_text();
        if (failed) return -1;
    }
}

void func_08A9E8E8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x320u);
    // The prologue's saves, reloaded by the epilogue.
    put(rt, frame.at(0x2F8u), ctx.gpr[18]);
    put(rt, frame.at(0x314u), ctx.gpr[31]);
    put(rt, frame.at(0x310u), ctx.gpr[30]);
    put(rt, frame.at(0x30Cu), ctx.gpr[23]);
    put(rt, frame.at(0x308u), ctx.gpr[22]);
    put(rt, frame.at(0x304u), ctx.gpr[21]);
    put(rt, frame.at(0x300u), ctx.gpr[20]);
    put(rt, frame.at(0x2FCu), ctx.gpr[19]);
    put(rt, frame.at(0x2F4u), ctx.gpr[17]);
    put(rt, frame.at(0x2F0u), ctx.gpr[16]);
    const s32 result = format_stream(rt, ctx, frame, ctx.gpr[4], ctx.gpr[5]);
    ctx.gpr[2] = static_cast<u32>(result);
    ctx.gpr[31] = word(rt, frame.at(0x314u));
    ctx.gpr[30] = word(rt, frame.at(0x310u));
    ctx.gpr[23] = word(rt, frame.at(0x30Cu));
    ctx.gpr[22] = word(rt, frame.at(0x308u));
    ctx.gpr[21] = word(rt, frame.at(0x304u));
    ctx.gpr[20] = word(rt, frame.at(0x300u));
    ctx.gpr[19] = word(rt, frame.at(0x2FCu));
    ctx.gpr[18] = word(rt, frame.at(0x2F8u));
    ctx.gpr[17] = word(rt, frame.at(0x2F4u));
    ctx.gpr[16] = word(rt, frame.at(0x2F0u));
}

} // namespace
} // namespace big_08A9E8E8
} // namespace gt::game

#define BIG08A9E8E8(address, name, kind) GT_DECOMP(address, gt::game::big_08A9E8E8::name, gt::ReturnKind::kind)
BIG08A9E8E8(0x08A9E8E8u, func_08A9E8E8, Word);
