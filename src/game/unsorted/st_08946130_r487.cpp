// Structured rewrites of functions from 08946130 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08946130_r487 {

using namespace gt::game::structured;

namespace {

// add.s / mul.s where the first operand's NaN wins; callers give the operands in the order the original build evaluates them.
static float add_r487(float a, float b) { return std::isnan(a) ? a + 0.0f : a + b; }
static float mul_r487(float a, float b) { return std::isnan(a) ? a + 0.0f : psp_mul(a, b); }

} // namespace

} // namespace st_08946130_r487
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08946130_r487;

// Per-frame motion update of a car (argument 0): planar velocity, speed and heading in the state block, each wheel's velocity
// and cross product, and the two per-axle values at state+0x5FC.
GT_FUNCTION(0x08946130u, update_planar_motion, Void, (Game &game, Ptr<Car> car)) {
    GT_FRAME(0x50u);
    const Ptr<CarState> state = car->state;
    float x = 0.0f;
    float y = 0.0f;
    for (u32 axis = 0u; axis < 3u; ++axis) {
        const float component = state->velocity.velocity[axis];
        const float along_x = float_at(game, state + 0x4Cu + axis * 4u);
        const float along_y = float_at(game, state + 0x58u + axis * 4u);
        x = add_r487(x, mul_r487(component, along_x));
        y = add_r487(mul_r487(component, along_y), y);  // the original adds with the product first
    }
    const float x_squared = mul_r487(x, x);
    const float y_squared = mul_r487(y, y);
    state->speed = x;
    state->lateral_speed = y;
    const float speed = sqrt_or_zero(game, add_r487(x_squared, y_squared));
    state->planar_speed = speed;
    if (speed < float_of(0x3E8E38E4u)) {
        const float heading = state->euler[2u];
        state->planar_speed = 0.0f;
        state->f6D8 = heading;
    } else {
        const float across = state->velocity.velocity[0u];
        const float ahead = state->velocity.velocity[1u];
        state->f6D8 = compute_arctangent2(game, -across, ahead);
    }

    const u32 timer = state->f74E;
    if (timer >= 2u) {
        state->f74E = timer - 1u;
    } else if (timer != 0u) {
        const float steer = state->body_yaw_rate;
        const float half_pi = float_of(0x3FC90FDBu);
        if (float_of(0xBFC90FDBu) < steer && steer < half_pi) {
            if (state->planar_speed == 0.0f) {
                state->f74E = 0u;
            } else {
                float angle = get_angle_difference(game, address_of(state->euler[2u]), address_of(state->f6D8));
                if (angle < 0.0f) angle = -angle;
                if (half_pi < angle) {
                    angle = float_of(0x40490FDBu) - angle;
                    if (angle < 0.0f) angle = -angle;
                }
                if (angle < float_of(0x3E32B8C2u)) state->f74E = 0u;
            }
        }
    }

    const Ptr<CarState> block = car->state;
    const Ptr<CarRecord> source = car->record;
    const float yaw_rate = block->body_yaw_rate;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_08946130_wheel> wheel = get_indexed_state_member(game, car, index);
        const float offset_y = mul_r487(source->y_offsets[index], yaw_rate);
        wheel->f2C = block->lateral_speed - offset_y;
        const float offset_x = mul_r487(yaw_rate, source->x_offsets[index]);
        wheel->f30 = add_r487(offset_x, block->speed);
    }
    store_ratio_over_wheel_sum(game, car);

    state->speed_limit = state->speed;
    const Ptr<CarState> moving = car->state;
    const float phase_step = moving->speed_limit;
    if (!(phase_step < 0.0f)) {
        const float rate = func_0895549C(game, car);
        const float period = float_of(0x4C989680u);  // 8e7
        const float advance = mul_r487(phase_step, rate);
        float phase = add_r487(moving->phase, advance);
        moving->phase = phase;
        if (period <= phase) {
            phase = phase - period;
            moving->phase = phase;
        }
    }
    const float forward_speed = state->speed_limit;
    if (forward_speed < 0.0f) state->speed_limit = -forward_speed;
    step_ramp_and_damped_spring(game, car);

    const Ptr<CarRecord> specification = car->record;
    const u32 layout = specification->vehicle_state.drivetrain_type;
    const Ptr<CarState> motion = car->state;
    if (layout == 3u && !(motion->brake_input == 0.0f)) {
        const float lateral = motion->speed;
        if (float_of(0xBE8E38E4u) < lateral && lateral < float_of(0x3E8E38E4u)) {
            return;
        }
    }
    // One mark per axle: set when one of its wheels got a new value at +0x34.
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_08946130_wheel_v2> wheel = get_indexed_state_member(game, car, index);
        if (wheel->f53 == 0u) {
            const Ptr<Object_08946130_vector> vector = get_indexed_member(game, car, index);
            const float first = vector->f0;
            const float second = vector->f4;
            const float along_x = wheel->f30;
            const float along_y = wheel->f2C;
            wheel->f34 = mul_r487(second, along_x) - mul_r487(first, along_y);
            put(game, frame.at((index >> 1) * 4u), 1u);
        }
    }

    const Ptr<Object_0893EB08> table = address_of(specification->vehicle_state);
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const u32 left = axle * 2u;
        const u32 right = left ^ 1u;
        if (word(game, frame.at(axle * 4u)) == 0u) {
            const u32 skip = table->axle_types[axle];
            if (skip != 0u) continue;
        }
        const Ptr<Object_08946130_left_wheel> left_wheel = get_indexed_state_member(game, car, left);
        const float left_value = left_wheel->f34;
        const Ptr<Object_08946130_right_wheel> right_wheel = get_indexed_state_member(game, car, right);
        const float right_value = right_wheel->f34;
        const u32 shared = table->override_flag;
        float ratio = specification->vehicle_state.inverse_spring[axle];
        const float mean = mul_r487(add_r487(left_value, right_value), 0.5f);
        if (shared != 0u) {
            const u32 entry = table->driven_axle * 4u + table;
            ratio = float_at(game, entry + 0xB0u);
        }
        motion->driven_wheel_speeds[axle] = mul_r487(ratio, mean);
    }
}

