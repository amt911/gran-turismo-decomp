// Functions from 08944000 on, in address order.
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x0894419C (no arguments): fills the timer tables. Six bytes at 0x08CF2AF0 get 0, six at 0x08CF2AE8 get 10 and six at
// 0x08CF2AE0 get 1; the loop walks the index 1, 2, 3 and again 5, 6, 7 (it increments once more before testing `>= 6`),
// which is exactly six stores per table. Then build_inverse_divisor_table() and fill_percentage_ramp_table() fill the level tables. Eleven rounds
// store 0.01 * (50 + 10k - 40) at 0x08CF2B8C + 4k, 0.01 * (50 + 10k) at 0x08CF2BBC + 4k and 0.01 * (44 + 7k) at both
// 0x08CF2B2C + 4k and 0x08CF2B5C + 4k; the last round clears 0x08CF2AF8 and stores k/10 at 0x08CF2AFC + 4k for k = 0..10.
// v0 is 0.
GT_FUNCTION(0x0894419Cu, initialize_lookup_tables, Void, (Game &game)) {
    GT_FRAME(0x10u);
    for (u32 index = 0u; index < 6u; ++index) table_channel_lower_limits[index] = 0u;
    for (u32 index = 0u; index < 6u; ++index) table_channel_upper_limits[index] = 0x0Au;
    for (u32 index = 0u; index < 6u; ++index) table_channel_rates[index] = 1u;
    build_inverse_divisor_table(game);
    fill_percentage_ramp_table(game);
    for (u32 round = 0u; round < 11u; ++round) {
        const u32 high = 50u + 10u * round;
        const u32 low = 44u + 7u * round;
        const float third = hot::psp_mul(static_cast<float>(high - 40u), 0.01f);
        const float second = hot::psp_mul(static_cast<float>(high), 0.01f);
        const float first = hot::psp_mul(static_cast<float>(low), 0.01f);
        put_float(game, data_grip_value_braking + 4u * round, third);
        put_float(game, data_grip_value_no_braking + 4u * round, second);
        put_float(game, data_grip_scale_braking + 4u * round, first);
        put_float(game, data_grip_scale_no_braking + 4u * round, first);
    }
    g_balance_level_factor_table = 0u;
    for (u32 index = 0u; index < 11u; ++index)
        put_float(game, data_tenths_lookup_table + 4u * index, static_cast<float>(index) / 10.0f);
}

GT_FUNCTION(0x08944378u, func_08944378, Word, (Game &game, Ptr<Object_088A6068_1> self)) {
    return self->f128 == 0x202u ? 1u : 0u;
}

// clamp_byte_pair_to_step(u8 *a, u8 *b): both bytes stepped by clamp_byte_to_step(byte, 5, 50, 5).
GT_FUNCTION(0x089443BCu, clamp_byte_pair_to_step, Void, (Game &game, u32 a, u32 b)) {
    GT_FRAME(0x10u);
    for (const u32 at : {a, b})
        put8(game, at, static_cast<u8>(static_cast<u8>((clamp_byte_to_step(game, u8_at(game, at), 5u, 50u, 5u)))));
}

// step_clamped_level(this) -> when func_08944378 allows and the two levels +0x12C / +0x12D differ, clamp_byte_to_step
// of +0x12A with them stepped (clamp_byte_pair_to_step); else 0.
GT_FUNCTION(0x08944418u, step_clamped_level, Word, (Game &game, Ptr<Object_088A6068_1> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    if (func_08944378(game, self) == 0u) return 0u;
    const u32 second = self->f12D;
    const u32 first = self->f12C;
    if (second == first) return 0u;
    put8(game, frame.at(1u), static_cast<u8>(static_cast<u8>(second)));
    local_0 = static_cast<u8>(static_cast<u8>(first));
    (void)clamp_byte_pair_to_step(game, address_of(local_0), frame.at(1u));
    return clamp_byte_to_step(game, self->f12A, local_0, u8_at(game, frame.at(1u)), 5u);
}

// reset_balance_to_default(this): the car's (+0x8) six balance bytes +0x540.. (16 cleared first) = the average of the
// two default tables 0x08CF2AF0 and 0x08CF2AE8.
GT_FUNCTION(0x08944484u, reset_balance_to_default, Void, (Game &game, Ptr<Car> owner)) {
    const Ptr<CarState> car = owner->state;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_memset(game, car + 1344u, 0u, 16u);
    }
    for (u32 i = 0u; i < 6u; ++i) {
        const s32 sum = table_channel_lower_limits[i] + table_channel_upper_limits[i];
        car->balance[i] = static_cast<u8>(static_cast<u8>((static_cast<u32>(sum / 2))));
    }
}

// -1 unless 1 <= number <= 6. The two outputs that are not null are filled, for number 2 from the bytes +0x16 / +0x17 of the record at +0x270,
// else from the signed byte tables at 0x08CF2AF0 and 0x08CF2AE8. The result is the signed byte at +0x540 + number - 1 of the car state.
GT_FUNCTION(0x089444F8u, get_balance_and_limits, Word, (Game &game, Ptr<Car> self, s32 number, Ptr<u32> first_out, Ptr<u32> second_out)) {
    const Ptr<CarState> state = self->state;
    if (number <= 0 || number >= 7) {
        return 0xFFFFFFFFu;
    }
    const u32 index = static_cast<u32>(number - 1);
    if (index == 1u) {
        const Ptr<Object_0893EB08> record = address_of(self->record->vehicle_state);
        if (first_out != 0u) *first_out = record->channel_floor;
        if (second_out != 0u) *second_out = record->f17;
    } else {
        if (first_out != 0u) *first_out = static_cast<u32>(table_channel_lower_limits[index]);
        if (second_out != 0u) *second_out = static_cast<u32>(table_channel_upper_limits[index]);
    }
    return static_cast<u32>(state->balance[index]);
}

