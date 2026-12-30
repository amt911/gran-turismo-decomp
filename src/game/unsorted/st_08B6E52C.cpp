// Structured rewrites of functions from 08B6E52C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB6.hpp"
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
GT_FUNCTION(0x08B6F110u, convert_double_to_uint32, Word, (Game &game, u32 low, u32 high)) {
    GT_FRAME(0x20u);
    const u32 limit_low = g_limit_low, limit_high = g_limit_high;
    if (signed_of(compare_doubles_2(game, low, high, limit_low, limit_high)) < 0) {
        return convert_double_to_int(game, low, high);
    }
    const u64 reduced = subtract_doubles(game, low, high, limit_low, limit_high);
    const u32 converted = convert_double_to_int(game, low_200(reduced), high_200(reduced));
    return converted + 0x80000000u;
}

// Converts the double in a0 / a1 to an unsigned 64-bit integer (v0 low, v1 high): the high word is the value times 2^-32, the
// low word what is left after taking that word times 2^32 away.
GT_FUNCTION(0x08B6F1B8u, convert_double_to_uint64, DoubleWord, (Game &game, u32 low, u32 high)) {
    const u32 down_low = g_down_low, down_high = g_down_high;
    GT_FRAME(0x20u);
    const u64 scaled = multiply_doubles(game, low, high, down_low, down_high);
    const u32 upper = convert_double_to_uint32(game, low_200(scaled), high_200(scaled));
    u64 upper_value = convert_int_to_double(game, upper);
    if (signed_of(upper) < 0) {
        const u32 wrap_low = g_wrap_low, wrap_high = g_wrap_high;
        upper_value = double_add(game, low_200(upper_value), high_200(upper_value), wrap_low, wrap_high);
    }
    const u32 up_low = g_convert_double_up_low, up_high = g_convert_double_up_high;
    const u64 product = multiply_doubles(game, low_200(upper_value), high_200(upper_value), up_low, up_high);
    const u64 rest = double_add(game, low, high, low_200(product), high_200(product));
    const u32 lower = convert_double_to_uint32(game, low_200(rest), high_200(rest));
    return pair(lower, upper);
}

// Takes the double that 0x08B70F28 returns and converts it to an unsigned 64-bit integer (v0 low, v1 high) after scaling by
// the constants at 0x08CB6930 (down) and 0x08CB6940 (up).
GT_FUNCTION(0x08B6F37Cu, convert_float_to_uint64, DoubleWord, (Game &game, float input_number)) {
    GT_FRAME(0x20u);
    const u64 value = float_to_double(game, input_number);
    const u32 down_low = g_convert_float_down_low, down_high = g_convert_float_down_high;
    const u64 scaled = multiply_doubles(game, low_200(value), high_200(value), down_low, down_high);
    const u32 upper = convert_double_to_uint32(game, low_200(scaled), high_200(scaled));
    u64 upper_value = convert_int_to_double(game, upper);
    if (signed_of(upper) < 0) {
        const u32 wrap_low = g_convert_float_wrap_low, wrap_high = g_convert_float_wrap_high;
        upper_value = double_add(game, low_200(upper_value), high_200(upper_value), wrap_low, wrap_high);
    }
    const u32 up_low = g_convert_float_up_low, up_high = g_convert_float_up_high;
    const u64 product = multiply_doubles(game, low_200(upper_value), high_200(upper_value), up_low, up_high);
    const u64 rest = double_add(game, low_200(value), high_200(value), low_200(product), high_200(product));
    const u32 lower = convert_double_to_uint32(game, low_200(rest), high_200(rest));
    return pair(lower, upper);
}

} // namespace gt::game

