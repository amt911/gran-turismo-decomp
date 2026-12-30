// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

inline bool nan_bits(float value) {
    return (bits_of(value) & 0x7FFFFFFFu) > 0x7F800000u;
}
inline float quiet_nan(float value) {
    u32 bits = bits_of(value);
    if ((bits & 0x7FFFFFFFu) > 0x7F800000u) bits |= 0x00400000u;
    return float_of(bits);
}
inline float mul_first_nan(float first, float second) {
    if (nan_bits(first)) return quiet_nan(first);
    if (nan_bits(second)) return quiet_nan(second);
    return psp_mul(first, second);
}
inline float mul_second_nan(float first, float second) {
    if (nan_bits(second)) return quiet_nan(second);
    if (nan_bits(first)) return quiet_nan(first);
    return psp_mul(first, second);
}

} // namespace

// Computes an exponential-like function of x, selecting scaling and polynomial branches by magnitude and sign.
GT_FUNCTION(0x08B6BE8Cu, compute_hyperbolic_sine, Float, (Game &game, float x)) {
    GT_FRAME(0x20u);
    const u32 magnitude = bits_of(x) & 0x7FFFFFFFu;
    float result = 0.0f;
    if (magnitude > 0x7F7FFFFFu) {
        return x + x;
    }
    const float scale = float_at(game, (bits_of(x) >> 31) != 0u ? data_negative_sine_scale.address : (&g_hyperbolic_sine_positive_scale).address);
    const float constant_c = g_hyperbolic_sine_constant_c;
    bool rational = false;
    if (magnitude > 0x41AFFFFFu) {
        if (magnitude <= 0x42B17217u) {
            const float reduced = func_08B663A4(game, x);
            result = mul_first_nan(scale, func_08B6AB30(game, reduced));
        } else if (magnitude <= 0x42B2D4FCu) {
            const float reduced = func_08B663A4(game, x);
            const float scaled = mul_first_nan(reduced, g_hyperbolic_sine_positive_scale);
            const float root = func_08B6AB30(game, scaled);
            const float first = mul_first_nan(scale, root);
            result = mul_second_nan(first, root);
        } else {
            result = mul_first_nan(x, g_08CB64B8);
        }
    } else if (magnitude > 0x317FFFFFu) {
        rational = true;
    } else if (constant_c < x + g_08CB64B8) {
        result = x;
    } else {
        rational = true;
    }
    if (rational) {
        const float reduced = func_08B663A4(game, x);
        const float t = compute_exp_minus_one(game, reduced);
        if (magnitude > 0x3F7FFFFFu) {
            const float c = g_hyperbolic_sine_constant_c;
            float q = t + c;
            q = t / q;
            q = t + q;
            result = mul_first_nan(scale, q);
        } else {
            const float c = g_hyperbolic_sine_constant_c;
            float square = psp_mul(t, t);
            float twice = t + t;
            const float denom = t + c;
            square = square / denom;
            twice = twice - square;
            result = mul_second_nan(scale, twice);
        }
    }
    return result;
}

} // namespace gt::game