// has_balance_or_override(this) -> 1 when this->ptr8's signed byte at +3 is 2 or its byte at +0xE is set,
// else whether get_balance_and_limits(this, 4, 0, 0) is positive.
GT_FUNCTION(0x08944588u, has_balance_or_override, Word, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> q = self->state;
    u32 result = 1u;
    if (q->balance_mode != 2 && q->override_flag == 0u) {
        GT_FRAME(0x10u);
        result = static_cast<s32>(get_balance_and_limits(game, self, 4u, 0u, 0u)) > 0 ? 1u : 0u;
    }
    return result;
}

// get_balance_level_factor(this, x) -> x, or for a car not in mode 2 (+0x8's +0x3) nor flagged (+0xE) with kind-4
// parts (is_action_allowed) the factor of the table at 0x08CF2AF8 for get_balance_and_limits's count (0..10).
GT_FUNCTION(0x089446C0u, get_balance_level_factor, Float, (Game &game, Ptr<Car> self, float result)) {
    const Ptr<CarState> state = self->state;
    if (state->balance_mode != 2 && state->override_flag == 0u) {
        GT_FRAME(0x20u);
        if (static_cast<s32>(is_action_allowed(game, self, 4u)) > 0) {
            auto count = static_cast<s32>(get_balance_and_limits(game, self, 4u, 0u, 0u));
            count = count < 0 ? 0 : std::min(count, 10);
            result = float_at(game, &g_balance_level_factor_table + (static_cast<u32>(count) << 2));
        }
    }
    return result;
}

// scale_grip_by_balance_level(this, braking, x) -> x scaled by the grip table for the surface step get_balance_and_limits finds
// (0..10; tables 0x08CF2B2C / 0x08CF2B5C by braking), or the replacement table value (0x08CF2B8C /
// 0x08CF2BBC) when the override flag (0x08CF2B28) is off and has_balance_or_override holds; x itself for a car in
// state 2 or flagged (+0xE), or when is_action_allowed finds no surface.
GT_FUNCTION(0x08944768u, scale_grip_by_balance_level, Float, (Game &game, Ptr<Car> self, u32 braking, float x)) {
    const Ptr<CarState> record = self->state;
    if (record->balance_mode == 2) return x;
    if (record->override_flag != 0u) return x;
    GT_FRAME(0x20u);
    const u32 kind = braking != 0u ? 6u : 5u;
    if (static_cast<s32>(is_action_allowed(game, self, kind)) <= 0) return x;
    auto step = static_cast<s32>(get_balance_and_limits(game, self, kind, 0u, 0u));
    step = step < 0 ? 0 : std::min(step, 10);
    const auto index = static_cast<u32>(step) * 4u;
    if (g_balance_mode != 0u || has_balance_or_override(game, self) == 0u) {
        return hot::psp_mul(x, float_at(game, (braking == 0u ? data_grip_scale_no_braking.address : data_grip_scale_braking.address) + index));
    } else {
        return float_at(game, (braking != 0u ? data_grip_value_braking.address : data_grip_value_no_braking.address) + index);
    }
}

GT_FUNCTION(0x08944A70u, func_08944A70, Word, (Game &)) {
    return table_08CF2BEC;
}

// Static initialiser: constructs the global when asked to.
GT_FUNCTION(0x08944A7Cu, init_static_global, Void, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) func_08946698(game, table_08CF2BEC);
}

// load_two_setting_bytes(): two settings bytes of D_08CDE508 (+0x18F and +0x18E) become D_08CF2E9C (the float byte@0x18F * 0.01f + 1.0f) and D_08CF2EA0 (the word byte@0x18E). v0 = the high half of
// the address (0x08CF0000), v1 = the second byte, f0 = 1.0f and f1 = the float, as the instructions leave them.
GT_FUNCTION(0x089455E0u, load_two_setting_bytes, Void, (Game &game)) {
    const float scale = static_cast<float>(static_cast<s32>((g_setting_scale)));
    const u32 second = g_second_setting_byte;
    g_traction_control_enabled = second;
    const float result = hot::psp_mul(scale, float_of(0x3C23D70Au)) + float_of(0x3F800000u);
    g_traction_control_scale = result;
}

// Small readers: func_08945628 (1), func_088F8A14(this, i) (the signed byte i at +0x24), func_08B2080C
// (+0x8 minus +0x4), func_089499F8 (whether the byte at +0x158 is 9).
GT_FUNCTION(0x08945628u, func_08945628, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08945630u, is_value_nonzero, Word, (Game &game, Ptr<Object_08945630> control)) {
    const float control_value = control->traction_gain;
    const float zero = 0.0f;
    return control_value == zero ? 0u : 1u;
}

// func_08945654(this): +0x570 = the float at +0x534, +0x574 = 0.
GT_FUNCTION(0x08945654u, func_08945654, Void, (Game &game, Ptr<CarState> constants)) {
    const float reset_value = constants->throttle_input;
    constants->traction_control_velocity = 0.0f;
    constants->traction_control_position = reset_value;
}

GT_FUNCTION(0x08945DB0u, step_ramp_and_damped_spring, Void, (Game &game, Ptr<Car> car)) {
    GT_FRAME(0x20u);
    const Ptr<CarState> state = car->state;
    const float limit = state->speed_limit;
    const float answer = func_0895549C(game, car);
    // f718 moves toward f714 by at most `step`
    const float step = hot::psp_mul(answer, std::bit_cast<float>(0x42DE38E4u));
    const float current = state->spring_current;
    const bool below = current < limit;
    const float up = step + current;
    const float down = current - step;
    float next = down;
    if (below) {
        next = up;
        if (limit < up) next = limit;
    } else if (down < limit) {
        next = limit;
    }
    state->spring_current = next;

    // damped spring from f720 (value) and f71C (its rate of change) toward f6B8
    const float value = state->velocity_factor;
    const float change = state->spring_change;
    const float time_step = std::bit_cast<float>(0x3C88AB7Cu);
    const float acceleration = hot::psp_mul(state->lateral_acceleration - value, 200.0f) + hot::psp_mul(change, -20.0f);
    const float next_change = change + hot::psp_mul(acceleration, time_step);
    const float moved = hot::psp_mul(next_change, time_step);
    state->spring_change = next_change;
    state->velocity_factor = value + moved;
}

