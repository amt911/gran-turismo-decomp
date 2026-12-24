// Structured rewrites of functions from 08B69EBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B69EBC_zr465 {

using namespace gt::game::structured;

// Soft-float square root of the double in a1:a0 (low, high): NaN/infinity goes to 0x08B71394 + 0x08B71328, a negative
// value to 0x08B712B0 + 0x08B71720, +-0 is returned as is; otherwise the mantissa is normalized, the exponent halved and
// the root built bit by bit (22 bits high, 32 low), rounding up when a remainder is left. Result pair in v1:v0.
void func_08B69EBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if ((high & 0x7FF00000u) == 0x7FF00000u) {
        const u32 square_low = call(rt, ctx, 0x08B71394u, {low, high, low, high});
        const u32 square_high = given_high(ctx);
        call(rt, ctx, 0x08B71328u, {low, high, square_low, square_high});
        return;
    }
    if (signed_of(high) <= 0) {
        if (((high & 0x7FFFFFFFu) | low) == 0u) {
            give_pair(ctx, low, high);
            return;
        }
        if (signed_of(high) < 0) {
            const u32 difference_low = call(rt, ctx, 0x08B712B0u, {low, high, low, high});
            const u32 difference_high = given_high(ctx);
            call(rt, ctx, 0x08B71720u, {difference_low, difference_high, difference_low, difference_high});
            return;
        }
    }
    u32 mantissa_high = high;
    u32 mantissa_low = low;
    u32 exponent = static_cast<u32>(signed_of(high) >> 20);
    if (exponent == 0u) {
        if (high == 0u) {
            do {
                mantissa_high = mantissa_low >> 11;
                exponent -= 21u;
                mantissa_low <<= 21;
            } while (mantissa_high == 0u);
        }
        u32 shift = 0u;
        u32 back = 32u;
        if ((mantissa_high & 0x100000u) == 0u) {
            do {
                mantissa_high <<= 1;
                ++shift;
            } while ((mantissa_high & 0x100000u) == 0u);
            back = 32u - shift;
        }
        const u32 carried = mantissa_low >> (back & 31u);
        exponent -= shift;
        mantissa_high |= carried;
        mantissa_low <<= (shift & 31u);
        exponent += 1u;
    }
    const u32 unbiased = exponent - 0x3FFu;
    u32 ix0 = with_bit_field(mantissa_high, 0u, 20u, 12u) | 0x100000u;
    if ((unbiased & 1u) != 0u) {
        ix0 += ix0 + (mantissa_low >> 31);
        mantissa_low <<= 1;
    }
    const u32 half_exponent = static_cast<u32>(signed_of(unbiased) >> 1);
    ix0 += ix0 + (mantissa_low >> 31);
    u32 ix1 = mantissa_low << 1;

    u32 root_high = 0u;
    u32 sum_high = 0u;
    u32 bit = 0x200000u;
    for (u32 count = 22u; count != 0u; --count) {
        const u32 trial = sum_high + bit;
        const u32 carry = ix1 >> 31;
        const bool below = signed_of(ix0) < signed_of(trial);
        ix1 <<= 1;
        if (!below) {
            ix0 -= trial;
            root_high += bit;
            sum_high = trial + bit;
        }
        ix0 += carry + ix0;
        bit >>= 1;
    }

    u32 root_low = 0u;
    u32 sum_low = 0u;
    bit = 0x80000000u;
    for (u32 count = 32u; count != 0u; --count) {
        const u32 trial = bit + sum_low;
        const u32 borrow = ix1 < trial ? 1u : 0u;
        const bool take = signed_of(sum_high) < signed_of(ix0) || (sum_high == ix0 && borrow == 0u);
        if (take) {
            ix0 -= sum_high;
            ix1 -= trial;
            root_low += bit;
            sum_low = trial + bit;
            if ((trial & 0x80000000u) != 0u && signed_of(sum_low) >= 0) sum_high += 1u;
            ix0 -= borrow;
        }
        const u32 doubled = (ix1 >> 31) + ix0;
        bit >>= 1;
        ix1 <<= 1;
        ix0 += doubled;
    }

    u32 result_low = root_low >> 1;
    if ((ix0 | ix1) != 0u) {
        if (root_low == 0xFFFFFFFFu) {
            root_high += 1u;
            result_low = 0u;
        } else {
            result_low = (root_low + (root_low & 1u)) >> 1;
        }
    }
    const u32 result_base = static_cast<u32>(signed_of(root_high) >> 1) + 0x3FE00000u;
    if ((root_high & 1u) != 0u) result_low |= 0x80000000u;
    give_pair(ctx, result_low, result_base + (half_exponent << 20));
}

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
    if (!(signed_of(0x3E3FFFFFu) < signed_of(x_high & 0x7FFFFFFFu))) {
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
    if (use_y != 0u) {
        const u32 half_low = call(rt, ctx, 0x08B71394u, {y_low, y_high, word(rt, 0x08CB68D0u), word(rt, 0x08CB68D4u)});
        const u32 half_high = given_high(ctx);
        const u32 term_low = call(rt, ctx, 0x08B71394u, {cube_low, cube_high, poly_low, poly_high});
        const u32 term_high = given_high(ctx);
        const u32 mixed_low = call(rt, ctx, 0x08B712B0u, {half_low, half_high, term_low, term_high});
        const u32 mixed_high = given_high(ctx);
        const u32 square_mixed_low = call(rt, ctx, 0x08B71394u, {square_low, square_high, mixed_low, mixed_high});
        const u32 square_mixed_high = given_high(ctx);
        const u32 added_low = call(rt, ctx, 0x08B712B0u, {square_mixed_low, square_mixed_high, y_low, y_high});
        const u32 added_high = given_high(ctx);
        const u32 scaled_low = call(rt, ctx, 0x08B71394u,
                                    {cube_low, cube_high, word(rt, 0x08CB68C8u), word(rt, 0x08CB68CCu)});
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
        const u32 correction_low = call(rt, ctx, 0x08B71394u, {cube_low, cube_high, with_c8_low, with_c8_high});
        const u32 correction_high = given_high(ctx);
        const u32 result_low = call(rt, ctx, 0x08B71328u, {x_low, x_high, correction_low, correction_high});
        const u32 result_high = given_high(ctx);
        give_pair(ctx, result_low, result_high);
    }
}

} // namespace st_08B69EBC_zr465
} // namespace gt::game

GT_DECOMP(0x08B69EBCu, gt::game::st_08B69EBC_zr465::func_08B69EBC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B6D284u, gt::game::st_08B69EBC_zr465::func_08B6D284, gt::ReturnKind::DoubleWord);
