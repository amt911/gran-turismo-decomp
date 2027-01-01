// Structured rewrites of functions from 0893E0FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_0893E0FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0893E0FC;

// One step of the body motion of a car (argument 0; constants at car+8, state at car+0xC): the wheels' load changes, the pitch and roll
// rates from springs and dampers, the body angles and orientation, then the heave velocity and, with per-wheel loads, the wheels' +0x54.
GT_FUNCTION(0x0893E0FCu, update_body_motion, Void, (Game &game, Ptr<Car> car)) {
    GT_FRAME(0x90u);
    constexpr Ptr<Object_0893E0FC_settings> settings = pointer_cast<Object_0893E0FC_settings>(&g_settings_table);
    const u32 force = frame.at(0x00u);      // three floats
    const u32 load = frame.at(0x0Cu);       // one float per wheel
    const u32 vector = frame.at(0x1Cu);     // the two axle sums, later a push axis
    const u32 loads_flag = frame.at(0x30u);
    const auto store = [&](Ptr<float> address, float value) { *address = value; };
    const auto wheel_of = [&](u32 index) { return get_indexed_state_member(game, car, index); };
    // +0xE0 of the wheel, dropped when the wheel's +0x54 is zero; the original asks for the wheel twice.
    const auto damper_of = [&](u32 index) {
        const Ptr<Object_0893E0FC_first> first = wheel_of(index);
        const float damper = first->damper;
        const Ptr<Object_0893E0FC_second> second = wheel_of(index);
        return second->damper_enabled == 0.0f ? 0.0f : damper;
    };

    const Ptr<CarState> constants = car->state;
    const Ptr<CarRecord> state = car->record;
    const float dt = func_0895549C(game, car);
    const Ptr<CarRecord> axles = car->record;
    for (u32 offset = 0u; offset < 16u; offset += 4u) put(game, load + offset, 0u);
    const Ptr<CarState> info = car->state;
    const bool alternate = info->balance_mode == 2 || info->override_flag != 0u;
    const bool per_wheel = u8_at(game, settings + (alternate ? 0x15Au : 0x159u)) == 2u;
    put(game, loads_flag, per_wheel ? 1u : 0u);

    float heave = 0.0f;
    float pitch_sum = 0.0f;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0893E0FC_wheel> wheel = wheel_of(index);
        const Ptr<Object_0893E0FC_contact> contact = get_indexed_member(game, car, index);
        const float change = mul_first_r3212(sub_r3212(mul_second_r3212(contact->f4, add_first_r3212(wheel->f88, wheel->f8C)),
            wheel->f48), axles->vehicle_state.axle_torque_factors[index >> 1]);
        pitch_sum = add_second_r3212(pitch_sum, mul_first_r3212(change, axles->pitch_factors[index >> 1]));
        const float value = word(game, loads_flag) != 0u ? mul_first_r3212(neg_r3212(change), axles->axle_factor[index >> 1]) : div_r3212(change, axles->f10[index >> 1]);
        if (index < 2u) {
            heave = add_first_r3212(heave, value);
            store(load + index * 4u, value);
        } else {
            heave = sub_r3212(heave, value);
            store(load + index * 4u, neg_r3212(value));
        }
    }
    if (func_0893E0F4(game) != 0u) return;

    if (func_089557BC(game, car) == 0u) {
        // Pitch rate: front and rear sums of springs and dampers.
        put(game, vector + 4u, 0u);
        put(game, vector, 0u);
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_0893E0FC_wheel_v2> wheel = wheel_of(index);
            const Ptr<float> sum = vector + (index >> 1) * 4u;
            store(sum, add_second_r3212(wheel->fD8, *sum));
        }
        for (u32 index = 0u; index < 4u; ++index) {
            const float damper = damper_of(index);
            const Ptr<float> sum = vector + (index >> 1) * 4u;
            store(sum, add_second_r3212(damper, *sum));
        }
        const float moment = sub_r3212(mul_first_r3212(float_at(game, vector), state->front_moment_factor), mul_first_r3212(float_at(game, vector + 4u), state->rear_moment_factor));
        float pitch = add_second_r3212(constants->body_pitch_rate, mul_second_r3212(dt, add_first_r3212(moment, pitch_sum)));
        if (constants->balance_mode == 4) pitch = ease_pitch_input(game, car, pitch);
        const float pitch_limit = float_of(0x3FC90FDBu);
        if (pitch_limit < pitch) {
            pitch = pitch_limit;
        } else if (pitch < -pitch_limit) {
            pitch = -pitch_limit;
        }
        store(address_of(constants->body_pitch_rate), pitch);

        // Roll rate: left and right differences, with the anti-roll term.
        put(game, vector + 4u, 0u);
        put(game, vector, 0u);
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_0893E0FC_wheel_v3> wheel = wheel_of(index);
            const u32 axle = index >> 1;
            const Ptr<float> sum = vector + axle * 4u;
            const float spring = wheel->fD8;
            store(sum, (index & 1u) == 0u ? add_second_r3212(spring, *sum) : sub_r3212(*sum, spring));
            if (settings->f185 == 2u) {
                const float travel = sub_r3212(wheel->fC8, state->axles[axle].fC);
                const float lift = add_first_r3212(add_first_r3212(travel, state->vehicle_state.axle_torque_factors[axle]), state->extra_travel);
                store(sum, sub_r3212(*sum, mul_first_r3212(mul_first_r3212(mul_second_r3212(wheel->f80, lift), wheel->fD0), 0.5f)));
            }
        }
        for (u32 index = 0u; index < 4u; ++index) {
            const float damper = damper_of(index);
            const Ptr<float> sum = vector + (index >> 1) * 4u;
            store(sum, (index & 1u) == 0u ? add_second_r3212(damper, *sum) : sub_r3212(*sum, damper));
        }
        const Ptr<CarState> body = car->state;
        const float torque = add_second_r3212(mul_first_r3212(float_at(game, vector), state->front_torque_factor), mul_first_r3212(float_at(game, vector + 4u), state->rear_torque_factor));
        float roll = add_second_r3212(constants->roll_rate, mul_second_r3212(dt, torque));
        func_0895549C(game, car);
        const float roll_limit = float_of(0x41490FDBu);
        if (roll_limit < roll) {
            roll = roll_limit;
        } else if (roll < -roll_limit) {
            roll = -roll_limit;
        }
        if (body->balance_mode == 4) roll = ease_roll_input(game, car, roll);
        store(address_of(body->roll_rate), roll);
    }

    update_euler_angle_rates(game, car);
    const float pitched = add_first_r3212(constants->euler[0u], mul_first_r3212(dt, constants->pitch_rate));
    const float rolled = add_first_r3212(constants->euler[1u], mul_first_r3212(dt, constants->euler_roll_rate));
    store(address_of(constants->euler[0u]), pitched);
    store(address_of(constants->euler[1u]), rolled);
    // No argument is set here: a0 is what 0x08946598 left.
    if (func_0894CCB8(game) == 0u) {
        const float tilt_limit = float_of(0x3F1C61AAu);
        for (u32 offset = 0u; offset < 8u; offset += 4u) {
            const float angle = float_at(game, constants + 0x6FCu + offset);
            if (tilt_limit < angle) {
                store(constants + 0x6FCu + offset, tilt_limit);
                put(game, constants + 0x6E4u + offset, 0u);
            } else if (angle < -tilt_limit) {
                store(constants + 0x6FCu + offset, -tilt_limit);
                put(game, constants + 0x6E4u + offset, 0u);
            }
        }
    }
    const Ptr<Object_0893C3E4_2> up = constants + 0x34u;
    compute_rotation_axes(game, address_of(constants->forward), address_of(constants->right), up, address_of(constants->euler[0u]), address_of(constants->euler[1u]), address_of(constants->euler[2u]));

    const u32 extra_lift = settings->extra_lift;
    const u32 push_mode = settings->push_mode;
    if (extra_lift != 0u) {
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 axle = index >> 1;
            const Ptr<Object_0893E0FC_wheel_v4> wheel = wheel_of(index);
            const float travel = sub_r3212(wheel->fC8, state->axles[axle].fC);
            const float sunk = add_first_r3212(add_first_r3212(travel, state->vehicle_state.axle_torque_factors[axle]), state->extra_travel);
            const float lift = div_r3212(sunk, state->half_track_widths[axle]);
            const float part = mul_first_r3212(mul_first_r3212(mul_first_r3212(lift, wheel->f80), wheel->fD0), 0.5f);
            const Ptr<float> slot = load + index * 4u;
            if ((index & 1u) == 0u) {
                heave = add_first_r3212(heave, part);
                store(slot, add_second_r3212(part, *slot));
            } else {
                heave = sub_r3212(heave, part);
                store(slot, sub_r3212(*slot, part));
            }
        }
    }

    if (push_mode == 0u) {
        // Heave along the body's vertical axis.
        float total = 0.0f;
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_0893E0FC_wheel_v5> wheel = wheel_of(index);
            total = add_second_r3212(total, wheel->fD8);
        }
        for (u32 index = 0u; index < 4u; ++index) {
            const float damper = damper_of(index);
            total = add_first_r3212(total, damper);
        }
        const float accel = div_r3212(add_second_r3212(heave, total), constants->mass);
        const float vertical = add_second_r3212(accel, mul_first_r3212(constants->up.z, -9.8f));
        const float step = mul_second_r3212(dt, accel);
        store(address_of(constants->vertical_offset), vertical);
        for (u32 offset = 0u; offset < 12u; offset += 4u) {
            store(constants + 0x6CCu + offset, add_second_r3212(float_at(game, constants + 0x6CCu + offset), mul_first_r3212(step, float_at(game, up + offset))));
        }
        store(address_of(constants->velocity.velocity[2u]), add_first_r3212(constants->velocity.velocity[2u], mul_first_r3212(dt, -9.8f)));
        return;
    }

    // Heave from each wheel's push.
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, force + offset, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        // The push axis: the wheel's geometry in mode 2, else the vector at constants+0x64.
        Ptr<Object_0893C3E4_2> axis = address_of(constants->ground_normal);
        if (push_mode == 2u) {
            const Ptr<Object_0893CF04_normal> geometry = func_0893C780(game, car, index);
            axis = vector;
            store(vector, geometry->x);
            store(vector + 4u, neg_r3212(geometry->z));
            store(vector + 8u, geometry->y);
        }
        float along = 0.0f;
        for (u32 offset = 0u; offset < 12u; offset += 4u) along = add_second_r3212(along, mul_first_r3212(float_at(game, axis + offset), float_at(game, up + offset)));
        const Ptr<Object_0893E0FC_wheel_v6> wheel = wheel_of(index);
        float excess = sub_r3212(wheel->f54, state->axles[index >> 1].maximum);
        if (excess < 0.0f) excess = 0.0f;
        const float push = mul_first_r3212(excess, along);
        for (u32 offset = 0u; offset < 12u; offset += 4u) {
            store(force + offset, add_second_r3212(float_at(game, force + offset), mul_first_r3212(push, float_at(game, axis + offset))));
        }
    }
    float lift = sub_r3212(heave, add_first_r3212(constants->suspension_offsets[0u], constants->suspension_offsets[1u]));
    if (state->aid_mode == 7u) {
        const float gap = sub_r3212(sub_r3212(constants->position[2u], constants->ground_height), add_first_r3212(state->roll_height, 0.1f));
        const float ride = state->ride_force;
        if (gap <= 0.0f) {
            lift = sub_r3212(lift, ride);
        } else if (gap <= 0.1f) {
            lift = sub_r3212(lift, mul_second_r3212(ride, add_first_r3212(mul_first_r3212(gap, -10.0f), 1.0f)));
        }
    }
    for (u32 offset = 0u; offset < 12u; offset += 4u) {
        store(force + offset, add_second_r3212(float_at(game, force + offset), mul_first_r3212(lift, float_at(game, up + offset))));
    }
    const float mass = constants->mass;
    for (u32 offset = 0u; offset < 12u; offset += 4u) store(force + offset, div_r3212(float_at(game, force + offset), mass));
    store(force + 8u, sub_r3212(float_at(game, force + 8u), 9.8f));
    float vertical = 0.0f;
    for (u32 offset = 0u; offset < 12u; offset += 4u) {
        const float accel = float_at(game, force + offset);
        const float speed = add_first_r3212(float_at(game, constants + 0x6CCu + offset), mul_first_r3212(dt, accel));
        vertical = add_second_r3212(vertical, mul_first_r3212(accel, float_at(game, up + offset)));
        store(constants + 0x6CCu + offset, speed);
    }
    if (constants->balance_mode == 4) {
        store(address_of(constants->velocity.velocity[2u]), reduce_by_velocity_projection(game, car, constants->velocity.velocity[2u]));
    }
    store(address_of(constants->vertical_offset), vertical);

    const u32 apply_loads = word(game, loads_flag);
    if (apply_loads == 0u) return;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0893E0FC_wheel_v7> wheel = wheel_of(index);
        float value = add_second_r3212(wheel->f54, float_at(game, load + index * 4u));
        store(address_of(wheel->f54), value);
        if (value < 0.0f) {
            value = 0.0f;
            store(address_of(wheel->f54), value);
        }
        if (value < float_of(0x3C20902Fu)) wheel->f54 = 0.0f;
    }
}

} // namespace gt::game