// Copies the eight words of the block at a1 (+0x00..+0x1C) to fields +0x4D0..+0x4EC of the block at word(owner + 8), and clears
// its word at +0x72C. Returns the block in v0.
GT_FUNCTION(0x08945E80u, copy_eight_words_and_reset, Void, (Game &game, Ptr<Car> owner, Ptr<u32> source)) {
    const Ptr<CarState> target = owner->state;
    u32 words[8];
    for (unsigned i = 0; i < 8; ++i) words[i] = source[i];
    for (unsigned i = 0; i < 8; ++i) target->f4D0[i] = words[i];
    target->f72C = 0u;
}

GT_FUNCTION(0x08945ECCu, func_08945ECC, Word, (Game &game, Ptr<Car> self)) {
    return self->state + 0x4D0u;
}

GT_FUNCTION(0x08945ED8u, func_08945ED8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08945EE0u, func_08945EE0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08945EE8u, func_08945EE8, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> answer = self->state;
    answer->f728 = 0u;
    answer->phase = 0.0f;
}

// get_value_or_difference(this, k) -> of this->+8's floats a = +0x724, b = +0x728: k 0 -> a - b, k 1 -> b, else a.
GT_FUNCTION(0x08945EF8u, get_value_or_difference, Float, (Game &game, Ptr<Car> self, u32 k)) {
    const Ptr<CarState> inner = self->state;
    const Ptr<Object_08945EF8_object> object = pointer_cast<Object_08945EF8_object>(inner);
    if (k == 0u) {
        const float subtrahend = object->f728;
        return object->f724 - subtrahend;
    }
    return float_of(word(game, object + (k != 1u ? 0x724u : 0x728u)));
}

// update_ground_height_and_tilt(self): reads the four parts get_indexed_state_member(self, i) (float +0xBC each, kept at sp+0..0xC); the body
// self+8 copies +0x10/+0x14 to +0x40/+0x44. Unless func_0894CCB8() and func_089557BC(self) are both non-zero, with
// a..d the four floats and s = limits(self+0xC)+0x20: x = a + (c - a)s, y = b + s(d - b), w = |+0x18 x compute_sine(body+0x6FC)|,
// h = |+0x1C x compute_sine(body+0x700)|; body+0x708 = compute_arctangent2(((a+b) - (c+d)) x 0.5, w), +0x70C = compute_arctangent2(x - y, h),
// +0x48 = (x + y) x 0.5. Otherwise body+0x48 = float +0xC of func_0893C780(self, 0). Ends in compute_rotation_axes over the body's fields.
GT_FUNCTION(0x08945F6Cu, update_ground_height_and_tilt, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x60u);
    const Ptr<CarState> body = self->state;
    const Ptr<CarRecord> limits = self->record;
    float part[4];
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_08945F6C_entry> entry = get_indexed_state_member(game, self, i);
        part[i] = entry->fBC;
        put_float(game, frame.at(i * 4u), part[i]);
    }
    body->ground_x = body->position[0u];
    body->ground_y = body->position[1u];
    if (func_0894CCB8(game) != 0u && func_089557BC(game, self) != 0u) {
        const Ptr<Object_08945F6C_point> point = func_0893C780(game, self, 0u);
        body->ground_height = point->ground_height;
    } else {
        const float scale = limits->axle_shares[0u];
        const float across = hot::psp_mul(part[2] - part[0], scale);
        const float down = hot::psp_mul(scale, part[3] - part[1]);
        const float first_sum = part[0] + part[1];
        const float second_sum = part[2] + part[3];
        const float x = part[0] + across;
        const float y = part[1] + down;
        const float width_scale = limits->wheel_base;
        const float height_scale = limits->track;
        float width = hot::psp_mul(width_scale, compute_sine(game, body->euler[0u]));
        float height = hot::psp_mul(height_scale, compute_sine(game, body->euler[1u]));
        if (width < 0.0f) width = -width;
        if (height < 0.0f) height = -height;
        body->ground_pitch[0u] = std::bit_cast<u32>(compute_arctangent2(game, hot::psp_mul(first_sum - second_sum, 0.5f), width));
        body->ground_roll = compute_arctangent2(game, x - y, height);
        body->ground_height = hot::psp_mul(x + y, 0.5f);
    }
    frame.close();
    compute_rotation_axes(game, address_of(body->forward_axis), address_of(body->side_axis), address_of(body->ground_normal), body + 0x708u, address_of(body->ground_roll), address_of(body->euler[2u]));
}

// update_euler_angle_rates(this): the car state's (+0x8) steering geometry from the angles +0x6FC / +0x700 (compute_sine_cosine
// sine and cosine) — +0x6EC, +0x6E4 and +0x6E8 — skipped while the first cosine is near zero.
GT_FUNCTION(0x08946598u, update_euler_angle_rates, Void, (Game &game, Ptr<Car> car)) {
    const Ptr<CarState> state = car->state;
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    (void)compute_sine_cosine(game, address_of(local_4), &local_0, state->euler[0u]);
    const float c0 = local_0;
    if (c0 < std::bit_cast<float>(0x3A83126Fu) && std::bit_cast<float>(0xBA83126Fu) < c0) return;
    (void)compute_sine_cosine(game, frame.at(12u), &local_8, state->euler[1u]);
    const float inverse = 1.0f / local_0;
    const float a = state->body_pitch_rate, b = state->body_yaw_rate, offset = state->roll_rate;
    const float c1 = local_8, sine = float_at(game, frame.at(12u));
    state->yaw_rate = std::bit_cast<u32>(hot::psp_mul(inverse, hot::psp_mul(b, c1) - hot::psp_mul(a, sine)));
    state->pitch_rate = hot::psp_mul(a, c1) + hot::psp_mul(b, sine);
    const float twist = hot::psp_mul(hot::psp_mul(b, c1) - hot::psp_mul(a, sine), local_4);
    state->euler_roll_rate = offset + hot::psp_mul(inverse, twist);
}

GT_FUNCTION(0x08946688u, func_08946688, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08946690u, func_08946690, Void, (Game &game, Ptr<u8> self)) {
    *self = 0u;
}

GT_FUNCTION(0x08946698u, func_08946698, Void, (Game &game, Ptr<u8> self)) {
    *self = 0u;
}

