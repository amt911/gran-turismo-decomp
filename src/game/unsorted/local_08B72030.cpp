// Functions that share the helpers of this file.
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// An IEEE double from its parts: the low word, and the sign, 11-bit exponent and top 20 bits of the fraction in the high word.
u64 double_from_parts(u32 sign, u32 exponent, u32 fraction, u32 low) {
    u32 high = with_bit_field(0u, fraction, 0u, 20u);
    high = with_bit_field(high, exponent, 20u, 11u);
    high = with_bit_field(high, sign, 31u, 1u);
    return pair(low, high);
}
// Rounds off the low 8 bits of a significand, ties to even.
u64 round_low_byte(u64 value) {
    if ((value & 0xFFu) != 0x80u) return value + 0x7Fu;
    return (value & 0x100u) != 0u ? value + 0x80u : value;
}

} // namespace

// Packs the unpacked number at `record` (+0 class, +4 sign, +8 exponent, +0x10 64-bit significand) into an IEEE double
// (low word first): classes 0-1 NaN, 2 zero, 4 infinity, else rounded, with denormals.
GT_FUNCTION(0x08B72030u, func_08B72030, DoubleWord, (Game &game, u32 record)) {
    const u32 kind = word(game, record);
    const u32 low = word(game, record + 0x10u);
    const u32 high = word(game, record + 0x14u);
    const u32 sign = word(game, record + 4u);
    if (kind < 2u) return double_from_parts(sign, 0x7FFu, high | 0x7FFFFu, 0xFFFFFFFFu);
    if (kind == 4u) return double_from_parts(sign, 0x7FFu, 0u, 0u);
    if (kind == 2u || (low | high) == 0u) return double_from_parts(sign, 0u, 0u, 0u);

    const s32 exponent = s32_at(game, record + 8u);
    u64 significand = pair(low, high);
    if (exponent >= -0x3FE) {
        if (exponent >= 0x400) return double_from_parts(sign, 0x7FFu, 0u, 0u);
        u32 biased = static_cast<u32>(exponent) + 0x3FFu;
        significand = round_low_byte(significand);
        if (0x1FFFFFFFu < static_cast<u32>(significand >> 32)) {
            significand >>= 1;
            biased = static_cast<u32>(exponent) + 0x400u;
        }
        const u32 upper = static_cast<u32>(significand >> 32);
        return double_from_parts(sign, biased, upper >> 8, upper << 24 | static_cast<u32>(significand) >> 8);
    }
    // Below the normal range: shifted right into a denormal, keeping a sticky bit for what falls off.
    const u32 shift = static_cast<u32>(-0x3FE) - static_cast<u32>(exponent);
    if (signed_of(shift) < 0x39) {
        const u64 dropped = significand & ((u64{1} << (shift & 63u)) - 1u);
        significand = significand >> (shift & 63u) | (dropped != 0u ? 1u : 0u);
    } else {
        significand = 0u;
    }
    significand = round_low_byte(significand);
    const u32 upper = static_cast<u32>(significand >> 32);
    return double_from_parts(sign, 0x0FFFFFFFu < upper ? 1u : 0u, upper >> 8, upper << 24 | static_cast<u32>(significand) >> 8);
}

} // namespace gt::game
