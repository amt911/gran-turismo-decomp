// Functions from 08B68000 on, in address order.
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// --- 0x08B6A1AC (f12 = x) -> f0 = acos(x) ------------------------------------------------------------------------------
// The libm acosf, branch for branch: |x| == 1 answers 0 or pi, |x| > 1 the guest's (x - x) / (x - x), |x| > 0.49999997
// the square-root form (0x08B6C020) with a Newton correction over the root's truncated mantissa, and |x| > 0x23000000
// the direct polynomial in x * x; smaller magnitudes answer pi / 2 from 0x08CB62CC. Every constant is a table word.
GT_FUNCTION(0x08B6A1ACu, func_08B6A1AC, Float, (Game &game, float x)) {
    Frame frame(game, 0x20u);
    const u32 bits = std::bit_cast<u32>(x);
    // `ins v1, zero, 31, 1`: the magnitude, with the sign bit cleared.
    const u32 magnitude = bits << 1u >> 1u;
    const float one = float_at(game, 0x08CB62F8u);
    if (magnitude == 0x3F800000u) {
        return static_cast<s32>(bits) > 0 ? 0.0f : float_at(game, 0x08CB62C8u);
    }
    if (magnitude > 0x3F800000u) {
        // `sub.s f0, f12, f12` then `div.s f0, f0, f0`: the guest's invalid operation, kept as the FPU provides it.
        const float difference = x - x;
        return difference / difference;
    }
    const float half = float_at(game, 0x08CB6304u);
    const float c1 = float_at(game, 0x08CB62D0u);
    const float c2 = float_at(game, 0x08CB62D4u);
    const float c3 = float_at(game, 0x08CB62E8u);
    const float c4 = float_at(game, 0x08CB62D8u);
    const float c5 = float_at(game, 0x08CB62ECu);
    const float c6 = float_at(game, 0x08CB62DCu);
    const float c7 = float_at(game, 0x08CB62F0u);
    const float c8 = float_at(game, 0x08CB62E0u);
    const float c9 = float_at(game, 0x08CB62F4u);
    const float c10 = float_at(game, 0x08CB62E4u);
    const float tiny = float_at(game, 0x08CB62FCu);
    if (magnitude > 0x3EFFFFFFu) {
        // |x| in (0.49999997, 1): t = (1 - x) / 2 or (x + 1) / 2 on the sign, then the polynomial in t over the root.
        float t;
        if (static_cast<s32>(bits) >= 0) {
            t = (one - x) * half;
        } else {
            t = (x + one) * half;
        }
        const float root = func_08B6C020(game, t);
        float p = t * c1;
        p = p + c2;
        p = t * p;
        p = p - c4;
        p = t * p;
        p = p + c6;
        p = t * p;
        p = p - c8;
        p = t * p;
        p = p + c10;
        p = t * p;
        float q = t * c3;
        q = q - c5;
        q = t * q;
        q = q + c7;
        q = t * q;
        q = q - c9;
        q = t * q;
        q = q + one;
        if (static_cast<s32>(bits) >= 0) {
            // `ins v0, zero, 0, 12`: the root with its low twelve mantissa bits cleared.
            const float truncated = std::bit_cast<float>((std::bit_cast<u32>(root) >> 12u) << 12u);
            const float square = truncated * truncated;
            const float sum = root + truncated;
            float correction = t - square;
            correction = correction / sum;
            float scaled = p / q;
            scaled = root * scaled;
            correction = correction + scaled;
            const float total = truncated + correction;
            return total + total;
        }
        float scaled = p / q;
        scaled = root * scaled;
        scaled = scaled - tiny;
        float total = root + scaled;
        total = total * float_at(game, 0x08CB6308u);
        return total + float_at(game, 0x08CB630Cu);
    }
    if (magnitude <= 0x23000000u) {
        return float_at(game, 0x08CB62CCu);
    }
    // |x| in (1.4e-18, 0.49999997]: the polynomial in x * x, then x - (tiny - x * (s * p / q)).
    const float square = x * x;
    float p = square * c1;
    p = p + c2;
    p = square * p;
    p = p - c4;
    p = square * p;
    p = p + c6;
    p = square * p;
    p = p - c8;
    p = square * p;
    p = p + c10;
    float q = square * c3;
    q = q - c5;
    q = square * q;
    q = q + c7;
    q = square * q;
    q = q - c9;
    q = square * q;
    q = q + one;
    float quotient = square * p;
    quotient = quotient / q;
    quotient = x * quotient;
    float rest = tiny - quotient;
    rest = x - rest;
    return float_at(game, 0x08CB6300u) - rest;
}