// load_parameters_once(this, v, force): unless the byte +0x0 is set and force is 0: load_settings_ratios(this + 0x29C), convert_raw_parameter_tables(this +
// 4, v or 0 for -1), and the byte +0x0 = 1.
GT_FUNCTION(0x089466A0u, load_parameters_once, Void, (Game &game, Ptr<Object_089426C4_5> self, u32 value_or_none, u32 force)) {
    const u32 value = value_or_none == 0xFFFFFFFFu ? 0u : value_or_none;
    if ((force & 255u) == 0u && self->is_loaded != 0u) return;
    GT_FRAME(0x10u);
    (void)load_settings_ratios(game, address_of(self->settings_ratios));
    (void)convert_raw_parameter_tables(game, address_of(self->parameter_record), value);
    self->is_loaded = 1u;
}

GT_FUNCTION(0x08946708u, func_08946708, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08946710u, func_08946710, Word, (Game &game, Ptr<u16> destination, u32 value)) {
    *destination = static_cast<u16>(value);
    return 1u;
}

GT_FUNCTION(0x0894671Cu, func_0894671C, Word, (Game &game, Ptr<Object_0894161C> self, Ptr<float> value)) {
    self->keys = value;
    return 1u;
}

GT_FUNCTION(0x08946728u, func_08946728, Word, (Game &game, Ptr<Object_0894161C> self, Ptr<float> value)) {
    self->f8 = value;
    return 1u;
}

// check_three_conditions_and_clear(this, _, a, c) -> (0 < (func_08946710(this, ...) & func_0894671C(this, a))) & func_08946728(this, c); the bytes +0x3 and +0x2 are cleared.
GT_FUNCTION(0x08946734u, check_three_conditions_and_clear, Word, (Game &game, Ptr<Object_0894161C> self, u32 value, Ptr<float> a, Ptr<float> c)) {
    GT_FRAME(0x20u);
    u32 both = func_08946710(game, pointer_cast<u16>(self), value);
    both &= func_0894671C(game, self, a);
    const u32 last = func_08946728(game, self, c);
    both = both > 0u ? 1u : 0u;
    self->f3 = 0u;
    const u32 result = both & last;
    self->f2 = 0u;
    return result;
}

// evaluate_curve_at(curve, x) -> the curve's value at x: count (s16) at +0x0, ascending keys at +0x4, values at
// +0x8; clamped to the end values, linear between the two keys around x.
GT_FUNCTION(0x089467ACu, evaluate_curve_at, Float, (Game &game, Ptr<Object_0894161C> curve, float x)) {
    const Ptr<float> keys = curve->keys;
    const auto last = static_cast<u32>(curve->key_count - 1);
    const auto key = [&](u32 i) { return float(keys[i]); };
    const auto value = [&](u32 i) { return float(curve->f8[i]); };
    if (x <= key(0u)) {
        return value(0u);
    }
    if (key(last) <= x) {
        return value(last);
    }
    u32 i = 1u;
    if (last >= 2u && !(x < key(1u))) {
        for (i = 2u; i != last; ++i) {
            if (x < key(i)) break;
        }
    }
    const float low_key = key(i - 1u), low = value(i - 1u), high = value(i);
    return low + hot::psp_mul(x - low_key, high - low) / (key(i) - low_key);
}

// evaluate_curve_by_bisection(curve, x) -> as evaluate_curve_at, the segment found by bisection while more than four keys
// remain (a key equal to x gives its value directly), then linearly.
GT_FUNCTION(0x089468C0u, evaluate_curve_by_bisection, Float, (Game &game, Ptr<Object_0894161C> curve, float x)) {
    const Ptr<float> keys = curve->keys;
    const auto last = static_cast<u32>(curve->key_count - 1);
    const auto key = [&](u32 i) { return float(keys[i]); };
    const auto value = [&](u32 i) { return float(curve->f8[i]); };
    if (x <= key(0u)) {
        return value(0u);
    }
    if (key(last) <= x) {
        return value(last);
    }
    u32 low = 0u;
    u32 high = last;
    if (!(last < 4u)) {
        do {
            const u32 middle = (low + high) >> 1;
            const float at = key(middle);
            if (x < at) {
                high = middle;
            } else if (x == at) {
                return value(middle);
            } else {
                low = middle;
            }
        } while (!(high - low < 4u));
    }
    u32 i = low;
    if (low < high && !(x < key(low))) {
        i = high;
        for (u32 j = low + 1u; j != high; ++j) {
            if (x < key(j)) {
                i = j;
                break;
            }
        }
    }
    const float upper_key = key(i), lower_key = key(i - 1u);
    const float lower = value(i - 1u), upper = value(i);
    return lower + hot::psp_mul(upper - lower, x - lower_key) / (upper_key - lower_key);
}

// The value of a keyed curve at a time: linear between keys, cut to zero where the values are not negative.
GT_FUNCTION(0x08946A28u, evaluate_negative_curve_at, Float, (Game &game, Ptr<Object_08946A28> curve, float time)) {
    const Ptr<float> keys = curve->keys;
    if (time <= *keys) {
        return *curve->f4;
    }
    const s32 count = curve->count;
    const Ptr<float> values = curve->f4;
    float value = *values;
    const s32 last = count - 1;
    if (last <= 0) {
        return value;
    }
    if (0.0f <= value) {
        return 0.0f;
    }
    s32 i = 0;
    for (;;) {
        const u32 offset = static_cast<u32>(i) * 4u;
        const float next_key = float_at(game, keys + offset + 0x4u);
        if (!(next_key < time)) {
            const float key = float_at(game, keys + offset);
            const float part = (time - key) / (next_key - key);
            const float next_value = float_at(game, values + offset + 0x4u);
            return hot::psp_mul(part, next_value) + hot::psp_mul(value, 1.0f - part);
        }
        const float reached = float_at(game, values + offset + 0x4u);
        i += 1;
        if (i == last) {
            return reached;
        }
        value = values[i];
        if (0.0f <= value) {
            return 0.0f;
        }
    }
}

