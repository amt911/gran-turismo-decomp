// Functions that share the helpers of this file.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Float arctangent (fdlibm atanf shape) of x: range-reduces |x| and evaluates the odd polynomial, returning f0.
// NaN inputs/constants can differ only in NaN bits/sign from host add/mul operand order, as the old form did.
GT_FUNCTION(0x08B65F0Cu, compute_arctangent_2, Float, (Game &game, float x)) {
    GT_FRAME(0x10u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 hx = bits_of(x);
    const u32 ix = hx & 0x7FFFFFFFu;
    const auto constant = [&](u32 address) { return float_at(game, address); };
    s32 id;
    if (signed_of(ix) > 0x507FFFFF) {
        if (signed_of(ix) > 0x7F800000) return x + x;
        if (signed_of(hx) <= 0) return (-constant(data_arctangent_offset_1)) - constant(data_arctangent_offset_2);
        return constant(data_arctangent_offset_1) + constant(data_arctangent_offset_2);
    }
    if (signed_of(ix) > 0x3EDFFFFF) {
        const float magnitude = func_08B663A4(game, x);
        if (signed_of(ix) > 0x3F97FFFF) {
            if (signed_of(ix) > 0x401BFFFF) {
                id = 3;
                x = constant(data_arctangent_numerator) / magnitude;
            } else {
                id = 2;
                const float three_halves = constant(data_three_halves);
                const float scaled = psp_mul(magnitude, three_halves);
                const float numerator = magnitude - three_halves;
                x = numerator / (scaled + constant(data_one));
            }
        } else if (signed_of(ix) > 0x3F2FFFFF) {
            id = 1;
            const float one = constant(data_one);
            x = (magnitude - one) / (magnitude + one);
        } else {
            id = 0;
            const float doubled = magnitude + magnitude;
            const float numerator = doubled - constant(data_one);
            x = numerator / (magnitude + constant(data_arctangent_denominator_offset));
        }
    } else {
        id = -1;
        if (!(signed_of(ix) > 0x30FFFFFF)) {
            if (constant(data_one) < x + constant(data_arctangent_threshold)) return x;
        }
    }
    const float z = psp_mul(x, x);
    const float w = psp_mul(z, z);
    float even = psp_mul(w, constant(data_arctangent_even_coeff_1));
    float odd = psp_mul(w, constant(data_arctangent_odd_coeff_1));
    even = even + constant(data_arctangent_even_coeff_2);
    even = psp_mul(w, even);
    odd = odd + constant(data_arctangent_odd_coeff_2);
    even = even + constant(data_arctangent_even_coeff_3);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(data_arctangent_odd_coeff_3);
    even = even + constant(data_arctangent_even_coeff_4);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(data_arctangent_odd_coeff_4);
    even = even + constant(data_arctangent_even_coeff_5);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(data_arctangent_odd_coeff_5);
    even = even + constant(data_arctangent_even_coeff_6);
    odd = psp_mul(w, odd);
    even = psp_mul(z, even);
    if (id < 0) {
        const float sum = even + odd;
        return x - psp_mul(x, sum);
    }
    float rest = even + odd;
    rest = psp_mul(x, rest);
    rest = rest - float_at(game, data_arctangent_subtrahends + static_cast<u32>(id) * 4u);
    rest = rest - x;
    const float result = float_at(game, data_arctangent_minuends + static_cast<u32>(id) * 4u) - rest;
    return signed_of(hx) >= 0 ? result : -result;
}

// Float tangent kernel (fdlibm __kernel_tan shape) of x with y = f1 and iy = a0, over the odd polynomial; returns f0.
// NaN inputs/constants can differ only in NaN bits/sign from host add/mul operand order, as the old form did.
GT_FUNCTION(0x08B6DFD0u, compute_tangent_kernel, Float, (Game &game, u32 iy, float x, float y)) {
    GT_FRAME(0x10u);
    const SavedAndReloaded saved(game, frame, {{31u, 0x0u}});
    const u32 hx = bits_of(x);
    const u32 ix = hx & 0x7FFFFFFFu;
    const auto constant = [&](u32 address) { return float_at(game, address); };
    if (signed_of(ix) <= 0x317FFFFF) {
        if (truncated_word(x) == 0u) {
            if ((ix | (iy + 1u)) == 0u) {
                const float magnitude = func_08B663A4(game, x);
                return constant(data_tangent_kernel_constant_1) / magnitude;
            }
            if (iy == 1u) return x;
            return constant(data_tangent_kernel_constant_2) / x;
        }
    } else if (signed_of(ix) > 0x3F2CA13F) {
        if (signed_of(hx) < 0) {
            x = -x;
            y = -y;
        }
        const float high = constant(data_tangent_high_offset) - x;
        const float low = constant(data_tangent_low_offset) - y;
        y = 0.0f;
        x = high + low;
    }
    const float z = psp_mul(x, x);
    const float w = psp_mul(z, z);
    float odd = psp_mul(w, constant(data_08CB6548));
    float even = psp_mul(w, constant(data_tangent_even_coeff_1));
    odd = odd + constant(data_08CB654C);
    even = even + constant(data_tangent_even_coeff_2);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(data_08CB6550);
    even = even + constant(data_tangent_even_coeff_3);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(data_08CB6554);
    even = even + constant(data_tangent_even_coeff_4);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(data_08CB6558);
    even = even + constant(data_tangent_even_coeff_5);
    odd = psp_mul(w, odd);
    const float xz = psp_mul(x, z);
    float tail = psp_mul(w, even);
    odd = odd + constant(data_08CB655C);
    tail = tail + constant(data_08CB6544);
    odd = psp_mul(z, odd);
    tail = tail + odd;
    const float last = psp_mul(xz, constant(data_08CB6560));
    float inner = psp_mul(xz, tail);
    inner = y + inner;
    float rest = psp_mul(z, inner);
    rest = y + rest;
    rest = rest + last;
    const float sum = x + rest;
    if (signed_of(ix) > 0x3F2CA13F) {
        const float step = static_cast<float>(signed_of(iy));
        const float sign = static_cast<float>(1 - ((signed_of(hx) >> 30) & 2));
        float quotient = psp_mul(sum, sum) / (sum + step);
        quotient = quotient - rest;
        quotient = x - quotient;
        quotient = psp_mul(quotient, constant(data_08CB6564));
        const float inside = step + quotient;
        return psp_mul(sign, inside);
    }
    if (iy == 1u) return sum;
    float inverse = constant(data_tangent_kernel_constant_2) / sum;
    const float head = float_of(bits_of(sum) & ~0xFFFu);
    float correction = head - x;
    correction = rest - correction;
    const float cut = float_of(bits_of(inverse) & ~0xFFFu);
    float product = psp_mul(head, cut);
    const float scaled = psp_mul(correction, cut);
    product = product + constant(data_tangent_kernel_constant_1);
    product = product + scaled;
    inverse = psp_mul(inverse, product);
    return cut + inverse;
}

} // namespace gt::game
