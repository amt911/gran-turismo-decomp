// Batch 347 — 0x08A9E8E8 (4324 B, 1081 instructions): the game's own printf engine. It walks a format string and
// fetches its arguments through the *sink* object in a0 instead of a va_list, writes every run of output through the
// sink and keeps the running count in the sink. Only caller: 0x08AB37F0 (src/game/unsorted/hot_leaves.cpp), which
// builds the sink with 0x08AB3560 and passes the format held at +0x14 of a record; it ignores the return value.
//
// Signature: func_08A9E8E8(sink *self, const char *format) -> characters written, -1 when a write fails.
// The sink (every field proven by this function's own stores; the constructor at 0x08AB3560 writes +0x20..+0x2C):
//   +0x00 vtable   +0x04 run start (the first byte of the literal run still to be written)
//   +0x08 cursor   +0x0C flags    +0x10 width   +0x14 precision   +0x18 length modifier
//   +0x1C running count of characters written
// The vtable (0x08CD5768; each slot's behaviour read in its own listing):
//   +0x08 next int argument (sets a1 itself from +0x2C)      +0x0C next s64 argument (v0 = low, v1 = high)
//   +0x14 next double argument (v0/v1 = the bit pattern)     +0x18 build the next string argument (a0 = object, a1 = self)
//   +0x1C "unread" the conversion letter (word(self+4) = word(self+8); returns 0)
//   +0x24 write(self, data, length) -> count written, or -1
//
// Flags (a 17-entry jump table at 0x08C8FAB0 for ' '..'0'): '-' 0x01 left justify, '+' 0x02 force a sign, '0' 0x04 zero
// pad, ' ' 0x08 space for a sign, '#' 0x10 alternate form; 0x40 is set by 'g'/'G' and read by the float epilogue.
// Conversion table at 0x08C8FAF4, 52 entries from 'E': e/E scientific, f fixed (F is NOT in the table: it prints as
// itself), g/G the '-'4..precision choice, c, s, d/i, u, o, x/X, p (x with '#'), t (decimal with a decimal point), and
// the default for everything else. Quirks reproduced on purpose: an unknown conversion letter is printed as literal
// text (slot 0x1C pulls the run start back to it) and is not counted; %c ignores width and precision; %g prints
// precision+1 significant digits and trims the trailing zeros, and with '#' it keeps a lone decimal point; the digit
// buffers are the frame's own (0x38 upward for the float digits, 0x2B1 downward for the integer digits, so the two
// meet exactly at 0x2B2).
//
// Paths the synthetic cases cannot reach (read against the asm by hand): every one that gets past a vtable call, since a
// synthetic sink has no answering vtable. The shallow path (format string ends before any '%') is comparable. Shapes in
// config/synth_shapes.txt: only one register can be described, and this function needs a0 = a sink with a live vtable
// and a1 = a valid format, so the shape gives the sink its vtable word and the format stays arena data.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_347 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Read at their runtime addresses (the ELF's relocation-resolved lui/addiu pairs).
constexpr u32 kEmptyStringCell = 0x08D74FD0u;    // the shared empty std::string's rep; its data pointer is +0xC
constexpr u32 kPowersOfTen64 = 0x08C93940u;      // 8-byte 10^k, k = 0, 1, ... (the decimal digit loop divides by these)
constexpr u32 kPowersOfTenDouble = 0x08C93D10u;  // 8-byte IEEE-754 bit patterns of 10^k, k = -324 at index 0
constexpr u32 kHexDigitsLower = 0x08C8FA90u;     // "0123456789abcdef"
constexpr u32 kHexDigitsUpper = 0x08C8FAA0u;     // "0123456789ABCDEF"
constexpr u32 kZeroFill = 0x08C8FA70u;           // 16 '0'
constexpr u32 kSpaceFill = 0x08C8FA80u;          // 16 ' '

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A `lw v1, slot(vtable); jalr v1` call: the slot's target is the callee's own entry v0, and its v0 / v1 / f0 are what
// the next instruction sees.
GuestResult call_slot(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_indirect(rt, ctx, target, arguments, {});
}
u32 virtual_target(Runtime &rt, u32 self, u32 offset) { return word(rt, word(rt, self) + offset); }
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 signed_byte_at(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(byte_at(rt, address))));
}
u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The sink's write slot and the count it adds: the original adds the callee's count to +0x1C after every successful
// write and gives up on -1.
bool emit(Runtime &rt, AllegrexContext &ctx, u32 self, u32 data, u32 length) {
    const u32 written = call_slot(rt, ctx, virtual_target(rt, self, 0x24u), {self, data, length}).v0;
    if (written == 0xFFFFFFFFu) return false;
    put(rt, self + 0x1Cu, written + word(rt, self + 0x1Cu));
    return true;
}
// The same write in chunks of at most 16 bytes: the original's pad loops take min(left, 16) and loop while left != 0.
bool emit_fill(Runtime &rt, AllegrexContext &ctx, u32 self, u32 source, u32 count) {
    for (u32 left = count; left != 0u;) {
        const u32 chunk = left < 0x10u ? left : 0x10u;
        if (!emit(rt, ctx, self, source, chunk)) return false;
        left -= chunk;
    }
    return true;
}
// The libstdc++ copy-on-write string at `slot`: the shared empty cell is left alone, else the rep's word at data-4 is
// decremented (0x08B60804 returns the old value) and, when it was not positive, the rep is freed (0x08B8542C).
void release_string(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 slot) {
    const u32 data = word(rt, slot);
    if (data - 0x0Cu == kEmptyStringCell) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu})) > 0) return;
    (void)call(rt, ctx, 0x08B8542Cu, {data - 0x0Cu, frame.at(0x1u)});
}