// evaluate_positive_curve_at(curve, x) -> as evaluate_curve_at walked from the top: count (s16) at +0x0, values at +0x4,
// keys at +0x8. The last value when x <= the last key; going down, 0 at a value <= 0, else the blend with
// the key below once that key is not under x, the first value when the walk reaches it.
GT_FUNCTION(0x08946B38u, evaluate_positive_curve_at, Float, (Game &game, Ptr<Object_08946B38> curve, float x)) {
    const Ptr<float> keys = curve->keys;
    const Ptr<float> values = curve->f4;
    const auto key = [&](s32 i) { return float(keys[i]); };
    const auto value = [&](s32 i) { return float(values[i]); };
    s32 i = curve->count - 1;
    if (x <= key(i) || i <= 0) {
        return value(i);
    }
    for (;;) {
        const float current = value(i);
        if (current <= 0.0f) {
            return 0.0f;
        }
        const float below = key(i - 1);
        if (!(below < x)) {
            const float t = (x - key(i)) / (below - key(i));
            return hot::psp_mul(t, value(i - 1)) + hot::psp_mul(current, 1.0f - t);
        }
        if (--i == 0) {
            return value(0);
        }
    }
}

// `value` divided by the float of the car record chosen by `pair` / 2
GT_FUNCTION(0x08946C58u, func_08946C58, Float, (Game &game, Ptr<CarRecord> record, u32 pair, float value)) {
    return value / record->vehicle_state.fB8[static_cast<s32>(pair) >> 1];
}

// update_drive_and_slope_forces(this): the car's (+0x8) steering loads +0x57C / +0x580 (evaluate_curve_at_input / apply_optional_rational_scaling of
// +0x170 of +0xC at +0x590), the four wheels' contact terms (+0xA0 of get_indexed_state_member(i), from
// func_0893C780(i)'s normal and the car's +0x1C..+0x24) and -(their weighted sum + +0x6A0 + +0x684) into
// +0x6AC; then compute_wheel_intensity_and_angle(this).
GT_FUNCTION(0x08946D80u, update_drive_and_slope_forces, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> car = self->state;
    {
        GT_FRAME(0x30u);
        const Ptr<Object_0894BFA0> body = address_of(self->record->engine);
        (void)update_rate_factors(game, self);
        (void)compute_slope_force_and_grip(game, self);
        car->engine_torque = evaluate_curve_at_input(game, address_of(body->f0), car->engine_speed);
        car->extra_torque = apply_optional_rational_scaling(game, body, car->engine_speed);
        const float base = car->f6A0 + car->slope_force;
        float sum = 0.0f;
        for (u32 i = 0u; i < 4u; ++i) {
            const Ptr<Object_08946D80_wheel> wheel = get_indexed_state_member(game, self, i);
            const Ptr<Object_0893CF04_normal> normal = func_0893C780(game, self, i);
            const float nz = normal->z, ny = normal->y, nx = normal->x;
            const float term = hot::psp_mul(hot::psp_mul(nx, ny), car->forward.x) + hot::psp_mul(hot::psp_mul(-nz, ny), car->forward.y) +
                               hot::psp_mul(hot::psp_mul(ny, ny) - 1.0f, car->forward.z);
            wheel->fA0 = term;
            sum = sum + hot::psp_mul(term, wheel->f54);
        }
        car->f6AC = -(base + sum);
    }
    compute_wheel_intensity_and_angle(game, self);
}

