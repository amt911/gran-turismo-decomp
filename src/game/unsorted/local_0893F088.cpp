// Functions that share the helpers of this file.
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

float table(Game &game, u32 address, float x) {
    return evaluate_curve_by_bisection(game, address, x);  // 0x089468C0(table, x): the table lookup
}

float curve(Game &game, u32 self, float x) {
    return get_torque_at_speed(game, self, x);
}

} // namespace

// The car's engine for one frame: steps its speed (in radians per second) and returns its torque plus the torque of the coupling
GT_FUNCTION(0x0893F088u, step_engine_and_get_torque, Float, (Game &game, Ptr<Car> car)) {
    constexpr float kSixty = 60.0f;
    constexpr float kTwoPi = std::bit_cast<float>(0x40C90FDBu);
    constexpr float kTick = std::bit_cast<float>(0x38DBC304u);
    GT_FRAME(0x70u);
    const Ptr<Car> self = car;
    const Ptr<CarState> state = self->state;
    const Ptr<CarRecord> first_record = self->record;
    const Ptr<Object_0893EB08> setup = address_of(first_record->vehicle_state);
    const Ptr<Object_0893F088_st> engine_state = state + 0x778u;

    const float frame_time = func_0895549C(game, self);
    const float f5ec = state->f5EC;
    const u32 minimum_rpm = self->record->engine.fCE;
    const float minimum_rate = hot::psp_mul((static_cast<float>(minimum_rpm)), float_of(0x3DD67750u));
    const bool f5ec_is_zero = f5ec == 0.0f;

    const u32 dir = state->gear;
    float driven_rate = hot::psp_mul((state->driven_wheel_speeds[setup->driven_axle]), setup->gear_ratios[dir]);
    if (dir == 0u) driven_rate = -driven_rate;

    u32 brake_and_throttle = 0u;
    if (f5ec_is_zero) {
        if (float_of(0x3F4CCCCDu) < state->brake && 0.0f < state->throttle) brake_and_throttle = 1u;
    }

    // Mode with hysteresis, driven by the level kept in the engine state.
    const float level = hot::psp_mul(engine_state->level, (8.0f)) + 0.5f;
    u32 mode = engine_state->mode;
    if (mode == 1u) {
        if (float_of(0x40D9999Au) <= level) { mode = 0u; engine_state->mode = 0u; }
        else if (level < 1.5f) { mode = 2u; engine_state->mode = 2u; }
    } else if (mode == 0u) {
        if (level < float_of(0x40C66666u)) { mode = 1u; engine_state->mode = 1u; }
    } else if (mode == 2u) {
        if (2.5f <= level) { mode = 1u; engine_state->mode = 1u; }
    }
    const bool in_mode_two = mode == 2u;
    const bool in_a_mode = mode != 0u;
    const u32 kind = setup->profile_type;

    float speed = state->speed;
    u32 slide = 0u;
    if (kind == 3u) slide = !(speed < float_of(0x3CE38E3Au)) ? 1u : 0u;

    float slide_demand = 0.0f;
    float slide_excess = 0.0f;
    if (dir == 0u) {
        slide = 0u;
    } else if (slide != 0u) {
        const float slide_input = state->throttle_input;
        const float threshold = float_of(0x3DCCCCCDu);
        const float scale = (slide_input >= threshold) ? table(game, data_slide_speed_scale_table, speed) : table(game, data_default_speed_scale_table, speed);
        if (slide_input >= threshold) slide_demand = hot::psp_mul(scale, (slide_input - threshold)) / float_of(0x3F666666u);
        else slide_demand = hot::psp_mul(scale, (slide_input - threshold)) / float_of(0xBDCCCCCDu);
        if (!(slide_demand <= 0.0f)) {
            const float current_power = hot::psp_mul(hot::psp_mul(state->engine_torque, (hot::psp_mul(state->engine_speed, kSixty) / kTwoPi)), kTick);
            if (current_power < slide_demand) {
                if (speed < 0.0f) {
                    slide_excess = slide_demand - 0.0f;
                } else if (!(speed < float_of(0x40B1C71Du))) {
                    slide_excess = slide_demand - 25.0f;
                } else {
                    slide_excess = slide_demand - hot::psp_mul(speed, 4.5f);
                }
                if (slide_excess < 0.0f) slide_excess = 0.0f;
            } else {
                slide_excess = slide_demand;
            }
        } else {
            slide_excess = 0.0f;
        }
    }

    // The input, faded out when moving the wrong way for `dir`.
    const float input = state->throttle_input;
    float faded_input = input;
    {
        const float wrong_way_speed = (dir != 0u) ? speed : -speed;
        const float limit = float_of(0x40855556u);
        if (!(wrong_way_speed <= limit)) {
            const float over = (limit - wrong_way_speed) / limit;
            float blend = 0.0f;
            if (!(0.0f < over)) {
                if (over < -1.0f) blend = float_of(0xBF4CCCCDu);
                else blend = hot::psp_mul(over, float_of(0x3F4CCCCDu));
            }
            faded_input = blend + hot::psp_mul(input, (1.0f - blend));
        }
    }

    // How much of the curve is asked for: from the brake when it is pressed, otherwise from the input.
    float demand;
    const float brake = state->brake;
    bool negative_demand;
    if (!(brake <= 0.0f) && !f5ec_is_zero) {
        const float brake_demand = hot::psp_mul(brake, (-4.0f));
        const float magnitude = (driven_rate < 0.0f) ? -driven_rate : driven_rate;
        float fraction = hot::psp_mul(magnitude, float_of(0x3CC391D1u));
        if (1.0f < fraction) fraction = 1.0f;
        demand = hot::psp_mul(fraction, brake_demand);
        if (demand < -1.0f) demand = -1.0f;
        negative_demand = !(0.0f <= demand);
    } else {
        demand = faded_input;
        if (driven_rate < 0.0f) {
            float fraction = hot::psp_mul((driven_rate / float_of(0x43517084u) + 1.0f), (4.0f));
            if (1.0f < fraction) fraction = 1.0f;
            else if (fraction < 0.0f) fraction = 0.0f;
            demand = hot::psp_mul(faded_input, fraction);
        }
        negative_demand = !(0.0f <= demand);
    }
    float torque = 0.0f;
    if (!negative_demand || float_of(0x3DD67750u) <= driven_rate || driven_rate <= float_of(0xBDD67750u)) {
        torque = hot::psp_mul(curve(game, self, driven_rate), demand);
    }
    if (brake_and_throttle != 0u) torque = 0.0f;
    if (state->engine_stopped != 0u) torque = 0.0f;
    if (slide != 0u) torque = 0.0f;

    const float driven_rpm = hot::psp_mul(driven_rate, kSixty) / kTwoPi;
    float power = hot::psp_mul(hot::psp_mul(torque, driven_rpm), kTick);
    if (driven_rate < 0.0f) power = -power;

    u32 pulling = (brake_and_throttle == 0u && 0.0f < torque) ? 1u : 0u;
    u32 holding_back = (torque < 0.0f && !f5ec_is_zero) ? 1u : 0u;

    const Ptr<CarRecord> record = self->record;
    const u32 record_kind = record->vehicle_state.profile_type;
    const float top_rate = (record_kind == 3u) ? float_of(0x4402E653u) : (record_kind == 2u) ? float_of(0x43EB9E95u) : float_of(0x43D17084u);
    const float first_dir_input = (dir == 1u) ? input : 0.0f;
    float target_rate = top_rate;
    u32 decoupled = 1u;
    if (brake_and_throttle == 0u) {
        decoupled = 0u;
        target_rate = 0.0f;
        if (!(speed < 0.0f)) {
            bool from_table = false;
            if (!(speed >= float_of(0x419B8E39u))) {
                if (slide != 0u) from_table = true;
                else if (10.0f <= power) target_rate = hot::psp_mul(top_rate, first_dir_input);
            } else {
                if (slide != 0u) from_table = true;
                else target_rate = hot::psp_mul(top_rate, first_dir_input);
            }
            if (from_table) {
                const float table_rate = table(game, &g_slide_rate_table, slide_excess);
                target_rate = (top_rate < table_rate) ? top_rate : table_rate;
                speed = state->speed;
                decoupled = 0u;
            }
        }
    }

    float margin = 0.0f;
    float lowest_rate;
    const float rate_1000_rpm = float_of(0x42D17084u);
    if (float_of(0x419B8E39u) <= speed) {
        if (target_rate < rate_1000_rpm) {
            if (in_a_mode) { margin = rate_1000_rpm; target_rate = rate_1000_rpm; lowest_rate = -rate_1000_rpm; decoupled = 1u; }
            else { target_rate = rate_1000_rpm; lowest_rate = float_of(0x42D388AEu); }
        } else {
            lowest_rate = -rate_1000_rpm;
        }
    } else {
        lowest_rate = -rate_1000_rpm;
    }
    if (target_rate < minimum_rate && !in_mode_two) {
        target_rate = 0.0f;
        if (state->throttle == 0.0f) lowest_rate = float_of(0x42D388AEu);
    }
    const float previous_rate = state->engine_speed;
    u32 below_lowest = (previous_rate < lowest_rate) ? 1u : 0u;

    if (in_a_mode && brake_and_throttle == 0u) {
        margin = float_of(0x43517084u);
        if (!in_mode_two) margin = rate_1000_rpm;
        if (target_rate < minimum_rate) decoupled = 1u;
        const float raised_rate = margin + target_rate;
        below_lowest = 0u;
        if (!(top_rate < raised_rate)) {
            target_rate = raised_rate;
        } else {
            if (!in_mode_two) margin = top_rate - target_rate;
            target_rate = top_rate;
        }
    }
    const float lead = hot::psp_mul((target_rate - driven_rate), 2.5f);
    const float held_rate = engine_state->held_rate;
    float highest = float_of(0x4482E653u), lowest = float_of(0xC482E653u);
    if (record->vehicle_state.profile_type != 3u) { lowest = float_of(0xC42A2B6Bu); highest = float_of(0x442A2B6Bu); }
    float wanted_rate = target_rate + lead;
    if (highest < wanted_rate || wanted_rate < lowest) {
        wanted_rate = (highest < wanted_rate) ? highest : lowest;
        target_rate = driven_rate + (wanted_rate - driven_rate) / 3.5f;
        if (target_rate < minimum_rate) target_rate = 0.0f;
    }

    const float fastest_step = float_of(0x45A39FE7u);
    float step;
    if (minimum_rate <= previous_rate) {
        if (previous_rate <= minimum_rate) { step = fastest_step; if (!(target_rate == 0.0f)) step = 0.0f; }
        else step = 0.0f;
    } else {
        if (target_rate < minimum_rate) { step = fastest_step; if (!(target_rate == 0.0f)) step = 0.0f; }
        else step = fastest_step;
    }

    // Move the held rate towards the wanted one without passing it.
    float next_rate = held_rate;
    if (held_rate < wanted_rate) {
        if (step == 0.0f) step = float_of(0x4482E653u);
        next_rate = held_rate + hot::psp_mul(step, frame_time);
        if (wanted_rate < next_rate) next_rate = wanted_rate;
    } else if (wanted_rate < held_rate) {
        if (step == 0.0f) step = float_of(0x4402E653u);
        next_rate = held_rate - hot::psp_mul(step, frame_time);
        if (next_rate < wanted_rate) next_rate = wanted_rate;
    }
    const float ahead = next_rate - driven_rate;
    engine_state->held_rate = next_rate;
    u32 coupled = 1u;
    const float new_rate = driven_rate + ahead / 3.5f;
    state->engine_speed = new_rate;
    if (!(minimum_rate <= new_rate)) coupled = 0u;

    float coupling_torque = 0.0f;
    float coupling_power;
    float current_rate;
    if (coupled == 0u || below_lowest != 0u) {
        coupling_power = coupling_torque;
        current_rate = state->engine_speed;
    } else {
        float share = 1.0f;
        if (slide == 0u) {
            const float fraction = target_rate / float_of(0x43D17084u);
            share = fraction + 0.0f;
            if (1.0f < share) share = 1.0f;
        }
        coupling_torque = update_smoothed_gauge(game, self, share);
        if (slide == 0u) {
            if (hot::psp_mul(faded_input, coupling_torque) < 0.0f) coupling_torque = 0.0f;
        }
        current_rate = state->engine_speed;
        coupling_power = hot::psp_mul((hot::psp_mul(coupling_torque, (hot::psp_mul(current_rate, kSixty) / kTwoPi))), kTick);
    }
    if (slide != 0u) power = slide_demand - coupling_power;

    {
        const Ptr<CarRecord> gain_record = self->record;
        const float state_rate = self->state->engine_speed;
        const float record_minimum_rate = hot::psp_mul((static_cast<float>(gain_record->engine.fCE)), float_of(0x3DD67750u));
        float gain = 0.0f;
        if (!(state_rate < record_minimum_rate) && !(coupling_power <= 0.0f)) {
            const float rpm = hot::psp_mul(current_rate, kSixty) / kTwoPi;
            if (gain_record->vehicle_state.profile_type == 1u) gain = hot::psp_mul(coupling_power, table(game, data_type1_rpm_gain_table, rpm));
            else gain = hot::psp_mul(coupling_power, table(game, data_default_rpm_gain_table, rpm));
        }
        state->boost_timer += hot::psp_mul(gain, frame_time);
    }

    // Part of the coupling's torque and power is taken away from what it gives back.
    float taken_torque = 0.0f;
    float taken_power = 0.0f;
    if (0.0f < coupling_power) {
        bool power_from_torque = false;
        if (decoupled != 0u) {
            taken_torque = coupling_torque;
            coupling_torque = 0.0f;
            if (slide != 0u) {
                taken_power = coupling_power;
                coupling_power = 0.0f;
                power = power + taken_power;
                taken_torque = 0.0f;
            } else {
                power_from_torque = true;
            }
        } else if (slide != 0u) {
            taken_power = hot::psp_mul(margin, coupling_power) / state->engine_speed;
            if (coupling_power < taken_power) taken_power = coupling_power;
            else if (taken_power < 0.0f) taken_power = 0.0f;
            coupling_power = coupling_power - taken_power;
            power = power + taken_power;
            taken_torque = 0.0f;
        } else {
            float part = hot::psp_mul(margin, coupling_torque) / state->engine_speed;
            if (coupling_torque < part) part = coupling_torque;
            else if (part < 0.0f) part = 0.0f;
            coupling_torque = coupling_torque - part;
            taken_torque = part + coupling_torque / 3.5f;
            power_from_torque = true;
        }
        if (power_from_torque) {
            taken_power = 0.0f;
            if (0.0f < taken_torque) taken_power = hot::psp_mul((hot::psp_mul((hot::psp_mul(state->engine_speed, kSixty) / kTwoPi), taken_torque)), kTick);
        }
    }
    if (coupled != 0u && decoupled == 0u) {
        if (slide != 0u) {
            coupling_torque = 0.0f;
            if (!(driven_rpm < 100.0f)) coupling_torque = coupling_power / hot::psp_mul(driven_rpm, kTick);
        } else {
            coupling_torque = hot::psp_mul(coupling_torque, 2.5f) / 3.5f;
        }
    }
    u32 moving;
    if (slide != 0u) {
        moving = (0.0f < taken_power) ? 1u : 0u;
        if (0.0f < slide_demand && 0.0f < coupling_power) moving = 1u;
    } else {
        moving = (0.0f < taken_torque) ? 1u : 0u;
    }

    if (in_mode_two && taken_power < power) {
        float ratio = taken_power / power;
        if (ratio < 0.0f) ratio = -ratio;
        torque = hot::psp_mul(torque, ratio);
        power = taken_power;
    }
    if (slide != 0u) {
        const float curve_torque = curve(game, self, driven_rate);
        const float power_per_torque = hot::psp_mul(driven_rpm, kTick);
        float power_limit = hot::psp_mul(curve_torque, power_per_torque);
        if (power_limit < 0.0f) power_limit = -power_limit;
        if (power_limit < power) {
            torque = curve_torque;
            power = power_limit;
        } else {
            power_limit = -power_limit;
            torque = -curve_torque;
            if (power < power_limit) {
                power = power_limit;
            } else if (driven_rpm <= float_of(0xBDD67750u) || float_of(0x3DD67750u) <= driven_rpm) {
                torque = power / power_per_torque;
            } else {
                torque = curve_torque;
                if (!(0.0f <= power)) torque = -curve_torque;
            }
        }
    }

    float level_change;
    {
        const Ptr<CarRecord> level_record = self->record;
        float change = hot::psp_mul((taken_power - power), 1000.0f);
        change = change / ((level_record->vehicle_state.profile_type == 3u) ? 500.0f : 274.0f);
        change = hot::psp_mul(frame_time, change);
        level_change = change / float_of(0x46B6D000u);
        const float new_level = level_change + engine_state->level;
        engine_state->level = new_level;
        if (1.0f < new_level) engine_state->level = 1.0f;
        else if (new_level < 0.0f) engine_state->level = 0.0f;
    }

    if (slide == 0u) {
        if (below_lowest != 0u) coupled = 0u;
    } else {
        if (brake_and_throttle == 0u && 0.0f < power) pulling = 1u;
        if (power < 0.0f && !f5ec_is_zero) holding_back = 1u;
        if (below_lowest != 0u) coupled = 0u;
    }

    engine_state->f8 = 0u;
    if (brake_and_throttle != 0u) {
        engine_state->f8 = 5u;
    } else if (coupled != 0u && decoupled == 0u && 0.0f < coupling_torque && 0.0f < slide_demand) {
        engine_state->f8 = 5u;
    } else if (pulling != 0u) {
        engine_state->f8 |= 4u;
    } else if (holding_back != 0u && slide_demand < 0.0f) {
        engine_state->f8 = 2u;
    }
    if (moving != 0u || engine_state->mode != 0u) engine_state->f8 |= 8u;
    if (0.0f < level_change) engine_state->f8 |= 0x10u;
    else if (level_change < 0.0f) engine_state->f8 |= 0x20u;

    return torque + coupling_torque;
}

} // namespace gt::game
