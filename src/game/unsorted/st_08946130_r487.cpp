// Structured rewrites of functions from 08946130 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08946130u, func_08946130, Void, (Game &game, u32 car)) {
    Frame frame(game, 0x50u);
    const u32 state = word(game, car + 8u);
    float x = 0.0f;
    float y = 0.0f;
    for (u32 axis = 0u; axis < 3u; ++axis) {
        const float component = float_at(game, state + 0x6CCu + axis * 4u);
        const float along_x = float_at(game, state + 0x4Cu + axis * 4u);
        const float along_y = float_at(game, state + 0x58u + axis * 4u);
        x = add_r487(x, mul_r487(component, along_x));
        y = add_r487(mul_r487(component, along_y), y);  // the original adds with the product first
    }
    const float x_squared = mul_r487(x, x);
    const float y_squared = mul_r487(y, y);
    put_float(game, state + 0x6C4u, x);
    put_float(game, state + 0x6C8u, y);
    const float speed = func_08B49D7C(game, add_r487(x_squared, y_squared));
    put_float(game, state + 0x6DCu, speed);
    if (speed < float_of(0x3E8E38E4u)) {
        const float heading = float_at(game, state + 0x704u);
        put(game, state + 0x6DCu, 0u);
        put_float(game, state + 0x6D8u, heading);
    } else {
        const float across = float_at(game, state + 0x6CCu);
        const float ahead = float_at(game, state + 0x6D0u);
        put_float(game, state + 0x6D8u, func_08B4A430(game, -across, ahead));
    }

    const u32 timer = u8_at(game, state + 0x74Eu);
    if (timer >= 2u) {
        put8(game, state + 0x74Eu, timer - 1u);
    } else if (timer != 0u) {
        const float steer = float_at(game, state + 0x6F8u);
        const float half_pi = float_of(0x3FC90FDBu);
        if (float_of(0xBFC90FDBu) < steer && steer < half_pi) {
            if (float_at(game, state + 0x6DCu) == 0.0f) {
                put8(game, state + 0x74Eu, 0u);
            } else {
                float angle = func_0893C60C(game, state + 0x704u, state + 0x6D8u);
                if (angle < 0.0f) angle = -angle;
                if (half_pi < angle) {
                    angle = float_of(0x40490FDBu) - angle;
                    if (angle < 0.0f) angle = -angle;
                }
                if (angle < float_of(0x3E32B8C2u)) put8(game, state + 0x74Eu, 0u);
            }
        }
    }

    const u32 block = word(game, car + 8u);
    const u32 source = word(game, car + 0xCu);
    const float yaw_rate = float_at(game, block + 0x6F8u);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = func_08955300(game, car, index);
        const float offset_y = mul_r487(float_at(game, source + 0x40u + index * 4u), yaw_rate);
        put_float(game, wheel + 0x2Cu, float_at(game, block + 0x6C8u) - offset_y);
        const float offset_x = mul_r487(yaw_rate, float_at(game, source + 0x30u + index * 4u));
        put_float(game, wheel + 0x30u, add_r487(offset_x, float_at(game, block + 0x6C4u)));
    }
    func_0894A5BC(game, car);

    put_float(game, state + 0x714u, float_at(game, state + 0x6C4u));
    const u32 moving = word(game, car + 8u);
    const float phase_step = float_at(game, moving + 0x714u);
    if (!(phase_step < 0.0f)) {
        const float rate = func_0895549C(game, car);
        const float period = float_of(0x4C989680u);  // 8e7
        const float advance = mul_r487(phase_step, rate);
        float phase = add_r487(float_at(game, moving + 0x724u), advance);
        put_float(game, moving + 0x724u, phase);
        if (period <= phase) {
            phase = phase - period;
            put_float(game, moving + 0x724u, phase);
        }
    }
    const float forward_speed = float_at(game, state + 0x714u);
    if (forward_speed < 0.0f) put_float(game, state + 0x714u, -forward_speed);
    func_08945DB0(game, car);

    const u32 specification = word(game, car + 0xCu);
    const u32 layout = u8_at(game, specification + 0x270u);
    const u32 motion = word(game, car + 8u);
    if (layout == 3u && !(float_at(game, motion + 0x53Cu) == 0.0f)) {
        const float lateral = float_at(game, motion + 0x6C4u);
        if (float_of(0xBE8E38E4u) < lateral && lateral < float_of(0x3E8E38E4u)) {
            return;
        }
    }
    // One mark per axle: set when one of its wheels got a new value at +0x34.
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = func_08955300(game, car, index);
        if (u8_at(game, wheel + 0x53u) == 0u) {
            const u32 vector = func_089554A8(game, car, index);
            const float first = float_at(game, vector);
            const float second = float_at(game, vector + 4u);
            const float along_x = float_at(game, wheel + 0x30u);
            const float along_y = float_at(game, wheel + 0x2Cu);
            put_float(game, wheel + 0x34u, mul_r487(second, along_x) - mul_r487(first, along_y));
            put(game, frame.at((index >> 1) * 4u), 1u);
        }
    }

    const u32 table = specification + 0x270u;
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const u32 left = axle * 2u;
        const u32 right = left ^ 1u;
        if (word(game, frame.at(axle * 4u)) == 0u) {
            const u32 skip = u8_at(game, table + axle + 0x14u);
            if (skip != 0u) continue;
        }
        const u32 left_wheel = func_08955300(game, car, left);
        const float left_value = float_at(game, left_wheel + 0x34u);
        const u32 right_wheel = func_08955300(game, car, right);
        const float right_value = float_at(game, right_wheel + 0x34u);
        const u32 shared = u8_at(game, table + 4u);
        float ratio = float_at(game, specification + 0x320u + axle * 4u);
        const float mean = mul_r487(add_r487(left_value, right_value), 0.5f);
        if (shared != 0u) {
            const u32 entry = u8_at(game, table + 2u) * 4u + table;
            ratio = float_at(game, entry + 0xB0u);
        }
        put_float(game, motion + 0x5FCu + axle * 4u, mul_r487(ratio, mean));
    }
}

