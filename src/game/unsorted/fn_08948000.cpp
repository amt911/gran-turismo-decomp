// Functions from 08948000 on, in address order.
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
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

// func_08948170(this) -> whether this->ptrC's byte at +0x270 is 7.
GT_FUNCTION(0x08948170u, func_08948170, Word, (Game &game, Ptr<Car> self)) {
    return self->record->vehicle_state.drivetrain_type == 7u ? 1u : 0u;
}

// clear_feedback_level_if_allowed(this): when func_08948170(this) holds, clears this->ptr8's byte at +0x77D.
GT_FUNCTION(0x08948184u, clear_feedback_level_if_allowed, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x10u);
    if (func_08948170(game, self) != 0u) {
        const Ptr<CarState> q = self->state;
        put8(game, q + 0x77Du, 0u);
    }
}

// reset_feedback_record(this): when func_08948170 allows, the feedback record (+0x778 of the car +0x8) takes the
// default 0x08CF2EC4 with its two flags cleared.
GT_FUNCTION(0x089481B8u, reset_feedback_record, Void, (Game &game, Ptr<Car> self)) {
    {
        GT_FRAME(0x10u);
        if (func_08948170(game, self) == 0u) return;
    }
    const Ptr<Object_089481B8_record> record = self->state + 1912u;
    record->f5 = 0u;
    record->feedback_level_limit = bits(g_feedback_level_limit);
    record->f4 = 0u;
}

// clear_flags_and_counters(record): clears its 32 bytes of flags and counters.
GT_FUNCTION(0x08948AE4u, clear_flags_and_counters, Void, (Game &game, Ptr<Object_08948AE4> r)) {
    for (const u32 at : {0x16u, 0x0u, 0x1Fu, 0x1u, 0x2u, 0x3u}) r->input_record[at] = 0u;
    r->f4 = 0u;
    r->f6 = 0u;
    r->f7 = 0u;
    for (const u32 at : {0x8u, 0xAu, 0xCu, 0xEu, 0x10u}) put16(game, r + at, 0u);
    for (u32 at = 0x12u; at <= 0x1Eu; ++at) {
        if (at != 0x16u) r->input_record[at] = 0u;
    }
}

// clamp_input_values(this): clamps the input halfwords — steering +0x4 to [-8192, 8192], the pedals +0x8..+0x10
// to [0, 4096].
GT_FUNCTION(0x08948B78u, clamp_input_values, Void, (Game &game, u32 self)) {
    auto clamp = [&](u32 at, s32 low, s32 high) {
        const auto value = s16_at(game, self + at);
        if (!(value < high + 1)) put16(game, self + at, static_cast<u16>(high));
        else if (value < low) put16(game, self + at, static_cast<u16>(low));
    };
    clamp(4u, -8192, 8192);
    for (const u32 at : {8u, 10u, 12u, 14u, 16u}) clamp(at, 0, 4096);
}

// copy_input_state with other constants:
GT_FUNCTION(0x08948C4Cu, copy_input_state_2, Word, (Game &game, u32 dst, u32 src)) {
    if (((src | dst) & 3u) == 0u) {
        for (u32 i = 0; i < 32u; i += 4u) put(game, dst + i, word(game, src + i));
    } else {
        for (u32 i = 0; i < 32u; i += 2u) put16(game, dst + i, u16_at(game, src + i));
    }
    return dst;
}

// Clears the fields of a small record.
GT_FUNCTION(0x08948CD4u, clear_record_fields_2, Void, (Game &game, Ptr<Object_08948CD4> self)) {
    self->f13 = 0u;
    self->f2 = 0u;
    self->f4 = 0u;
    self->f6 = 0u;
    self->f7 = 0u;
    self->f8 = 0u;
    self->fA = 0u;
    self->fC = 0u;
    self->fE = 0u;
    self->f10 = 0u;
    self->f12 = 0u;
}

// Per-frame smoothing of a gauge toward `t`. When the table's fFC is 0, the state takes `t` directly (f584, f59C) and the byte f736 is cleared. Otherwise the
// two halfwords f588[i] move toward their target by the rate from func_0895549C, the gauge value f584 becomes `t` times get_capped_curve_multiplier of them, and f5A4, f5A0,
// the mode byte f57B and f58C (the larger of the two halfwords) are updated. In both cases apply_limiter_with_hysteresis gives the result (stored in f5A8), and the byte f736
// gets a level from 1 to 0x7F.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only
// review, branch targets and delay slots included): `if (signed_of(moved) < 0) state->f588[i] = 0u;`; `if (weight < lowest_weight) weight = lowest_weight;`;
// `if (start < 0.0f) start = 0.0f;`; `else if (mode == 1u) {`; `if (0.9f < t) state->f57B = 0u;`; `if (signed_of(low) < signed_of(high)) state->f58C = high;`;
// `if (excess <= 0.0f || result <= 0.0f) {`; `if (!(588.0f <= result)) {`; `if (signed_of(truncated) < 0x80) level = ...`.
GT_FUNCTION(0x089491A0u, update_smoothed_gauge, Float, (Game &game, Ptr<Car> self, float t)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    const Ptr<CarState> state = self->state;
    const Ptr<Object_0894BFA0> table = address_of(self->record->engine);
    const float rate = func_0895549C(game, self);
    float ratio;
    float peak = 0.0f, result = 0.0f;
    if (table->multiplier_limit == 0.0f) {
        state->f584 = t;
        state->f736 = 0u;
        state->f59C = t;
        ratio = t;
    } else {
        const u32 at = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(state->rpm_limit))));
        peak = get_capped_curve_multiplier(game, table, at, at, &local_0);
        const u32 scale = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(state->rpm_limit))));
        const float previous = state->f584;
        bits(state->f59C) = bits(state->f584);
        const float goal = hot::psp_mul(static_cast<float>(signed_of(scale)), previous) / peak;
        for (u32 i = 0u; i != 2u; ++i) {
            if (table->base_values[i] == 0.0f) continue;
            const u32 position = static_cast<u32>(static_cast<s32>(static_cast<s16>(state->rpm_history[i])));
            const float gain = table->gains[i];
            const float change = hot::psp_mul(rate, hot::psp_mul(goal - static_cast<float>(signed_of(position)), gain));
            const u32 moved = static_cast<u32>(static_cast<s32>(static_cast<s16>((position + truncated_word(change)))));
            state->rpm_history[i] = moved;
            if (signed_of(moved) < 0) state->rpm_history[i] = 0u;
        }
        const u32 first = static_cast<u32>(static_cast<s32>(static_cast<s16>(state->rpm_history[0u])));
        const u32 second = static_cast<u32>(static_cast<s32>(static_cast<s16>(state->rpm_history[1u])));
        const float found = get_capped_curve_multiplier(game, table, first, second, &local_0);
        const u32 scale_now = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(state->rpm_limit))));
        result = hot::psp_mul(t, found);
        const float lowest_weight = 0.0625f;
        float weight = hot::psp_mul(hot::psp_mul(static_cast<float>(signed_of(scale_now)), std::bit_cast<float>(0x39800000u)), -0.25f) + 0.5f;
        if (weight < lowest_weight) weight = lowest_weight;
        const float rest = 1.0f - t;
        const float average = state->curve_average;
        const u32 mode = state->gauge_mode;
        state->f5A0 = 0.0f;
        state->curve_average = hot::psp_mul(result + hot::psp_mul(weight, rest) + average, 0.5f);
        if (mode == 0u) {
            if (t < 0.75f) {
                float start = state->f584 - 0.8f;
                if (start < 0.0f) start = 0.0f;
                state->f5A0 = start;
                state->gauge_mode = 1u;
            }
        } else if (mode == 1u) {
            if (0.9f < t) state->gauge_mode = 0u;
        }
        state->f584 = result;
        ratio = 1.0f;
        if (!(peak <= result)) ratio = result / peak;
        const u32 low = state->rpm_history[0u];
        const u32 high = static_cast<u32>(static_cast<s32>(static_cast<s16>(state->rpm_history[1u])));
        state->rpm_display = low;
        if (signed_of(low) < signed_of(high)) state->rpm_display = high;
    }
    result = apply_limiter_with_hysteresis(game, self, ratio);
    if (!(0.0f < table->multiplier_limit)) {
        state->drag_factor = result;
        return result;
    }
    const float excess = state->f59C - 0.75f;
    if (excess <= 0.0f || result <= 0.0f) {
        state->f736 = 1u;
    } else {
        float strength = excess;
        if (!(588.0f <= result)) strength = hot::psp_mul(hot::psp_mul(result, excess), std::bit_cast<float>(0x3ADEE95Cu));
        const u32 truncated = truncated_word(hot::psp_mul(hot::psp_mul(strength, strength), 128.0f));
        u32 level = 0x7Fu;
        if (signed_of(truncated) < 0x80) level = signed_of(truncated) > 0 ? (truncated & 0xFFu) : 1u;
        state->f736 = level;
    }
    state->drag_factor = result;
    return result;
}