// Moves a damped spring (position +0x594, speed +0x598 of the car at a0 + 8) towards the s16 at +0x58E; soft_word (a byte) selects
// the soft constants, zero the stiff ones. The time step comes from 0x0895549C.
GT_FUNCTION(0x08949DE0u, update_smoothed_engine_speed, Void, (Game &game, Ptr<Car> object, u32 soft_word)) {
    const u32 soft = soft_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<CarState> car = object->state;
    const float target = static_cast<float>(car->rpm_limit);
    const Ptr<float> position = address_of(car->f594);
    const Ptr<float> speed = address_of(car->engine_speed_rate);
    float stiffness = 100.0f, damping = 20.0f;
    if (soft == 0u) {
        stiffness = 1000.0f;
        damping = 50.0f;
    }
    const float offset = target - *position;
    const float drag = damping * *speed;
    const float acceleration = stiffness * offset - drag;
    const float step = func_0895549C(game, object);
    const float new_speed = add_r487(mul_r487(acceleration, step), *speed);
    *speed = new_speed;
    const float moved = mul_r487(step, new_speed);
    *position = add_r487(*position, moved);
}

// Fills the float block at object from the bytes and halfwords of record: [4] = byte1 * 0.01 * deg, [8] = byte2 * 100,
// [0xC] = byte3, [0x14] = half4 * 1000, [0x18] = half6 * 1000, [0x20] = a3, [0x1C] = 0; 0x08946734(object + 0x24, 2,
// object + 0x14, object + 0x1C, 0, 0); [0x10] = 1 / a3, [0x34] = a2 + a3, [0x30] = 0, [0x38] = byte8 / 100, [0x3C] = byte9
// / 100; 0x08946734(object + 0x40, 2, object + 0x30, object + 0x38, 0, 0); [0x4C] = byteA * deg / 100, [0x50] = byteB *
// deg / 100; tail-calls 0x08946734(object + 0x54, 2, object + 0x30, object + 0x4C, 0, 0).
GT_FUNCTION(0x0895EEF8u, build_parameters_from_record, Word, (Game &game, Ptr<Object_0895EEF8> object, Ptr<Object_0895EEF8_1> record, u32 arg2, u32 arg3)) {
    const float thousand = float_of(0x447A0000u);
    const float degrees = float_of(0x3C8EFA35u);
    const float hundred = 100.0f;
    const auto as_float = [](u32 value) { return static_cast<float>(static_cast<s32>(value)); };
    const float divisor = as_float(arg3);
    const float inverse = 1.0f / divisor;
    {
        GT_FRAME(0x30u);
        object->f4 = psp_mul(psp_mul(as_float(record->f1), float_of(0x3C23D70Au)), degrees);
        object->f8 = psp_mul(as_float(record->f2), hundred);
        object->fC = as_float(record->f3);
        // Each halfword is read before the stores the original makes after reading it (record and object may overlap).
        const s32 half4 = record->f4;
        object->f1C = 0.0f;
        object->f14 = psp_mul(static_cast<float>(half4), thousand);
        const s32 half6 = record->f6;
        object->divisor = divisor;
        object->f18 = psp_mul(static_cast<float>(half6), thousand);
        check_three_conditions_and_clear(game, address_of(object->f24), 2u, address_of(object->f14), address_of(object->f1C));
        object->f30 = 0.0f;
        object->f34 = as_float(arg3 + arg2);
        object->inverse = inverse;
        object->f38 = as_float(record->f8) / hundred;
        object->f3C = as_float(record->f9) / hundred;
        check_three_conditions_and_clear(game, address_of(object->f40), 2u, address_of(object->f30), address_of(object->f38));
        object->f4C = psp_mul(as_float(record->fA), degrees) / hundred;
        object->f50 = psp_mul(as_float(record->fB), degrees) / hundred;
        frame.close();
        return check_three_conditions_and_clear(game, address_of(object->f54), 2u, address_of(object->f30), address_of(object->f4C));
    }
}

} // namespace gt::game
