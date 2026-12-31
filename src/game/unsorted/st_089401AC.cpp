// Structured rewrites of functions from 089401AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Whether the object (a0) allows the action kind (a1, 1-6) given the flags of its record at +8: 0 or 1, 6 for a kind of 0 or
// less and -1 for a kind of 7 or more. The answer is returned in both v0 and v1.
GT_FUNCTION(0x089445D8u, is_action_allowed, Word, (Game &game, Ptr<Car> self, u32 kind)) {
    GT_FRAME(0x10u);
    if (signed_of(kind) <= 0) return 6u;
    if (signed_of(kind) >= 7) return 0xFFFFFFFFu;
    const Ptr<CarState> record = self->state;
    if (record->balance_mode == 2 || record->override_flag != 0u) return 0u;
    u32 mask = 0u;
    switch (kind) {
    case 1u: mask = 1u; break;
    case 2u: mask = 2u; break;
    case 3u: mask = 4u; break;
    case 4u: mask = 8u; break;
    default: mask = 0x10u; break;
    }
    if ((record->action_mask & mask) != 0u) return 0u;
    if (kind == 3u) return has_balance_or_override(game, self) != 0u ? 1u : 0u;
    if (kind == 2u) return record->balance[1u] != 0 ? 1u : 0u;
    return 1u;
}

// Returns the value (f12), replaced by an entry of the table at 0x08CF2AB0 when the object (a0) has a record kind other than
// 2, flag +0xE clear and action 2 allowed: the entry is picked by the level from 0x089444F8, in steps of 5.
GT_FUNCTION(0x089448D4u, get_level_table_override, Float, (Game &game, Ptr<Car> self, float otherwise)) {
    GT_FRAME(0x20u);
    const Ptr<CarState> record = self->state;
    if (record->balance_mode == 2 || record->override_flag != 0u) return otherwise;
    if (signed_of(is_action_allowed(game, self, 2u)) <= 0) return otherwise;
    const s32 level = signed_of(get_balance_and_limits(game, self, 2u, 0u, 0u));
    s32 above = 0;
    if (level >= 5) above = level < 51 ? level - 5 : 45;
    return float_at(game, table_level_percentage_ramp + static_cast<u32>(above / 5) * 4u);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Blends a value (f12) towards 1: the weight is 0.3 of how far f13 is below 4.1666665 (as a fraction of it), never negative.
// Returns (1 - weight) * value + weight.
GT_FUNCTION(0x089401ACu, blend_value_towards_one, Float, (Game &, float value, float level)) {
    const float full = float_of(0x40855556u);
    const float shortfall = (full - level) / full;
    float weight = 0.0f;
    if (!(shortfall < 0.0f)) weight = shortfall * float_of(0x3E99999Au);
    return weight + psp_mul(1.0f - weight, value);
}

// Sets byte +4 of the record at self+8 from byte +1 of the request (a1): 0 when the record's kind (+3) is 2, the request's byte
// when it is 0 or 4. Then runs 0x08958B94 with "request byte +0xB is set" and continues into 0x0895BB58(self, value_word & 0xFF).
GT_FUNCTION(0x08940218u, apply_feedback_request, Void, (Game &game, Ptr<Car> self, Ptr<Object_08940218_1> request, u32 value_word)) {
    const u32 value = value_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        const Ptr<CarState> record = self->state;
        const s32 kind = record->balance_mode;
        const u32 setting = static_cast<u32>(request->setting);
        if (kind == 2) {
            record->transmission_type = 0u;
        } else if (kind == 4 || kind == 0) {
            record->transmission_type = setting;
        }
        const u32 enabled = request->enabled != 0 ? 1u : 0u;
        set_feedback_flag(game, self, enabled);
    }
    set_feedback_switch(game, self, value);
}

// Converts two byte arrays (t0, t1; count_word entries) into floats at a1 (byte * 0x3E8E38E4) and a2 (byte * 0.2 * pi / 180), then
// continues into 0x08946734(self, count, first output, second output, 0, 0).
GT_FUNCTION(0x0894161Cu, build_curve_from_byte_arrays, Void,
            (Game &game, Ptr<Object_0894161C> self, Ptr<float> first_output, Ptr<float> second_output, u32 count_word, Ptr<u8> first_source, Ptr<u8> second_source)) {
    const u32 count = count_word & 0xFFu;
    for (u32 index = 0u; index < count; ++index) {
        const u32 first = first_source[index];
        first_output[index] = static_cast<float>(signed_of(first)) * float_of(0x3E8E38E4u);
        const u32 second = second_source[index];
        second_output[index] = static_cast<float>(signed_of(second)) * float_of(0x3E4CCCCDu) * float_of(0x3C8EFA35u);
    }
    check_three_conditions_and_clear(game, self, count, first_output, second_output);
}

