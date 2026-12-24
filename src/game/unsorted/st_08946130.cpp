// Structured rewrites of functions from 08946130 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08946130 {

using namespace gt::game::structured;

namespace {

// add.s / mul.s with the first operand's NaN winning, as the original: the host compiler may swap the operands of + and *.
static float add_r285(float a, float b) { return std::isnan(a) ? a + 0.0f : a + b; }
static float mul_r285(float a, float b) { return std::isnan(a) ? a + 0.0f : psp_mul(a, b); }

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
        x = add_r285(x, mul_r285(component, along_x));
        y = add_r285(y, mul_r285(component, along_y));
    }
    const float x_squared = mul_r285(x, x);
    const float y_squared = mul_r285(y, y);
    put_float(rt, state + 0x6C4u, x);
    put_float(rt, state + 0x6C8u, y);
    const float speed = call_float(rt, ctx, 0x08B49D7Cu, {}, {add_r285(x_squared, y_squared)});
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
        const float offset_y = psp_mul(float_at(rt, source + 0x40u + index * 4u), yaw_rate);
        put_float(rt, wheel + 0x2Cu, float_at(rt, block + 0x6C8u) - offset_y);
        const float offset_x = psp_mul(yaw_rate, float_at(rt, source + 0x30u + index * 4u));
        put_float(rt, wheel + 0x30u, offset_x + float_at(rt, block + 0x6C4u));
    }
    call(rt, ctx, 0x0894A5BCu, {car});

    put_float(rt, state + 0x714u, float_at(rt, state + 0x6C4u));
    const u32 moving = word(rt, car + 8u);
    const float phase_step = float_at(rt, moving + 0x714u);
    if (!(phase_step < 0.0f)) {
        const float rate = call_float(rt, ctx, 0x0895549Cu, {car});
        const float period = float_of(0x4C989680u);  // 8e7
        float phase = psp_mul(phase_step, rate) + float_at(rt, moving + 0x724u);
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
            put_float(rt, wheel + 0x34u, psp_mul(second, along_x) - psp_mul(first, along_y));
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
        const float mean = psp_mul(left_value + right_value, 0.5f);
        if (shared != 0u) {
            const u32 entry = u8_at(rt, table + 2u) * 4u + table;
            give(ctx, entry);
            ratio = float_at(rt, entry + 0xB0u);
        }
        put_float(rt, motion + 0x5FCu + axle * 4u, psp_mul(ratio, mean));
    }
}

// Scaled ratio of the sub-record's (+8 of argument 0) +57C/+580 fields, times what 0x08947BA4 returns (called with f0 = 1 - ratio), less 1.
// -1 when the limit at +530/+534 is not above the ratio or the byte at +5F8 is not above the one at 0x08CDE05B; 0 by the other two bytes.
void func_08947E60(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 record = word(rt, argument(ctx, 0) + 0x8u);
    const float scale = static_cast<float>(s16_at(rt, record + 0x58Eu));
    const float unit = float_of(0x38DBC304u);
    const float pad = float_at(rt, 0x08CF2EA4u);
    float sum = add_r285(float_at(rt, record + 0x57Cu), float_at(rt, record + 0x580u));
    sum = mul_r285(sum, scale);
    sum = mul_r285(sum, unit);
    const float mid = sum + pad;
    const float total = pad + mid;
    const float ratio = sum / total;
    float limit = u8_at(rt, record + 0x5F9u) == 2u ? float_at(rt, record + 0x530u) : float_at(rt, record + 0x534u);
    if (limit <= ratio) {
        give_float(ctx, -1.0f);
        return;
    }
    const float complement = 1.0f - ratio;
    const float arg = (limit - ratio + (limit - ratio)) / complement;
    // f12 is still the function's own; f0 holds the complement, which a callee that leaves f0 alone hands back.
    give_float(ctx, complement);
    const float response = call_float(rt, ctx, 0x08947BA4u, {}, {float_argument(ctx, 0)});
    const float scaled = mul_r285(arg, response);
    const s32 byte_at_5f8 = static_cast<s32>(u8_at(rt, record + 0x5F8u));
    if (!(s8_at(rt, 0x08CDE05Bu) < byte_at_5f8)) {
        give_float(ctx, -1.0f);
        return;
    }
    if (1.0f < scaled) {
        const bool low = byte_at_5f8 < s8_at(rt, 0x08CDE05Du);
        const bool high = s8_at(rt, 0x08CDE05Cu) < byte_at_5f8;
        give_float(ctx, (low || high) ? 0.0f : scaled - 1.0f);
        return;
    }
    give_float(ctx, scaled - 1.0f);
}

// A signed limit for the object (a0): a magnitude from the state's (+8) speed, capped by twice a curve value of the record
// that 0x0894268C picks, with the sign of the state's float +0x520.
void func_089481FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 state = word(rt, object + 8u);
    const u32 table = word(rt, object + 0xCu);
    const float input = float_at(rt, state + 0x520u);
    const float speed = float_at(rt, state + 0x6C4u);
    const float response = call_float(rt, ctx, 0x08B49F68u, {object}, {input});
    float magnitude = mul_r285(speed, response);
    magnitude = magnitude / float_at(rt, table + 0x18u);
    magnitude = mul_r285(magnitude, float_at(rt, state + 0x6C4u));
    if (magnitude < 0.0f) magnitude = -magnitude;

    const u32 side = 0.0f < float_at(rt, state + 0x520u) ? 1u : 0u;
    const u32 wheel = call(rt, ctx, 0x08955300u, {object, side});
    const u32 target = call(rt, ctx, 0x0894268Cu, {table, side, u8_at(rt, wheel + 0xE9u)});
    float slip = float_at(rt, state + 0x520u) * 1.5f;
    if (slip < 0.0f) slip = -slip;
    const float curve = call_float(rt, ctx, 0x089467ACu, {target + 0x6Cu}, {slip});
    float bound = mul_r285(curve, float_at(rt, target));
    bound = bound + bound;
    if (bound < 0.0f) bound = -bound;
    if (bound < magnitude) magnitude = bound;
    if (float_at(rt, state + 0x520u) < 0.0f) magnitude = -magnitude;
    give_float(ctx, magnitude);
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
    const float new_speed = add_r285(float_at(rt, speed), mul_r285(acceleration, step));
    put_float(rt, speed, new_speed);
    const float moved = mul_r285(step, new_speed);
    put_float(rt, position, add_r285(float_at(rt, position), moved));
}

} // namespace st_08946130
} // namespace gt::game

GT_DECOMP(0x08946130u, gt::game::st_08946130::func_08946130, gt::ReturnKind::Word);
GT_DECOMP(0x08947E60u, gt::game::st_08946130::func_08947E60, gt::ReturnKind::Float);
GT_DECOMP(0x089481FCu, gt::game::st_08946130::func_089481FC, gt::ReturnKind::Float);
GT_DECOMP(0x08949DE0u, gt::game::st_08946130::func_08949DE0, gt::ReturnKind::Word);
