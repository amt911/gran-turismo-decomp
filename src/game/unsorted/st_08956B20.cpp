// Structured rewrites of functions from 08956B20 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08956B20 {

using namespace gt::game::structured;

namespace {

// The turn that brings an angle at or beyond pi (or -pi) back: -2 pi, +2 pi, or zero when it needs none.
static float wrap_shift_760(float angle) {
    const float pi = float_of(0x40490FDBu), turn = float_of(0x40C90FDBu);
    if (pi <= angle) return -turn;
    if (angle <= -pi) return turn;
    return 0.0f;
}

// Wraps the angle stored at `address` by one turn when needed, adding the same turn to the float at `accumulator`.
static void wrap_stored_760(Game &game, u32 address, u32 accumulator) {
    const float angle = float_at(game, address);
    const float shift = wrap_shift_760(angle);
    if (shift == 0.0f) return;
    put_float(game, address, angle + shift);
    put_float(game, accumulator, float_at(game, accumulator) + shift);
}

// value, plus value * gain * -0.0167 when (target - current) * value is positive (both fields of the block at object + 8).
static float eased_760(Game &game, u32 object, u32 target_offset, u32 current_offset, u32 gain_address, float value) {
    const u32 state = word(game, object + 8u);
    const float current = float_at(game, state + current_offset);
    if (0.0f < psp_mul(float_at(game, state + target_offset) - current, value)) {
        const float change = psp_mul(psp_mul(value, float_at(game, gain_address)), float_of(0xBC88AB7Cu));
        value = value + change;
    }
    return value;
}

} // namespace

} // namespace st_08956B20
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08956B20;

// Per-step angle update of a car object (a0): wraps its angles and those of its four entries into [-pi, pi], carrying each turn into
// the record from 0x089551B0, then copies seven words of that record and runs 0x08956540 and 0x089503E0.
GT_FUNCTION(0x08956B20u, advance_and_wrap_angles, Void, (Game &game, Ptr<Car> self)) {
    {
        GT_FRAME(0x30u);
        const Ptr<CarState> state = self->state;
        const Ptr<CarRecord> table = self->record;
        const Ptr<float> record = func_089551B0(game, self);
        const float factor = func_0895549C(game, self);
        wrap_stored_760(game, state + 0x704u, record + 0x3Cu);
        if (func_0894CCB8(game) != 0u) {
            for (u32 i = 0u; i < 2u; ++i) wrap_stored_760(game, state + 0x6FCu + i * 4u, record + 0x34u + i * 4u);
        }
        u32 rounds_left = 2u;
        for (u32 i = 0u; i < 4u; ++i) {
            const Ptr<Object_08956B20_entry> entry = get_indexed_state_member(game, self, i);
            const float weight = table->vehicle_state.inverse_spring[i >> 1];
            float angle = psp_mul(factor, psp_mul(entry->weighted_angle, weight));
            if (state->angle_reset_flag != 0u) angle = 0.0f;
            angle = angle + entry->angle_offset;
            for (rounds_left = 2u; rounds_left != 0u; --rounds_left) {
                const float shift = wrap_shift_760(angle);
                if (shift == 0.0f) break;
                angle = angle + shift;
                const Ptr<float> accumulator = address_of(record[i + 34u]);
                *accumulator += shift;
            }
            entry->angle_offset = angle;
        }
        u32 values[7];
        for (u32 i = 0u; i < 7u; ++i) values[i] = bits(record[i]);
        bits(record[7u]) = values[0];
        bits(record[66u]) = values[6];
        for (u32 i = 1u; i < 6u; ++i) bits(record[i + 7u]) = values[i];
        fill_telemetry_record(game, self);
    }
    smooth_pedal_inputs(game, self);
}

// The float at +0x318 + 4 * (index / 2) of the table at object + 0xC; self = object, half_index = index.
GT_FUNCTION(0x08956E6Cu, func_08956E6C, Float, (Game &game, Ptr<Car> self, u32 half_index)) {
    const Ptr<CarRecord> table = self->record;
    const s32 pair = signed_of(half_index) >> 1;
    return table->vehicle_state.axle_torque_factors[pair];
}

// The float at +0x328 + 4 * (index / 2) of the table at object + 0xC; self = object, half_index = index.
GT_FUNCTION(0x08956E84u, func_08956E84, Float, (Game &game, Ptr<Car> self, u32 half_index)) {
    const Ptr<CarRecord> table = self->record;
    const s32 pair = signed_of(half_index) >> 1;
    return table->vehicle_state.fB8[pair];
}

// A control value (f0) of a car object (a0) for input number a1, according to the device kind in its table.
GT_FUNCTION(0x08957930u, get_control_value, Float, (Game &game, Ptr<Car> self, u32 input)) {
    const Ptr<CarRecord> table = self->record;
    if (table->layout == 8u) {
        if (input == 0u) {
            return interpolate_second_value(game, self);
        }
        if (input == 1u) return get_normalized_first_value(game, self);
        return -1.0f;
    }
    const u32 type = table->aid_mode;
    s32 available = 0;
    if (type < 9u) {
        const u32 bit = 1u << type;
        if ((bit & 0x166u) != 0u) {
            available = 1;
        } else if ((bit & 0x8u) != 0u) {
            available = 2;
        } else if ((bit & 0x10u) != 0u) {
            available = 4;
        }
    }
    float result = -1.0f;
    if (signed_of(input) < available) {
        const Ptr<CarState> state = self->state;
        if (type != 4u) {
            result = state->control_values[input];
        } else if (input == 1u) {
            const float pedal = state->control_values[1u];
            result = 0.0f < pedal ? pedal : 0.0f;
        } else if (input == 2u) {
            const float pedal = state->control_values[1u];
            float total = state->control_values[0u];
            if (pedal < 0.0f) total = total - pedal;
            result = 1.0f < total ? 1.0f : total;
        } else if (input == 3u) {
            const float pedal = state->control_values[1u];
            float total = state->control_values[0u];
            if (0.0f < pedal) total = total + pedal;
            result = 1.0f < total ? 1.0f : total;
        } else if (input == 0u) {
            const float pedal = state->control_values[1u];
            result = pedal < 0.0f ? -pedal : 0.0f;
        } else {
            result = 0.0f;
        }
    }
    return result;
}

