// Functions that share the helpers of this file.
#include "gt/functions/0890.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

inline float ordered_add(float left, float right) {
    volatile float left_value = left;
    volatile float right_value = right;
    return left_value + right_value;
}

inline float mul_left(float left, float right) {
    volatile float left_value = left;
    volatile float right_value = right;
    if ((std::isinf(left_value) && right_value == 0.0f) || (std::isinf(right_value) && left_value == 0.0f)) {
        return std::bit_cast<float>(0x7FC00000u);
    }
    return left_value * right_value;
}

inline float mul_right(float left, float right) {
    return mul_left(right, left);
}

} // namespace

// Collects up to `max_count` entries of a looped track that lie between a position and a look-ahead distance.
GT_FUNCTION(0x08907BA8u, func_08907BA8, Word, (Game &game, u32 self, u32 out, u32 max_count, u32 ahead, float position)) {
    const s32 max = static_cast<s32>(max_count);
    const float ahead_value = static_cast<float>(static_cast<s32>(ahead));
    Frame frame(game, 0x20u);
    const float target = ordered_add(mul_left(ahead_value, float_at(game, self + 0x14u)), position);
    float limit = func_08907ADC(game, self, target);
    const float length = func_08907A60(game, self);
    s32 index = static_cast<s32>(func_08907B3C(game, self, limit));
    s32 found = 0;
    if (index >= 0) {
        for (;;) {
            const u32 entry = word(game, self + 0x24u) + static_cast<u32>(index) * 124u;
            const float begin = float_at(game, entry + 0x4u);
            const float lap_back = limit - length;
            index = static_cast<s32>(static_cast<u32>(index) + 1u);
            if (!(begin <= limit) || !(found < max)) break;
            if (limit < float_at(game, entry + 0x8u)) {
                put(game, out, entry);
                found += 1;
                out += 4u;
            }
            const s32 count = static_cast<s32>(word(game, self + 0x20u));
            if (!(index < count)) {
                const bool done = limit <= lap_back;
                limit = lap_back;
                index = static_cast<s32>(static_cast<u32>(index) - static_cast<u32>(count));
                if (done) break;
            }
        }
    }
    return static_cast<u32>(found);
}

// Builds a five-float shelving record from an angle, a gain, a divisor and a slope (first variant).
GT_FUNCTION(0x08AD735Cu, func_08AD735C, Word, (Game &game, u32 out, float gain, float angle, float divisor, float level)) {
    Frame frame(game, 0x30u);
    const u32 result = func_08B498AC(game, frame.at(0x0u), frame.at(0x4u), angle);
    const float floor_value = std::bit_cast<float>(0x39800000u);
    const float sine = float_at(game, frame.at(0x0u));
    const float cosine = float_at(game, frame.at(0x4u));
    if (!(floor_value < level)) level = floor_value;
    const float root = std::sqrt(level);
    const float root_root = std::sqrt(root);
    const float less = root - 1.0f;
    const float more = ordered_add(root, 1.0f);
    const float minus_two = mul_left(root, -2.0f);
    const float less_cos = mul_left(less, cosine);
    const float more_cos = mul_left(more, cosine);
    const float more_minus = more - less_cos;
    float less_minus = less - more_cos;
    const float less_plus = ordered_add(less, more_cos);
    const float more_plus = ordered_add(more, less_cos);
    less_minus = ordered_add(less_minus, less_minus);
    const float middle = mul_left(minus_two, less_plus);
    const float alpha = mul_left(root_root, sine) / divisor;
    float scale = ordered_add(alpha, more_minus);
    const float first = more_plus - alpha;
    const float second = ordered_add(alpha, more_plus);
    const float third = more_minus - alpha;
    scale = 1.0f / scale;
    const float third_part = mul_left(root, first);
    const float second_part = mul_left(root, second);
    const float scaled_gain = mul_left(gain, scale);
    put_float(game, out + 0x10u, mul_left(third, scale));
    put_float(game, out + 0x0u, mul_left(second_part, scaled_gain));
    put_float(game, out + 0x4u, mul_right(middle, scaled_gain));
    put_float(game, out + 0x8u, mul_left(third_part, scaled_gain));
    put_float(game, out + 0xCu, mul_left(less_minus, scale));
    return result;
}