// Fills the 16-bit table `out` (entries 1..n, n = byte +0x155) from a car's settings `self`: wheel data from
// classify_drivetrain and compute_entry_dimensions (a non-zero `clear` first clears byte +0x156). A gear table row (0x08CDE070 + 6 * row,
// row 0 below 5 gears, n - 5 below 8, else 2) gives three ratios interpolated by (speed - 150) / 250; the base is
// 100 * byte +0xBD rpm in rad/s times the radius over `speed` km/h in m/s, over lh +0x150 thousandths (times lh +0x152
// thousandths when byte +0x154 is 1). Entry n, n-1 .. 1 get 1000 * the running value (the first one also times the first
// ratio), each step multiplying it by the second and that by the third; entry 0 = (3 * entry 1 + entry 2) / 4, rounded
// toward zero.
GT_FUNCTION(0x089494D4u, build_gear_ratio_table, Void, (Game &game, Ptr<Object_0893C2C0> self, u32 speed, Ptr<u16> out, u32 clear)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(u8, local_1, 1u);
    GT_LOCAL(u8, local_2, 2u);
    GT_LOCAL(u8, local_3, 3u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    if ((clear & 0xFFu) != 0u) self->gear_flag = 0u;
    classify_drivetrain(game, self, &local_0, &local_1, &local_2, &local_3, &local_10, &local_14);
    compute_entry_dimensions(game, self, local_2, &local_4, &local_8, &local_C);
    const auto gears = static_cast<s32>(self->gear_count);
    const u32 row = gears < 5 ? 0u : (gears < 8 ? static_cast<u32>(gears - 5) : 2u);
    const Ptr<Object_089494D4_ratios> ratios = data_gear_ratio_table + row * 6u;
    const auto byte_of = [&](Ptr<u8> at) { return static_cast<float>(static_cast<s32>(*at)); };
    const auto half_of = [&](Ptr<s16> at) {
        return static_cast<float>(*at);
    };
    const float thousandth = std::bit_cast<float>(0x3A83126Fu);
    const float meters_per_second = hot::psp_mul(static_cast<float>(static_cast<s32>(speed)), std::bit_cast<float>(0x3E8E38E4u));
    const float blend = static_cast<float>(static_cast<s32>(speed - 0x96u)) / 250.0f;
    float divisor = hot::psp_mul(half_of(address_of(self->base_half)), thousandth);
    if (self->mode == 1u) divisor = hot::psp_mul(divisor, hot::psp_mul(half_of(address_of(self->half)), thousandth));
    const float second_start = 200.0f / byte_of(address_of(ratios->f1)), third_start = 200.0f / byte_of(address_of(ratios->third_start));
    const float first_start = 200.0f / byte_of(address_of(ratios->first_start));
    const float first_end = 200.0f / byte_of(address_of(ratios->first_end)), second_end = 200.0f / byte_of(address_of(ratios->second_end));
    const float third_end = 200.0f / byte_of(address_of(ratios->third_end));
    const u32 rpm = self->rpm_hundreds * 100u;
    const float radians_per_second = hot::psp_mul(static_cast<float>(static_cast<s32>(rpm)), std::bit_cast<float>(0x3DD67750u));
    const float base = hot::psp_mul(radians_per_second, local_4) / meters_per_second;
    const float first = first_start + hot::psp_mul(blend, first_end - first_start);
    float step = second_start + hot::psp_mul(blend, second_end - second_start);
    const float step_factor = third_start + hot::psp_mul(blend, third_end - third_start);
    float value = base / divisor;
    u32 slot = out + static_cast<u32>(gears) * 2u;
    for (s32 i = 0; i < gears; ++i) {
        if (gears - i == 1) value = hot::psp_mul(value, first);
        const u32 whole = truncated_word(hot::psp_mul(value, 1000.0f));
        value = hot::psp_mul(value, step);
        step = hot::psp_mul(step, step_factor);
        *Ptr<u16>{slot} = static_cast<u16>(whole);
        slot -= 2u;
    }
    const s32 entry_1 = s16(out[1u]);
    const s32 entry_2 = s16(out[2u]);
    const s32 sum = entry_1 * 3 + entry_2;
    const s32 average = (sum < 0 ? sum + 3 : sum) >> 2;
    *out = static_cast<u16>(average);
}

GT_FUNCTION(0x08949960u, func_08949960, Float, (Game &game, Ptr<Object_08949960> self)) {
    return self->fC->f1474;
}

GT_FUNCTION(0x0894996Cu, func_0894996C, Float, (Game &game, Ptr<Object_0894996C> self)) {
    return self->f8->f5B8;
}

GT_FUNCTION(0x08949978u, func_08949978, Float, (Game &game, Ptr<Object_08949978> self)) {
    return self->f8->f5BC;
}

// reset_boost(this, keep): resets the car's (+0x8) boost — on (+0x5C1), timers cleared, the level
// +0x5D4 / +0x5D0 from the setup's (+0xC) +0x13E3 when kept (else 0) — and its two thresholds +0x5D8 /
// +0x5DC = 0.74 x level + the setup's +0x68 / +0x6C.
GT_FUNCTION(0x08949984u, reset_boost, Void, (Game &game, Ptr<Car> self, u32 keep_level)) {
    const Ptr<CarState> car = self->state;
    car->f5C1 = 1u;
    car->boost_timer = 0.0f;
    car->f5C2 = 0u;
    car->f5C8 = 0.0f;
    car->f5CC = 0.0f;
    float level = 0.0f;
    if (keep_level != 0u) level = static_cast<float>(static_cast<s32>(self->record->f13E3));
    car->f5D4 = level;
    car->f5D0 = level;
    const Ptr<CarState> state = self->state;
    const Ptr<CarRecord> setup = self->record;
    const float scaled = hot::psp_mul(state->f5D4, std::bit_cast<float>(0x3F3D70A4u));
    state->effective_weight = scaled + setup->mass;
    state->mass = scaled + setup->sprung_mass;
}

GT_FUNCTION(0x089499F8u, func_089499F8, Word, (Game &game, Ptr<Object_0893C2C0> self)) {
    return self->f158 == 9u ? 1u : 0u;
}

// func_08949A08(this) -> whether the byte at +0x281 is 9.
GT_FUNCTION(0x08949A08u, func_08949A08, Word, (Game &game, Ptr<CarRecord> self)) {
    return self->vehicle_state.gearbox_type == 9u ? 1u : 0u;
}

GT_FUNCTION(0x08949A18u, set_unset_value_to_limit, Void, (Game &game, Ptr<Object_0893C2C0> self)) {
    GT_FRAME(0x10u);
    if (func_089499F8(game, self) != 0u) {
        const u32 answer = self->minimum;
        if (answer == 0u) {
            const u32 limit = g_unset_value_limit;
            const u32 answer_2 = u32(self->angle_degrees) < limit ? 1u : 0u;
            if (answer_2 != 0u) self->minimum = limit;
        }
    }
}

// Turns the two percentage settings into fractions.
GT_FUNCTION(0x08949A68u, load_percentages_as_fractions, Void, (Game &game)) {
    const u32 second = g_second_percentage;
    const u32 first = g_first_percentage;
    g_second_fraction = static_cast<float>(second) / 100.0f;
    g_first_fraction = static_cast<float>(first) / 100.0f;
}

GT_FUNCTION(0x08949AACu, func_08949AAC, Float, (Game &game)) {
    return g_second_fraction;
}

GT_FUNCTION(0x08949AB8u, func_08949AB8, Float, (Game &game)) {
    return g_first_fraction;
}

// clear_state_bytes(this): clears the byte at +0x1 and then the low byte of the halfword at +0x0, the
// bytes at +0xE and +0xF and the halfword at +0xC.
GT_FUNCTION(0x08949AC4u, clear_state_bytes, Word, (Game &game, Ptr<Object_08949AC4> self)) {
    put8(game, self + 0x1u, 0u);
    const u32 kept = self->f0 & 0xFF00u;
    self->fF = 0u;
    self->f0 = static_cast<u16>(kept);
    self->fC = 0u;
    self->fE = 0u;
    return kept;
}

GT_FUNCTION(0x08949AE4u, func_08949AE4, Word, (Game &game, Ptr<Object_08949AC4> self)) {
    return clear_state_bytes(game, self);
}

GT_FUNCTION(0x08949AECu, func_08949AEC, Void, (Game &game, Ptr<Object_08949AC4> self)) {
    clear_state_bytes(game, self);
}

// func_08949AF4(args) -> get_entry_member_2000(args->first, *args->ptr8 as a byte).
GT_FUNCTION(0x08949AF4u, func_08949AF4, Word, (Game &game, Ptr<Car> args)) {
    return get_entry_member_2000(game, args->world, args->state->slot_state[0u]);
}

// Float angle to a sign: x = f12. Writes to sign_out the float +1.0 when x < -pi/2 or 0 <= x < pi/2, else -1.0 (ranges
// checked in that order with pi/2 = 0x3FC90FDB; the -1.0 branch covers -pi/2 <= x < 0 and x >= pi/2). f0 and f1 are left
// as the asm leaves them on each path.
GT_FUNCTION(0x08949B9Cu, fold_angle_and_get_sign, Float, (Game &game, Ptr<float> sign_out, float x)) {
    const float pi = std::bit_cast<float>(0x40490FDBu);
    const float half_pi = std::bit_cast<float>(0x3FC90FDBu);
    const float neg_half_pi = std::bit_cast<float>(0xBFC90FDBu);
    bool below = x < neg_half_pi;
    float sign = 1.0f;
    float result = x + pi;
    if (!below) {
        sign = -1.0f;
        below = x < (0.0f);
        result = -x;
        if (!below) {
            below = x < half_pi;
            sign = 1.0f;
            result = x;
            if (!below) {
                result = pi - x;
                sign = -1.0f;
            }
        }
    }
    *sign_out = sign;
    return result;
}

// find_curve_peak_angle(this) -> an angle: without the fixed flag (+0x251), the one of 0..45 degrees whose curve
// value (evaluate_curve_at of +0x6C at fold_angle_and_get_sign's input) times fold_angle_and_get_sign's factor is largest (90
// degrees when none is positive), in radians; with it, the value at the curve's largest key.
GT_FUNCTION(0x08949C24u, find_curve_peak_angle, Float, (Game &game, Ptr<Object_08949C24> self)) {
    const Ptr<Object_0894161C> curve = address_of(self->curve_fourth);
    constexpr float kRadiansPerDegree = std::bit_cast<float>(0x3C8EFA35u);
    if (self->f251 != 0u) {
        const s32 count = curve->key_count;
        float best = 0.0f, value = 0.0f;
        const Ptr<float> keys = curve->f8;
        for (s32 i = 0; i < count; ++i) {
            if (const float key = keys[i]; best < key) {
                best = key;
                value = curve->keys[i];
            }
        }
        return value;
    }
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    float largest = 0.0f;
    s32 best = 90;
    for (s32 degrees = 0; degrees != 46; ++degrees) {
        const float input = fold_angle_and_get_sign(game, &local_0, hot::psp_mul(static_cast<float>(degrees), kRadiansPerDegree));
        const float value = hot::psp_mul(evaluate_curve_at(game, curve, input), local_0);
        if (largest < value) {
            largest = value;
            best = degrees;
        }
    }
    return hot::psp_mul(static_cast<float>(best), kRadiansPerDegree);
}

// reset_smoothed_engine_speed(this): for the object at +0x8, +0x594 = (float) the signed halfword at +0x58E, +0x598 = 0.
GT_FUNCTION(0x08949DC4u, reset_smoothed_engine_speed, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    const auto value = s32(object->rpm_limit);
    object->engine_speed_rate = 0.0f;
    const float converted_value = static_cast<float>(value);
    object->f594 = converted_value;
}

// get_truncated_value_with_jitter(this): o = this[2], p = this[3]; t = (float)(int) the float at o + 0x594; when func_08949A08(p) answers non-zero and |t - (float) the halfword at p + 0x23E| < 100, t += random * 60 - 10
// (random = get_random_scaled_float with f12 = 1.0); the answer is the truncation of t. v0 = (int) t.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): func_08949A08 answering non-zero (the halfword at +0x23E, the distance test and the random term). The compared cases all take the `beql` (answer 0) and answer trunc(t).
GT_FUNCTION(0x08949E8Cu, get_truncated_value_with_jitter, Word, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x20u);
    const Ptr<CarState> owner = self->state;
    const Ptr<CarRecord> target = self->record;
    const float raw = owner->f594;
    float t = static_cast<float>(static_cast<s32>((truncated_word(raw))));
    if (func_08949A08(game, target) != 0u) {
        const u32 half = target->engine.fCE;
        float difference = t - static_cast<float>(static_cast<s32>(half));
        if (difference < 0.0f) difference = -difference;
        if (difference < float_of(0x42C80000u)) {
            const float random = get_random_scaled_float(game, 1.0f);
            t = t + (hot::psp_mul(random, float_of(0x42700000u)) - float_of(0x41200000u));
        }
    }
    return truncated_word(t);
}