// Adds an amount (f12) to the object's (a0) current value, capped at the float at 0x08CF2EC4, and stores the sum. Returns the
// part of the amount that fitted.
GT_FUNCTION(0x08947C74u, add_to_level_capped, Void, (Game &game, Ptr<Car> self, float amount)) {
    GT_FRAME(0x20u);
    const float current = func_08947B98(game, self);
    add_to_feedback_level(game, self, amount);
    float sum = current + amount;
    const float limit = g_feedback_level_limit;
    if (limit < sum) {
        amount = amount - (sum - limit);
        sum = limit;
    }
    func_08947B44(game, self, sum);
}

// Runs 0x089494D4(object, a1) into a stack record and then 0x08949730(byte +0x155, record, a3, t0), with the object's
// halfword at +0x150 replaced by a2 for the duration.
GT_FUNCTION(0x089498F4u, compute_tuning_range_with_override, Word, (Game &game, Ptr<Object_0893C2C0> object, u32 source, u32 replacement, Ptr<s16> third, Ptr<s16> fourth)) {
    GT_FRAME(0x30u);
    GT_LOCAL(s16, local_0, 0u);
    const u32 previous = u16(object->base_half);
    object->base_half = replacement;
    build_gear_ratio_table(game, object, source, pointer_cast<u16>(&local_0), 0u);
    const u32 result = compute_gear_ratio_tuning_range(game, object->gear_count, &local_0, third, fourth);
    object->base_half = previous;
    return result;
}

// Updates the state (+8) of the object (a0). With the flag (airborne) set it only clears byte +0xF. Otherwise that byte says whether
// the object is at rest: then nine accumulators are cleared, else the pair at +0x6CC advances by the frame time.
GT_FUNCTION(0x0894AA7Cu, update_standstill_state, Void, (Game &game, Ptr<Car> object, u32 airborne)) {
    const u32 flag = airborne & 0xFFu;
    GT_FRAME(0x30u);
    const Ptr<CarState> state = object->state;
    const float step_time = func_0895549C(game, object);
    if (flag != 0u) {
        state->angle_reset_flag = 0u;
        return;
    }
    bool resting = false;
    if (state->engine_stopped != 0u) {
        resting = true;
    } else if (state->override_flag == 0u && state->balance_mode != 2) {
        const float speed = state->speed;
        if (float_of(0xBE8E38E4u) < speed && speed < float_of(0x3E8E38E4u)) {
            bool stopped = true;
            for (u32 index = 0u; index < 4u; ++index) {
                const Ptr<Object_0894AA7C_wheel> wheel = get_indexed_state_member(game, object, index);
                if (!(wheel->f70 == 0.0f)) {
                    stopped = false;
                    break;
                }
            }
            const bool held = 0.0f < state->brake || 0.0f < state->brake_input;
            resting = stopped && held;
        }
    }
    state->angle_reset_flag = resting ? 1u : 0u;
    if (resting) {
        for (const u32 offset : {0x6C8u, 0x6F8u, 0x6CCu, 0x6D0u, 0x6A4u, 0x6B4u, 0x6B8u, 0x6C0u, 0x6C4u}) {
            put(game, state + offset, 0u);
        }
        return;
    }
    const float first_rate = state->f6B4;
    const float second_rate = state->lateral_acceleration;
    const float first_step = psp_mul(step_time, first_rate);
    const float second_step = psp_mul(step_time, second_rate);
    u32 element = state;
    for (u32 index = 0u; index < 2u; ++index, element += 4u) {
        const float first = float_at(game, element + 0x1Cu);
        const float second = float_at(game, element + 0x28u);
        const float total = float_at(game, element + 0x6CCu);
        put_float(game, element + 0x6CCu, total + (psp_mul(first_step, first) + psp_mul(second_step, second)));
    }
}

// For each of two entries whose float at self+0xE4 is not zero, calls 0x0894C07C(self, first_input or second_input as a signed halfword, index)
// and stores the result in the float pair at a3 (zero otherwise). Returns 1 plus the sum of the results.
GT_FUNCTION(0x0894C178u, compute_combined_curve_multiplier, Float, (Game &game, Ptr<Object_0894BFA0> self, u32 first_input, u32 second_input, Ptr<float> output)) {
    GT_FRAME(0x40u);
    put16(game, frame.at(0u), first_input);
    put16(game, frame.at(2u), second_input);
    *output = 0.0f;
    output[1u] = 0.0f;
    float sum = 0.0f;
    for (u32 index = 0u; index < 2u; ++index) {
        if (self->base_values[index] == 0.0f) continue;
        const u32 input = static_cast<u32>(s16_at(game, frame.at(index * 2u)));
        const float share = evaluate_piecewise_curve(game, self, input, index);
        sum = sum + share;
        output[index] = share;
    }
    return sum + 1.0f;
}

} // namespace gt::game
