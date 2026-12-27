// Functions that share the helpers of this file.
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Float arctangent (fdlibm atanf shape) of x: range-reduces |x| and evaluates the odd polynomial, returning f0.
// NaN inputs/constants can differ only in NaN bits/sign from host add/mul operand order, as the old form did.
GT_FUNCTION(0x08B65F0Cu, func_08B65F0C, Float, (Game &game, float x)) {
    Frame frame(game, 0x10u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 hx = bits_of(x);
    const u32 ix = hx & 0x7FFFFFFFu;
    const auto constant = [&](u32 address) { return float_at(game, address); };
    s32 id;
    if (signed_of(ix) > 0x507FFFFF) {
        if (signed_of(ix) > 0x7F800000) return x + x;
        if (signed_of(hx) <= 0) return (-constant(0x08CB6264u)) - constant(0x08CB6268u);
        return constant(0x08CB6264u) + constant(0x08CB6268u);
    }
    if (signed_of(ix) > 0x3EDFFFFF) {
        const float magnitude = func_08B663A4(game, x);
        if (signed_of(ix) > 0x3F97FFFF) {
            if (signed_of(ix) > 0x401BFFFF) {
                id = 3;
                x = constant(0x08CB627Cu) / magnitude;
            } else {
                id = 2;
                const float three_halves = constant(0x08CB6278u);
                const float scaled = psp_mul(magnitude, three_halves);
                const float numerator = magnitude - three_halves;
                x = numerator / (scaled + constant(0x08CB6270u));
            }
        } else if (signed_of(ix) > 0x3F2FFFFF) {
            id = 1;
            const float one = constant(0x08CB6270u);
            x = (magnitude - one) / (magnitude + one);
        } else {
            id = 0;
            const float doubled = magnitude + magnitude;
            const float numerator = doubled - constant(0x08CB6270u);
            x = numerator / (magnitude + constant(0x08CB6274u));
        }
    } else {
        id = -1;
        if (!(signed_of(ix) > 0x30FFFFFF)) {
            if (constant(0x08CB6270u) < x + constant(0x08CB626Cu)) return x;
        }
    }
    const float z = psp_mul(x, x);
    const float w = psp_mul(z, z);
    float even = psp_mul(w, constant(0x08CB6280u));
    float odd = psp_mul(w, constant(0x08CB6298u));
    even = even + constant(0x08CB6284u);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB629Cu);
    even = even + constant(0x08CB6288u);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB62A0u);
    even = even + constant(0x08CB628Cu);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB62A4u);
    even = even + constant(0x08CB6290u);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB62A8u);
    even = even + constant(0x08CB6294u);
    odd = psp_mul(w, odd);
    even = psp_mul(z, even);
    if (id < 0) {
        const float sum = even + odd;
        return x - psp_mul(x, sum);
    }
    float rest = even + odd;
    rest = psp_mul(x, rest);
    rest = rest - float_at(game, 0x08C96024u + static_cast<u32>(id) * 4u);
    rest = rest - x;
    const float result = float_at(game, 0x08C96034u + static_cast<u32>(id) * 4u) - rest;
    return signed_of(hx) >= 0 ? result : -result;
}

// Float tangent kernel (fdlibm __kernel_tan shape) of x with y = f1 and iy = a0, over the odd polynomial; returns f0.
// NaN inputs/constants can differ only in NaN bits/sign from host add/mul operand order, as the old form did.
GT_FUNCTION(0x08B6DFD0u, func_08B6DFD0, Float, (Game &game, u32 iy, float x, float y)) {
    Frame frame(game, 0x10u);
    const SavedAndReloaded saved(game, frame, {{31u, 0x0u}});
    const u32 hx = bits_of(x);
    const u32 ix = hx & 0x7FFFFFFFu;
    const auto constant = [&](u32 address) { return float_at(game, address); };
    if (signed_of(ix) <= 0x317FFFFF) {
        if (truncated_word(x) == 0u) {
            if ((ix | (iy + 1u)) == 0u) {
                const float magnitude = func_08B663A4(game, x);
                return constant(0x08CB6520u) / magnitude;
            }
            if (iy == 1u) return x;
            return constant(0x08CB6524u) / x;
        }
    } else if (signed_of(ix) > 0x3F2CA13F) {
        if (signed_of(hx) < 0) {
            x = -x;
            y = -y;
        }
        const float high = constant(0x08CB6528u) - x;
        const float low = constant(0x08CB652Cu) - y;
        y = 0.0f;
        x = high + low;
    }
    const float z = psp_mul(x, x);
    const float w = psp_mul(z, z);
    float odd = psp_mul(w, constant(0x08CB6548u));
    float even = psp_mul(w, constant(0x08CB6530u));
    odd = odd + constant(0x08CB654Cu);
    even = even + constant(0x08CB6534u);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB6550u);
    even = even + constant(0x08CB6538u);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB6554u);
    even = even + constant(0x08CB653Cu);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB6558u);
    even = even + constant(0x08CB6540u);
    odd = psp_mul(w, odd);
    const float xz = psp_mul(x, z);
    float tail = psp_mul(w, even);
    odd = odd + constant(0x08CB655Cu);
    tail = tail + constant(0x08CB6544u);
    odd = psp_mul(z, odd);
    tail = tail + odd;
    const float last = psp_mul(xz, constant(0x08CB6560u));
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
        quotient = psp_mul(quotient, constant(0x08CB6564u));
        const float inside = step + quotient;
        return psp_mul(sign, inside);
    }
    if (iy == 1u) return sum;
    float inverse = constant(0x08CB6524u) / sum;
    const float head = float_of(bits_of(sum) & ~0xFFFu);
    float correction = head - x;
    correction = rest - correction;
    const float cut = float_of(bits_of(inverse) & ~0xFFFu);
    float product = psp_mul(head, cut);
    const float scaled = psp_mul(correction, cut);
    product = product + constant(0x08CB6520u);
    product = product + scaled;
    inverse = psp_mul(inverse, product);
    return cut + inverse;
}

} // namespace gt::game
