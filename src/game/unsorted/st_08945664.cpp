// Structured rewrites of functions from 08945664 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08945664 {

using namespace gt::game::structured;

// Traction control of a car (argument 0; argument 1 is its controller with the gains at +0x20..+0x2C). The driven wheels' grip,
// slip and torque give a cut factor that scales the throttle at constants+0x534 (above 100 km/h through a spring filter).
void func_08945664(Runtime &rt, AllegrexContext &ctx) {
    const u32 car = argument(ctx, 0);
    const u32 control = argument(ctx, 1);
    u32 constants = 0u;
    // True: the function ends in the jump to 0x08945654, taken after the frame is closed.
    const bool forward = [&]() -> bool {
        constexpr u32 kRace = 0x08CDE508u;
        GuestFrame frame(ctx, 0x60u);
        constants = word(rt, car + 8u);
        const u32 active = call(rt, ctx, 0x08945630u, {control});
        const u32 state = word(rt, car + 0xCu);
        const s32 kind = s8_at(rt, constants + 3u);
        put8(rt, constants + 0x731u, active);
        const u32 drivetrain = state + 0x270u;
        const bool assisted = kind == 2 || u8_at(rt, constants + 0xEu) != 0u;
        const u32 opponent = call(rt, ctx, 0x0894D050u, {word(rt, car)});
        u32 follower = 0u;
        u32 lead = 0u;
        if (!assisted) {
            if (signed_of(call(rt, ctx, 0x089445D8u, {car, 1u})) > 0) {
                follower = call(rt, ctx, 0x089444F8u, {car, 1u, 0u, 0u});
                if (follower == 0u) put8(rt, constants + 0x731u, 0u);
            }
            lead = opponent;
        }
        const bool manual = u8_at(rt, constants + 0x5F8u) == 0u || (opponent == 0u && u8_at(rt, constants + 0x69Du) == 4u);
        const u32 engaged = u8_at(rt, constants + 0x731u);
        give(ctx, engaged);
        if (engaged == 0u && !manual) return true;
        if (call(rt, ctx, 0x089557BCu, {car}) != 0u) {
            give(ctx, lead);
            return true;
        }
        const bool limit_slip = lead == 0u && !manual && !assisted;
        give(ctx, lead);
        if (float_at(rt, constants + 0x57Cu) <= 0.0f) return false;
        const u32 enabled = u8_at(rt, constants + 0x5F9u);
        give(ctx, enabled);
        if (enabled == 0u) return true;
        if (!(0.0f < float_at(rt, constants + 0x534u))) return false;

        float grip = 1.0f;
        float tyre = 1.0f;
        float wheel_term = 1.0f;
        float slip = 0.0f;
        float torque = 0.0f;
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 layout = u8_at(rt, drivetrain);
            bool driven = true;
            if (layout == 1u) {
                driven = index < 2u;
            } else if (layout == 0u || layout - 5u <= 2u) {
                driven = index >= 2u;
            }
            if (!driven) continue;
            const u32 wheel = call(rt, ctx, 0x08955300u, {car, index});
            const u32 tyre_state = call(rt, ctx, 0x0894268Cu, {state, index, u8_at(rt, wheel + 0xE9u)});
            const float ratio = float_at(rt, wheel + 0x3Cu);
            bool loaded;
            if (limit_slip) {
                float speed;
                if (u8_at(rt, tyre_state + 0x251u) == 0u) {
                    const float factor = call_float(rt, ctx, 0x08B49CC8u, {car}, {float_at(rt, wheel + 0x24u)});
                    const float target = static_cast<float>(u8_at(rt, kRace + 0x167u));
                    speed = psp_mul(factor, psp_mul(target, float_of(0x3E8E38E4u)));
                } else {
                    const u32 velocity = call(rt, ctx, 0x089554A8u, {car, index});
                    speed = psp_mul(float_at(rt, velocity + 0x10u), float_at(rt, wheel + 0x2Cu)) +
                            psp_mul(float_at(rt, velocity + 0xCu), float_at(rt, wheel + 0x30u));
                }
                if (speed < 0.0f) speed = -speed;
                loaded = 0.0f < float_at(rt, wheel + 0x54u);
                if (loaded && slip < speed) slip = speed;
            } else {
                loaded = 0.0f < float_at(rt, wheel + 0x54u);
            }
            if (loaded && ratio < grip) {
                grip = ratio;
                tyre = float_at(rt, tyre_state + 0x164u);
                wheel_term = float_at(rt, wheel + 0x38u);
            }
            torque = torque + psp_mul(float_at(rt, wheel + 0x58u), float_at(rt, drivetrain + (index >> 1) * 4u + 0xA8u));
        }
        if (!manual) tyre = psp_mul(tyre, float_at(rt, control + 0x2Cu));

        if (u8_at(rt, kRace + 0x190u) != 0u) {
            const float unit = float_of(0x4031C71Du);
            const u32 start_speed = u8_at(rt, kRace + 0x191u);
            const float speed = float_at(rt, constants + 0x6C4u);
            const float start = psp_mul(static_cast<float>(start_speed), unit);
            if (start < speed) {
                const float end = psp_mul(static_cast<float>(u8_at(rt, kRace + 0x192u)), unit);
                float boost = psp_mul(static_cast<float>(u8_at(rt, kRace + 0x193u)), float_of(0x3C23D70Au));
                if (speed < end) boost = psp_mul(boost, (speed - start) / (end - start));
                tyre = psp_mul(tyre, boost + 1.0f);
            }
        }

        const u32 gear = u8_at(rt, drivetrain + 2u);
        const float base = float_at(rt, constants + 0x6ACu);
        const u32 gear_side = u8_at(rt, constants + 0x5F8u);
        float drive = psp_mul(base, float_at(rt, drivetrain + gear * 4u + 0xA8u)) + torque;
        if (gear_side == 0u) drive = -drive;
        float force = drive / float_at(rt, drivetrain + gear_side * 4u + 0x58u);
        if (call(rt, ctx, 0x0895BBC4u, {drivetrain}) != 0u && u8_at(rt, constants + 0x5F8u) != 0u) {
            force = drive / psp_mul(float_at(rt, drivetrain + 0x5Cu), float_at(rt, constants + 0x5F0u));
        }
        const float limit = float_at(rt, constants + 0x57Cu);
        const float demand = force / limit;
        const float gain = psp_mul(manual ? 3.0f : float_at(rt, control + 0x20u), wheel_term);
        float cut;
        if (lead != 0u) {
            const u32 rpm = u16_at(rt, state + 0x23Cu);
            const s32 excess = signed_of((rpm + u16_at(rt, drivetrain + 0x36u)) >> 1) - s16_at(rt, constants + 0x58Eu);
            cut = psp_mul(psp_mul(float_at(rt, control + 0x20u), 5.0f), static_cast<float>(excess)) / static_cast<float>(rpm);
        } else {
            cut = demand + psp_mul(gain, grip - tyre);
        }
        if (cut < 0.0f) {
            cut = 0.0f;
        } else if (1.0f < cut) {
            cut = 1.0f;
        }
        const float reserve = float_at(rt, constants + 0x580u);
        const float floor = reserve / (limit + reserve);
        const float span = 1.0f - floor;
        float factor = floor + psp_mul(cut, span);

        u32 result = limit_slip ? 1u : 0u;
        if (limit_slip) {
            const float threshold = float_at(rt, control + 0x28u);
            float capped = 1.0f;
            if (threshold < slip) {
                float scale;
                if (follower != 0u) {
                    const float follower_gain = call_float(rt, ctx, 0x0894F1A0u, {follower});
                    scale = 1.0f - psp_mul(slip - threshold, follower_gain);
                } else {
                    scale = 1.0f - psp_mul(slip - threshold, float_at(rt, control + 0x24u));
                }
                if (scale < 0.0f) scale = 0.0f;
                result = 0x08CF0000u;
                float part = psp_mul(scale, span);
                if (word(rt, 0x08CF2EA0u) != 0u) {
                    scale = psp_mul(scale, psp_mul(demand, float_at(rt, 0x08CF2E9Cu)));
                    if (1.0f < scale) scale = 1.0f;
                    part = psp_mul(scale, span);
                }
                capped = floor + part;
            }
            if (capped < factor) factor = capped;
        }
        give(ctx, result);

        if (float_at(rt, constants + 0x6C4u) < float_of(0x41DE38E4u)) {
            if (factor < 1.0f) {
                const u32 flag = u8_at(rt, constants + 0x731u);
                give(ctx, flag);
                if (flag != 0u) {
                    give(ctx, 2u);
                    put8(rt, constants + 0x731u, 2u);
                }
            }
            put_float(rt, constants + 0x534u, psp_mul(factor, float_at(rt, constants + 0x534u)));
            return true;
        }

        const float throttle = float_at(rt, constants + 0x534u);
        float position = float_at(rt, constants + 0x570u);
        float velocity = float_at(rt, constants + 0x574u);
        const float sixtieth = float_of(0x3C88AB7Cu);
        const float wanted = psp_mul(psp_mul(factor, throttle), 1.1f);
        velocity = velocity + psp_mul(psp_mul(wanted - position, 500.0f) + psp_mul(velocity, -50.0f), sixtieth);
        put_float(rt, constants + 0x574u, velocity);
        position = position + psp_mul(velocity, sixtieth);
        put_float(rt, constants + 0x570u, position);
        if (throttle < position) {
            put_float(rt, constants + 0x570u, throttle);
            put(rt, constants + 0x574u, 0u);
        } else if (position < 0.0f) {
            put_float(rt, constants + 0x574u, 0.0f);
            put_float(rt, constants + 0x570u, 0.0f);
        }
        if (float_at(rt, constants + 0x570u) < throttle) {
            const u32 flag = u8_at(rt, constants + 0x731u);
            give(ctx, flag);
            if (flag != 0u) {
                give(ctx, 2u);
                put8(rt, constants + 0x731u, 2u);
            }
            put_float(rt, constants + 0x534u, float_at(rt, constants + 0x570u));
        }
        return false;
    }();
    if (forward) tail_call(ctx, 0x08945654u, {constants});
}

