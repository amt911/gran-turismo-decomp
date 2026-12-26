// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08B6ECC4u, func_08B6ECC4, Float, (Game &game, u32 shift, float value)) {
    Frame frame(game, 0x20u);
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
        x = multiply_float(x, float_at(game, 0x08CB65BCu));
        pattern = std::bit_cast<u32>(x);
        const s32 scaled_exponent = static_cast<s32>((pattern >> 23) & 0xFFu) - 25;
        if (n < -50000) return multiply_float(x, float_at(game, 0x08CB65C0u));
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
            constant = float_at(game, overflow ? 0x08CB65C4u : 0x08CB65C0u);
        } else {
            pattern = (pattern & ~(0xFFu << 23)) | (static_cast<u32>(combined + 25) << 23);
            return multiply_float(std::bit_cast<float>(pattern), float_at(game, 0x08CB65C8u));
        }
    } else {
        constant = float_at(game, 0x08CB65C4u);
    }
    const float adjusted = func_08B6EE30(game, constant, x);
    return multiply_float(adjusted, constant);
}

} // namespace gt::game
