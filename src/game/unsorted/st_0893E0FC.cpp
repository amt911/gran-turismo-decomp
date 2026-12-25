// Structured rewrites of functions from 0893E0FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0893E0FC {

using namespace gt::game::structured;

namespace {

// One FPU operation each, kept out of line so the original's operand order decides which NaN comes out.
[[gnu::noinline]] static float add_first_r3212(float fs, float ft) { return std::isnan(fs) ? float_of(bits_of(fs) | 0x00400000u) : fs + ft; }
[[gnu::noinline]] static float add_second_r3212(float fs, float ft) { return std::isnan(ft) ? float_of(bits_of(ft) | 0x00400000u) : fs + ft; }
[[gnu::noinline]] static float sub_r3212(float fs, float ft) { return fs - ft; }
[[gnu::noinline]] static float mul_first_r3212(float fs, float ft) { return std::isnan(fs) ? float_of(bits_of(fs) | 0x00400000u) : psp_mul(fs, ft); }
[[gnu::noinline]] static float mul_second_r3212(float fs, float ft) { return std::isnan(ft) ? float_of(bits_of(ft) | 0x00400000u) : psp_mul(fs, ft); }
[[gnu::noinline]] static float div_r3212(float fs, float ft) { return fs / ft; }
// `neg.s` flips the sign bit even of a NaN.
[[gnu::noinline]] static float neg_r3212(float value) { return float_of(bits_of(value) ^ 0x80000000u); }

} // namespace