// compute_wheel_drive_forces(car): brake assist and wheel drive force (constants = car+8, state = car+0xC, settings = car->0 +
// 0x64). While func_0895EA38 / func_0895EA44 of the settings enable it (and constants+0xC bit 0x10 is clear), each
// wheel's slip +0xB4 (EA38) or +0xB0 (EA44) is mapped through the settings' piecewise thresholds to a grip factor
// +0x5C (multiplied in when both are on) and, unless the other mode wins, an indicator byte +0xB9; the factor is then
// held at least at the tyre's +0x68 (get_slot_by_row_and_column). Then, per wheel, the tyre (state+0x4A0 + 0x268 * slot from
// state+0x1318) sets the contact record of get_indexed_member (+0x20 slot % 3, +0x21 flags) and the drive force +0x58 is the
// load +0x54 scaled by func_08946C58 / evaluate_curve_at, the surface (+0x228 when the geometry of func_0893C780 has bit
// 0x40 in +0x2F), the grip factor, +0xA8 (when update_surface_coefficients allows), the axle's state+0x1350 and the tyre grip at
// +0x8 + 4 * compound; the steering terms adjust the contact's +0x14.
GT_FUNCTION(0x08946EC0u, compute_wheel_drive_forces, Void, (Game &game, Ptr<Car> car)) {
    GT_FRAME(0x60u);
    const auto trunc = [&](float value) { return truncated_word(value); };
    const Ptr<Object_0895E63C> settings = address_of(car->world->wheel_record);
    const Ptr<CarState> constants = car->state;
    const Ptr<CarRecord> state = car->record;
    const auto slip_mode = [&] { return func_0895EA38(game, settings) != 0u; };
    const auto lock_mode = [&] { return func_0895EA44(game, settings) != 0u; };
    const auto wheel_of = [&](u32 index) { return get_indexed_state_member(game, car, index); };
    constexpr float kFine = std::bit_cast<float>(0x427F999Au);
    constexpr float kCoarse = std::bit_cast<float>(0x41FF3333u);
    bool grip_scaled = false;
    if ((slip_mode() || lock_mode()) && (constants->state_flags & 0x10u) == 0u) {
        if (slip_mode()) {
            for (u32 index = 0u; index < 4u; ++index) {
                const Ptr<Object_08946EC0_wheel> wheel = wheel_of(index);
                const float slip = wheel->fB4;
                const float top = settings->top_value;
                u32 indicator;
                if (top <= slip) {
                    wheel->fB4 = top;
                    wheel->f5C = 1.0f - settings->f1C;
                    if (lock_mode()) continue;
                    indicator = 0x7Fu;
                } else if (settings->lower_slip_threshold <= slip) {
                    const float from = settings->lower_slip_threshold;
                    const float t = (slip - from) / (top - from);
                    const float base = settings->base_value_2;
                    wheel->f5C = (1.0f - base) - hot::psp_mul(t, settings->f1C - base);
                    if (lock_mode()) continue;
                    indicator = 1.0f <= t ? 0x7Fu : trunc(hot::psp_mul(t, kFine)) + 0x40u;
                } else if (settings->upper_slip_threshold <= slip) {
                    const float from = settings->upper_slip_threshold;
                    const float t = (slip - from) / (settings->lower_slip_threshold - from);
                    const float base = settings->fC;
                    wheel->f5C = (1.0f - base) - hot::psp_mul(t, settings->base_value_2 - base);
                    if (lock_mode()) continue;
                    indicator = 1.0f <= t ? 0x40u : trunc(hot::psp_mul(t, kCoarse)) + 0x20u;
                } else if (0.0f <= slip) {
                    const float t = slip / settings->upper_slip_threshold;
                    wheel->f5C = 1.0f - hot::psp_mul(t, settings->fC);
                    if (lock_mode()) continue;
                    indicator = 1.0f <= t ? 0x20u : trunc(hot::psp_mul(t, kCoarse));
                } else if (slip < settings->negative_slip_threshold) {
                    wheel->f5C = 1.0f;
                    if (lock_mode()) continue;
                    indicator = 0x80u;
                } else if (lock_mode()) {
                    wheel->f5C = 1.0f;
                    if (lock_mode()) continue;
                    indicator = 0x80u;
                } else {
                    const float t = wheel->fB4 / settings->negative_slip_threshold;
                    wheel->f5C = 1.0f - hot::psp_mul(t, settings->reduction_factor);
                    indicator = 1.0f <= t ? 0xC1u : 0u - trunc(hot::psp_mul(t, kFine));
                }
                wheel->fB9 = indicator;
            }
        }
        if (lock_mode()) {
            for (u32 index = 0u; index < 4u; ++index) {
                const Ptr<Object_08946EC0_wheel_v2> wheel = wheel_of(index);
                const float slip = wheel->fB0;
                const float start = settings->slip_start;
                float factor;
                u32 indicator;
                if (start < slip) {
                    float t = (slip - start) / (settings->slip_end - start);
                    float scaled;
                    if (1.0f < t) {
                        scaled = kFine;
                        t = 1.0f;
                    } else {
                        scaled = hot::psp_mul(t, kFine);
                    }
                    const float base = settings->base_factor;
                    indicator = trunc(scaled) + 0x40u;
                    factor = (1.0f - base) - hot::psp_mul(t, settings->end_factor - base);
                } else if (0.0f <= slip) {
                    const float t = slip / start;
                    indicator = trunc(hot::psp_mul(t, kFine));
                    factor = 1.0f - hot::psp_mul(t, settings->base_factor);
                } else {
                    const float low = settings->low_value;
                    factor = 1.0f;
                    indicator = 0x80u;
                    if (low <= slip) {
                        const float t = slip / low;
                        indicator = 0u - trunc(hot::psp_mul(t, kFine));
                        factor = 1.0f - hot::psp_mul(t, settings->scaling_reduction);
                    }
                }
                wheel->fB9 = indicator;
                if (slip_mode()) factor = hot::psp_mul(factor, wheel->f5C);
                wheel->f5C = factor;
            }
        }
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_08946EC0_wheel_v3> wheel = wheel_of(index);
            const Ptr<Object_08946EC0_tyre> tyre = get_slot_by_row_and_column(game, state, index, wheel->fE9);
            const float least = tyre->f68;
            if (wheel->f5C < least) wheel->f5C = least;
        }
        grip_scaled = true;
    }
    const bool use_side = constants->side_mode == 1u && update_surface_coefficients(game, car) != 0u;
    const float toe = constants->euler[1u] - constants->ground_roll;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 axle = index >> 1;
        const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
        const Ptr<Object_08946EC0_contact> contact = get_indexed_member(game, car, index);
        const u32 slot = u8_at(game, state + axle * 24u + wheel->column_index + 0x1318u);
        contact->slot_mod3 = slot % 3u;
        const Ptr<Object_0894268C_result> tyre = address_of(state->tyres[slot]);
        contact->tyre_flags = (u32(tyre->f251) << 1) | u32(tyre->f250);
        float force = wheel->f54;
        const float shaped = func_08946C58(game, state, index, force);
        force = hot::psp_mul(force, evaluate_curve_at(game, address_of(tyre->f224), shaped));
        const Ptr<Object_08946EC0_geometry> geometry = func_0893C780(game, car, index);
        if ((geometry->flags & 0x40u) != 0u) force = hot::psp_mul(force, car->world->parameters_and_tables.parameter_record.f144);
        if (grip_scaled) force = hot::psp_mul(force, wheel->f5C);
        if (use_side) force = hot::psp_mul(force, wheel->fA8);
        force = hot::psp_mul(force, state->f1350[axle]);
        const bool even = (index & 1u) == 0u;
        float steer = (even ? -toe : toe) + wheel->f1C;
        if (index < 2u) {
            const float turn = hot::psp_mul(wheel->f10, state->turn_scale);
            steer = even ? steer + turn : steer - turn;
        }
        float camber = hot::psp_mul(steer, state->camber_gain[axle]);
        if (1.0f < camber) {
            camber = 1.0f;
        } else if (camber < -1.0f) {
            camber = -1.0f;
        }
        const float shift = hot::psp_mul(camber, hot::psp_mul(state->vehicle_state.fB8[axle], 0.5f));
        contact->f14 = even ? contact->f14 - shift : shift + contact->f14;
        const float curve = evaluate_curve_at(game, address_of(state->steering_curve[axle]), steer);
        wheel->f58 = hot::psp_mul(curve, hot::psp_mul(force, tyre->f8[wheel->column_index]));
    }
}

