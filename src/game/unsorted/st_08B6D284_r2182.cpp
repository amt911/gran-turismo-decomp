// Structured rewrites of functions from 08B6D284 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Soft-float polynomial in x^2 for the double x = a1:a0 and y = a3:a2, flag t0, through the helpers 0x08B71394 (product),
// 0x08B712B0 (sum) and 0x08B71328 (difference) with the constants at 0x08CB68A0..0x08CB68D4. When |x| <= 0x3E3FFFFF in
// the high word and 0x08B71DC8(x, y) answers 0, the result is x. With t0 set: x + (square*(y/2 + cube*poly) - cube*c8);
// otherwise x - cube*(square*poly + c8). Result pair in v1:v0.
GT_FUNCTION(0x08B6D284u, func_08B6D284, DoubleWord, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 use_y)) {
    u64 both_11 = 0u;
    u64 both_10 = 0u;
    u64 both_9 = 0u;
    u64 both_7 = 0u;
    u64 both_5 = 0u;
    const u32 x_low = a0, x_high = a1;
    const u32 y_low = a2, y_high = a3;
    Frame frame(game, 0x40u);
    put(game, frame.at(8u), y_low);
    put(game, frame.at(0xCu), y_high);
    if (signed_of(0x3E3FFFFFu) >= signed_of(x_high & 0x7FFFFFFFu)) {
        if (func_08B71DC8(game, x_low, x_high) == 0u) {
            return pair(x_low, x_high);
        }
    }
    const u64 both = func_08B71394(game, x_low, x_high, x_low, x_high);
    const u32 square_low = static_cast<u32>(both);
    const u32 square_high = static_cast<u32>(both >> 32);
    const u64 both_2 = func_08B71394(game, x_low, x_high, square_low, square_high);
    const u32 cube_low = static_cast<u32>(both_2);
    const u32 cube_high = static_cast<u32>(both_2 >> 32);
    put(game, frame.at(0u), cube_low);
    put(game, frame.at(4u), cube_high);
    const u64 both_3 = func_08B71394(game, square_low, square_high, word(game, 0x08CB68A0u), word(game, 0x08CB68A4u));
    u32 poly_low = static_cast<u32>(both_3);
    u32 poly_high = static_cast<u32>(both_3 >> 32);
    const u32 c8a8_low = word(game, 0x08CB68A8u), c8a8_high = word(game, 0x08CB68ACu);
    const u64 both_4 = func_08B712B0(game, poly_low, poly_high, c8a8_low, c8a8_high);
    const u32 sum_low = static_cast<u32>(both_4);
    const u32 sum_high = static_cast<u32>(both_4 >> 32);
    poly_low = static_cast<u32>(both_5 = func_08B71394(game, square_low, square_high, sum_low, sum_high));
    poly_high = static_cast<u32>(both_5 >> 32);
    const u32 c8b0_low = word(game, 0x08CB68B0u), c8b0_high = word(game, 0x08CB68B4u);
    const u64 both_6 = func_08B71328(game, poly_low, poly_high, c8b0_low, c8b0_high);
    const u32 diff1_low = static_cast<u32>(both_6);
    const u32 diff1_high = static_cast<u32>(both_6 >> 32);
    poly_low = static_cast<u32>(both_7 = func_08B71394(game, square_low, square_high, diff1_low, diff1_high));
    poly_high = static_cast<u32>(both_7 >> 32);
    const u32 c8b8_low = word(game, 0x08CB68B8u), c8b8_high = word(game, 0x08CB68BCu);
    const u64 both_8 = func_08B712B0(game, poly_low, poly_high, c8b8_low, c8b8_high);
    const u32 sum2_low = static_cast<u32>(both_8);
    const u32 sum2_high = static_cast<u32>(both_8 >> 32);
    poly_low = static_cast<u32>(both_9 = func_08B71394(game, square_low, square_high, sum2_low, sum2_high));
    poly_high = static_cast<u32>(both_9 >> 32);
    const u32 c8c0_low = word(game, 0x08CB68C0u), c8c0_high = word(game, 0x08CB68C4u);
    poly_low = static_cast<u32>(both_10 = func_08B71328(game, poly_low, poly_high, c8c0_low, c8c0_high));
    poly_high = static_cast<u32>(both_10 >> 32);
    const u32 first_low = word(game, frame.at(8u)), first_high = word(game, frame.at(0xCu));
    if (use_y != 0u) {
        const u32 half_low =
            static_cast<u32>(both_11 = func_08B71394(game, first_low, first_high, word(game, 0x08CB68D0u), word(game, 0x08CB68D4u)));
        const u32 half_high = static_cast<u32>(both_11 >> 32);
        const u64 both_12 = func_08B71394(game, word(game, frame.at(0u)), word(game, frame.at(4u)), poly_low, poly_high);
        const u32 term_low = static_cast<u32>(both_12);
        const u32 term_high = static_cast<u32>(both_12 >> 32);
        const u64 both_13 = func_08B712B0(game, half_low, half_high, term_low, term_high);
        const u32 mixed_low = static_cast<u32>(both_13);
        const u32 mixed_high = static_cast<u32>(both_13 >> 32);
        const u64 both_14 = func_08B71394(game, square_low, square_high, mixed_low, mixed_high);
        const u32 square_mixed_low = static_cast<u32>(both_14);
        const u32 square_mixed_high = static_cast<u32>(both_14 >> 32);
        const u64 both_15 = func_08B712B0(game, square_mixed_low, square_mixed_high, word(game, frame.at(8u)), word(game, frame.at(0xCu)));
        const u32 added_low = static_cast<u32>(both_15);
        const u32 added_high = static_cast<u32>(both_15 >> 32);
        const u32 c8c8_low = word(game, 0x08CB68C8u), c8c8_high = word(game, 0x08CB68CCu);
        const u64 both_16 = func_08B71394(game, word(game, frame.at(0u)), word(game, frame.at(4u)), c8c8_low, c8c8_high);
        const u32 scaled_low = static_cast<u32>(both_16);
        const u32 scaled_high = static_cast<u32>(both_16 >> 32);
        const u64 both_17 = func_08B71328(game, added_low, added_high, scaled_low, scaled_high);
        const u32 correction_low = static_cast<u32>(both_17);
        const u32 correction_high = static_cast<u32>(both_17 >> 32);
        const u64 both_18 = func_08B712B0(game, x_low, x_high, correction_low, correction_high);
        const u32 result_low = static_cast<u32>(both_18);
        const u32 result_high = static_cast<u32>(both_18 >> 32);
        return pair(result_low, result_high);
    } else {
        const u64 both_19 = func_08B71394(game, square_low, square_high, poly_low, poly_high);
        const u32 square_poly_low = static_cast<u32>(both_19);
        const u32 square_poly_high = static_cast<u32>(both_19 >> 32);
        const u64 both_20 = func_08B712B0(game, square_poly_low, square_poly_high, word(game, 0x08CB68C8u), word(game, 0x08CB68CCu));
        const u32 with_c8_low = static_cast<u32>(both_20);
        const u32 with_c8_high = static_cast<u32>(both_20 >> 32);
        const u64 both_21 = func_08B71394(game, word(game, frame.at(0u)), word(game, frame.at(4u)), with_c8_low, with_c8_high);
        const u32 correction_low = static_cast<u32>(both_21);
        const u32 correction_high = static_cast<u32>(both_21 >> 32);
        const u64 both_22 = func_08B71328(game, x_low, x_high, correction_low, correction_high);
        const u32 result_low = static_cast<u32>(both_22);
        const u32 result_high = static_cast<u32>(both_22 >> 32);
        return pair(result_low, result_high);
    }
}

} // namespace gt::game
