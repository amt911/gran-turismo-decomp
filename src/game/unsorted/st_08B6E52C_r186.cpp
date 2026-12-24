// Structured rewrites of functions from 08B6E52C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6E52C_r186 {

using namespace gt::game::structured;

namespace {

static u32 low_word_r186(u64 pair) { return static_cast<u32>(pair); }
static u32 high_word_r186(u64 pair) { return static_cast<u32>(pair >> 32); }
// (value + bias) - bias through the soft-float add (0x08B71328) and subtract (0x08B712B0), with the bias picked by the sign.
// The sum passes through the caller's frame at +0 / +4.
static u64 round_by_bias_r186(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 sign, u32 low, u32 high) {
    const u32 bias = 0x08C966A0u + sign * 8u;
    const u32 bias_low = word(rt, bias), bias_high = word(rt, bias + 4u);
    const u64 sum = call_wide(rt, ctx, 0x08B71328u, {bias_low, bias_high, low, high});
    put(rt, frame.at(0u), low_word_r186(sum));
    put(rt, frame.at(4u), high_word_r186(sum));
    return call_wide(rt, ctx, 0x08B712B0u, {low_word_r186(sum), high_word_r186(sum), bias_low, bias_high});
}

} // namespace

// Rounds the double in a0 (low) / a1 (high) to an integral value, halves going to even (rint), and returns it in v0 / v1.
// An exponent of 0x400 (infinity or NaN) returns the value added to itself.
void func_08B6E52C(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 sign = high >> 31;
    const u32 field = bit_field(high, 20u, 11u);
    const s32 exponent = signed_of(field) - 0x3FF;
    if (exponent >= 0x14) {
        if (exponent >= 0x34) {
            if (exponent != 0x400) {
                give_pair(ctx, low, high);
                return;
            }
            const u64 doubled = call_wide(rt, ctx, 0x08B71328u, {low, high, low, high});
            give_pair(ctx, low_word_r186(doubled), high_word_r186(doubled));
            return;
        }
        // The fraction bits are all in the low word.
        const u32 shift = field - 0x413u;
        u32 mask = 0xFFFFFFFFu >> (shift & 31u);
        if ((low & mask) == 0u) {
            give_pair(ctx, low, high);
            return;
        }
        mask >>= 1;
        u32 kept_low = low;
        if ((low & mask) != 0u) kept_low = (low & ~mask) | static_cast<u32>(0x40000000 >> (shift & 31u));
        const u64 rounded = round_by_bias_r186(rt, ctx, frame, sign, kept_low, high);
        give_pair(ctx, low_word_r186(rounded), high_word_r186(rounded));
        return;
    }
    if (exponent < 0) {
        if ((low | with_bit_field(high, 0u, 31u, 1u)) == 0u) {
            give_pair(ctx, low, high);
            return;
        }
        u32 fraction = low | with_bit_field(high, 0u, 20u, 12u);
        fraction |= 0u - fraction;
        const u32 marked_high = ((fraction >> 12) & 0x80000u) | with_bit_field(high, 0u, 0u, 17u);
        const u64 rounded = round_by_bias_r186(rt, ctx, frame, sign, low, marked_high);
        give_pair(ctx, low_word_r186(rounded), with_bit_field(high_word_r186(rounded), 0u, 31u, 1u) | (sign << 31));
        return;
    }
    u32 mask = static_cast<u32>(0xFFFFF >> (exponent & 31));
    if ((low | (mask & high)) == 0u) {
        give_pair(ctx, low, high);
        return;
    }
    mask >>= 1;
    u32 kept_low = low;
    u32 kept_high = high;
    if ((low | (high & mask)) != 0u) {
        if (exponent == 0x13) {
            kept_low = 0x40000000u;
        } else {
            kept_high = (high & ~mask) | static_cast<u32>(0x20000 >> (exponent & 31));
        }
    }
    const u64 rounded = round_by_bias_r186(rt, ctx, frame, sign, kept_low, kept_high);
    give_pair(ctx, low_word_r186(rounded), high_word_r186(rounded));
}