// 0x089475F0: a leaf table computation with no calls. It reads 24 bytes from 0x08CDE054..0x08CDE06E, turns them into floats
// (weights of 100, 981, 99840 and 6000, and 0.1), and stores 25 results at 0x08CF2E.. / 0x08CF2EC0..0x08CF2F04. f20 and f21
// are saved on the frame and given back; v0 and v1 are 0x08CF0000 and f0 is the last result.
GT_FUNCTION(0x089475F0u, compute_globals_from_setting_bytes, Void, (Game &game)) {
    GT_FRAME(0x10u);

    const float hundred = std::bit_cast<float>(0x42C80000u);
    const float six_thousand = std::bit_cast<float>(0x45BB8000u);
    const float big = std::bit_cast<float>(0x47C35000u);
    const float nine_eighty_one = std::bit_cast<float>(0x44750000u);
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);

    // the bytes, as the original loads them
    const u32 b_06e = g_08CDE06E;
    const u32 b_06d = g_08CDE06D;
    const u32 b_067 = g_08CDE067;
    const u32 b_060 = g_setting_byte_060;
    const u32 b_05f = g_setting_byte_05f;
    const u32 b_063 = g_08CDE063;
    const u32 b_062 = g_setting_byte_062;
    const u32 b_05e = g_setting_byte_05e;
    const u32 b_068 = g_08CDE068;
    const u32 b_064 = g_08CDE064;
    const u32 b_06c = g_08CDE06C;
    const u32 b_06b = g_08CDE06B;
    const u32 b_06a = g_08CDE06A;
    const u32 b_069 = g_08CDE069;
    const u32 b_066 = g_08CDE066;
    const u32 b_061 = g_setting_byte_061;
    const u32 b_065 = g_08CDE065;
    const u32 b_05a = g_setting_byte_05a;
    const u32 b_059 = g_setting_byte_059;
    const u32 b_058 = g_setting_byte_058;
    const u32 b_057 = g_setting_byte_057;
    const u32 b_056 = g_setting_byte_056;
    const u32 b_055 = g_setting_byte_055;
    const u32 b_054 = g_setting_byte_054;

    // the first group of weights
    const float w1 = static_cast<float>(b_06e);
    const float w2 = static_cast<float>(b_06d);
    const float w3 = static_cast<float>(b_067);
    const float span = w2 + (w1 + w1);
    const float lift = hot::psp_mul(w3, span);
    const float w4 = static_cast<float>(b_060);
    const float w5 = static_cast<float>(b_05f);
    const float w6 = static_cast<float>(b_063) / big;
    const float w7 = static_cast<float>(b_062) / hundred;
    const float w8 = static_cast<float>(b_05e);
    const float w10 = static_cast<float>(b_064);
    const float ratio = w8 / w1;
    const float mix4 = hot::psp_mul(lift, w4) / hundred;
    const float mix5 = hot::psp_mul(lift, w5) / hundred;

    // the integer sums, stored as floats
    const u32 c11x10 = b_06c * 10u;
    const u32 c12x10 = b_06b * 10u;
    const u32 c13x10 = b_06a * 10u;
    const u32 c14x10 = b_069 * 10u;
    const u32 c15x5 = b_066 * 5u;
    const u32 c17x5 = b_065 * 5u;
    const float f_c9 = static_cast<float>(b_068);
    g_torque_bound_11 = static_cast<float>(c11x10);
    g_gear_ratio_cap_12 = static_cast<float>(c12x10);
    g_torque_bound_13 = static_cast<float>(c13x10);
    g_gear_ratio_cap_14 = static_cast<float>(c14x10);
    g_torque_bound_scale = hot::psp_mul(f_c9, tenth);
    g_torque_limit_15 = static_cast<float>(c15x5);
    g_gear_ratio = static_cast<float>(c17x5);
    g_ratio_offset_reference = hot::psp_mul(w10, hundred);
    g_ratio_offset_factor = w6;
    g_ratio_raise_factor = w7;
    g_ratio_raise_rate = static_cast<float>(b_061);
    g_normalized_range_bottom = mix4;
    g_normalized_range_top = mix5;
    g_08CF2EA8 = w1;
    g_08CF2EA4 = w2;
    g_feedback_level_limit = lift;
    g_curvature_blend_ratio = ratio;

    // the second group
    const float six_over_span = six_thousand / span;
    const float tail0 = static_cast<float>(b_05a) / hundred;
    const float tail1 = static_cast<float>(b_059) / nine_eighty_one;
    const float tail2 = static_cast<float>(b_058) / nine_eighty_one;
    const float tail3 = static_cast<float>(b_057) / hundred;
    const float tail4 = static_cast<float>(b_056) / nine_eighty_one;
    const float tail5 = static_cast<float>(b_055) / nine_eighty_one;
    const float tail6 = static_cast<float>(b_054) / hundred;
    g_feedback_level_factor = six_over_span;
    g_wheel_torque_blend = tail0;
    g_torque_release_step_1 = tail1;
    g_torque_press_step_2 = tail2;
    g_torque_band_width_3 = tail3;
    g_torque_release_step_4 = tail4;
    g_torque_press_step_5 = tail5;
    g_torque_band_width_6 = tail6;
}

// Leaf: throttle = f12 * factor, where factor is 49.0 when the int in a0 is below 101, else 0x47BA6236 / (float)a0 capped at 49.0.
GT_FUNCTION(0x089479ECu, scale_throttle_by_engine_speed, Float, (Game &, s32 count, float throttle)) {
    float factor = 49.0f;
    if (count >= 101) {
        factor = std::bit_cast<float>(0x47BA6236u) / static_cast<float>(count);
        if (49.0f < factor) factor = 49.0f;
    }
    return hot::psp_mul(factor, throttle);
}

// --- 0x08947A30: a float member of the display list, by the object's type byte (returns in f0) --------------------------------
GT_FUNCTION(0x08947A30u, get_value_by_type, Float, (Game &game, Ptr<Object_0893EB08> self)) {
    GT_FRAME(0x10u);
    const float result = std::bit_cast<float>(0x41598A02u);
    if (self->drivetrain_type == 7u) {
        compute_globals_from_setting_bytes(game);
        // the relocated `lui` base of the two constants below
        const float doubled = g_08CF2EA8 + g_08CF2EA8;
        return (doubled + g_08CF2EA4) / std::bit_cast<float>(0x3F3C49BAu);
    } else if (self->profile_type != 4u) {
        return 0.0f;
    }
    return result;
}

GT_FUNCTION(0x08947AA0u, func_08947AA0, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> inner = self->state;
    const float divisor = g_feedback_level_limit;
    const float answer = float_at(game, inner + 0x778u);
    return answer / divisor;
}

