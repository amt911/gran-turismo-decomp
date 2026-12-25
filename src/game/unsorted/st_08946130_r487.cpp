// Structured rewrites of functions from 08946130 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Per-frame motion update of a car (argument 0): planar velocity, speed and heading in the state block, each wheel's velocity
// and cross product, and the two per-axle values at state+0x5FC.
void func_08946130(Runtime &rt, AllegrexContext &ctx) {
    const u32 car = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 state = word(rt, car + 8u);
    float x = 0.0f;
    float y = 0.0f;
    for (u32 axis = 0u; axis < 3u; ++axis) {
        const float component = float_at(rt, state + 0x6CCu + axis * 4u);
        const float along_x = float_at(rt, state + 0x4Cu + axis * 4u);
        const float along_y = float_at(rt, state + 0x58u + axis * 4u);
        x = add_r487(x, mul_r487(component, along_x));
        y = add_r487(mul_r487(component, along_y), y);  // the original adds with the product first
    }
    const float x_squared = mul_r487(x, x);
    const float y_squared = mul_r487(y, y);
    put_float(rt, state + 0x6C4u, x);
    put_float(rt, state + 0x6C8u, y);
    const float speed = call_float(rt, ctx, 0x08B49D7Cu, {}, {add_r487(x_squared, y_squared)});
    put_float(rt, state + 0x6DCu, speed);
    if (speed < float_of(0x3E8E38E4u)) {
        const float heading = float_at(rt, state + 0x704u);
        put(rt, state + 0x6DCu, 0u);
        put_float(rt, state + 0x6D8u, heading);
    } else {
        const float across = float_at(rt, state + 0x6CCu);
        const float ahead = float_at(rt, state + 0x6D0u);
        put_float(rt, state + 0x6D8u, call_float(rt, ctx, 0x08B4A430u, {}, {-across, ahead}));
    }

    const u32 timer = u8_at(rt, state + 0x74Eu);
    if (timer >= 2u) {
        put8(rt, state + 0x74Eu, timer - 1u);
    } else if (timer != 0u) {
        const float steer = float_at(rt, state + 0x6F8u);
        const float half_pi = float_of(0x3FC90FDBu);
        if (float_of(0xBFC90FDBu) < steer && steer < half_pi) {
            if (float_at(rt, state + 0x6DCu) == 0.0f) {
                put8(rt, state + 0x74Eu, 0u);
            } else {
                float angle = call_float(rt, ctx, 0x0893C60Cu, {state + 0x704u, state + 0x6D8u});
                if (angle < 0.0f) angle = -angle;
                if (half_pi < angle) {
                    angle = float_of(0x40490FDBu) - angle;
                    if (angle < 0.0f) angle = -angle;
                }
                if (angle < float_of(0x3E32B8C2u)) put8(rt, state + 0x74Eu, 0u);
            }
        }
    }

    const u32 block = word(rt, car + 8u);
    const u32 source = word(rt, car + 0xCu);
    const float yaw_rate = float_at(rt, block + 0x6F8u);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = call(rt, ctx, 0x08955300u, {car, index});
        const float offset_y = mul_r487(float_at(rt, source + 0x40u + index * 4u), yaw_rate);
        put_float(rt, wheel + 0x2Cu, float_at(rt, block + 0x6C8u) - offset_y);
        const float offset_x = mul_r487(yaw_rate, float_at(rt, source + 0x30u + index * 4u));
        put_float(rt, wheel + 0x30u, add_r487(offset_x, float_at(rt, block + 0x6C4u)));
    }
    call(rt, ctx, 0x0894A5BCu, {car});

    put_float(rt, state + 0x714u, float_at(rt, state + 0x6C4u));
    const u32 moving = word(rt, car + 8u);
    const float phase_step = float_at(rt, moving + 0x714u);
    if (!(phase_step < 0.0f)) {
        const float rate = call_float(rt, ctx, 0x0895549Cu, {car});
        const float period = float_of(0x4C989680u);  // 8e7
        const float advance = mul_r487(phase_step, rate);
        float phase = add_r487(float_at(rt, moving + 0x724u), advance);
        put_float(rt, moving + 0x724u, phase);
        if (period <= phase) {
            phase = phase - period;
            put_float(rt, moving + 0x724u, phase);
        }
    }
    const float forward_speed = float_at(rt, state + 0x714u);
    if (forward_speed < 0.0f) put_float(rt, state + 0x714u, -forward_speed);
    call(rt, ctx, 0x08945DB0u, {car});

    const u32 specification = word(rt, car + 0xCu);
    const u32 layout = u8_at(rt, specification + 0x270u);
    const u32 motion = word(rt, car + 8u);
    if (layout == 3u && !(float_at(rt, motion + 0x53Cu) == 0.0f)) {
        const float lateral = float_at(rt, motion + 0x6C4u);
        if (float_of(0xBE8E38E4u) < lateral && lateral < float_of(0x3E8E38E4u)) {
            give(ctx, frame.at(0u));
            return;
        }
    }
    // One mark per axle: set when one of its wheels got a new value at +0x34.
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = call(rt, ctx, 0x08955300u, {car, index});
        if (u8_at(rt, wheel + 0x53u) == 0u) {
            const u32 vector = call(rt, ctx, 0x089554A8u, {car, index});
            const float first = float_at(rt, vector);
            const float second = float_at(rt, vector + 4u);
            const float along_x = float_at(rt, wheel + 0x30u);
            const float along_y = float_at(rt, wheel + 0x2Cu);
            put_float(rt, wheel + 0x34u, mul_r487(second, along_x) - mul_r487(first, along_y));
            put(rt, frame.at((index >> 1) * 4u), 1u);
        }
    }

    const u32 table = specification + 0x270u;
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const u32 left = axle * 2u;
        const u32 right = left ^ 1u;
        if (word(rt, frame.at(axle * 4u)) == 0u) {
            const u32 skip = u8_at(rt, table + axle + 0x14u);
            give(ctx, skip);
            if (skip != 0u) continue;
        }
        const u32 left_wheel = call(rt, ctx, 0x08955300u, {car, left});
        const float left_value = float_at(rt, left_wheel + 0x34u);
        const u32 right_wheel = call(rt, ctx, 0x08955300u, {car, right});
        const float right_value = float_at(rt, right_wheel + 0x34u);
        const u32 shared = u8_at(rt, table + 4u);
        give(ctx, shared);
        float ratio = float_at(rt, specification + 0x320u + axle * 4u);
        const float mean = mul_r487(add_r487(left_value, right_value), 0.5f);
        if (shared != 0u) {
            const u32 entry = u8_at(rt, table + 2u) * 4u + table;
            give(ctx, entry);
            ratio = float_at(rt, entry + 0xB0u);
        }
        put_float(rt, motion + 0x5FCu + axle * 4u, mul_r487(ratio, mean));
    }
}

