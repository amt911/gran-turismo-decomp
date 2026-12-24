// Structured rewrites of functions from 08B6D284 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6D284_r2182 {

using namespace gt::game::structured;

// Soft-float polynomial in x^2 for the double x = a1:a0 and y = a3:a2, flag t0, through the helpers 0x08B71394 (product),
// 0x08B712B0 (sum) and 0x08B71328 (difference) with the constants at 0x08CB68A0..0x08CB68D4. When |x| <= 0x3E3FFFFF in
// the high word and 0x08B71DC8(x, y) answers 0, the result is x. With t0 set: x + (square*(y/2 + cube*poly) - cube*c8);
// otherwise x - cube*(square*poly + c8). Result pair in v1:v0.
void func_08B6D284(Runtime &rt, AllegrexContext &ctx) {
    const u32 x_low = argument(ctx, 0), x_high = argument(ctx, 1);
    const u32 y_low = argument(ctx, 2), y_high = argument(ctx, 3);
    const u32 use_y = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(8u), y_low);
    put(rt, frame.at(0xCu), y_high);
    if (signed_of(0x3E3FFFFFu) >= signed_of(x_high & 0x7FFFFFFFu)) {
        if (call(rt, ctx, 0x08B71DC8u, {x_low, x_high, y_low, y_high}) == 0u) {
            give_pair(ctx, x_low, x_high);
            return;
        }
    }
    const u32 square_low = call(rt, ctx, 0x08B71394u, {x_low, x_high, x_low, x_high});
    const u32 square_high = given_high(ctx);
    const u32 cube_low = call(rt, ctx, 0x08B71394u, {x_low, x_high, square_low, square_high});
    const u32 cube_high = given_high(ctx);
    put(rt, frame.at(0u), cube_low);
    put(rt, frame.at(4u), cube_high);
    u32 poly_low = call(rt, ctx, 0x08B71394u,
                        {square_low, square_high, word(rt, 0x08CB68A0u), word(rt, 0x08CB68A4u)});
    u32 poly_high = given_high(ctx);
    const u32 c8a8_low = word(rt, 0x08CB68A8u), c8a8_high = word(rt, 0x08CB68ACu);
    const u32 sum_low = call(rt, ctx, 0x08B712B0u, {poly_low, poly_high, c8a8_low, c8a8_high});
    const u32 sum_high = given_high(ctx);
    poly_low = call(rt, ctx, 0x08B71394u, {square_low, square_high, sum_low, sum_high});
    poly_high = given_high(ctx);
    const u32 c8b0_low = word(rt, 0x08CB68B0u), c8b0_high = word(rt, 0x08CB68B4u);
    const u32 diff1_low = call(rt, ctx, 0x08B71328u, {poly_low, poly_high, c8b0_low, c8b0_high});
    const u32 diff1_high = given_high(ctx);
    poly_low = call(rt, ctx, 0x08B71394u, {square_low, square_high, diff1_low, diff1_high});
    poly_high = given_high(ctx);
    const u32 c8b8_low = word(rt, 0x08CB68B8u), c8b8_high = word(rt, 0x08CB68BCu);
    const u32 sum2_low = call(rt, ctx, 0x08B712B0u, {poly_low, poly_high, c8b8_low, c8b8_high});
    const u32 sum2_high = given_high(ctx);
    poly_low = call(rt, ctx, 0x08B71394u, {square_low, square_high, sum2_low, sum2_high});
    poly_high = given_high(ctx);
    const u32 c8c0_low = word(rt, 0x08CB68C0u), c8c0_high = word(rt, 0x08CB68C4u);
    poly_low = call(rt, ctx, 0x08B71328u, {poly_low, poly_high, c8c0_low, c8c0_high});
    poly_high = given_high(ctx);
    const u32 first_low = word(rt, frame.at(8u)), first_high = word(rt, frame.at(0xCu));
    if (use_y != 0u) {
        const u32 half_low =
            call(rt, ctx, 0x08B71394u, {first_low, first_high, word(rt, 0x08CB68D0u), word(rt, 0x08CB68D4u)});
        const u32 half_high = given_high(ctx);
        const u32 term_low = call(rt, ctx, 0x08B71394u,
                                  {word(rt, frame.at(0u)), word(rt, frame.at(4u)), poly_low, poly_high});
        const u32 term_high = given_high(ctx);
        const u32 mixed_low = call(rt, ctx, 0x08B712B0u, {half_low, half_high, term_low, term_high});
        const u32 mixed_high = given_high(ctx);
        const u32 square_mixed_low = call(rt, ctx, 0x08B71394u, {square_low, square_high, mixed_low, mixed_high});
        const u32 square_mixed_high = given_high(ctx);
        const u32 added_low = call(rt, ctx, 0x08B712B0u,
                                   {square_mixed_low, square_mixed_high, word(rt, frame.at(8u)), word(rt, frame.at(0xCu))});
        const u32 added_high = given_high(ctx);
        const u32 c8c8_low = word(rt, 0x08CB68C8u), c8c8_high = word(rt, 0x08CB68CCu);
        const u32 scaled_low = call(rt, ctx, 0x08B71394u,
                                    {word(rt, frame.at(0u)), word(rt, frame.at(4u)), c8c8_low, c8c8_high});
        const u32 scaled_high = given_high(ctx);
        const u32 correction_low = call(rt, ctx, 0x08B71328u, {added_low, added_high, scaled_low, scaled_high});
        const u32 correction_high = given_high(ctx);
        const u32 result_low = call(rt, ctx, 0x08B712B0u, {x_low, x_high, correction_low, correction_high});
        const u32 result_high = given_high(ctx);
        give_pair(ctx, result_low, result_high);
    } else {
        const u32 square_poly_low = call(rt, ctx, 0x08B71394u, {square_low, square_high, poly_low, poly_high});
        const u32 square_poly_high = given_high(ctx);
        const u32 with_c8_low = call(rt, ctx, 0x08B712B0u,
                                     {square_poly_low, square_poly_high, word(rt, 0x08CB68C8u), word(rt, 0x08CB68CCu)});
        const u32 with_c8_high = given_high(ctx);
        const u32 correction_low = call(rt, ctx, 0x08B71394u,
                                        {word(rt, frame.at(0u)), word(rt, frame.at(4u)), with_c8_low, with_c8_high});
        const u32 correction_high = given_high(ctx);
        const u32 result_low = call(rt, ctx, 0x08B71328u, {x_low, x_high, correction_low, correction_high});
        const u32 result_high = given_high(ctx);
        give_pair(ctx, result_low, result_high);
    }
}

} // namespace st_08B6D284_r2182
} // namespace gt::game

GT_DECOMP(0x08B6D284u, gt::game::st_08B6D284_r2182::func_08B6D284, gt::ReturnKind::DoubleWord);
