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

} // namespace st_08B6E52C_r186
} // namespace gt::game

GT_DECOMP(0x08B6E52Cu, gt::game::st_08B6E52C_r186::func_08B6E52C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B729C4u, gt::game::st_08B6E52C_r186::func_08B729C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B7748Cu, gt::game::st_08B6E52C_r186::func_08B7748C, gt::ReturnKind::Word);
