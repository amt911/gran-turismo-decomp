// Functions that share the helpers of this file.
#include "gt/types/0890.hpp"
#include "gt/types/08AD.hpp"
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
GT_FUNCTION(0x08907BA8u, collect_entries_in_range, Word, (Game &game, Ptr<Object_08907A60> self, Ptr<u32> out, u32 max_count, u32 ahead, float position)) {
    const s32 max = static_cast<s32>(max_count);
    const float ahead_value = static_cast<float>(static_cast<s32>(ahead));
    GT_FRAME(0x20u);
    const float target = ordered_add(mul_left(ahead_value, self->step_span), position);
    float limit = wrap_into_period(game, self, target);
    const float length = get_inner_step_span(game, self);
    s32 index = static_cast<s32>(find_record_index_by_key(game, self, limit));
    s32 found = 0;
    if (index >= 0) {
        for (;;) {
            const Ptr<Object_08907A60_origin> entry = self->records + static_cast<u32>(index) * 124u;
            const float begin = entry->begin;
            const float lap_back = limit - length;
            index = static_cast<s32>(static_cast<u32>(index) + 1u);
            if (!(begin <= limit) || !(found < max)) break;
            if (limit < entry->upper_bound) {
                *out = entry;
                found += 1;
                ++out;
            }
            const s32 count = static_cast<s32>(self->record_count);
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
GT_FUNCTION(0x08AD735Cu, compute_high_shelf_coefficients, Word, (Game &game, Ptr<Object_08AD735C> out, float gain, float angle, float divisor, float level)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 result = compute_sine_cosine(game, address_of(local_0), &local_4, angle);
    const float floor_value = std::bit_cast<float>(0x39800000u);
    const float sine = local_0;
    const float cosine = local_4;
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
    out->fifth_coefficient = mul_left(third, scale);
    out->first_coefficient = mul_left(second_part, scaled_gain);
    out->second_coefficient = mul_right(middle, scaled_gain);
    out->third_coefficient = mul_left(third_part, scaled_gain);
    out->fourth_coefficient = mul_left(less_minus, scale);
    return result;
}

// Builds a five-float record (a pitch/drag style parameter set) from an angle and three factors.
GT_FUNCTION(0x08AD7AA0u, compute_peaking_coefficients, Word, (Game &game, Ptr<Object_08AD7AA0> out, float gain, float angle, float divisor, float ratio)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 result = compute_sine_cosine(game, address_of(local_0), &local_4, angle);
    const float side = mul_left(local_4, -2.0f);
    const float alpha = mul_left(local_0, 0.5f) / divisor;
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
    out->fifth_coefficient = mul_left(1.0f - down, scale);
    out->first_coefficient = mul_left(high, scaled_gain);
    out->second_coefficient = mul_left(side, scaled_gain);
    out->third_coefficient = mul_left(low, scaled_gain);
    out->fourth_coefficient = mul_left(side, scale);
    return result;
}

// Builds a five-float shelving record from an angle, a gain, a divisor and a slope (second variant).
GT_FUNCTION(0x08AD7B90u, compute_low_shelf_coefficients, Word, (Game &game, Ptr<Object_08AD7B90> out, float gain, float angle, float divisor, float level)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 result = compute_sine_cosine(game, address_of(local_0), &local_4, angle);
    const float floor_value = std::bit_cast<float>(0x39800000u);
    const float sine = local_0;
    const float cosine = local_4;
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
    out->fifth_coefficient = mul_left(third, scale);
    out->first_coefficient = mul_left(second_part, scaled_gain);
    out->f4 = mul_right(middle, scaled_gain);
    out->third_coefficient = mul_left(third_part, scaled_gain);
    out->fourth_coefficient = mul_left(less_plus, scale);
    return result;
}

} // namespace gt::game