GT_FUNCTION(0x08B6AD94u, func_08B6AD94, Float, (Game &game, float x, float y)) {
    constexpr u32 kSignedZeros = 0x08C96218u;
    const u32 x_bits = bits_of(x);
    const u32 sign = x_bits & 0x80000000u;
    s32 hx = static_cast<s32>(x_bits ^ sign);
    const s32 hy = static_cast<s32>(bits_of(y) & 0x7FFFFFFFu);
    const auto signed_zero = [&]() { return float_at(game, kSignedZeros + 4u * (sign >> 31)); };

    if (hy == 0 || hx > 0x7F7FFFFF || hy > 0x7F800000) {
        const float product = hot::psp_mul(x, y);
        return product / product;
    }
    if (hx < hy) {
        return x;
    }
    if (hx == hy) {
        return signed_zero();
    }

    // The unbiased exponents; a denormal counts the shifts that bring its top bit to bit 31.
    s32 ix = (hx >> 23) - 0x7F;
    if (hx <= 0x7FFFFF) {
        ix = -0x7E;
        for (s32 i = static_cast<s32>(static_cast<u32>(hx) << 8); i > 0; i = static_cast<s32>(static_cast<u32>(i) << 1)) --ix;
    }
    s32 iy = (hy >> 23) - 0x7F;
    if (hy <= 0x7FFFFF) {
        iy = -0x7E;
        for (s32 i = static_cast<s32>(static_cast<u32>(hy) << 8); i >= 0; i = static_cast<s32>(static_cast<u32>(i) << 1)) --iy;
    }

    // Both mantissas as 24-bit integers.
    s32 mx = ix >= -0x7E ? ((hx & 0x7FFFFF) | 0x800000) : static_cast<s32>(static_cast<u32>(hx) << (static_cast<u32>(-0x7E - ix)));
    const s32 my = iy >= -0x7E ? ((hy & 0x7FFFFF) | 0x800000) : static_cast<s32>(static_cast<u32>(hy) << (static_cast<u32>(-0x7E - iy)));

    for (s32 steps = ix - iy; steps > 0; --steps) {
        const s32 difference = mx - my;
        if (difference < 0) {
            mx = static_cast<s32>(static_cast<u32>(mx) << 1);
        } else {
            if (difference == 0) {
                return signed_zero();
            }
            mx = static_cast<s32>(static_cast<u32>(difference) << 1);
        }
    }
    if (mx - my >= 0) mx -= my;
    if (mx == 0) {
        return signed_zero();
    }
    while (mx <= 0x7FFFFF) {
        mx = static_cast<s32>(static_cast<u32>(mx) << 1);
        --iy;
    }

    u32 result;
    if (!(iy < -0x7E)) {
        result = sign | (static_cast<u32>(mx - 0x800000) | (static_cast<u32>(iy + 0x7F) << 23));
    } else {
        result = sign | static_cast<u32>(mx >> static_cast<u32>(-0x7E - iy));
    }
    return std::bit_cast<float>(result);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B6AF7C (x in $f12): the natural logarithm of a float — fdlibm's `__ieee754_logf` kernel, read word by word
// from the asm: +-0 answers -two25 / 0 (+-inf), a negative x answers (x - x) / 0 (the 0/0 NaN), anything with the
// exponent field above 0x7F7FFFFF answers x + x (inf or a NaN), a subnormal is scaled up by 2^25 (k -= 25).
// The mantissa then picks x or x/2 around 2^23 + 0x4AFB20 and the exponent k becomes dk; f near 0 (the mantissa
// within 15 of 2^23) takes the R = f*f*(0.5 - f/3) form, everything else s = f/(2 + f) with the Lg1..Lg7 polynomial
// at 0x08CB63C4..0x08CB63F4. The 0xFFCF5C30 / 0x35C288 pair built from the mantissa picks the hfsq form or the
// R form of the correction. Result in $f0 (bits compared), as after each `div.s` / mul.s (psp_mul).
GT_FUNCTION(0x08B6AF7Cu, func_08B6AF7C, Float, (Game &game, float x)) {
    const u32 bits = bits_of(x);
    if ((bits << 1) == 0u) {  // `ins v0, zero, 31, 1` of the raw word: +-0 answers -two25 / 0.0f
        return float_at(game, 0x08CB63B8u) / 0.0f;
    }
    const s32 raw = static_cast<s32>(bits);
    if (raw < 0) {  // negative (and not -0): (x - x) / 0.0f
        return (x - x) / 0.0f;
    }
    if (static_cast<u32>(raw) > 0x7F7FFFFFu) {  // inf or NaN: x + x
        return x + x;
    }
    float value = x;
    u32 value_bits = static_cast<u32>(raw);
    s32 scale = 0;
    if (value_bits <= 0x007FFFFFu) {  // subnormal: x *= two25, k -= 25
        scale = -25;
        value = hot::psp_mul(x, float_at(game, 0x08CB63BCu));
        value_bits = bits_of(value);
    }
    const u32 mantissa = value_bits & 0x007FFFFFu;
    // `i = (ix + (0x95f64 << 3)) & 0x800000; k += i >> 23; x = ix | (i ^ 0x3f800000)`.
    const u32 carry = (mantissa + 0x4AFB20u) & 0x00800000u;
    const u32 exponent_bits = carry != 0u ? (0x00800000u ^ 0x3F800000u) : 0x3F800000u;
    const float reduced = float_of(mantissa | exponent_bits);
    const s32 k = (static_cast<s32>(value_bits) >> 23) + scale - 0x7F + static_cast<s32>(carry >> 23);
    // `(0x007fffff & (0x8000 + ix)) < 0xc000` compiled as `((mantissa + 0xF) & 0x7fffff) < 0x10`.
    const bool near_one = ((mantissa + 0xFu) & 0x007FFFFFu) < 0x10u;

    const float f = reduced - float_at(game, 0x08CB63C0u);  // f12 = x - 1
    if (near_one) {
        if (f == 0.0f) {
            if (k == 0) {
                return 0.0f;
            }
            const float dk = static_cast<float>(k);
            const float high = hot::psp_mul(dk, float_at(game, 0x08CB63C4u));  // ln2_hi
            const float low = hot::psp_mul(dk, float_at(game, 0x08CB63C8u));   // ln2_lo
            return high + low;
        }
        const float third = hot::psp_mul(f, float_at(game, 0x08CB63CCu));  // f * (-1/3)
        const float square = hot::psp_mul(f, f);
        const float poly = third + float_at(game, 0x08CB63D0u);       // + 0.5
        const float r = hot::psp_mul(square, poly);                      // R = f*f*(0.5 - f/3)
        if (k == 0) {
            return f - r;
        }
        const float dk = static_cast<float>(k);
        const float low = hot::psp_mul(dk, float_at(game, 0x08CB63D4u));   // dk * (-ln2_lo)
        const float high = hot::psp_mul(dk, float_at(game, 0x08CB63C4u));  // dk * ln2_hi
        return high - ((r + low) - f);
    }

    const float s = f / (float_at(game, 0x08CB63D8u) + f);  // f6 = f / (2 + f)
    const float dk = static_cast<float>(k);               // f7
    const float z = hot::psp_mul(s, s);                        // f4
    const float w = hot::psp_mul(z, z);                        // f3
    // t2 = z*(Lg1 + w*(Lg3 + w*(Lg5 + w*Lg7))); t1 = w*(Lg2 + w*(Lg4 + w*Lg6)).
    float chain = hot::psp_mul(w, float_at(game, 0x08CB63E8u));  // w * Lg7
    chain = chain + float_at(game, 0x08CB63ECu);            // + Lg5
    chain = hot::psp_mul(w, chain);
    chain = chain + float_at(game, 0x08CB63F0u);            // + Lg3
    chain = hot::psp_mul(w, chain);
    chain = chain + float_at(game, 0x08CB63F4u);            // + Lg1
    const float t2 = hot::psp_mul(z, chain);
    float other = hot::psp_mul(w, float_at(game, 0x08CB63DCu));  // w * Lg6
    other = other + float_at(game, 0x08CB63E0u);            // + Lg4
    other = hot::psp_mul(w, other);
    other = other + float_at(game, 0x08CB63E4u);            // + Lg2
    const float t1 = hot::psp_mul(w, other);
    const float r_sum = t1 + t2;  // f1 = R

    const u32 selector = (mantissa + 0xFFCF5C30u) | (0x35C288u - mantissa);
    if (static_cast<s32>(selector) > 0) {
        const float hfsq = hot::psp_mul(f, hot::psp_mul(f, float_at(game, 0x08CB63D0u)));  // f5 = f * (f * 0.5)
        if (k == 0) {
            return f - (hfsq - hot::psp_mul(s, r_sum + hfsq));
        }
        float inner = r_sum + hfsq;
        const float low = hot::psp_mul(dk, float_at(game, 0x08CB63C8u));   // dk * ln2_lo
        inner = hot::psp_mul(s, inner);
        inner = inner + low;
        inner = hfsq - inner;
        const float high = hot::psp_mul(dk, float_at(game, 0x08CB63C4u));  // dk * ln2_hi
        inner = inner - f;
        return high - inner;
    }
    if (k != 0) {
        float inner = f - r_sum;
        const float low = hot::psp_mul(dk, float_at(game, 0x08CB63D4u));   // dk * (-ln2_lo)
        inner = hot::psp_mul(s, inner);
        inner = inner + low;
        inner = inner - f;
        const float high = hot::psp_mul(dk, float_at(game, 0x08CB63C4u));  // dk * ln2_hi
        return high - inner;
    }
    return f - hot::psp_mul(s, f - r_sum);
}

} // namespace gt::game
