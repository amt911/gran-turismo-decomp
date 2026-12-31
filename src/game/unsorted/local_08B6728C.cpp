// Functions that share the helpers of this file.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The end of the SVID error handling: errno gets `code` (0: none), then the record's own nonzero err; the result is (float) retval.
float finish_math_error(Game &game, u32 record, u32 code) {
    if (code != 0u) put(game, get_thread_record(game), code);
    if (word(game, record + 0x20u) != 0u) {
        const u32 slot = get_thread_record(game);
        put(game, slot, word(game, record + 0x20u));
    }
    return double_to_float(game, word(game, record + 0x18u), word(game, record + 0x1Cu));
}

} // namespace

// The libm two-argument wrapper (domain error when y = 0) with SVID error handling: r = compute_float_remainder_2(x, y); unless the mode word at
// 0x08C96698 is -1, y or x is NaN (func_08B6ECB0) or y is not 0, a record {type 1, name 0x08CB5E5C, arg1 = x, arg2 = y, err 0} gets
// retval = x in mode 0, else 0.0 / 0.0; in mode 2, or when matherr (func_08B6E524) does not handle it, errno = EDOM.
GT_FUNCTION(0x08B6728Cu, compute_float_remainder_checked, Float, (Game &game, float x, float y)) {
    GT_FRAME(0x50u);
    const float result = compute_float_remainder_2(game, x, y);
    const u32 mode = g_math_mode;
    if (mode == 0xFFFFFFFFu) return result;
    if (func_08B6ECB0(game, y) != 0u) return result;
    if (func_08B6ECB0(game, x) != 0u) return result;
    if (!(y == 0.0f)) return result;
    const u32 record = frame.at(0u);
    put(game, record, 1u);
    put(game, record + 4u, text_08CB5E5C);
    put(game, record + 0x20u, 0u);
    const u64 wide_x = float_to_double(game, x);
    const u32 x_low = static_cast<u32>(wide_x);
    const u32 x_high = static_cast<u32>(wide_x >> 32);
    put(game, record + 8u, x_low);
    put(game, record + 0xCu, x_high);
    const u64 wide_y = float_to_double(game, y);
    put(game, record + 0x10u, static_cast<u32>(wide_y));
    put(game, record + 0x14u, static_cast<u32>(wide_y >> 32));
    bool raise = false;
    if (mode == 0u) {
        put(game, record + 0x18u, x_low);
        put(game, record + 0x1Cu, x_high);
    } else {
        const u64 not_a_number = divide_doubles(game, 0u, 0u, 0u, 0u);
        put(game, record + 0x18u, static_cast<u32>(not_a_number));
        put(game, record + 0x1Cu, static_cast<u32>(not_a_number >> 32));
        raise = mode == 2u;
    }
    u32 code = 0u;
    if (raise || func_08B6E524(game) == 0u) code = 0x21u;
    return finish_math_error(game, record, code);
}

// The libm logarithm wrapper with SVID error handling: r = compute_natural_log(x); unless the mode word at 0x08C96698 is -1, x is NaN or
// x > 0, a record {name 0x08CB5E64, arg1 = arg2 = x, retval = the double at 0x08CB6608 in mode 0, else minus that at 0x08C96690}
// gets type 2 (x = 0; mode 2: errno 0x22) or 1 (x < 0); else matherr decides and errno = 0x21 when unhandled (or x < 0 in mode 2).
GT_FUNCTION(0x08B67418u, compute_natural_log_checked, Float, (Game &game, float x)) {
    GT_FRAME(0x50u);
    const float result = compute_natural_log(game, x);
    const u32 mode = g_math_mode;
    if (mode == 0xFFFFFFFFu) return result;
    if (func_08B6ECB0(game, x) != 0u) return result;
    if (0.0f < x) return result;
    const u32 record = frame.at(0u);
    put(game, record + 4u, text_08CB5E64);
    put(game, record + 0x20u, 0u);
    const u64 wide = float_to_double(game, x);
    const u32 low = static_cast<u32>(wide);
    const u32 high = static_cast<u32>(wide >> 32);
    put(game, record + 8u, low);
    put(game, record + 0xCu, high);
    put(game, record + 0x10u, low);
    put(game, record + 0x14u, high);
    if (mode == 0u) {
        put(game, record + 0x18u, g_08CB6608);
        put(game, record + 0x1Cu, g_08CB660C);
    } else {
        put(game, record + 0x18u, g_math_constant_low);
        put(game, record + 0x1Cu, g_math_constant_high ^ 0x80000000u);
    }
    u32 code = 0u;
    if (x == 0.0f) {
        put(game, record, 2u);
        if (mode == 2u) {
            code = 0x22u;
        } else if (func_08B6E524(game) == 0u) {
            code = 0x21u;
        }
    } else {
        put(game, record, 1u);
        if (mode == 2u || func_08B6E524(game) == 0u) code = 0x21u;
    }
    return finish_math_error(game, record, code);
}

} // namespace gt::game
