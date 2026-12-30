// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The FPU arithmetic of the console: a NaN operand keeps the first source's sign and payload (quieted).
inline bool ordered_nan(float value) {
    return (bits_of(value) & 0x7FFFFFFFu) > 0x7F800000u;
}
inline float ordered_quiet(float value) {
    return float_of(bits_of(value) | 0x00400000u);
}
inline float ordered_add(float a, float b) {
    if (ordered_nan(a)) return ordered_quiet(a);
    if (ordered_nan(b)) return ordered_quiet(b);
    return a + b;
}
inline float ordered_sub(float a, float b) {
    if (ordered_nan(a)) return ordered_quiet(a);
    if (ordered_nan(b)) return ordered_quiet(b);
    return a - b;
}
inline float ordered_mul(float a, float b) {
    if (ordered_nan(a)) return ordered_quiet(a);
    if (ordered_nan(b)) return ordered_quiet(b);
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return float_of(0x7FC00000u);
    return a * b;
}
inline float ordered_div(float a, float b) {
    if (ordered_nan(a)) return ordered_quiet(a);
    if (ordered_nan(b)) return ordered_quiet(b);
    return a / b;
}

} // namespace

// 0x08B6E920 (f12 = x): the shape of fdlibm's expm1f, returning expm1(x) in f0.
// The constants are floats in .rodata (0x08CB6568..0x08CB65B8).
GT_FUNCTION(0x08B6E920u, compute_exp_minus_one, Float, (Game &game, float x)) {
    const u32 raw = bits_of(x);
    const u32 magnitude = raw & 0x7FFFFFFFu;
    const u32 sign = raw & 0x80000000u;
    float lo = 0.0f;
    s32 k = 0;
    // 0 = reduce by ln2, 1 = k and hi/lo are set, 2 = k == 0
    int stage;
    if (magnitude <= 0x4195B843u) {
        if (magnitude > 0x3EB17218u) {
            if (magnitude > 0x3F851591u) {
                stage = 0;
            } else if (sign != 0u) {
                float t = ordered_add(x, g_exp_input_offset);
                x = ordered_sub(t, g_exp_split_constant_b);
                lo = ordered_sub(ordered_sub(t, x), g_exp_split_constant_b);
                k = -1;
                stage = 1;
            } else {
                float t = ordered_sub(x, g_exp_input_offset);
                x = ordered_sub(t, g_exp_split_constant_a);
                lo = ordered_sub(ordered_sub(t, x), g_exp_split_constant_a);
                k = 1;
                stage = 1;
            }
        } else if (magnitude > 0x32FFFFFFu) {
            stage = 2;
        } else {
            const float t = ordered_add(x, g_exp_t_offset);
            return ordered_sub(x, ordered_sub(t, t));
        }
    } else {
        if (magnitude > 0x7F800000u) {
            return ordered_add(x, x);
        }
        if (magnitude == 0x7F800000u) {
            return sign == 0u ? x : g_08CB6568;
        }
        if (sign != 0u) {
            if (ordered_add(x, g_exp_input_threshold) < 0.0f) {
                return g_08CB6568;
            }
            stage = 0;
        } else if (magnitude > 0x42B17217u) {
            return g_08CB656C;
        } else {
            stage = 0;
        }
    }
    if (stage == 0) {
        float scaled = ordered_mul(x, g_exp_scale_factor);
        const float half = sign == 0u ? g_exp_half_sign_zero : g_exp_half_sign_nonzero;
        scaled = ordered_add(half, scaled);
        k = static_cast<s32>(truncated_word(scaled));
        const float kf = static_cast<float>(k);
        const float hi_term = ordered_mul(kf, g_exp_hi_term_factor);
        const float lo_term = ordered_mul(kf, g_exp_split_constant_a);
        const float t = ordered_add(x, hi_term);
        x = ordered_sub(t, lo_term);
        lo = ordered_sub(ordered_sub(t, x), lo_term);
        stage = 1;
    }
    const float half = g_exp_half_sign_zero;
    const float one = g_exp_one;
    const float hfx = ordered_mul(x, half);
    const float hxs = ordered_mul(x, hfx);
    float series = ordered_add(ordered_mul(hxs, g_exp_series_coeff_1), g_exp_series_coeff_2);
    series = ordered_sub(ordered_mul(hxs, series), g_exp_series_coeff_3);
    series = ordered_add(ordered_mul(hxs, series), g_exp_series_coeff_4);
    series = ordered_sub(ordered_mul(hxs, series), g_exp_series_coeff_5);
    series = ordered_add(ordered_mul(hxs, series), one);
    const float term = ordered_sub(g_exp_term_constant, ordered_mul(hfx, series));
    const float denom = ordered_sub(g_exp_denominator_constant, ordered_mul(x, term));
    const float e = ordered_mul(hxs, ordered_div(ordered_sub(series, term), denom));
    if (k == 0) {
        return ordered_sub(x, ordered_sub(ordered_mul(x, e), hxs));
    }
    float corrected = ordered_sub(ordered_mul(x, ordered_sub(e, lo)), lo);
    const float shifted = ordered_sub(corrected, hxs);
    if (k == -1) {
        return ordered_sub(ordered_mul(ordered_sub(x, shifted), half), half);
    }
    if (k == 1) {
        if (x < g_exp_small_threshold) {
            return ordered_mul(ordered_sub(shifted, ordered_add(x, half)), g_exp_output_scale);
        }
        const float twice = ordered_add(ordered_sub(x, shifted), ordered_sub(x, shifted));
        return ordered_add(twice, one);
    }
    const u32 exponent = static_cast<u32>(k) << 23;
    if (static_cast<u32>(k) + 1u >= 0x3Au) {
        const float y = ordered_sub(one, ordered_sub(shifted, x));
        return ordered_sub(float_of(bits_of(y) + exponent), one);
    } else if (k < 0x17) {
        const s32 shifted_bits = static_cast<s32>(0x01000000) >> (static_cast<u32>(k) & 31u);
        const float y = ordered_sub(float_of(0x3F800000u - static_cast<u32>(shifted_bits)), ordered_sub(shifted, x));
        return float_of(bits_of(y) + exponent);
    } else {
        const float scale = float_of(static_cast<u32>(0x7F - k) << 23);
        const float y = ordered_add(ordered_sub(x, ordered_add(shifted, scale)), one);
        return float_of(bits_of(y) + exponent);
    }
}

} // namespace gt::game