// Stores `value` through the pointer in table[index] when index is below 0x133 and its kind byte at 0x08D72BB4 is 4;
// anything else goes to 0x08B77B04 and then runs on into 0x08B72A14.
void func_08B729C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 first = table;
    if (index < 0x133) {
        first = u8_at(rt, 0x08D72BB4u + static_cast<u32>(index));
        const u32 slot = word(rt, table + static_cast<u32>(index) * 4u);
        if (first == 4u) {
            put(rt, slot, value);
            give(ctx, 4u);
            return;
        }
    }
    call(rt, ctx, 0x08B77B04u, {first, static_cast<u32>(index), value, table});
    call(rt, ctx, 0x08B72A14u);
    frame.release();  // no epilogue on this path: sp stays lowered
}

// Looks up a word of `object` by the high bits of a selector byte: 0x20 gives +4, 0x30 gives +8, 0x00, 0x10, 0x50 and
// selector 0xFF give 0; the other kinds go to 0x08B77B04 twice and then give +8.
void func_08B75EDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0) & 0xFFu;
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (selector == 0xFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 kind = selector & 0x70u;
    if (kind == 0x20u) {
        give(ctx, word(rt, object + 4u));
    } else if (kind < 0x21u || kind == 0x50u) {
        give(ctx, 0u);
    } else {
        if (kind != 0x30u) {
            // Each call gets a1 as the one before left it, and the word is read through what the second one leaves there.
            const GuestResult first = call_full(rt, ctx, 0x08B77B04u, {kind, object});
            const GuestResult second = call_full(rt, ctx, 0x08B77B04u, {kind, first.a1});
            give(ctx, word(rt, second.a1 + 8u));
            return;
        }
        give(ctx, word(rt, object + 8u));
    }
}

// Translates the open flags `a1` into the system's ones and opens the path `a0` with permissions 0644.
void func_08B7748C(Runtime &rt, AllegrexContext &ctx) {
    const u32 path = argument(ctx, 0);
    const u32 flags = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    // The variadic tail is spilled into the frame.
    for (u32 index = 2u; index < 8u; ++index) put(rt, frame.at(0x18u + (index - 2u) * 4u), argument(ctx, index));
    u32 mode = 0u;
    switch (flags & 3u) {
    case 0u: mode = 1u; break;
    case 1u: mode = 2u; break;
    case 2u: mode = 3u; break;
    default: break;
    }
    if ((flags & 8u) != 0u) mode |= 0x100u;
    const u32 with_bit_9 = mode | (flags & 0x200u);
    mode |= flags & 0xE00u;
    const u32 with_bit_2 = mode | 4u;
    if ((flags & 0x4000u) != 0u) mode = with_bit_2;
    call(rt, ctx, 0x08C7A870u, {path, mode, 0x1A4u, with_bit_2, with_bit_9, flags & 0x800u, flags & 0x4000u, flags & 0x400u});
}

// Duplicates the string `a0`: 0x08B796C4 gives the reentrancy block, 0x08B35DAC allocates length + 1 bytes from it and
// 0x08B79A88 copies the text. Returns the copy, or null when the allocation fails.
void func_08B7BBF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    u32 reent;
    {
        GuestFrame frame(ctx, 0x10u);
        reent = call(rt, ctx, 0x08B796C4u);
    }
    GuestFrame frame(ctx, 0x10u);
    const u32 size = call(rt, ctx, 0x08B35F60u, {text, text}) + 1u;
    const u32 copy = call(rt, ctx, 0x08B35DACu, {reent, size});
    if (copy != 0u) call(rt, ctx, 0x08B79A88u, {copy, text, size});
    give(ctx, copy);
}

