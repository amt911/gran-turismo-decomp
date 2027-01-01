// Functions that share the helpers of this file.
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The FPU's sum and product, kept out of line so that the first operand stays first: with two NaNs it decides the one that comes out.
[[gnu::noinline]] float plus(float left, float right) { return left + right; }
[[gnu::noinline]] float times(float left, float right) { return psp_mul(left, right); }

} // namespace

// Traction control of a car; `control` is its controller with the gains at +0x20..+0x2C. The driven wheels' grip, slip and torque give
// a cut factor that scales the throttle at constants+0x534 (above 100 km/h through a spring filter). The early ends and the low-speed
// path finish in the jump to 0x08945654(constants).
GT_FUNCTION(0x08945664u, apply_traction_control, Void, (Game &game, Ptr<Car> car, Ptr<Object_08945630> control)) {
    constexpr u32 kRace = &g_settings_table;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, follower_slot, 4u);
    GT_LOCAL(u32, lead_slot, 8u);
    GT_LOCAL(u32, limit_slip_slot, 0u);
    const Ptr<CarState> constants = car->state;
    const u32 active = is_value_nonzero(game, control);
    const Ptr<CarRecord> state = car->record;
    const s32 kind = constants->balance_mode;
    constants->traction_active = active;
    const Ptr<Object_0893EB08> drivetrain = address_of(state->vehicle_state);
    const bool assisted = kind == 2 || constants->override_flag != 0u;
    follower_slot = 0u;
    lead_slot = 0u;
    const u32 opponent = get_mode_code(game, car->world);
    if (!assisted) {
        const s32 result = static_cast<s32>(is_action_allowed(game, car, 1u));
        lead_slot = opponent;
        follower_slot = 0u;
        if (result > 0) {
            const u32 follower = get_balance_and_limits(game, car, 1, 0u, 0u);
            follower_slot = follower;
            lead_slot = opponent;
            if (follower == 0u) {
                constants->traction_active = 0u;
                lead_slot = opponent;
            }
        }
    }
    const bool manual = constants->gear == 0u || (opponent == 0u && constants->grounded_count == 4u);
    const u32 engaged = constants->traction_active;
    if ((engaged == 0u && !manual) || func_089557BC(game, car) != 0u) {
        frame.close();
        func_08945654(game, constants);
        return;
    }
    const u32 lead = lead_slot;  // reloaded from the frame after the call
    const bool limit_slip = lead == 0u && !manual && !assisted;
    limit_slip_slot = limit_slip ? 1u : 0u;
    if (constants->engine_torque <= 0.0f) return;
    if (constants->f5F9 == 0u) {
        frame.close();
        func_08945654(game, constants);
        return;
    }
    if (!(0.0f < constants->throttle_input)) return;

    float grip = 1.0f;
    float tyre = 1.0f;
    float wheel_term = 1.0f;
    float slip = 0.0f;
    float torque = 0.0f;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 layout = drivetrain->drivetrain_type;
        bool driven = true;
        if (layout == 1u) {
            driven = index < 2u;
        } else if (layout == 0u || layout - 5u <= 2u) {
            driven = index >= 2u;
        }
        if (!driven) continue;
        const Ptr<Object_08945664_wheel> wheel = get_indexed_state_member(game, car, index);
        const Ptr<Object_08945664_tyre_state> tyre_state = get_slot_by_row_and_column(game, state, index, wheel->column_index);
        const float ratio = wheel->ratio;
        bool loaded;
        if (limit_slip_slot != 0u) {
            float speed;
            if (tyre_state->f251 == 0u) {
                const float factor = compute_cosine(game, wheel->angle);
                const float target = static_cast<float>(u8_at(game, kRace + 0x167u));
                speed = times(times(target, float_of(0x3E8E38E4u)), factor);
            } else {
                const u32 velocity = get_indexed_member(game, car, index);
                const float along = times(Ptr<Object_08945664_velocity>(velocity)->f10, wheel->direction_x);
                speed = plus(times(Ptr<Object_08945664_velocity>(velocity)->fC, wheel->f30), along);
            }
            if (speed < 0.0f) speed = -speed;
            loaded = 0.0f < wheel->f54;
            if (loaded && slip < speed) slip = speed;
        } else {
            loaded = 0.0f < wheel->f54;
        }
        if (loaded && ratio < grip) {
            grip = ratio;
            tyre = tyre_state->f164;
            wheel_term = wheel->f38;
        }
        torque = plus(times(wheel->torque_factor, drivetrain->axle_torque_factors[index >> 1]), torque);
    }
    if (!manual) tyre = times(tyre, control->tyre_factor);

    if (u8_at(game, kRace + 0x190u) != 0u) {
        const float unit = float_of(0x4031C71Du);
        const float speed = constants->speed;
        const float start = times(static_cast<float>(u8_at(game, kRace + 0x191u)), unit);
        if (start < speed) {
            const float end = times(static_cast<float>(u8_at(game, kRace + 0x192u)), unit);
            float boost = times(static_cast<float>(u8_at(game, kRace + 0x193u)), float_of(0x3C23D70Au));
            if (speed < end) boost = times(boost, (speed - start) / (end - start));
            tyre = times(boost + 1.0f, tyre);
        }
    }

    const u32 gear = drivetrain->driven_axle;
    const float base = constants->f6AC;
    const u32 gear_side = constants->gear;
    float drive = plus(times(base, drivetrain->axle_torque_factors[gear]), torque);
    if (gear_side == 0u) drive = -drive;
    float force = drive / drivetrain->gear_ratios[gear_side];
    if (func_0895BBC4(game, drivetrain) != 0u && constants->gear != 0u) {
        force = drive / times(drivetrain->gear_ratios[1u], constants->drive_factor);
    }
    const float limit = constants->engine_torque;
    const float demand = force / limit;
    const float gain = times(manual ? 3.0f : float(control->traction_gain), wheel_term);
    float cut;
    if (lead_slot != 0u) {
        const u32 rpm = state->engine.limit;
        const s32 excess = static_cast<s32>((rpm + drivetrain->rpm_offsets[0u]) >> 1) - constants->rpm_limit;
        cut = times(times(control->traction_gain, 5.0f), static_cast<float>(excess)) / static_cast<float>(rpm);
    } else {
        cut = plus(times(grip - tyre, gain), demand);
    }
    if (cut < 0.0f) {
        cut = 0.0f;
    } else if (1.0f < cut) {
        cut = 1.0f;
    }
    const float reserve = constants->extra_torque;
    const float lowest = reserve / plus(limit, reserve);
    const float span = 1.0f - lowest;
    float factor = plus(times(span, cut), lowest);

    if (limit_slip_slot != 0u) {
        const float threshold = control->slip_threshold;
        float capped = 1.0f;
        if (threshold < slip) {
            float scale;
            if (follower_slot != 0u) {
                const float follower_gain = get_follower_slot_value(game, follower_slot);
                scale = 1.0f - times(slip - threshold, follower_gain);
            } else {
                scale = 1.0f - times(slip - threshold, control->slip_scale_factor);
            }
            if (scale < 0.0f) scale = 0.0f;
            float part = times(scale, span);
            if (g_traction_control_enabled != 0u) {
                scale = times(times(demand, g_traction_control_scale), scale);
                if (1.0f < scale) scale = 1.0f;
                part = times(scale, span);
            }
            capped = plus(lowest, part);
        }
        if (capped < factor) factor = capped;
    }

    if (constants->speed < float_of(0x41DE38E4u)) {
        if (factor < 1.0f && constants->traction_active != 0u) constants->traction_active = 2u;
        constants->throttle_input = times(factor, constants->throttle_input);
        frame.close();
        func_08945654(game, constants);
        return;
    }

    const float throttle = constants->throttle_input;
    float position = constants->traction_control_position;
    float velocity = constants->traction_control_velocity;
    const float sixtieth = float_of(0x3C88AB7Cu);
    const float wanted = times(times(factor, throttle), 1.1f);
    velocity = plus(times(plus(times(wanted - position, 500.0f), times(velocity, -50.0f)), sixtieth), velocity);
    constants->traction_control_velocity = velocity;
    position = plus(position, times(velocity, sixtieth));
    constants->traction_control_position = position;
    if (throttle < position) {
        constants->traction_control_position = throttle;
        constants->traction_control_velocity = 0.0f;
    } else if (position < 0.0f) {
        constants->traction_control_velocity = 0.0f;
        constants->traction_control_position = 0.0f;
    }
    if (constants->traction_control_position < throttle) {
        if (constants->traction_active != 0u) constants->traction_active = 2u;
        constants->throttle_input = constants->traction_control_position;
    }
}

} // namespace gt::game