// Builds a five-float record (a pitch/drag style parameter set) from an angle and three factors.
GT_FUNCTION(0x08AD7AA0u, func_08AD7AA0, Word, (Game &game, u32 out, float gain, float angle, float divisor, float ratio)) {
    Frame frame(game, 0x30u);
    const u32 result = func_08B498AC(game, frame.at(0x0u), frame.at(0x4u), angle);
    const float side = mul_left(float_at(game, frame.at(0x4u)), -2.0f);
    const float alpha = mul_left(float_at(game, frame.at(0x0u)), 0.5f) / divisor;
    const float floor_value = std::bit_cast<float>(0x39800000u);
    if (!(floor_value < ratio)) ratio = floor_value;
    const float root = std::sqrt(ratio);
    const float inverse = 1.0f / root;
    const float up = mul_left(alpha, root);
    const float low = 1.0f - up;
    const float high = ordered_add(up, 1.0f);
    const float down = mul_left(alpha, inverse);
    const float scale = 1.0f / ordered_add(down, 1.0f);
    const float scaled_gain = mul_right(gain, scale);
    put_float(game, out + 0x10u, mul_left(1.0f - down, scale));
    put_float(game, out + 0x0u, mul_left(high, scaled_gain));
    put_float(game, out + 0x4u, mul_left(side, scaled_gain));
    put_float(game, out + 0x8u, mul_left(low, scaled_gain));
    put_float(game, out + 0xCu, mul_left(side, scale));
    return result;
}

// Builds a five-float shelving record from an angle, a gain, a divisor and a slope (second variant).
GT_FUNCTION(0x08AD7B90u, func_08AD7B90, Word, (Game &game, u32 out, float gain, float angle, float divisor, float level)) {
    Frame frame(game, 0x30u);
    const u32 result = func_08B498AC(game, frame.at(0x0u), frame.at(0x4u), angle);
    const float floor_value = std::bit_cast<float>(0x39800000u);
    const float sine = float_at(game, frame.at(0x0u));
    const float cosine = float_at(game, frame.at(0x4u));
    if (!(floor_value < level)) level = floor_value;
    const float root = std::sqrt(level);
    const float root_root = std::sqrt(root);
    const float less = root - 1.0f;
    const float more = ordered_add(root, 1.0f);
    const float twice = ordered_add(root, root);
    const float less_cos = mul_left(less, cosine);
    const float more_cos = mul_left(more, cosine);
    const float more_plus = ordered_add(more, less_cos);
    float less_plus = ordered_add(less, more_cos);
    const float less_minus = less - more_cos;
    const float more_minus = more - less_cos;
    less_plus = mul_left(less_plus, -2.0f);
    const float middle = mul_left(twice, less_minus);
    const float alpha = mul_left(root_root, sine) / divisor;
    float scale = ordered_add(alpha, more_plus);
    const float first = more_minus - alpha;
    const float second = ordered_add(alpha, more_minus);
    const float third = more_plus - alpha;
    scale = 1.0f / scale;
    const float third_part = mul_left(root, first);
    const float second_part = mul_left(root, second);
    const float scaled_gain = mul_left(gain, scale);
    put_float(game, out + 0x10u, mul_left(third, scale));
    put_float(game, out + 0x0u, mul_left(second_part, scaled_gain));
    put_float(game, out + 0x4u, mul_right(middle, scaled_gain));
    put_float(game, out + 0x8u, mul_left(third_part, scaled_gain));
    put_float(game, out + 0xCu, mul_left(less_plus, scale));
    return result;
}

} // namespace gt::game
