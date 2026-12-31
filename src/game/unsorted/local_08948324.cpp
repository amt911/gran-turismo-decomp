// Functions that share the helpers of this file.
#include "gt/globals/08CF2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

struct Sides {
    float value[2];
    float sum[2];
};

enum class Band { AboveZeroNear, AboveZeroFar, BelowZeroNear, BelowZeroFar };

void apply_band(Sides &sides, float half, float blend, Band which) {
    const float plus = hot::psp_mul(blend, half + 1.0f);
    const float minus = hot::psp_mul(blend, 1.0f - half);
    switch (which) {
    case Band::AboveZeroNear:  // 0x089485D0: value0 = blend * (1 - half), clamp it at -1 after value1's edge.
        sides.value[0] = minus;
        sides.value[1] = plus;
        if (1.0f < sides.value[1]) {
            const float excess = sides.value[1] - 1.0f;
            sides.value[1] = 1.0f;
            sides.value[0] = sides.value[0] - excess;
        }
        if (sides.value[0] < -1.0f) sides.value[0] = -1.0f;
        break;
    case Band::AboveZeroFar:  // 0x08948664: the other way round.
        sides.value[0] = minus;
        sides.value[1] = plus;
        if (1.0f < sides.value[0]) {
            const float excess = sides.value[0] - 1.0f;
            sides.value[0] = 1.0f;
            sides.value[1] = sides.value[1] - excess;
        }
        if (sides.value[1] < -1.0f) sides.value[1] = -1.0f;
        break;
    case Band::BelowZeroNear:  // 0x08948904: value0 = blend * (half + 1), clamped at -1, then value1 at 0.
        sides.value[0] = plus;
        sides.value[1] = minus;
        if (sides.value[0] < -1.0f) {
            const float excess = sides.value[0] + 1.0f;
            sides.value[0] = -1.0f;
            sides.value[1] = sides.value[1] - excess;
        }
        if (0.0f < sides.value[1]) sides.value[1] = 0.0f;
        break;
    case Band::BelowZeroFar:  // 0x08948998: the other way round.
        sides.value[0] = plus;
        sides.value[1] = minus;
        if (sides.value[1] < -1.0f) {
            const float excess = sides.value[1] + 1.0f;
            sides.value[1] = -1.0f;
            sides.value[0] = sides.value[0] - excess;
        }
        if (0.0f < sides.value[0]) sides.value[0] = 0.0f;
        break;
    }
}

} // namespace