// For each of the four wheels: the wheel record from get_indexed_state_member, a record from get_slot_by_row_and_column (car record, index, wheel
// byte +0xE9) and two floats from get_indexed_member. difference = second float * wheel +0x30 - first float * wheel +0x2C,
// compared with reference = wheel +0x34; wheel +0x51 is cleared first.
// Byte +0x250 of the second record non-zero: +0x51 / +0x52 get the signs (+1 / -1) of the comparisons of the difference
// with the reference; +0x38 = 1.0f and +0x3C = clamp(+-(difference - reference) * car record +0x1348, -1, 1).
// Byte +0x250 zero: with |reference| below 1 degree: factor = get_low_speed_ramp_factor(0), +0x52 = sign(reference vs difference),
// amount = 1 or 0 and +0x51 = -1; otherwise amount = (difference - reference) * get_low_speed_ramp_factor(0 or 1) divided by the
// reference or the difference. +0x38 = the factor; amount is clamped to [-1, 1]; +0x3C = 0 when +0x51 == 0, else the
// amount, scaled by (x / (byte 0x08CDE508[0x100 or 0x101] * 0.27777779f)) when |x| is below that bound (x = difference
// with 0x100, reference with 0x101).
// Branches the compared cases do not take (checked against the asm by hand): see the PR.
GT_FUNCTION(0x0894A15Cu, update_wheel_slip_ratios, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x50u);
    constexpr u32 kBounds = &g_settings_table;
    const float one_degree = std::bit_cast<float>(0x3C8E38E4u);
    const float minus_one_degree = std::bit_cast<float>(0xBC8E38E4u);
    const float zero = 0.0f;
    const Ptr<CarRecord> record = self->record;
    for (u32 i = 0u; i != 4u; ++i) {
        const Ptr<Object_0893BB3C_wheel> wheel = get_indexed_state_member(game, self, i);
        const Ptr<Object_0894A15C_b> wheel_record = get_slot_by_row_and_column(game, record, i, wheel->column_index);
        const Ptr<Object_0894A15C_c> pair = get_indexed_member(game, self, i);
        const float first_value = pair->f0;
        const float second_value = pair->f4;
        const float second_scale = wheel->second_scale;
        const float first_scale = wheel->first_scale;
        wheel->f51 = 0u;
        const float second_product = hot::psp_mul(second_value, second_scale);
        const float first_product = hot::psp_mul(first_value, first_scale);
        const float reference = wheel->reference;
        const float difference = second_product - first_product;
        if (wheel_record->f250 != 0u) {
            float excess = difference - reference;
            if (zero <= reference) {
                if (difference <= reference) {
                    wheel->f52 = 1u;
                    wheel->f51 = 1u;
                } else {
                    wheel->f52 = 0xFFFFFFFFu;
                    wheel->f51 = 0xFFFFFFFFu;
                }
            } else {
                excess = -excess;
                if (reference <= difference) {
                    wheel->f52 = 0xFFFFFFFFu;
                    wheel->f51 = 1u;
                } else {
                    wheel->f52 = 1u;
                    wheel->f51 = 0xFFFFFFFFu;
                }
            }
            const float scaled = hot::psp_mul(excess, record->slip_factor);
            const float one = 1.0f;
            wheel->f38 = one;
            if (one < scaled) {
                wheel->f3C = one;
            } else {
                const float minus_one = -1.0f;
                if (!(scaled < minus_one)) {
                    wheel->f3C = scaled;
                } else {
                    wheel->f3C = minus_one;
                }
            }
            continue;
        }
        float factor;
        float amount;
        if (reference <= minus_one_degree || one_degree <= reference) {
            if (zero < reference) {
                if (difference <= reference) {
                    factor = get_low_speed_ramp_factor(game, 1u, second_scale);
                    amount = hot::psp_mul(difference - reference, factor) / reference;
                    wheel->f52 = 1u;
                    wheel->f51 = 1u;
                } else {
                    factor = get_low_speed_ramp_factor(game, 0u, second_scale);
                    if (one_degree <= difference || difference <= minus_one_degree) {
                        amount = hot::psp_mul(factor, difference - reference) / difference;
                    } else {
                        amount = 0.0f;
                    }
                    wheel->f52 = 0xFFFFFFFFu;
                    wheel->f51 = 0xFFFFFFFFu;
                }
            } else {
                if (reference <= difference) {
                    factor = get_low_speed_ramp_factor(game, 1u, second_scale);
                    amount = hot::psp_mul(difference - reference, factor) / reference;
                    wheel->f52 = 0xFFFFFFFFu;
                    wheel->f51 = 1u;
                } else {
                    factor = get_low_speed_ramp_factor(game, 0u, second_scale);
                    if (one_degree <= difference || difference <= minus_one_degree) {
                        amount = hot::psp_mul(factor, difference - reference) / difference;
                    } else {
                        amount = 0.0f;
                    }
                    wheel->f52 = 1u;
                    wheel->f51 = 0xFFFFFFFFu;
                }
            }
        } else {
            factor = get_low_speed_ramp_factor(game, 0u, second_scale);
            if (reference < difference) {
                amount = 1.0f;
                wheel->f52 = 0xFFFFFFFFu;
            } else if (difference < reference) {
                amount = 1.0f;
                wheel->f52 = 1u;
            } else {
                amount = 0.0f;
                wheel->f52 = 0u;
            }
            wheel->f51 = 0xFFFFFFFFu;
        }
        wheel->f38 = factor;
        if (1.0f < amount) {
            amount = 1.0f;
        } else {
            const float low = -1.0f;
            if (amount < low) amount = low;
        }
        const u32 direction = static_cast<u32>(static_cast<s32>(static_cast<s8>(wheel->f51)));
        if (direction == 0u) {
            wheel->f3C = 0.0f;
            continue;
        }
        float measured = difference;
        u32 bound;
        if (signed_of(direction) >= 0) {
            measured = reference;
            bound = u8_at(game, kBounds + 0x101u);
        } else {
            bound = u8_at(game, kBounds + 0x100u);
        }
        if (bound == 0u) {
            wheel->f3C = amount;
            continue;
        }
        const float limit = hot::psp_mul(static_cast<float>(signed_of(bound)), std::bit_cast<float>(0x3E8E38E4u));
        if (measured < zero) measured = -measured;
        if (!(measured < limit)) {
            wheel->f3C = amount;
        } else {
            const float fraction = measured / limit;
            wheel->f3C = hot::psp_mul(amount, fraction);
        }
    }
}