// 08A9F0D4..08A9F238: the padding and writes shared by the integer conversions and %s. `extra` is the sign + prefix
// character count, `prefix_char` the sign character (0 when there is none), `prefix_length` the bytes packed in the
// frame's prefix word, `zero_pad` the zero count (grown by the width here), `text_length` the length of the string at
// frame + 0xC. False when a write fails.
bool emit_text(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 width, u32 text_length,
               u32 prefix_char, u32 prefix_length, u32 zero_pad, u32 extra) {
    const u32 flags = word(rt, frame.at(0x2E0u));
    u32 right_pad = 0u;
    put(rt, frame.at(0x2D8u), 0u);
    const u32 content = zero_pad + extra + text_length;  // F044
    if (static_cast<s32>(content) < static_cast<s32>(width)) {  // slt against the field width (signed)
        const u32 pad = width - content;
        if ((flags & 0x4u) != 0u) {
            zero_pad += pad;                            // '0': zeros right after the sign and prefix
        } else if ((flags & 0x1u) != 0u) {
            right_pad = pad;                            // '-': spaces on the right
        } else {
            put(rt, frame.at(0x2D8u), pad);
            if (pad != 0u && !emit_fill(rt, ctx, self, kSpaceFill, pad)) return false;
            put(rt, frame.at(0x2D8u), 0u);
        }
    }
    // F0D4: the sign character and the prefix bytes go to frame + 0x28 (0x2D4 holds the count in its low byte and the
    // characters at bits 8 and 16).
    u32 end = frame.at(0x28u);
    if (prefix_char != 0u) {
        put_byte(rt, end, prefix_char);
        end = frame.at(0x29u);
    }
    if (prefix_length != 0u) {
        put_byte(rt, end, word(rt, frame.at(0x2D4u)) >> 8);
        if (prefix_length != 1u) {
            put_byte(rt, end + 0x1u, word(rt, frame.at(0x2D4u)) >> 16);
            end += 0x2u;
        } else {
            end += 0x1u;
        }
    }
    if (!emit(rt, ctx, self, frame.at(0x28u), end - frame.at(0x28u))) return false;
    if (zero_pad != 0u && !emit_fill(rt, ctx, self, kZeroFill, zero_pad)) return false;
    if (text_length != 0u) {
        u32 data = word(rt, frame.at(0x0Cu));
        if (static_cast<s32>(word(rt, data - 0x4u)) >= 0) {  // the rep is not shared: make it unique first
            (void)call(rt, ctx, 0x08B88FF8u, {frame.at(0x0Cu)});
            data = word(rt, frame.at(0x0Cu));
        }
        if (!emit(rt, ctx, self, data, text_length)) return false;
    }
    if (right_pad != 0u && !emit_fill(rt, ctx, self, kSpaceFill, right_pad)) return false;
    return true;
}