// Moves a damped spring (position +0x594, speed +0x598 of the car at a0 + 8) towards the s16 at +0x58E; a1 (a byte) selects
// the soft constants, zero the stiff ones. The time step comes from 0x0895549C.
void func_08949DE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 soft = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 car = word(rt, object + 8u);
    const float target = static_cast<float>(s16_at(rt, car + 0x58Eu));
    const u32 position = car + 0x594u;
    const u32 speed = car + 0x598u;
    float stiffness = 100.0f, damping = 20.0f;
    if (soft == 0u) {
        stiffness = 1000.0f;
        damping = 50.0f;
    }
    const float offset = target - float_at(rt, position);
    const float drag = damping * float_at(rt, speed);
    const float acceleration = stiffness * offset - drag;
    const float step = call_float(rt, ctx, 0x0895549Cu, {object, soft});
    const float new_speed = add_r487(mul_r487(acceleration, step), float_at(rt, speed));
    put_float(rt, speed, new_speed);
    const float moved = mul_r487(step, new_speed);
    put_float(rt, position, add_r487(float_at(rt, position), moved));
}

// Fills the float block at object from the bytes and halfwords of record: [4] = byte1 * 0.01 * deg, [8] = byte2 * 100,
// [0xC] = byte3, [0x14] = half4 * 1000, [0x18] = half6 * 1000, [0x20] = a3, [0x1C] = 0; 0x08946734(object + 0x24, 2,
// object + 0x14, object + 0x1C, 0, 0); [0x10] = 1 / a3, [0x34] = a2 + a3, [0x30] = 0, [0x38] = byte8 / 100, [0x3C] = byte9
// / 100; 0x08946734(object + 0x40, 2, object + 0x30, object + 0x38, 0, 0); [0x4C] = byteA * deg / 100, [0x50] = byteB *
// deg / 100; tail-calls 0x08946734(object + 0x54, 2, object + 0x30, object + 0x4C, 0, 0).
void func_0895EEF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const float thousand = float_of(0x447A0000u);
    const float degrees = float_of(0x3C8EFA35u);
    const float hundred = 100.0f;
    const auto as_float = [](u32 value) { return static_cast<float>(static_cast<s32>(value)); };
    const float divisor = as_float(arg3);
    const float inverse = 1.0f / divisor;
    {
        GuestFrame frame(ctx, 0x30u);
        put_float(rt, object + 4u, psp_mul(psp_mul(as_float(u8_at(rt, record + 1u)), float_of(0x3C23D70Au)), degrees));
        put_float(rt, object + 8u, psp_mul(as_float(u8_at(rt, record + 2u)), hundred));
        put_float(rt, object + 0xCu, as_float(u8_at(rt, record + 3u)));
        // Each halfword is read before the stores the original makes after reading it (record and object may overlap).
        const s32 half4 = s16_at(rt, record + 4u);
        put(rt, object + 0x1Cu, 0u);
        put_float(rt, object + 0x14u, psp_mul(static_cast<float>(half4), thousand));
        const s32 half6 = s16_at(rt, record + 6u);
        put_float(rt, object + 0x20u, divisor);
        put_float(rt, object + 0x18u, psp_mul(static_cast<float>(half6), thousand));
        call(rt, ctx, 0x08946734u, {object + 0x24u, 2u, object + 0x14u, object + 0x1Cu, 0u, 0u});
        put(rt, object + 0x30u, 0u);
        put_float(rt, object + 0x34u, as_float(arg3 + arg2));
        put_float(rt, object + 0x10u, inverse);
        put_float(rt, object + 0x38u, as_float(u8_at(rt, record + 8u)) / hundred);
        put_float(rt, object + 0x3Cu, as_float(u8_at(rt, record + 9u)) / hundred);
        call(rt, ctx, 0x08946734u, {object + 0x40u, 2u, object + 0x30u, object + 0x38u, 0u, 0u});
        put_float(rt, object + 0x4Cu, psp_mul(as_float(u8_at(rt, record + 0xAu)), degrees) / hundred);
        put_float(rt, object + 0x50u, psp_mul(as_float(u8_at(rt, record + 0xBu)), degrees) / hundred);
        tail_call(ctx, 0x08946734u, {object + 0x54u, 2u, object + 0x30u, object + 0x4Cu, 0u, 0u});
    }
}

} // namespace st_08946130_r487
} // namespace gt::game

GT_DECOMP(0x08946130u, gt::game::st_08946130_r487::func_08946130, gt::ReturnKind::Word);
GT_DECOMP(0x08949DE0u, gt::game::st_08946130_r487::func_08949DE0, gt::ReturnKind::Word);
GT_DECOMP(0x0895EEF8u, gt::game::st_08946130_r487::func_0895EEF8, gt::ReturnKind::Word);