// 0x0894A520 (a0 = a game object): sums over the four entries 0..3 the product of the float at +8 of the table
// 0x0894268C answers (indexed by the byte at +0xE9 of 0x08955300(a0, i)) and that table's own first float; f0 is the sum.
GT_FUNCTION(0x0894A520u, sum_wheel_value_products, Float, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x30u);
    const Ptr<CarRecord> table = self->record;
    float total = 0.0f;
    for (u32 slot = 0; slot < 4u; ++slot) {
        const Ptr<Object_0894A520_entry> entry = get_indexed_state_member(game, self, slot);
        const u32 index = entry->index;
        const Ptr<float> values = get_slot_by_row_and_column(game, table, slot, index);
        total = total + values[index + 2u] * *values;
    }
    return total;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0894A600 (car = self): the agent's speed / progress state machine. The float at word(self+8)+0x590 is the accumulator kept
// across frames and the byte at word(self+8)+0x5F9 selects the branch: 0 the plain accumulation through 0x0895549C(self),
// 1 one step of 0x0894A0DC (its answer compared against 0x0895BBC4(word(self+0xC)+0x270) and scaled by word(self+8)+0x5F0),
// 2 / 3 the throttle block (the selector byte at word(self+8)+4, or 0 when byte +0xE is set; the flag at +0x5EC; then the lane
// scale 0x0895BBB4 and the two lanes 0x08955300(self, 2i) / 2i+1), anything else keeps the accumulator. The route length at
// word(self+0xC)+0x23E scaled by 0x3DD67750 is the limit the accumulation is clamped to. The closing block moves the candidate
// against 0 and against the distance at word(self+0xC)+0x23C plus ten units, then stores the lap's frames into the halfword at
// word(self+8)+0x58E: the accumulator over 240 / 6.2831855 rounded toward zero, raised to the lap length - 1 when
// byte(word(self+0xC)+0x281) is not 4. v0 = that halfword's value.
GT_FUNCTION(0x0894A600u, update_engine_speed, Void, (Game &game, Ptr<Car> car)) {
    const Ptr<Car> self = car;               // s2
    const Ptr<CarState> state = self->state;     // s1
    const Ptr<CarRecord> lanes = self->record;   // s3
    GT_FRAME(0x40u);
    const float f21v = func_0895549C(game, self);  // f21
    float f20v = 0.0f;                                                  // f20
    u32 code = state->f5F9;
    float candidate = 0.0f;  // f4
    const bool free_running = code == 0u;  // this path leaves through 0x0894A9E4, past the final clamp
    if (code == 0u) {
        f20v = static_cast<float>(static_cast<s32>(lanes->engine.fCE)) * float_of(0x3DD67750u);
        float factor = 0.0f;  // f2
        if (lanes->vehicle_state.drivetrain_type == 7u) {
            factor = raise_ratio_toward_target(game, self);
        } else {
            factor = update_smoothed_gauge(game, self, state->throttle_input);
        }
        const float added = state->engine_speed + f21v * (factor * lanes->vehicle_state.rpm_rate);
        candidate = added;
        state->engine_speed = added;
        if (added < f20v) {
            candidate = f20v;
            state->engine_speed = f20v;
        }
        code = state->f5F9;
    } else {
        f20v = get_scaled_gear_ratio(game, self);
        code = state->f5F9;
        if (code == 1u) {
            const u32 answer = func_0895BBC4(game, address_of(lanes->vehicle_state));
            candidate = answer == 0u ? f20v : f20v * state->drive_factor;
            state->engine_speed = candidate;
            code = state->f5F9;
        } else if (code == 2u || code == 3u) {
            const u32 selector = state->override_flag != 0u ? 0u : u32(state->transmission_type);
            if ((selector == 3u || selector == 6u) && state->f5EC == 1.0f) {
                const float base = state->engine_speed;
                const u32 index = state->gear;
                const u32 answer = func_0895BBB4(game, address_of(lanes->vehicle_state));
                const u32 lane = answer != 0u ? (index <= 1u ? index : 1u) : index;
                float step = base / lanes->vehicle_state.gear_ratios[lane];
                state->driven_wheel_speeds[0u] = step;
                for (u32 i = 0; i < 2u; ++i) {
                    const float scale = lanes->vehicle_state.axle_torque_factors[i];
                    const u32 even = i << 1;
                    const u32 odd = even ^ 1u;
                    const Ptr<Object_0894A600_first> first = get_indexed_state_member(game, self, even);
                    step *= scale;
                    first->step = step;
                    if (odd != 0x7Fu) {
                        const Ptr<Object_0894A600_second> second = get_indexed_state_member(game, self, odd);
                        second->step = step;
                    }
                    if (i != 1u) state->driven_wheel_speeds[i + 1u] = step;
                }
                candidate = state->engine_speed;
                code = 1u;
                state->f5F9 = 1u;
            } else {
                const float upper = state->engine_speed_upper;   // f0
                const float current = state->engine_speed_current; // f1
                candidate = state->engine_speed;
                bool pulled = false;
                if (!(current < upper) && f20v <= candidate) {
                    candidate = f20v;
                    pulled = true;
                }
                if (!pulled && !(upper < current)) {
                    if (candidate <= f20v) {
                        candidate = f20v;
                        pulled = true;
                    }
                }
                if (pulled) {
                    code = 1u;
                    state->f512 = 0x0Cu;
                    state->f5F9 = 1u;
                    state->engine_speed = f20v;
                }
            }
            // 0x0894A880 / 0x0894A8C8: the code word decides between the lap-length test and the vehicle block
            if (code == 3u) {
                const float bound = static_cast<float>(static_cast<s32>(lanes->engine.fCE)) * float_of(0x3DD67750u);
                if (state->engine_speed_current <= bound) {
                    state->f5F9 = 0u;
                    code = 0u;
                }
            } else if (code == 2u) {
                const Ptr<CarState> other = self->state;
                const Ptr<CarRecord> vehicle = self->record;
                bool reached = other->engine_stopped != 0u;
                if (!reached) {
                    if (float_of(0x3F400000u) < other->brake) {
                        reached = true;
                    } else if (vehicle->vehicle_state.driven_axle == 1u && float_of(0x3E800000u) < other->brake_input) {
                        reached = true;
                    }
                }
                if (reached) {
                    const u32 units = static_cast<u32>(static_cast<s32>(lanes->engine.fCE) + 0x1F4u);
                    const float bound = static_cast<float>(static_cast<s32>(units)) * float_of(0x3DD67750u);
                    if (candidate < bound) {
                        code = 0u;
                        state->f5F9 = 0u;
                    } else {
                        const float limit = state->speed;
                        if (!(float_of(0x4031C71Du) <= limit) && float_of(0xC031C71Du) < limit) {
                            code = 0u;
                            state->f5F9 = 0u;
                        }
                    }
                }
            }
        } else {
            candidate = state->engine_speed;
        }
    }
    // 0x0894A998: a negative candidate stores zero; one past the distance stores the distance
    if (free_running) {
        // already stored above
    } else if (candidate < 0.0f) {
        state->engine_speed = 0.0f;
    } else {
        const float bound = static_cast<float>(static_cast<s32>(lanes->engine.limit) + 0xAu) * float_of(0x3DD67750u);
        if (bound <= candidate) state->engine_speed = bound;
    }
    if ((code & 0xFFu) != 3u) state->gear_change_flag = 0u;
    const Ptr<CarState> counter = self->state;
    const Ptr<CarRecord> vehicle = self->record;
    const float frames = (counter->engine_speed * float_of(0x42700000u)) / float_of(0x40C90FDBu);
    // trunc.w.s: toward zero; NaN and too large give 0x7FFFFFFF.
    const s32 rounded = !(frames < 2147483648.0f) ? 0x7FFFFFFF
                        : frames < -2147483648.0f ? static_cast<s32>(0x80000000u)
                                                  : static_cast<s32>(frames);
    const u32 flag = vehicle->vehicle_state.gearbox_type ^ 4u;
    const s32 lap = static_cast<s32>(vehicle->engine.fCE) - 1;
    const u32 chosen = flag != 0u ? static_cast<u32>(std::max(rounded, lap)) : static_cast<u32>(rounded);
    counter->rpm_limit = chosen;
}