// 08A9F240..08A9F8D8: the %f / %e / %E / %g / %G conversion. frame + 0x2D0 holds the notation (0 = fixed, the exponent
// letter = scientific, -1 = the %g choice still open), frame + 0x2DC the precision and frame + 0x2E0 the flags.
bool format_double(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 width, u32 conversion) {
    const u32 flags = word(rt, frame.at(0x2E0u));
    // F288: the double argument. The sign character is decided from the flags first, then the value's sign bit.
    const GuestResult argument = call_slot(rt, ctx, virtual_target(rt, self, 0x14u), {self});
    u32 sign = ' ';
    if ((flags & 0x8u) != 0u) sign = 0u;          // ' ' flag: no sign character
    if ((flags & 0x2u) != 0u) sign = '+';
    u32 low = argument.v0;
    u32 high = argument.v1;
    if (static_cast<s32>(high) < 0) {
        // the original clears bit 63 by shifting the two-word value (sll a1, a3, 1 / srl a0, a2, 1 / or ...)
        const u32 shifted = (high << 1) | (low >> 31);
        low = (shifted << 31) | ((low << 1) >> 1);
        high = shifted >> 1;
        sign = '-';
    }
    put(rt, frame.at(0x18u), low);
    put(rt, frame.at(0x1Cu), high);
    put(rt, frame.at(0x2C0u), sign);
    // F300..F380: k = the decimal exponent, the index of the greatest table entry whose bit pattern is <= the value
    // (the table holds 10^-324 .. 10^309 at index 324 = 1.0), minus 324.
    u32 k = 0u;
    put(rt, frame.at(0x2CCu), 0u);
    if ((low | high) != 0u) {
        u32 lower = 0u;
        u32 upper = 0x279u;
        for (;;) {
            const u32 middle = (lower + upper) >> 1;
            const u32 entry = kPowersOfTenDouble + middle * 8u;
            const u32 entry_low = word(rt, entry);
            const u32 entry_high = word(rt, entry + 0x4u);
            if (entry_low == low && entry_high == high) {
                k = middle - 0x144u;
                break;
            }
            if (lower == middle) {
                k = lower - 0x144u;
                break;
            }
            if (high < entry_high) {
                upper = middle;
            } else if (high != entry_high) {
                lower = middle;
            } else if (low < entry_low) {
                upper = middle;
            } else {
                lower = middle;
            }
        }
        put(rt, frame.at(0x2CCu), k);
    }
    // F384..F3B8: %g picks the notation — the letter ('g' - 2 = 'e', 'G' - 2 = 'E') unless -4 <= k < precision.
    if (static_cast<s32>(word(rt, frame.at(0x2D0u))) < 0) {
        const u32 precision = word(rt, frame.at(0x2DCu));
        if (static_cast<s32>(k) < -4 || static_cast<s32>(k) >= static_cast<s32>(precision)) {
            put(rt, frame.at(0x2D0u), conversion - 0x2u);
        } else {
            put(rt, frame.at(0x2D0u), 0u);
        }
    }
    // F3BC..F3EC: the number of digits to generate and the digit index the decimal point goes to.
    const u32 notation = word(rt, frame.at(0x2D0u));
    u32 digits = word(rt, frame.at(0x2DCu)) + 1u;   // precision + 1
    u32 ten_index = k + 0x144u;                     // the table index of 10^k
    u32 point = 1u;
    if (notation == 0u) {
        if (static_cast<s32>(k) >= 0) {
            point = k + 1u;
        } else {
            // a value below 1 gets a leading zero: k is clamped to 0 and the point stays after it
            k = 0u;
            put(rt, frame.at(0x2CCu), 0u);
            point = 1u;
            ten_index = 0x144u;
        }
        digits += k;
    }
    // F3F0..F424: the mantissa with its implicit bit and the binary exponent the digit loop starts from. A zero
    // exponent field (zero or denormal) leaves the register holding the conversion letter, as in the original.
    u32 binary_exponent = notation == 0u ? conversion : notation;
    const u32 field = (high >> 20) & 0x7FFu;
    u32 mantissa_high = (high & 0xFFFFFu) | (field != 0u ? 0x100000u : 0u);
    if (field != 0u) binary_exponent = field;
    if (static_cast<s32>(digits) > static_cast<s32>(ten_index)) digits = ten_index;  // `min` (signed)
    u32 mantissa_low = low;
    put(rt, frame.at(0x20u), mantissa_low);
    put(rt, frame.at(0x24u), mantissa_high);
    put(rt, frame.at(0x2C4u), 0u);
    // F430..F574: one digit per power of ten from 10^k downwards. The remainder is renormalised so its high word sits
    // in 0x100000..0x1FFFFF, and 0x2C4 tracks the position after the last non-zero digit (the trailing zero count).
    u32 emitted = 0u;
    if (static_cast<s32>(digits) > 0) {
        for (u32 index = 0u; index != digits; ++index) {
            const u32 entry = kPowersOfTenDouble + (ten_index - index) * 8u;
            const u32 divisor_high_field = word(rt, entry + 0x4u);
            const u32 divisor_exponent = (divisor_high_field >> 20) & 0x7FFu;
            const u32 divisor_low = word(rt, entry);
            const u32 divisor_high = (divisor_high_field & 0xFFFFFu) | (divisor_exponent != 0u ? 0x100000u : 0u);
            u32 digit = 0u;
            const u32 shift = binary_exponent - divisor_exponent;
            if (static_cast<s32>(shift) >= 0) {
                // the mantissa scaled to the divisor's exponent (sllv / srlv mask the amount to five bits)
                u32 scaled_high = (mantissa_high << (shift & 0x1Fu)) | (mantissa_low >> ((0x1Fu - shift) & 0x1Fu));
                u32 scaled_low = mantissa_low << (shift & 0x1Fu);
                if ((shift & 0x20u) != 0u) {
                    scaled_high = scaled_low;
                    scaled_low = 0u;
                }
                mantissa_low = scaled_low;
                mantissa_high = scaled_high;
                binary_exponent -= shift;
                put(rt, frame.at(0x20u), mantissa_low);
                put(rt, frame.at(0x24u), mantissa_high);
                digit = call(rt, ctx, 0x08C3029Cu, {frame.at(0x20u), 0u, divisor_low, divisor_high});
                mantissa_low = word(rt, frame.at(0x20u));
                mantissa_high = word(rt, frame.at(0x24u));
                if ((mantissa_low | mantissa_high) != 0u) {
                    while (mantissa_high <= 0xFFFFFu) {
                        const u32 next_low = mantissa_low << 1;
                        mantissa_high = (mantissa_high << 1) | (mantissa_low >> 31);
                        mantissa_low = next_low;
                        --binary_exponent;
                    }
                    put(rt, frame.at(0x20u), mantissa_low);
                    put(rt, frame.at(0x24u), mantissa_high);
                }
            }
            if (emitted == point) {
                put_byte(rt, frame.at(0x38u) + point, '.');
                emitted = point + 1u;
                put(rt, frame.at(0x2C4u), point);
            }
            put_byte(rt, frame.at(0x38u) + emitted, sext8(digit) + '0');
            ++emitted;
            if (digit != 0u) put(rt, frame.at(0x2C4u), emitted);
        }
    }
    // F578..F62C: the sign length (s3 is the sign test, set in the delay slot of the notation test), the significant
    // digits, the trailing zero count and the exponent suffix width.
    const u32 sign_char = word(rt, frame.at(0x2C0u));
    const u32 sign_length = sign_char != 0u ? 1u : 0u;
    u32 significant = word(rt, frame.at(0x2C4u));
    u32 trailing;
    u32 extra;
    if (word(rt, frame.at(0x2D0u)) == 0u) {
        const u32 precision = word(rt, frame.at(0x2DCu));
        if ((precision != 0u || (flags & 0x10u) != 0u) && significant == point) {
            ++significant;  // the decimal point right at the end of the digits still gets written
            put(rt, frame.at(0x2C4u), significant);
        }
        trailing = precision + k + 0x2u - significant;
        extra = 0u;
    } else {
        const u32 precision = word(rt, frame.at(0x2DCu));
        if ((flags & 0x40u) != 0u) {
            trailing = 0u;  // %g appends no zeros beyond the significant digits
            if ((flags & 0x10u) != 0u && significant == 1u) {
                significant = 0x2u;  // %#g keeps the decimal point of a single digit
                put(rt, frame.at(0x2C4u), significant);
            }
        } else {
            trailing = precision + 0x2u - significant;  // %e pads the mantissa to the precision
        }
        extra = (k + 0x63u) < 0xC7u ? 0x4u : 0x5u;  // "e+NN" is four characters, "e+NNN" five
    }
    // F630..F8D8: the padding, the sign, the zeros, the digits, the trailing zeros, the exponent and the right pad.
    const u32 content = sign_length + significant + trailing + extra;
    u32 leading = 0u;
    u32 right = 0u;
    if (static_cast<s32>(content) < static_cast<s32>(width)) {
        const u32 pad = width - content;
        if ((flags & 0x4u) != 0u) {
            leading = pad;
        } else if ((flags & 0x1u) != 0u) {
            right = pad;
        } else if (pad != 0u && !emit_fill(rt, ctx, self, kSpaceFill, pad)) {
            return false;
        }
    }
    if (sign_length != 0u) {
        put_byte(rt, frame.at(0x28u), sign_char);
        if (!emit(rt, ctx, self, frame.at(0x28u), 1u)) return false;
    }
    if (leading != 0u && !emit_fill(rt, ctx, self, kZeroFill, leading)) return false;
    if (significant != 0u && !emit(rt, ctx, self, frame.at(0x38u), significant)) return false;
    if (trailing != 0u && !emit_fill(rt, ctx, self, kZeroFill, trailing)) return false;
    const u32 letter = word(rt, frame.at(0x2D0u));
    if (letter != 0u) {
        put_byte(rt, frame.at(0x28u), letter);
        const u32 exponent = word(rt, frame.at(0x2CCu));
        u32 exponent_sign = '+';
        put(rt, frame.at(0x10u), exponent);
        if (static_cast<s32>(exponent) < 0) {
            put(rt, frame.at(0x10u), 0u - exponent);
            exponent_sign = '-';
        }
        put_byte(rt, frame.at(0x29u), exponent_sign);
        u32 at = frame.at(0x2Au);
        const u32 hundreds = call(rt, ctx, 0x08C303C4u, {frame.at(0x10u), 0x64u});
        if (hundreds != 0u) {
            put_byte(rt, frame.at(0x2Au), hundreds + '0');
            at = frame.at(0x2Bu);
        }
        const u32 tens = call(rt, ctx, 0x08C303C4u, {frame.at(0x10u), 0xAu});
        put_byte(rt, at, tens + '0');
        put_byte(rt, at + 0x1u, word(rt, frame.at(0x10u)) + '0');
        if (!emit(rt, ctx, self, frame.at(0x28u), at + 0x2u - frame.at(0x28u))) return false;
    }
    if (right != 0u && !emit_fill(rt, ctx, self, kSpaceFill, right)) return false;
    return true;
}

} // namespace

// 0x08A9E8E8 (a0 = the argument sink, a1 = the format): the walk of the format string; v0 = the count of characters
// written, or -1 when a write fails.

} // namespace new_batch_main_347
} // namespace gt::game

