// Functions that share the helpers of this file.
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_pair(Game &game, u32 target, u32 *high, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_address(game, target, arguments, {});
    *high = result.v1;
    return result.v0;
}

} // namespace

// 0x08B6E290 (a0 = low word, a1 = high word of a double): rounds it away from zero. A value whose fraction bits are
// all zero returns unchanged, an exponent of 0x7FF (inf/NaN) returns x + x, and |x| < 0.5 gives 0, -0.0 or -1.0.
// v0:v1 = the result.
GT_FUNCTION(0x08B6E290u, func_08B6E290, DoubleWord, (Game &game, u32 low, u32 high)) {
    const u32 exponent = ((high >> 20u) & ((1u << 11u) - 1u));
    const s32 unbiased = static_cast<s32>(exponent) - 0x3FF;
    Frame frame(game, 0x30u);

    u32 result_low = low;
    u32 result_high = high;

    if (unbiased < 20) {
        if (unbiased < 0) {
            // |x| < 0.5: only the sign of x + 0.5 decides.
            u32 sum_high;
            const u32 sum_low = call_pair(game, 0x08B71328u, &sum_high,
                                          {low, high, word(game, 0x08CB68D8u), word(game, 0x08CB68DCu)});
            if (static_cast<s32>(func_08B71A90(game, sum_low, sum_high, 0u, 0u)) > 0) {
                if (static_cast<s32>(high) >= 0) {
                    result_low = 0u;
                    result_high = 0u;
                } else if ((low | (high & ~(1u << 31))) != 0u) {
                    result_low = 0u;
                    result_high = 0xBFF00000u;
                } else {
                    result_low = low;
                    result_high = high;
                }
            }
        } else {
            // 0 <= unbiased < 20: the mask covers the fraction bits of the high word; a zero low word and no masked
            // high bits mean the value is already an integer.
            const u32 mask = 0x000FFFFFu >> static_cast<u32>(unbiased);
            if (((mask & high) | low) != 0u) {
                u32 sum_high;
                const u32 sum_low = call_pair(game, 0x08B71328u, &sum_high,
                                              {low, high, word(game, 0x08CB68D8u), word(game, 0x08CB68DCu)});
                if (static_cast<s32>(func_08B71A90(game, sum_low, sum_high, 0u, 0u)) > 0) {
                    if (static_cast<s32>(high) < 0) {
                        result_high = (high + (0x00100000u >> static_cast<u32>(unbiased))) & ~mask;
                    } else {
                        result_high = high & ~mask;
                    }
                    result_low = 0u;
                }
            }
        }
    } else if (unbiased < 0x34) {
        // 20 <= unbiased < 52: the fraction spills into the low word.
        const u32 mask = 0xFFFFFFFFu >> (exponent - 0x413u);
        if ((mask & low) != 0u) {
            u32 sum_high;
            const u32 sum_low = call_pair(game, 0x08B71328u, &sum_high,
                                          {low, high, word(game, 0x08CB68D8u), word(game, 0x08CB68DCu)});
            if (static_cast<s32>(func_08B71A90(game, sum_low, sum_high, 0u, 0u)) > 0) {
                if (static_cast<s32>(high) < 0) {
                    if (unbiased == 0x14) {
                        result_high = high + 1u;
                        result_low = low & ~mask;
                    } else {
                        const u32 half = 1u << static_cast<u32>(0x34 - unbiased);
                        const u32 moved = low + half;
                        result_high = high + (moved < low ? 1u : 0u);
                        result_low = moved & ~mask;
                    }
                } else {
                    result_high = high;
                    result_low = low & ~mask;
                }
            }
        }
    } else if (unbiased == 0x400) {
        // Inf / NaN: x + x, through the guest's own add.
        u32 sum_high;
        result_low = call_pair(game, 0x08B71328u, &sum_high, {low, high, low, high});
        result_high = sum_high;
    }

    return pair(result_low, result_high);
}

} // namespace gt::game