// update_tire_forces_and_clutch(car): tyre forces and the clutch for one step (course grip = car->0 + 0xE4, constants = car+8, state
// = car+0xC, drivetrain = state+0x270). The loaded wheels' slip speed (tyre +0x251: contact velocity x state+0x134C,
// else fold_angle_and_get_sign with its sign in the stack) is averaged over the front axle into +0x6B0; the clutch state +0x5F9
// (0 off, 1 slipping, 2 / 3 launch) follows the speed, pedals and drivetrain (func_0893EB40, func_0895BBC4 ..
// func_0895BBB4, get_scaled_gear_ratio); the drive share +0x90 (+0x84 x state+0x13A0, rear plus +0x53C x state+0x13A8) and
// contact flags +0x53 are set; the rolling drag +0x6A0 comes from the surface grip (evaluate_curve_at of the speed, x +0x4C
// on grass); each wheel's friction ellipse (+0x44 / +0x48 through evaluate_curve_by_bisection, sharpened by the surface's grip
// boost) and longitudinal / lateral limits (+0x64 / +0x68), the drive forces +0x88.. by direction, the slip curve
// (+0x6C / +0x74 / +0x7C) and the circle limit (sqrt_or_zero) are applied, nearly stopped cars balance their drive
// forces, and the gearbox / engine passes run (integrate_drive_speed .. update_standstill_state).
GT_FUNCTION(0x0894B310u, update_tire_forces_and_clutch, Void, (Game &game, Ptr<Car> car)) {
    GT_FRAME(0x80u);
    const auto wheel_of = [&](u32 index) { return get_indexed_state_member(game, car, index); };
    const auto contact_of = [&](u32 index) { return get_indexed_member(game, car, index); };
    const auto tyre_of = [&](Ptr<CarRecord> state, Ptr<Object_0893BB3C_wheel> wheel, u32 index) {
        return get_slot_by_row_and_column(game, state, index, wheel->column_index);
    };
    const auto curve = [&](Ptr<Object_0894161C> table, float x) { return evaluate_curve_at(game, table, x); };
    const auto ellipse = [&](Ptr<Object_0894161C> table, float x) { return evaluate_curve_by_bisection(game, table, x); };
    const auto grip_table = [&](Ptr<CarState> settings, Ptr<Object_0893D188_surfaces> course, u32 same_offset, u32 by_kind) {
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8(settings->balance_mode))))) == 2 || settings->override_flag != 0u) return course + same_offset;
        return course + static_cast<u32>(static_cast<s32>(static_cast<s8>(settings->tire_offset))) * 4u + by_kind;
    };
    GT_LOCAL(float, sign, 0u);
    float slip[4];
    float direction[4];
    float average = 0.0f;
    int loaded = 0;
    {
        const Ptr<CarRecord> state = car->record;
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
            const Ptr<Object_0894B310_contact> contact = contact_of(index);
            slip[index] = 0.0f;
            direction[index] = 0.0f;
            if (wheel->f70 == 0.0f) continue;
            const Ptr<Object_0894B310_tyre> tyre = tyre_of(state, wheel, index);
            float speed;
            if (tyre->f251 != 0u) {
                speed = hot::psp_mul(hot::psp_mul(contact->f10, wheel->first_scale) + hot::psp_mul(contact->fC, wheel->second_scale),
                                state->f134C);
                sign = 1.0f;
                if (speed < 0.0f) {
                    speed = -speed;
                    sign = -1.0f;
                }
            } else {
                speed = fold_angle_and_get_sign(game, &sign, wheel->f24);
                if (wheel->second_scale < 0.0f) sign = -sign;
            }
            slip[index] = speed;
            direction[index] = sign;
            if (index < 2u) {
                average = average + speed;
                ++loaded;
            }
        }
    }
    if (loaded >= 2) average = average / static_cast<float>(loaded);
    car->state->f6B0 = average;
    const Ptr<CarRecord> state = car->record;
    const Ptr<CarState> constants = car->state;
    constants->engine_speed_current = 0.0f;
    constants->engine_speed_upper = 0.0f;
    if (func_0893EB40(game, address_of(state->vehicle_state)) != 0u) {
        constants->f5F9 = constants->f5EC == 0.0f ? 0u : 1u;
    } else {
        const Ptr<CarState> settings = car->state;
        const Ptr<Object_0893EB08> drivetrain = address_of(car->record->vehicle_state);
        const auto set_clutch = [&](u32 value) {
            settings->f5F9 = value;
            return value;
        };
        u32 clutch = settings->f5F9;
        constexpr float kTenKmh = std::bit_cast<float>(0x4031C71Du);
        if (clutch == 0u) {
            if (!(settings->f5EC == 0.0f)) {
                const float speed = settings->speed;
                bool engage;
                if (!(speed <= kTenKmh) && settings->gear != 0u) {
                    engage = true;
                } else if (-kTenKmh <= speed) {
                    engage = false;
                } else {
                    engage = settings->gear == 0u;
                }
                if (engage) {
                    if (func_0895BBC4(game, drivetrain) == 0u) {
                        clutch = 0.25f < settings->throttle_input ? set_clutch(2u) : u32(settings->f5F9);
                    } else if (func_0895BBA4(game, drivetrain) != 0u) {
                        clutch = set_clutch(2u);
                    } else if (func_0895BBB4(game, drivetrain) == 0u) {
                        clutch = settings->f5F9;
                    } else {
                        clutch = set_clutch(settings->gear < 2u ? 2u : 1u);
                    }
                } else if (signed_of(drivetrain->f34) < signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(settings->rpm_limit)))))) {
                    clutch = set_clutch(2u);
                } else {
                    settings->f5EC = 0.0f;
                }
            }
        } else if (clutch == 1u) {
            if (settings->f5EC == 0.0f) {
                clutch = set_clutch(0u);
            } else if (func_0895BBC4(game, drivetrain) == 0u) {
                clutch = settings->f5F9;
            } else {
                const float launch = get_scaled_gear_ratio(game, car);
                clutch = settings->f5F9;
                settings->engine_speed_current = launch;
            }
        }
        if (((clutch - 2u) & 0xFFu) < 2u) {
            bool cut = true;
            if (settings->override_flag == 0u) {
                const u32 transmission = settings->transmission_type;
                if (transmission == 3u || transmission == 6u) cut = false;
            }
            settings->engine_speed_upper = settings->engine_speed;
            const float launch = get_scaled_gear_ratio(game, car);
            settings->engine_speed_current = launch;
            if (cut && settings->f5F9 == 3u) {
                if (launch < settings->engine_speed_upper) {
                    settings->throttle_input = 0.0f;
                } else {
                    settings->throttle_input = 1.0f;
                }
            }
        }
    }
    if (car->record->vehicle_state.gearbox_type == 4u) constants->f5F9 = 1u;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0894B310_wheel> wheel = wheel_of(index);
        const Ptr<Object_0894B310_again> again = wheel_of(index);
        wheel->f90 = hot::psp_mul(again->brake_factor, state->brake[index >> 1]);
    }
    const float rear_share = hot::psp_mul(constants->brake_input, state->rear_share);
    for (u32 index = 2u; index < 4u; ++index) {
        const Ptr<Object_0894B310_wheel_v3> wheel = wheel_of(index);
        wheel->f90 = rear_share + wheel->f90;
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0894B310_wheel_v4> wheel = wheel_of(index);
        u32 flags = wheel->f90 == 0.0f ? 0u : 2u;
        if (wheel->f54 == 0.0f) flags |= 1u;
        wheel->f53 = flags;
    }
    const Ptr<Object_0893D188_surfaces> course = car->world + 0xE4u;
    const Ptr<CarState> settings = car->state;
    settings->f6A4 = 0.0f;
    settings->f6B4 = 0.0f;
    settings->f6A0 = 0.0f;
    float grip_load = 0.0f;
    bool grass = false;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0894B310_wheel_v5> wheel = wheel_of(index);
        grip_load = grip_load + hot::psp_mul(wheel->f54, course->grip_load_coefficients[wheel->fE9]);
        if ((Ptr<Object_0894B310_given_v3>(func_0893C780(game, car, index))->f2F & 0x40u) != 0u) grass = true;
    }
    const float speed = settings->speed;
    if (0.0f < speed) {
        settings->f6A0 = hot::psp_mul(grip_load, -curve(pointer_cast<Object_0894161C>(course), speed));
    } else {
        settings->f6A0 = hot::psp_mul(grip_load, curve(pointer_cast<Object_0894161C>(course), -speed));
    }
    if (grass) settings->f6A0 = hot::psp_mul(settings->f6A0, course->grass_multiplier);
    const Ptr<CarRecord> tyre_state = car->record;
    float boost_front;
    float boost_rear;
    {
        const Ptr<CarState> settings_now = car->state;
        const Ptr<Object_0893D188_surfaces> grip_course = car->world + 0xE4u;
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8(settings_now->balance_mode))))) == 2 || settings_now->override_flag != 0u) {
            boost_rear = grip_course->rear_boost;
            boost_front = grip_course->front_boost;
        } else {
            const u32 row = grip_course + static_cast<u32>(static_cast<s32>(static_cast<s8>(settings_now->tire_offset))) * 4u;
            boost_rear = float_at(game, row + 0x60u);
            boost_front = float_at(game, row + 0x58u);
        }
    }
    const bool boosted = 0.0f < boost_front || 0.0f < boost_rear;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
        const Ptr<Object_0894B310_contact_v2> contact = contact_of(index);
        const Ptr<Object_0894B310_tyre_v2> tyre = tyre_of(tyre_state, wheel, index);
        const float load = wheel->heat;
        if (0.0f < load) {
            const float scale = hot::psp_mul(ellipse(address_of(tyre->fBC), contact->f1C), wheel->f58) / load;
            const float lateral = hot::psp_mul(scale, wheel->f48);
            wheel->f48 = lateral;
            wheel->f44 = hot::psp_mul(scale, wheel->f44);
            if (boosted) {
                const u32 mode = contact->f20;
                const float boost = mode == 1u ? boost_rear : boost_front;
                if ((mode == 0u || mode == 1u) && 0.0f < boost) {
                    const float factor = boost + 1.0f;
                    const float cx = contact->f10;
                    const float cz = contact->fC;
                    const float longitudinal = wheel->f44;
                    const float along = hot::psp_mul(hot::psp_mul(cx, longitudinal) + hot::psp_mul(lateral, cz), factor);
                    const float across = hot::psp_mul(lateral, cx) - hot::psp_mul(cz, longitudinal);
                    wheel->f44 = hot::psp_mul(cx, along) - hot::psp_mul(across, cz);
                    wheel->f48 = hot::psp_mul(cx, across) + hot::psp_mul(cz, along);
                }
            }
        }
        wheel->f64 = ellipse(address_of(tyre->fF8), wheel->f3C);
        wheel->f68 = ellipse(address_of(tyre->f1AC), contact->f1C);
    }
    {
        const Ptr<CarState> settings_now = car->state;
        const float side_boost = float_at(game, grip_table(settings_now, car->world + 0xE4u, 0x68u, 0x50u));
        if (0.0f < side_boost) {
            const float factor = side_boost + 1.0f;
            for (u32 index = 0u; index < 4u; ++index) {
                const Ptr<Object_0894B310_wheel_v6> wheel = wheel_of(index);
                if (Ptr<Object_0894B310_given>(contact_of(index))->f20 != 1u) wheel->f68 = hot::psp_mul(factor, wheel->f68);
            }
        }
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
        float drive = hot::psp_mul(wheel->f64, wheel->f58);
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(wheel->f52)))) < 0) drive = -drive;
        float forward = drive;
        float backward = 0.0f;
        if (!(signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(wheel->f51)))) > 0)) {
            backward = drive;
            forward = 0.0f;
        }
        wheel->f88 = forward;
        wheel->f8C = backward;
        wheel->f94 = forward;
        wheel->f98 = backward;
    }
    {
        const Ptr<CarRecord> slip_state = car->record;
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
            const Ptr<Object_0894B310_tyre_v3> tyre = tyre_of(slip_state, wheel, index);
            const float load = wheel->f70;
            if (load == 0.0f) {
                wheel->f78 = 0u;
                wheel->f74 = 0.0f;
                continue;
            }
            const float shape = curve(address_of(tyre->f6C), slip[index]);
            const float grip = wheel->f58;
            wheel->f78 = 0u;
            wheel->f6C = shape;
            wheel->f7C = hot::psp_mul(hot::psp_mul(load, 0.0f), grip);
            wheel->f74 = hot::psp_mul(hot::psp_mul(hot::psp_mul(direction[index], shape), load), grip);
        }
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
        const float grip = wheel->f58;
        if (!(0.0f < grip)) continue;
        const float limit = hot::psp_mul(grip, wheel->f68);
        const float drive = wheel->f88 + wheel->f8C;
        const float side = wheel->f74;
        const float total = sqrt_or_zero(game, hot::psp_mul(drive, drive) + hot::psp_mul(side, side));
        if (limit < total) {
            const float scale = limit / total;
            wheel->f74 = hot::psp_mul(scale, wheel->f74);
            wheel->f88 = hot::psp_mul(scale, wheel->f88);
            wheel->f8C = hot::psp_mul(scale, wheel->f8C);
            wheel->f98 = hot::psp_mul(scale, wheel->f98);
            wheel->f94 = hot::psp_mul(scale, wheel->f94);
        }
    }
    const float crawl = car->state->speed;
    const float slow = std::bit_cast<float>(0x3F555556u);
    if (!(crawl <= -slow) && !(slow <= crawl)) {
        bool balanced[4];
        float total = 0.0f;
        float driven = 0.0f;
        int count = 0;
        const float still = std::bit_cast<float>(0x3E8E38E4u);
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_0894B310_wheel_v2> wheel = wheel_of(index);
            const float grip = wheel->f58;
            balanced[index] = false;
            const float rate = wheel->f34;
            total = total + grip;
            if (still < rate || rate < -still || wheel->f90 == 0.0f || grip == 0.0f) continue;
            driven = driven + grip;
            ++count;
            balanced[index] = true;
        }
        if (count != 0) {
            const float share = total / driven;
            for (u32 index = 0u; index < 4u; ++index) {
                if (!balanced[index]) continue;
                const Ptr<Object_0893BB3C_wheel> wheel = wheel_of(index);
                const float push = hot::psp_mul(hot::psp_mul(share, wheel->fA0), wheel->f58);
                wheel->f8C -= push;
                wheel->f98 -= push;
            }
        }
    }
    for (u32 function : {0x0894AC4Cu, 0x0895BFC4u, 0x0895C140u, 0x0895C394u, 0x0895D7CCu}) call_address(game, function, {car});
    if (func_0893EB40(game, address_of(car->record->vehicle_state)) != 0u) {
        truncate_turn_fraction_to_whole_turns(game, car);
        update_drive_direction(game, car);
    } else if (func_0895BBA4(game, address_of(car->record->vehicle_state)) != 0u ||
               (func_0895BBB4(game, address_of(car->record->vehicle_state)) == 0u &&
                car->record->layout == 2u)) {
        update_engine_speed(game, car);
        update_drive_direction(game, car);
    } else {
        update_engine_speed(game, car);
        apply_requested_gear(game, car);
    }
    update_smoothed_engine_speed(game, car, 0u);
    float support = 0.0f;
    for (u32 index = 0u; index < 4u; ++index) support = support + Ptr<Object_0894B310_given_v2>(wheel_of(index))->f54;
    const u32 airborne = support == 0.0f ? 1u : 0u;
    accumulate_wheel_forces(game, car, airborne);
    update_standstill_state(game, car, airborne);
}