// The value of 0x08945EF8, scaled by 0.625 when the word at 0x08D6950C is 1.
void func_08945F2C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    float value = call_float(rt, ctx, 0x08945EF8u, {argument(ctx, 0)});
    if (word(rt, 0x08D6950Cu) == 1u) value = value * 0.625f;
    give_float(ctx, value);
}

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
        x = x + psp_mul(component, along_x);
        y = y + psp_mul(component, along_y);
    }
    const float x_squared = psp_mul(x, x);
    const float y_squared = psp_mul(y, y);
    put_float(rt, state + 0x6C4u, x);
    put_float(rt, state + 0x6C8u, y);
    const float speed = call_float(rt, ctx, 0x08B49D7Cu, {}, {x_squared + y_squared});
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

// min(1, throttle(+0x534) / (s / (c + (s + c)))) of the car's constants block (argument 0 is the car), where
// s = (+0x57C + +0x580) * (s16 at +0x58E) * 0x38DBC304 and c is the float at 0x08CF2EA4.
void func_08947AD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 constants = word(rt, argument(ctx, 0) + 8u);
    const float revs = static_cast<float>(s16_at(rt, constants + 0x58Eu));
    const float sum = float_at(rt, constants + 0x57Cu) + float_at(rt, constants + 0x580u);
    const float c = float_at(rt, 0x08CF2EA4u);
    const float scaled = psp_mul(psp_mul(sum, revs), float_of(0x38DBC304u));
    const float denominator = c + (scaled + c);
    float ratio = float_at(rt, constants + 0x534u) / (scaled / denominator);
    if (1.0f < ratio) ratio = 1.0f;
    give_float(ctx, ratio);
}

} // namespace st_08945664
} // namespace gt::game

GT_DECOMP(0x08945664u, gt::game::st_08945664::func_08945664, gt::ReturnKind::Word);
GT_DECOMP(0x08945F2Cu, gt::game::st_08945664::func_08945F2C, gt::ReturnKind::Float);
GT_DECOMP(0x08946130u, gt::game::st_08945664::func_08946130, gt::ReturnKind::Word);
GT_DECOMP(0x08947AD8u, gt::game::st_08945664::func_08947AD8, gt::ReturnKind::Float);