// One step of the body motion of a car (argument 0; constants at car+8, state at car+0xC): the wheels' load changes, the pitch and roll
// rates from springs and dampers, the body angles and orientation, then the heave velocity and, with per-wheel loads, the wheels' +0x54.
void func_0893E0FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 car = argument(ctx, 0);
    GuestFrame frame(ctx, 0x90u);
    constexpr u32 settings = 0x08CDE508u;
    const u32 force = frame.at(0x00u);      // three floats
    const u32 load = frame.at(0x0Cu);       // one float per wheel
    const u32 vector = frame.at(0x1Cu);     // the two axle sums, later a push axis
    const u32 loads_flag = frame.at(0x30u);
    const auto at = [&](u32 address) { return float_at(rt, address); };
    const auto store = [&](u32 address, float value) { put_float(rt, address, value); };
    const auto wheel_of = [&](u32 index) { return call(rt, ctx, 0x08955300u, {car, index}); };
    // +0xE0 of the wheel, dropped when the wheel's +0x54 is zero; the original asks for the wheel twice.
    const auto damper_of = [&](u32 index) {
        const u32 first = wheel_of(index);
        const float damper = at(first + 0xE0u);
        const u32 second = wheel_of(index);
        return at(second + 0x54u) == 0.0f ? 0.0f : damper;
    };

    const u32 constants = word(rt, car + 8u);
    const u32 state = word(rt, car + 0xCu);
    const float dt = call_float(rt, ctx, 0x0895549Cu, {car});
    const u32 axles = word(rt, car + 0xCu);
    for (u32 offset = 0u; offset < 16u; offset += 4u) put(rt, load + offset, 0u);
    const u32 info = word(rt, car + 8u);
    const bool alternate = s8_at(rt, info + 3u) == 2 || u8_at(rt, info + 0xEu) != 0u;
    const bool per_wheel = u8_at(rt, settings + (alternate ? 0x15Au : 0x159u)) == 2u;
    put(rt, loads_flag, per_wheel ? 1u : 0u);

    float heave = 0.0f;
    float pitch_sum = 0.0f;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = wheel_of(index);
        const u32 contact = call(rt, ctx, 0x089554A8u, {car, index});
        const u32 side = axles + (index >> 1) * 4u;
        const float change = mul_first_r3212(sub_r3212(mul_second_r3212(at(contact + 4u), add_first_r3212(at(wheel + 0x88u), at(wheel + 0x8Cu))),
            at(wheel + 0x48u)), at(side + 0x318u));
        pitch_sum = add_second_r3212(pitch_sum, mul_first_r3212(change, at(side + 0x160u)));
        const float value = word(rt, loads_flag) != 0u ? mul_first_r3212(neg_r3212(change), at(side + 0x168u)) : div_r3212(change, at(side + 0x10u));
        if (index < 2u) {
            heave = add_first_r3212(heave, value);
            store(load + index * 4u, value);
        } else {
            heave = sub_r3212(heave, value);
            store(load + index * 4u, neg_r3212(value));
        }
    }
    if (call(rt, ctx, 0x0893E0F4u, {car}) != 0u) return;

    if (call(rt, ctx, 0x089557BCu, {car}) == 0u) {
        // Pitch rate: front and rear sums of springs and dampers.
        put(rt, vector + 4u, 0u);
        put(rt, vector, 0u);
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 wheel = wheel_of(index);
            const u32 sum = vector + (index >> 1) * 4u;
            store(sum, add_second_r3212(at(wheel + 0xD8u), at(sum)));
        }
        for (u32 index = 0u; index < 4u; ++index) {
            const float damper = damper_of(index);
            const u32 sum = vector + (index >> 1) * 4u;
            store(sum, add_second_r3212(damper, at(sum)));
        }
        const float moment = sub_r3212(mul_first_r3212(at(vector), at(state + 0x150u)), mul_first_r3212(at(vector + 4u), at(state + 0x154u)));
        float pitch = add_second_r3212(at(constants + 0x6F0u), mul_second_r3212(dt, add_first_r3212(moment, pitch_sum)));
        if (s8_at(rt, constants + 3u) == 4) pitch = call_float(rt, ctx, 0x08959AC0u, {car}, {pitch});
        const float pitch_limit = float_of(0x3FC90FDBu);
        if (pitch_limit < pitch) {
            pitch = pitch_limit;
        } else if (pitch < -pitch_limit) {
            pitch = -pitch_limit;
        }
        store(constants + 0x6F0u, pitch);

        // Roll rate: left and right differences, with the anti-roll term.
        put(rt, vector + 4u, 0u);
        put(rt, vector, 0u);
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 wheel = wheel_of(index);
            const u32 axle = index >> 1;
            const u32 sum = vector + axle * 4u;
            const float spring = at(wheel + 0xD8u);
            store(sum, (index & 1u) == 0u ? add_second_r3212(spring, at(sum)) : sub_r3212(at(sum), spring));
            if (u8_at(rt, settings + 0x185u) == 2u) {
                const float travel = sub_r3212(at(wheel + 0xC8u), at(state + axle * 0x74u + 0x36Cu));
                const float lift = add_first_r3212(add_first_r3212(travel, at(state + axle * 4u + 0x318u)), at(state + 0x13F8u));
                store(sum, sub_r3212(at(sum), mul_first_r3212(mul_first_r3212(mul_second_r3212(at(wheel + 0x80u), lift), at(wheel + 0xD0u)), 0.5f)));
            }
        }
        for (u32 index = 0u; index < 4u; ++index) {
            const float damper = damper_of(index);
            const u32 sum = vector + (index >> 1) * 4u;
            store(sum, (index & 1u) == 0u ? add_second_r3212(damper, at(sum)) : sub_r3212(at(sum), damper));
        }
        const u32 body = word(rt, car + 8u);
        const float torque = add_second_r3212(mul_first_r3212(at(vector), at(state + 0x158u)), mul_first_r3212(at(vector + 4u), at(state + 0x15Cu)));
        float roll = add_second_r3212(at(constants + 0x6F4u), mul_second_r3212(dt, torque));
        call(rt, ctx, 0x0895549Cu, {car});
        const float roll_limit = float_of(0x41490FDBu);
        if (roll_limit < roll) {
            roll = roll_limit;
        } else if (roll < -roll_limit) {
            roll = -roll_limit;
        }
        if (s8_at(rt, body + 3u) == 4) roll = call_float(rt, ctx, 0x08959B0Cu, {car}, {roll});
        store(body + 0x6F4u, roll);
    }

    call(rt, ctx, 0x08946598u, {car});
    const float pitched = add_first_r3212(at(constants + 0x6FCu), mul_first_r3212(dt, at(constants + 0x6E4u)));
    const float rolled = add_first_r3212(at(constants + 0x700u), mul_first_r3212(dt, at(constants + 0x6E8u)));
    store(constants + 0x6FCu, pitched);
    store(constants + 0x700u, rolled);
    // No argument is set here: a0 is what 0x08946598 left.
    if (call(rt, ctx, 0x0894CCB8u) == 0u) {
        const float tilt_limit = float_of(0x3F1C61AAu);
        for (u32 offset = 0u; offset < 8u; offset += 4u) {
            const float angle = at(constants + 0x6FCu + offset);
            if (tilt_limit < angle) {
                store(constants + 0x6FCu + offset, tilt_limit);
                put(rt, constants + 0x6E4u + offset, 0u);
            } else if (angle < -tilt_limit) {
                store(constants + 0x6FCu + offset, -tilt_limit);
                put(rt, constants + 0x6E4u + offset, 0u);
            }
        }
    }
    const u32 up = constants + 0x34u;
    call(rt, ctx, 0x0893C3E4u, {constants + 0x1Cu, constants + 0x28u, up, constants + 0x6FCu, constants + 0x700u, constants + 0x704u});

    const u32 extra_lift = u8_at(rt, settings + 0x186u);
    const u32 push_mode = u8_at(rt, settings + 0x160u);
    if (extra_lift != 0u) {
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 axle = index >> 1;
            const u32 wheel = wheel_of(index);
            const float travel = sub_r3212(at(wheel + 0xC8u), at(state + axle * 0x74u + 0x36Cu));
            const float sunk = add_first_r3212(add_first_r3212(travel, at(state + axle * 4u + 0x318u)), at(state + 0x13F8u));
            const float lift = div_r3212(sunk, at(state + axle * 4u + 0x28u));
            const float part = mul_first_r3212(mul_first_r3212(mul_first_r3212(lift, at(wheel + 0x80u)), at(wheel + 0xD0u)), 0.5f);
            const u32 slot = load + index * 4u;
            if ((index & 1u) == 0u) {
                heave = add_first_r3212(heave, part);
                store(slot, add_second_r3212(part, at(slot)));
            } else {
                heave = sub_r3212(heave, part);
                store(slot, sub_r3212(at(slot), part));
            }
        }
    }

    if (push_mode == 0u) {
        // Heave along the body's vertical axis.
        float total = 0.0f;
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 wheel = wheel_of(index);
            total = add_second_r3212(total, at(wheel + 0xD8u));
        }
        for (u32 index = 0u; index < 4u; ++index) {
            const float damper = damper_of(index);
            total = add_first_r3212(total, damper);
        }
        const float accel = div_r3212(add_second_r3212(heave, total), at(constants + 0x5DCu));
        const float vertical = add_second_r3212(accel, mul_first_r3212(at(constants + 0x3Cu), -9.8f));
        const float step = mul_second_r3212(dt, accel);
        store(constants + 0x6BCu, vertical);
        for (u32 offset = 0u; offset < 12u; offset += 4u) {
            store(constants + 0x6CCu + offset, add_second_r3212(at(constants + 0x6CCu + offset), mul_first_r3212(step, at(up + offset))));
        }
        store(constants + 0x6D4u, add_first_r3212(at(constants + 0x6D4u), mul_first_r3212(dt, -9.8f)));
        give(ctx, constants + 0xCu);
        return;
    }

    // Heave from each wheel's push.
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, force + offset, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        // The push axis: the wheel's geometry in mode 2, else the vector at constants+0x64.
        u32 axis = constants + 0x64u;
        if (push_mode == 2u) {
            const u32 geometry = call(rt, ctx, 0x0893C780u, {car, index});
            axis = vector;
            store(vector, at(geometry + 0x18u));
            store(vector + 4u, neg_r3212(at(geometry + 0x20u)));
            store(vector + 8u, at(geometry + 0x1Cu));
        }
        float along = 0.0f;
        for (u32 offset = 0u; offset < 12u; offset += 4u) along = add_second_r3212(along, mul_first_r3212(at(axis + offset), at(up + offset)));
        const u32 wheel = wheel_of(index);
        float excess = sub_r3212(at(wheel + 0x54u), at(state + (index >> 1) * 0x74u + 0x3A4u));
        if (excess < 0.0f) excess = 0.0f;
        const float push = mul_first_r3212(excess, along);
        for (u32 offset = 0u; offset < 12u; offset += 4u) {
            store(force + offset, add_second_r3212(at(force + offset), mul_first_r3212(push, at(axis + offset))));
        }
    }
    float lift = sub_r3212(heave, add_first_r3212(at(constants + 0x688u), at(constants + 0x68Cu)));
    if (u8_at(rt, state + 0x140Fu) == 7u) {
        const float gap = sub_r3212(sub_r3212(at(constants + 0x18u), at(constants + 0x48u)), add_first_r3212(at(state + 0x5Cu), 0.1f));
        const float ride = at(state + 0x141Cu);
        if (gap <= 0.0f) {
            lift = sub_r3212(lift, ride);
        } else if (gap <= 0.1f) {
            lift = sub_r3212(lift, mul_second_r3212(ride, add_first_r3212(mul_first_r3212(gap, -10.0f), 1.0f)));
        }
    }
    for (u32 offset = 0u; offset < 12u; offset += 4u) {
        store(force + offset, add_second_r3212(at(force + offset), mul_first_r3212(lift, at(up + offset))));
    }
    const float mass = at(constants + 0x5DCu);
    for (u32 offset = 0u; offset < 12u; offset += 4u) store(force + offset, div_r3212(at(force + offset), mass));
    store(force + 8u, sub_r3212(at(force + 8u), 9.8f));
    float vertical = 0.0f;
    for (u32 offset = 0u; offset < 12u; offset += 4u) {
        const float accel = at(force + offset);
        const float speed = add_first_r3212(at(constants + 0x6CCu + offset), mul_first_r3212(dt, accel));
        vertical = add_second_r3212(vertical, mul_first_r3212(accel, at(up + offset)));
        store(constants + 0x6CCu + offset, speed);
    }
    if (s8_at(rt, constants + 3u) == 4) {
        store(constants + 0x6D4u, call_float(rt, ctx, 0x089599F0u, {car}, {at(constants + 0x6D4u)}));
    }
    store(constants + 0x6BCu, vertical);

    const u32 apply_loads = word(rt, loads_flag);
    give(ctx, apply_loads);
    if (apply_loads == 0u) return;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = wheel_of(index);
        float value = add_second_r3212(at(wheel + 0x54u), at(load + index * 4u));
        store(wheel + 0x54u, value);
        if (value < 0.0f) {
            value = 0.0f;
            store(wheel + 0x54u, value);
        }
        if (value < float_of(0x3C20902Fu)) put(rt, wheel + 0x54u, 0u);
    }
}

} // namespace st_0893E0FC
} // namespace gt::game

GT_DECOMP(0x0893E0FCu, gt::game::st_0893E0FC::func_0893E0FC, gt::ReturnKind::Word);
