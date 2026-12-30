// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

inline bool nan_bits(float value) {
    return (std::bit_cast<u32>(value) & 0x7FFFFFFFu) > 0x7F800000u;
}
inline float quiet_bits(float value) {
    return std::bit_cast<float>(std::bit_cast<u32>(value) | 0x00400000u);
}
inline float mul_left(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    if (nan_bits(a) && nan_bits(b)) return quiet_bits(a);
    return a * b;
}
inline float mul_right(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    if (nan_bits(a) && nan_bits(b)) return quiet_bits(b);
    return a * b;
}
inline float add_left(float a, float b) {
    if (nan_bits(a) && nan_bits(b)) return quiet_bits(a);
    return a + b;
}
inline float add_right(float a, float b) {
    if (nan_bits(a) && nan_bits(b)) return quiet_bits(b);
    return a + b;
}

} // namespace

// Evaluates an inverse-trigonometric-style polynomial approximation of `x` (float argument): handles 1, |x| > 1,
// |x| >= 0.5 with fabs/sqrt calls, |x| > 0.25 with a small polynomial, and tiny values; applies x's sign at the end.
GT_FUNCTION(0x08B6A500u, compute_arcsine_2, Float, (Game &game, float x)) {
    const u32 bits = std::bit_cast<u32>(x);
    const u32 magnitude = bits & ~(1u << 31u);  // clears the sign bit
    GT_FRAME(0x20u);
    const float half_pi = g_arcsine_half_pi;
    const float half_pi_low = g_arcsine_half_pi_low;
    const float huge = g_arcsine_huge;
    const float one = g_arcsine_one;
    if (magnitude == 0x3F800000u) return psp_mul(x, half_pi) + psp_mul(x, half_pi_low);
    if (signed_of(magnitude) > signed_of(0x3F800000u)) {
        const float difference = x - x;  // sub.s f0, f12, f12; div.s f12, f0, f0 (a NaN argument keeps its payload)
        return difference / difference;
    }
    // p and q over t, in the asm's operation order (the coefficients of 0x08CB6320..0x08CB6344 carry the magnitude of
    // the signed fdlibm constants, whose signs the subtractions below restore).
    const auto p_over_t = [&](float t) {
        float p = g_arcsine_p_initial;
        p = psp_mul(t, p) + g_arcsine_p_coeff_1;
        p = psp_mul(t, p) - g_arcsine_p_coeff_2;
        p = psp_mul(t, p) + g_arcsine_p_coeff_3;
        p = psp_mul(t, p) - g_arcsine_p_coeff_4;
        p = psp_mul(t, p) + g_arcsine_p_coeff_5;
        return psp_mul(t, p);
    };
    const auto q_over_t = [&](float t, float one_value) {
        float q = g_arcsine_q_initial;
        q = psp_mul(t, q) - g_arcsine_q_coeff_1;
        q = psp_mul(t, q) + g_arcsine_q_coeff_2;
        q = psp_mul(t, q) - g_arcsine_q_coeff_3;
        return psp_mul(t, q) + one_value;
    };
    // |x| >= 0.5: 0x08B663A4 (fabs), z = (1 - |x|) * 0.5, the polynomials, 0x08B6C020 (sqrtf) and the two answers; the
    // sign of x's bit pattern is applied last (08B6A7CC).
    const auto large = [&]() -> float {
        const float magnitude_f = func_08B663A4(game, x);
        // Everything the asm loads after the call (08B6A6D8 onwards) is read after it: the callee may write RAM.
        const float one_after = g_arcsine_one;
        const float z = psp_mul(one_after - magnitude_f, g_arcsine_z_scale);
        float p = g_arcsine_p_initial;
        float q = g_arcsine_q_initial;
        p = mul_left(z, p);
        p = add_left(p, g_arcsine_p_coeff_1);
        q = mul_left(z, q);
        q = q - g_arcsine_q_coeff_1;
        p = mul_left(z, p);
        p = p - g_arcsine_p_coeff_2;
        q = mul_left(z, q);
        q = add_left(q, g_arcsine_q_coeff_2);
        p = mul_left(z, p);
        p = add_right(p, g_arcsine_p_coeff_3);
        q = mul_left(z, q);
        q = q - g_arcsine_q_coeff_3;
        p = mul_left(z, p);
        p = p - g_arcsine_p_coeff_4;
        q = mul_left(z, q);
        p = mul_right(z, p);
        p = add_right(p, g_arcsine_p_coeff_5);
        q = add_left(q, one_after);
        p = mul_right(z, p);
        const float root = compute_square_root(game, z);
        const float w = p / q;
        const float half_pi_after = g_arcsine_half_pi;
        const float tiny_after = g_arcsine_tiny_after;
        float candidate;
        if (signed_of(magnitude) > signed_of(0x3F799999u)) {
            const float sum = root + psp_mul(root, w);
            candidate = half_pi_after - (sum + sum + tiny_after);
        } else {
            const float minus_two_after = g_arcsine_minus_two_after;
            const float quarter_after = g_arcsine_quarter_after;
            const float kept = std::bit_cast<float>((std::bit_cast<u32>(root) >> 12u) << 12u);  // `ins v0, zero, 0, 12`
            const float correction = (z - psp_mul(kept, kept)) / (root + kept);
            float value = psp_mul(w, root + root);
            value = value - (psp_mul(correction, minus_two_after) - tiny_after);
            value = value - (quarter_after + psp_mul(kept, minus_two_after));
            candidate = quarter_after - value;
        }
        return signed_of(bits) > 0 ? candidate : -candidate;
    };
    if (signed_of(magnitude) > signed_of(0x3EFFFFFFu)) return large();
    if (signed_of(magnitude) > signed_of(0x31FFFFFFu)) {
        const float t = psp_mul(x, x);
        return x + psp_mul(x, p_over_t(t) / q_over_t(t, one));
    }
    if (one < x + huge) return x;  // `huge + x > one`: every finite x of this size
    return large();
}

} // namespace gt::game