// 0x08948324 (a0 = object): per-frame update; a1 is not read. Returns the accessor's answer in v0, as the original leaves it.
GT_FUNCTION(0x08948324u, update_front_wheel_torques, Void, (Game &game, Ptr<Car> object)) {
    GT_FRAME(0x60u);
    const Ptr<CarState> state = object->state;
    const Ptr<Object_0893EB08> unit = address_of(object->record->vehicle_state);

    const float scale = func_0895549C(game, object);
    const u32 mode = static_cast<u8>(static_cast<u8>(state->f5F9));
    state->drive_torque = 0.0f;
    const float target = mode == 3u ? float(state->throttle) : float(state->throttle_input);
    const float rate = apply_limiter_with_hysteresis(game, object, target);
    const float facing = static_cast<float>(static_cast<s16>(static_cast<u16>(u16(state->rpm_limit))));
    float blend = g_wheel_torque_blend;
    float side = hot::psp_mul(rate, facing);
    side = hot::psp_mul(side, std::bit_cast<float>(0x38DBC304u));

    constexpr float kOne = 1.0f;
    const float turn = get_scaled_ratio_minus_one(game, object);
    const float decay = kOne - blend;
    const float curve = g_08CF2EA4;
    const float divisor = g_08CF2EA8;
    side = side + hot::psp_mul(turn, curve);
    const float doubled = divisor + divisor;
    side = hot::psp_mul(side, blend);
    side = side / decay;
    blend = side / doubled;
    if (kOne < blend) {
        blend = kOne;
    } else if (blend < -kOne) {
        blend = -kOne;
    }
    const float curvature = get_normalized_value_in_range(game, object);
    const float eased = curvature + hot::psp_mul(kOne - curvature, g_curvature_blend_ratio);
    if (eased < blend) blend = eased;

    const float drag = std::bit_cast<float>(0x3A832920u);
    const float dead_zone = std::bit_cast<float>(0x3E8E38E4u);
    bool inside[2] = {false, false};
    for (u32 i = 0u; i < 2u; ++i) {
        const Ptr<Object_08948324_side_state> side_state = get_indexed_state_member(game, object, i);
        float sideways = side_state->f34;
        if (sideways < 0.0f) sideways = -sideways;
        inside[i] = sideways < dead_zone;  // a NaN is not inside
        const Ptr<Object_08948324_same> same = get_indexed_state_member(game, object, i);
        const float limit = g_torque_limit_15;
        float slip = same->slip;
        if (slip < 0.0f) slip = -slip;
        float scaled = hot::psp_mul(hot::psp_mul(sideways, slip), drag);
        if (limit < scaled) scaled = limit;
        add_to_level_capped(game, object, hot::psp_mul(scaled, scale));
    }

    const float spin = hot::psp_mul(unit->axle_torque_factors[0u], std::bit_cast<float>(0x40C90FDBu));
    const float spun = hot::psp_mul(hot::psp_mul(spin, std::bit_cast<float>(0x411CCCCDu)), std::bit_cast<float>(0x44330CCDu));
    const float distance = spun / std::bit_cast<float>(0x4230851Eu);

    Sides sides{{blend, blend}, {0.0f, 0.0f}};
    if (0.0f < blend) {
        // 0x08948560: blend above zero.
        const float bound = hot::psp_mul(g_torque_bound_scale, g_torque_bound_11);
        const float pressed = get_limited_lateral_acceleration(game, object);
        float position = hot::psp_mul(pressed, g_torque_press_step_2);
        const float released = func_089564D8(game, object);
        position = position - hot::psp_mul(released, g_torque_release_step_1);
        const float band_width = g_torque_band_width_3;
        if (0.0f < position) {
            position = position - band_width;
            if (!(position < 0.0f)) apply_band(sides, hot::psp_mul(position, 0.5f), blend, Band::AboveZeroNear);
        } else if (position < 0.0f) {
            position = position + band_width;
            if (!(0.0f < position)) apply_band(sides, hot::psp_mul(position, 0.5f), blend, Band::AboveZeroFar);
        }
        // 0x089486C8: the lower clamp is -bound, the upper one bound (`f23` = bound).
        for (u32 i = 0u; i < 2u; ++i) {
            if (!inside[i]) {
                const Ptr<Object_08948324_side_state_v2> side_state = get_indexed_state_member(game, object, i);
                const float ratio = side_state->f34;
                const float factor = hot::psp_mul(distance, g_08CF2EA8) / ratio;
                float scaled = hot::psp_mul(sides.value[i], factor);
                if (ratio < 0.0f) scaled = -scaled;
                if (bound < scaled) {
                    scaled = bound;
                } else if (scaled < -bound) {
                    scaled = -bound;
                }
                sides.value[i] = scaled;  // the clamped value is the one kept
                float sum = hot::psp_mul(ratio, scaled) / distance;
                if (ratio < 0.0f) sum = -sum;
                sides.sum[i] = sum;
            } else if (state->brake == 0.0f) {  // bc1fl skips the two stores when it is not zero
                sides.sum[i] = 0.0f;
                sides.value[i] = bound;
            }
        }
        const float total = hot::psp_mul(scale, sides.sum[0] + sides.sum[1]);
        if (0.0f < total) {
            const float shrink = draw_from_stored_level(game, object, total) / total;
            sides.value[1] = hot::psp_mul(shrink, sides.value[1]);
            sides.sum[0] = hot::psp_mul(sides.sum[0], shrink);
            sides.value[0] = hot::psp_mul(shrink, sides.value[0]);
            sides.sum[1] = hot::psp_mul(shrink, sides.sum[1]);
        }
        const float sum = (0.0f < sides.sum[0] ? sides.sum[0] : 0.0f) + (0.0f < sides.sum[1] ? sides.sum[1] : 0.0f);
        state->drive_torque = sum / g_08CF2EA8;
        if (static_cast<u8>(static_cast<u8>(state->gear)) == 0u) {
            sides.value[0] = -sides.value[0];
            sides.value[1] = -sides.value[1];
        }
        const Ptr<Object_08948324_first> first = get_indexed_state_member(game, object, 0u);
        const float first_sum = first->torque + sides.value[0];
        first->torque = first_sum;  // before the second call
        const Ptr<Object_08948324_second> second = get_indexed_state_member(game, object, 1u);
        second->torque += sides.value[1];
        return;  // v0 = `second`
    }

    // 0x08948894: blend at or below zero.
    const float bound = hot::psp_mul(g_torque_bound_scale, g_torque_bound_13);
    const float pressed = get_limited_lateral_acceleration(game, object);
    float position = hot::psp_mul(pressed, g_torque_press_step_5);
    const float released = func_089564D8(game, object);
    position = position - hot::psp_mul(released, g_torque_release_step_4);
    const float band_width = g_torque_band_width_6;
    if (0.0f < position) {
        position = position - band_width;
        if (!(position < 0.0f)) apply_band(sides, hot::psp_mul(position, 0.5f), blend, Band::BelowZeroNear);
    } else if (position < 0.0f) {
        position = position + band_width;
        if (!(0.0f < position)) apply_band(sides, hot::psp_mul(position, 0.5f), blend, Band::BelowZeroFar);
    }
    // 0x089489FC: the same shape with -bound / bound as the clamp and the per-side value added at +0x9C.
    for (u32 i = 0u; i < 2u; ++i) {
        float value = sides.value[i];
        if (!inside[i]) {
            const Ptr<Object_08948324_side_state_v3> side_state = get_indexed_state_member(game, object, i);
            const float ratio = side_state->f34;
            float scaled = hot::psp_mul(value, hot::psp_mul(distance, g_08CF2EA8) / ratio);
            if (ratio < 0.0f) scaled = -scaled;
            if (scaled < -bound) {
                value = -bound;
            } else if (bound < scaled) {
                value = bound;
            } else {
                value = scaled;
            }
        }
        if (static_cast<u8>(static_cast<u8>(state->gear)) == 0u) value = -value;
        const Ptr<Object_08948324_side_state_v4> side_state = get_indexed_state_member(game, object, i);
        side_state->f9C = value + side_state->f9C;
    }
}

} // namespace gt::game