// Moves a damped spring (position +0x594, speed +0x598 of the car at a0 + 8) towards the s16 at +0x58E; a1 (a byte) selects
// the soft constants, zero the stiff ones. The time step comes from 0x0895549C.
GT_FUNCTION(0x08949DE0u, func_08949DE0, Void, (Game &game, u32 object, u32 a1)) {
    const u32 soft = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 car = word(game, object + 8u);
    const float target = static_cast<float>(s16_at(game, car + 0x58Eu));
    const u32 position = car + 0x594u;
    const u32 speed = car + 0x598u;
    float stiffness = 100.0f, damping = 20.0f;
    if (soft == 0u) {
        stiffness = 1000.0f;
        damping = 50.0f;
    }
    const float offset = target - float_at(game, position);
    const float drag = damping * float_at(game, speed);
    const float acceleration = stiffness * offset - drag;
    const float step = func_0895549C(game, object);
    const float new_speed = add_r487(mul_r487(acceleration, step), float_at(game, speed));
    put_float(game, speed, new_speed);
    const float moved = mul_r487(step, new_speed);
    put_float(game, position, add_r487(float_at(game, position), moved));
}

// Fills the float block at object from the bytes and halfwords of record: [4] = byte1 * 0.01 * deg, [8] = byte2 * 100,
// [0xC] = byte3, [0x14] = half4 * 1000, [0x18] = half6 * 1000, [0x20] = a3, [0x1C] = 0; 0x08946734(object + 0x24, 2,
// object + 0x14, object + 0x1C, 0, 0); [0x10] = 1 / a3, [0x34] = a2 + a3, [0x30] = 0, [0x38] = byte8 / 100, [0x3C] = byte9
// / 100; 0x08946734(object + 0x40, 2, object + 0x30, object + 0x38, 0, 0); [0x4C] = byteA * deg / 100, [0x50] = byteB *
// deg / 100; tail-calls 0x08946734(object + 0x54, 2, object + 0x30, object + 0x4C, 0, 0).
GT_FUNCTION(0x0895EEF8u, func_0895EEF8, Word, (Game &game, u32 object, u32 record, u32 arg2, u32 arg3)) {
    const float thousand = float_of(0x447A0000u);
    const float degrees = float_of(0x3C8EFA35u);
    const float hundred = 100.0f;
    const auto as_float = [](u32 value) { return static_cast<float>(static_cast<s32>(value)); };
    const float divisor = as_float(arg3);
    const float inverse = 1.0f / divisor;
    {
        Frame frame(game, 0x30u);
        put_float(game, object + 4u, psp_mul(psp_mul(as_float(u8_at(game, record + 1u)), float_of(0x3C23D70Au)), degrees));
        put_float(game, object + 8u, psp_mul(as_float(u8_at(game, record + 2u)), hundred));
        put_float(game, object + 0xCu, as_float(u8_at(game, record + 3u)));
        // Each halfword is read before the stores the original makes after reading it (record and object may overlap).
        const s32 half4 = s16_at(game, record + 4u);
        put(game, object + 0x1Cu, 0u);
        put_float(game, object + 0x14u, psp_mul(static_cast<float>(half4), thousand));
        const s32 half6 = s16_at(game, record + 6u);
        put_float(game, object + 0x20u, divisor);
        put_float(game, object + 0x18u, psp_mul(static_cast<float>(half6), thousand));
        func_08946734(game, object + 0x24u, 2u, object + 0x14u, object + 0x1Cu);
        put(game, object + 0x30u, 0u);
        put_float(game, object + 0x34u, as_float(arg3 + arg2));
        put_float(game, object + 0x10u, inverse);
        put_float(game, object + 0x38u, as_float(u8_at(game, record + 8u)) / hundred);
        put_float(game, object + 0x3Cu, as_float(u8_at(game, record + 9u)) / hundred);
        func_08946734(game, object + 0x40u, 2u, object + 0x30u, object + 0x38u);
        put_float(game, object + 0x4Cu, psp_mul(as_float(u8_at(game, record + 0xAu)), degrees) / hundred);
        put_float(game, object + 0x50u, psp_mul(as_float(u8_at(game, record + 0xBu)), degrees) / hundred);
        frame.close();
        return func_08946734(game, object + 0x54u, 2u, object + 0x30u, object + 0x4Cu);
    }
}

} // namespace gt::game