// strtoll with reentrancy block `a0`: text `a1`, optional end pointer `a2`, base `a3` (0 = from the prefix). On overflow
// returns the 64-bit limit and sets errno to ERANGE.
void func_08B7E014(Runtime &rt, AllegrexContext &ctx) {
    const u32 errno_out = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 end_out = argument(ctx, 2);
    u32 base = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(4u), errno_out);
    put(rt, frame.at(8u), end_out);
    constexpr u32 character_classes = 0x08C96BD9u;  // 1 upper, 2 lower, 4 digit, 8 space

    u32 next = text;  // the position after `letter`
    u32 letter = 0u;
    do {
        letter = static_cast<u32>(s8_at(rt, next));
        ++next;
    } while ((u8_at(rt, character_classes + letter) & 8u) != 0u);
    const bool negative = letter == '-';
    if (letter == '-' || letter == '+') {
        letter = static_cast<u32>(s8_at(rt, next));
        ++next;
    }

    bool hex_prefix = false;
    if ((base == 0u || base == 16u) && letter == '0') {
        const u32 mark = static_cast<u32>(s8_at(rt, next));
        hex_prefix = mark == 'x' || mark == 'X';
    }
    if (hex_prefix) {
        letter = static_cast<u32>(s8_at(rt, next + 1u));
        next += 2u;
        base = 16u;
    } else if (base == 0u) {
        base = letter == '0' ? 8u : 10u;
    }

    const u32 base_high = static_cast<u32>(signed_of(base) >> 31);
    const u32 limit_low = negative ? 0u : 0xFFFFFFFFu;
    const u32 limit_high = negative ? 0x80000000u : 0x7FFFFFFFu;
    const s32 last_digit = signed_of(call(rt, ctx, 0x08B708C4u, {limit_low, limit_high, base, base_high}));
    put(rt, frame.at(0u), static_cast<u32>(last_digit));
    const u64 cutoff = call_wide(rt, ctx, 0x08B702B4u, {limit_low, limit_high, base, base_high});
    const u64 wide_base = static_cast<u64>(base_high) << 32 | base;

    u64 total = 0u;
    s32 status = 0;  // 0 no digit yet, 1 digits, -1 overflow
    for (;;) {
        const u32 kind = u8_at(rt, character_classes + letter);
        u32 digit = letter - '0';
        if ((kind & 4u) == 0u) {
            if ((kind & 3u) == 0u) break;
            digit = letter - ((kind & 1u) != 0u ? 0x37u : 0x57u);
        }
        if (signed_of(digit) >= signed_of(base)) break;
        const bool overflow = status < 0 || cutoff < total || (total == cutoff && last_digit < signed_of(digit));
        letter = static_cast<u32>(s8_at(rt, next));
        ++next;
        if (overflow) {
            status = -1;
        } else {
            status = 1;
            total = total * wide_base + static_cast<u64>(static_cast<s64>(signed_of(digit)));
        }
    }

    u64 result = total;
    if (status < 0) {
        result = static_cast<u64>(limit_high) << 32 | limit_low;
        put(rt, errno_out, 0x22u);
    } else if (negative) {
        result = 0u - total;
    }
    if (end_out != 0u) put(rt, end_out, status != 0 ? next - 1u : text);
    give_pair(ctx, static_cast<u32>(result), static_cast<u32>(result >> 32));
}

} // namespace st_08B6E52C_r186
} // namespace gt::game

GT_DECOMP(0x08B6E52Cu, gt::game::st_08B6E52C_r186::func_08B6E52C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B729C4u, gt::game::st_08B6E52C_r186::func_08B729C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B75EDCu, gt::game::st_08B6E52C_r186::func_08B75EDC, gt::ReturnKind::Word);
GT_DECOMP(0x08B7748Cu, gt::game::st_08B6E52C_r186::func_08B7748C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7BBF4u, gt::game::st_08B6E52C_r186::func_08B7BBF4, gt::ReturnKind::Word);
GT_DECOMP(0x08B7E014u, gt::game::st_08B6E52C_r186::func_08B7E014, gt::ReturnKind::Word);