// Where f12 falls between the two limits at +0x1410 and +0x1414 of the table at object (self) + 0xC, as 0..1.
GT_FUNCTION(0x08957AD4u, get_fraction_between_limits, Float, (Game &game, Ptr<Car> self, float value)) {
    const Ptr<CarRecord> table = self->record;
    const float low = table->low_limit;
    const float high = table->high_limit;
    if (value <= low) {
        return 0.0f;
    } else if (high <= value) {
        return 1.0f;
    } else {
        return (value - low) / (high - low);
    }
}

// For device types 1, 2, 5, 6 and 8: adds f12 * table[+0x141C] * state[+0x610] to state[+0x68C] (a0 = car object).
GT_FUNCTION(0x089582ACu, add_amount_for_device_types, Void, (Game &game, Ptr<Car> self, float amount)) {
    const Ptr<CarRecord> table = self->record;
    const Ptr<CarState> state = self->state;
    const u32 type = table->aid_mode;
    const u32 matched = (1u << (type & 31u)) & 0x166u;
    if (type >= 9u || matched == 0u) return;
    const float change = psp_mul(psp_mul(table->ride_force, amount), state->control_values[0u]);
    state->suspension_offsets[1u] += change;
}

// Converts the bytes of the settings block at 0x08CDE1D8 into the floats at 0x08CF34D0 and builds a curve from its points with
// 0x08946734. No arguments; returns the float block.
GT_FUNCTION(0x0895871Cu, load_feedback_settings, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<u8> source = table_feedback_settings;
    const Ptr<float> output = &g_feedback_settings;
    const float ninth = float_of(0x3E8E38E4u), small = float_of(0x3AE4C388u);
    const float first = static_cast<float>(*source);
    const u32 count = source[3u];
    const float divisor = static_cast<float>(source[1u]);
    *output = first * float_of(0x3DCCCCCDu);
    for (u32 i = 0u; i < count; ++i) {
        const float position = static_cast<float>(source[i + 12u]);
        const float value = static_cast<float>(source[i + 4u]);
        const float fraction = position / divisor;
        output[i + 1u] = value * ninth;
        output[i + 9u] = fraction;
    }
    check_three_conditions_and_clear(game, &g_feedback_curve, count, address_of(output[1u]), address_of(output[9u]));
    const float signed_low = static_cast<float>(s8(source[21u]));
    const float signed_high = static_cast<float>(s8(source[25u]));
    const float byte_1b = static_cast<float>(source[27u]);
    const float byte_14 = static_cast<float>(source[20u]);
    const float byte_18 = static_cast<float>(source[24u]);
    const float byte_16 = static_cast<float>(source[22u]);
    const float byte_1a = static_cast<float>(source[26u]);
    const float byte_17 = static_cast<float>(source[23u]);
    output[27u] = byte_1b * small;
    output[20u] = byte_14 * ninth;
    output[21u] = byte_18 * ninth;
    output[22u] = signed_low / 100.0f;
    output[23u] = signed_high / 100.0f;
    output[24u] = byte_16 * small;
    output[25u] = byte_1a * small;
    output[26u] = byte_17 * small;
}

// When the device kind of a car object (a0) is 6, sets the pair at +0x778 of its state to (1.0, 0).
GT_FUNCTION(0x089588BCu, enable_feedback_for_kind_six, Void, (Game &game, Ptr<Car> self)) {
    if (self->record->layout != 6u) return;
    const Ptr<CarState> state = self->state;
    state->f778.f0 = 1.0f;
    state->f778.f4 = 0.0f;
}

// a0 = owner, a1 = argument: when the owner has a handle at +0x1C, prepares a 0x40-byte scratch block and passes it to the handle's
// virtual +8 together with the argument.
GT_FUNCTION(0x08958DF8u, send_entry_state_record, Void, (Game &game, Ptr<World> owner, u32 passed)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_0895A0D8_1, local_0, 0u);
    const Ptr<Object_089593B8> first = get_indexed_entry_block(game, owner, passed);
    const Ptr<Car> unit = get_entry_member_2010(game, owner, passed);
    const Ptr<Object_088A11F8> handle = owner->handler;
    if (handle == 0u) return;
    clear_two_word_triples(game, first);
    step_entry_damped_values(game, unit);
    const u32 found = func_08958D40(game, owner);
    pack_car_state_record(game, unit, &local_0, found);
    const Ptr<Object_088A11F8> target = owner->handler;
    call_virtual(game, target, 8u, {target, passed, address_of(local_0)});
}

// f12 eased by the gain at 0x08CF3548 while it pushes state[+0x708] towards state[+0x6FC] (car = car object).
GT_FUNCTION(0x08959AC0u, ease_pitch_input, Float, (Game &game, Ptr<Car> car, float pitch)) {
    return eased_760(game, car, 0x6FCu, 0x708u, &g_pitch_input_ease, pitch);
}

// f12 eased by the gain at 0x08CF3544 while it pushes state[+0x70C] towards state[+0x700] (car = car object).
GT_FUNCTION(0x08959B0Cu, ease_roll_input, Float, (Game &game, Ptr<Car> car, float roll)) {
    return eased_760(game, car, 0x700u, 0x70Cu, &g_roll_input_ease, roll);
}

} // namespace gt::game
