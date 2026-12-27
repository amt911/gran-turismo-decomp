// Structured rewrites of functions from 08B6E52C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6E52C {

using namespace gt::game::structured;

namespace {

static u32 low_200(u64 pair) { return static_cast<u32>(pair); }
static u32 high_200(u64 pair) { return static_cast<u32>(pair >> 32); }

} // namespace

} // namespace st_08B6E52C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B6E52C;

// Converts the double in a0 / a1 to an unsigned 32-bit integer: below the limit at 0x08CB6910 it converts directly, otherwise it
// subtracts the limit first and adds 0x80000000 to the result.
GT_FUNCTION(0x08B6F110u, func_08B6F110, Word, (Game &game, u32 low, u32 high)) {
    Frame frame(game, 0x20u);
    const u32 limit_low = word(game, 0x08CB6910u), limit_high = word(game, 0x08CB6914u);
    if (signed_of(func_08B71B30(game, low, high, limit_low, limit_high)) < 0) {
        return func_08B71DC8(game, low, high);
    }
    const u64 reduced = func_08B712B0(game, low, high, limit_low, limit_high);
    const u32 converted = func_08B71DC8(game, low_200(reduced), high_200(reduced));
    return converted + 0x80000000u;
}

// Converts the double in a0 / a1 to an unsigned 64-bit integer (v0 low, v1 high): the high word is the value times 2^-32, the
// low word what is left after taking that word times 2^32 away.
GT_FUNCTION(0x08B6F1B8u, func_08B6F1B8, DoubleWord, (Game &game, u32 low, u32 high)) {
    const u32 down_low = word(game, 0x08CB6918u), down_high = word(game, 0x08CB691Cu);
    Frame frame(game, 0x20u);
    const u64 scaled = func_08B71394(game, low, high, down_low, down_high);
    const u32 upper = func_08B6F110(game, low_200(scaled), high_200(scaled));
    u64 upper_value = func_08B71CE0(game, upper);
    if (signed_of(upper) < 0) {
        const u32 wrap_low = word(game, 0x08CB6920u), wrap_high = word(game, 0x08CB6924u);
        upper_value = func_08B71328(game, low_200(upper_value), high_200(upper_value), wrap_low, wrap_high);
    }
    const u32 up_low = word(game, 0x08CB6928u), up_high = word(game, 0x08CB692Cu);
    const u64 product = func_08B71394(game, low_200(upper_value), high_200(upper_value), up_low, up_high);
    const u64 rest = func_08B71328(game, low, high, low_200(product), high_200(product));
    const u32 lower = func_08B6F110(game, low_200(rest), high_200(rest));
    return pair(lower, upper);
}

// Takes the double that 0x08B70F28 returns and converts it to an unsigned 64-bit integer (v0 low, v1 high) after scaling by
// the constants at 0x08CB6930 (down) and 0x08CB6940 (up).
GT_FUNCTION(0x08B6F37Cu, func_08B6F37C, DoubleWord, (Game &game, float f0)) {
    Frame frame(game, 0x20u);
    const u64 value = func_08B70F28(game, f0);
    const u32 down_low = word(game, 0x08CB6930u), down_high = word(game, 0x08CB6934u);
    const u64 scaled = func_08B71394(game, low_200(value), high_200(value), down_low, down_high);
    const u32 upper = func_08B6F110(game, low_200(scaled), high_200(scaled));
    u64 upper_value = func_08B71CE0(game, upper);
    if (signed_of(upper) < 0) {
        const u32 wrap_low = word(game, 0x08CB6938u), wrap_high = word(game, 0x08CB693Cu);
        upper_value = func_08B71328(game, low_200(upper_value), high_200(upper_value), wrap_low, wrap_high);
    }
    const u32 up_low = word(game, 0x08CB6940u), up_high = word(game, 0x08CB6944u);
    const u64 product = func_08B71394(game, low_200(upper_value), high_200(upper_value), up_low, up_high);
    const u64 rest = func_08B71328(game, low_200(value), high_200(value), low_200(product), high_200(product));
    const u32 lower = func_08B6F110(game, low_200(rest), high_200(rest));
    return pair(lower, upper);
}

} // namespace gt::game