// 0 when the signed byte of the object at +8 is negative, else 1.
GT_FUNCTION(0x08947AB8u, get_non_negative_flag, Float, (Game &game, Ptr<Object_08947AB8> self)) {
    const Ptr<Object_08947AB8_object> object = self->f8;
    const s32 state = object->f77D;
    return state < 0 ? 0.0f : 1.0f;
}

GT_FUNCTION(0x08947B44u, func_08947B44, Void, (Game &game, Ptr<Car> self, float value)) {
    const Ptr<CarState> inner = self->state;
    inner->f778.f0 = value;
}

GT_FUNCTION(0x08947B98u, func_08947B98, Float, (Game &game, Ptr<Car> self)) {
    return self->state->f778.f0;
}

// 0x08947BA4 (self = ?, f0 =): 0x08947B98(self)'s value is normalised between the floats at 0x08CF2EB8 (bottom) and 0x08CF2EBC (top): 1.0f when it is
// at or above the top, 0.0f when it is at or below the bottom, else (value - bottom) / (top - bottom).
GT_FUNCTION(0x08947BA4u, get_normalized_value_in_range, Float, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x10u);
    const float value = func_08947B98(game, self);
    const float top = g_normalized_range_top;
    float result = 1.0f;
    if (!(top <= value)) {
        const float bottom = g_normalized_range_bottom;
        result = 0.0f;
        if (!(value <= bottom)) result = (value - bottom) / (top - bottom);
    }
    return result;
}

// Raises the ratio at state+0x534 (state = self+8) towards a target computed from the values at state+0x57C/0x580/0x58E, at most 1.
// While func_08947AA0 gives 1 or more it only hands the current ratio to update_smoothed_gauge.
GT_FUNCTION(0x08947CF0u, raise_ratio_toward_target, Float, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x20u);
    const Ptr<CarState> state = self->state;
    const float count = static_cast<float>(state->rpm_limit);
    float current = state->throttle_input;
    if (1.0f <= func_08947AA0(game, self)) {
        frame.close();
        return update_smoothed_gauge(game, self, current);
    }
    const float rate = psp_mul(g_ratio_raise_rate, float_of(0x46151B5Eu));
    const float limit_a = rate / count;
    const float base = state->engine_torque;
    const float factor = g_ratio_raise_factor;
    float limit = std::isnan(base) ? base + base : psp_mul(base, factor);
    const float offset = psp_mul(g_ratio_offset_reference - count, g_ratio_offset_factor);
    if (limit_a < limit) limit = limit_a;
    const float extra = state->extra_torque;
    float target = offset + (limit + extra) / (base + extra);
    if (target < 0.0f) target = 0.0f;
    if (current < target) current = target;
    if (1.0f < current) current = 1.0f;
    state->throttle_input = current;
    const float difference = update_smoothed_gauge(game, self, current) - limit;
    const float measure = func_0895549C(game, self);
    const float scaled = psp_mul(psp_mul(limit, count), float_of(0x38DBC304u));
    // With two NaNs a product keeps one operand's: the scaled limit here, the base for the limit (as the original does).
    add_to_level_capped(game, self, std::isnan(scaled) ? scaled : psp_mul(measure, scaled));
    return difference;
}

// a0 = a car. Asks three per-gear objects for their ratios (08955300(car, 2) and (car, 3), skipping the gear whose
// +0x84 is zero, multiplying the +0x98 of the second answer by the +0x34 of the third), takes the smaller of the global at
// 0x08CF2EB4 and the sum, scales it by 0895549C's answer and hands it to 08947C74; then, from the gear count at +0x58E of
// the car's +8 object, the per-gear level (0x08CF2EA4 / 0x08CF2EB0 or 0x08CF2EAC) either drives 08947C04 and divides by its
// answer, or, when 08947E60's answer is not positive, drives 08947C74 again and multiplies. The answer is in $f0.
GT_FUNCTION(0x08947F70u, compute_gear_ratio_and_level, Float, (Game &game, Ptr<Car> car)) {
    GT_FRAME(0x40u);
    const float step = std::bit_cast<float>(0x3A832920u);   // 0.00100068
    const float scale = std::bit_cast<float>(0x46151B5Eu);  // 9542.84
    const float base = get_scaled_ratio_minus_one(game, car);
    const Ptr<CarState> gears = car->state;  // the delay slot of the next jal
    const float factor = func_0895549C(game, car);
    float total = 0.0f;
    for (u32 gear = 2u; gear != 4u; ++gear) {
        const Ptr<Object_08947F70_entry> entry = get_indexed_state_member(game, car, gear);
        if (entry->f84 == 0.0f) continue;
        const Ptr<Object_08947F70_second> second = get_indexed_state_member(game, car, gear);
        const float level = second->level;  // the delay slot of the next jal
        const Ptr<Object_08947F70_third> third = get_indexed_state_member(game, car, gear);
        float value = level * third->f34;
        if (value < 0.0f) value = -value;
        total = total + value * step;
    }
    float ratio = g_gear_ratio;
    if (!(ratio < total)) ratio = total;
    add_to_level_capped(game, car, ratio * factor);
    if (!(0.0f < base)) {
        // No positive answer from 08947E60: the level drives the writer with a negative sign and multiplies.
        const float count = static_cast<float>(gears->rpm_limit);
        float level = (g_08CF2EA4 * scale) / count;
        const float cap = g_gear_ratio_cap_14;
        if (cap < level) level = cap;
        float argument_value = ((level * count) / scale) * base;
        argument_value = -argument_value;
        add_to_level_capped(game, car, factor * argument_value);
        return level * base;
    }
    const float count = static_cast<float>(gears->rpm_limit);
    float level = (g_08CF2EA4 * scale) / count;
    const float cap = g_gear_ratio_cap_12;
    if (cap < level) level = cap;
    const float held = level * base;                                // f21 in the asm
    const float argument_value = factor * (base * ((level * count) / scale));
    const float answer = draw_from_stored_level(game, car, argument_value);
    return held * (answer / argument_value);
}

} // namespace gt::game