GT_FUNCTION(0x0894BF50u, func_0894BF50, Void, (Game &game, Ptr<u8> self)) {
    set_default_settings(game, self);
}

GT_FUNCTION(0x0894BF58u, func_0894BF58, Word, (Game &game, Ptr<u8> self)) {
    return set_default_settings(game, self);
}

// evaluate_curve_at_input(this, x) -> evaluate_curve_by_bisection(this, x), after func_08958324 on a local 0x20-byte block.
GT_FUNCTION(0x0894BF60u, evaluate_curve_at_input, Float, (Game &game, Ptr<Object_0894161C> self, float x)) {
    GT_FRAME(0x40u);
    (void)func_08958324(game, frame.at(0u));
    const float result = evaluate_curve_by_bisection(game, self, x);
    return result;
}

// 0x0894BFA0: when the flag byte at 0x08CDE690 is 0, input_value = the float at +0xD0 times f12. Otherwise the table entry (body + 4 * the halfword at
// body) gives a rational term over the float at +0xD0. v0 = that entry (or the flag's high half on the first path); v1 = the flag.
GT_FUNCTION(0x0894BFA0u, apply_optional_rational_scaling, Float, (Game &game, Ptr<Object_0894BFA0> body, float input_value)) {
    const u32 value = g_direct_curve_flag;
    if (value == 0u) {
        const float answer = body->rate;
        return hot::psp_mul(answer, input_value);
    }
    const u32 entry = (static_cast<u32>(body->f0.key_count) << 2) + body;
    const float answer_2 = std::bit_cast<float>(0x3DE38E3Au);
    float rational_sum = hot::psp_mul(input_value, input_value);
    float entry_squared = float_at(game, entry + 8u);
    float numerator = body->rate;
    entry_squared = hot::psp_mul(entry_squared, entry_squared);
    const float answer_3 = hot::psp_mul(entry_squared, answer_2);
    rational_sum = rational_sum + answer_3;
    numerator = hot::psp_mul(numerator, rational_sum);
    return numerator / entry_squared;
}

} // namespace gt::game
