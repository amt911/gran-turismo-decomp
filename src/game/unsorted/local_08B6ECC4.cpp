// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

inline float multiply_float(float left, float right) {
    if ((std::isinf(left) && right == 0.0f) || (std::isinf(right) && left == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    const u32 left_bits = std::bit_cast<u32>(left);
    const u32 right_bits = std::bit_cast<u32>(right);
    if ((left_bits & 0x7FFFFFFFu) > 0x7F800000u) return std::bit_cast<float>(left_bits | 0x00400000u);
    if ((right_bits & 0x7FFFFFFFu) > 0x7F800000u) return std::bit_cast<float>(right_bits | 0x00400000u);
    return left * right;
}

} // namespace

// x * 2^n for the float value and integer shift: zero, infinities and NaNs come back (doubled for the last two), a subnormal is
// scaled up by 2^25 first, the exponent field is rewritten when the result is normal, a result below the smallest normal is built
// by scaling the exponent (+ 25) and a huge or tiny one goes through 0x08B6EE30 with a constant.
GT_FUNCTION(0x08B6ECC4u, scale_by_power_of_two, Float, (Game &game, u32 shift, float value)) {
    GT_FRAME(0x20u);
    float x = value;
    const s32 n = static_cast<s32>(shift);
    u32 pattern = std::bit_cast<u32>(x);
    const u32 magnitude = pattern & 0x7FFFFFFFu;
    if (magnitude == 0u) return x;
    const u32 exponent = magnitude >> 23;
    if (magnitude > 0x7F7FFFFFu) return x + x;
    s32 combined;
    if (magnitude > 0x007FFFFFu) {
        combined = static_cast<s32>(exponent) + n;
    } else {
        x = multiply_float(x, g_power_of_two_scale);
        pattern = std::bit_cast<u32>(x);
        const s32 scaled_exponent = static_cast<s32>((pattern >> 23) & 0xFFu) - 25;
        if (n < -50000) return multiply_float(x, g_power_scale_nonoverflow_constant);
        combined = scaled_exponent + n;
    }
    bool overflow = false;
    float constant = 0.0f;
    if (combined < 255) {
        if (combined > 0) {
            pattern = (pattern & ~(0xFFu << 23)) | (static_cast<u32>(combined) << 23);
            return std::bit_cast<float>(pattern);
        }
        if (combined < -22) {
            overflow = 50000 < n;
            constant = float_at(game, overflow ? (&g_power_scale_overflow_constant).address : (&g_power_scale_nonoverflow_constant).address);
        } else {
            pattern = (pattern & ~(0xFFu << 23)) | (static_cast<u32>(combined + 25) << 23);
            return multiply_float(std::bit_cast<float>(pattern), g_power_scale_result_factor);
        }
    } else {
        constant = g_power_scale_overflow_constant;
    }
    const float adjusted = copy_sign_float(game, constant, x);
    return multiply_float(adjusted, constant);
}

} // namespace gt::game
