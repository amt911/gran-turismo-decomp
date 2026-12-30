// Structured rewrites of functions from 08B6D284 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sine of x + y for a small x, y being the tail of x (the shape of fdlibm's __kernel_sin), in soft-float doubles through
// 0x08B71394 (product), 0x08B712B0 (difference) and 0x08B71328 (sum) with the constants at 0x08CB68A0..0x08CB68D4.
// When |x| <= 0x3E3FFFFF in the high word and 0x08B71DC8(x) answers 0, the result is x.
// With square = x*x, cube = square*x and poly a polynomial in square: with use_y set the result is
// x - ((square*(y*c8D0 - cube*poly) - y) + cube*c8C8), otherwise x + cube*(square*poly - c8C8).
GT_FUNCTION(0x08B6D284u, compute_sine_kernel_2, DoubleWord, (Game &game, u32 x_low, u32 x_high, u32 y_low, u32 y_high, u32 use_y)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    local_8 = y_low;
    local_C = y_high;
    if (signed_of(0x3E3FFFFFu) >= signed_of(x_high & 0x7FFFFFFFu)) {
        if (convert_double_to_int(game, x_low, x_high) == 0u) {
            return pair(x_low, x_high);
        }
    }
    const u64 square = multiply_doubles(game, x_low, x_high, x_low, x_high);
    const u32 square_low = static_cast<u32>(square), square_high = static_cast<u32>(square >> 32);
    const u64 cube = multiply_doubles(game, x_low, x_high, square_low, square_high);
    local_0 = static_cast<u32>(cube);
    local_4 = static_cast<u32>(cube >> 32);

    // the polynomial, by Horner's rule
    const u64 product_1 = multiply_doubles(game, square_low, square_high, g_08CB68A0, g_08CB68A4);
    const u32 coefficient_2_low = g_08CB68A8, coefficient_2_high = g_08CB68AC;
    const u64 step_1 = subtract_doubles(game, static_cast<u32>(product_1), static_cast<u32>(product_1 >> 32), coefficient_2_low, coefficient_2_high);
    const u64 product_2 = multiply_doubles(game, square_low, square_high, static_cast<u32>(step_1), static_cast<u32>(step_1 >> 32));
    const u32 coefficient_3_low = g_08CB68B0, coefficient_3_high = g_08CB68B4;
    const u64 step_2 = double_add(game, static_cast<u32>(product_2), static_cast<u32>(product_2 >> 32), coefficient_3_low, coefficient_3_high);
    const u64 product_3 = multiply_doubles(game, square_low, square_high, static_cast<u32>(step_2), static_cast<u32>(step_2 >> 32));
    const u32 coefficient_4_low = g_08CB68B8, coefficient_4_high = g_08CB68BC;
    const u64 step_3 = subtract_doubles(game, static_cast<u32>(product_3), static_cast<u32>(product_3 >> 32), coefficient_4_low, coefficient_4_high);
    const u64 product_4 = multiply_doubles(game, square_low, square_high, static_cast<u32>(step_3), static_cast<u32>(step_3 >> 32));
    const u32 coefficient_5_low = g_08CB68C0, coefficient_5_high = g_08CB68C4;
    const u64 poly = double_add(game, static_cast<u32>(product_4), static_cast<u32>(product_4 >> 32), coefficient_5_low, coefficient_5_high);
    const u32 poly_low = static_cast<u32>(poly), poly_high = static_cast<u32>(poly >> 32);

    const u32 tail_low = local_8, tail_high = local_C;
    if (use_y != 0u) {
        const u64 scaled_tail = multiply_doubles(game, tail_low, tail_high, g_08CB68D0, g_08CB68D4);
        const u64 cube_poly = multiply_doubles(game, local_0, local_4, poly_low, poly_high);
        const u64 inner = subtract_doubles(game, static_cast<u32>(scaled_tail), static_cast<u32>(scaled_tail >> 32),
                                        static_cast<u32>(cube_poly), static_cast<u32>(cube_poly >> 32));
        const u64 square_inner = multiply_doubles(game, square_low, square_high, static_cast<u32>(inner), static_cast<u32>(inner >> 32));
        const u64 less_tail = subtract_doubles(game, static_cast<u32>(square_inner), static_cast<u32>(square_inner >> 32), local_8, local_C);
        const u32 coefficient_1_low = g_08CB68C8, coefficient_1_high = g_08CB68CC;
        const u64 first_term = multiply_doubles(game, local_0, local_4, coefficient_1_low, coefficient_1_high);
        const u64 correction = double_add(game, static_cast<u32>(less_tail), static_cast<u32>(less_tail >> 32),
                                             static_cast<u32>(first_term), static_cast<u32>(first_term >> 32));
        const u64 result = subtract_doubles(game, x_low, x_high, static_cast<u32>(correction), static_cast<u32>(correction >> 32));
        return pair(static_cast<u32>(result), static_cast<u32>(result >> 32));
    } else {
        const u64 square_poly = multiply_doubles(game, square_low, square_high, poly_low, poly_high);
        const u64 inner = subtract_doubles(game, static_cast<u32>(square_poly), static_cast<u32>(square_poly >> 32), g_08CB68C8, g_08CB68CC);
        const u64 correction = multiply_doubles(game, local_0, local_4, static_cast<u32>(inner), static_cast<u32>(inner >> 32));
        const u64 result = double_add(game, x_low, x_high, static_cast<u32>(correction), static_cast<u32>(correction >> 32));
        return pair(static_cast<u32>(result), static_cast<u32>(result >> 32));
    }
}

} // namespace gt::game
