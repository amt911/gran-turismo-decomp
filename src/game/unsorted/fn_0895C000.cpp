// Functions from 0895C000 on, in address order.
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

// ---------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------
// 0x0895C140 (a0 = self): q = self[0xC], r = self[8], P = q + 0x270 (per-side data: bytes at P + 0x14 + i,
// floats at P + 0x1C + 4 * i). When P[0] == 7, 0x08948324(self, 7) runs first. For the sides i = 0, 1
// (a = 2 * i, b = a ^ 1) whose byte P[0x14 + i] - 6 is 0 or 1 and while r[0x6C4] is not below 0x4031C71D:
// g = the float 0x0895B5B0(self, sp) wrote to sp when it answers non-zero, otherwise (while r[0x6C4] is not
// above 0x42480001) g = min(|r[0x520]| * 0x40747645, 1.0f); p = P[0x1C + 4 * i] * g (nothing when p is
// 0.0f); A = 0x08955300(self, a), B = 0x08955300(self, b), m = (A[0x34] + B[0x34]) * 0.5f raised by m / 8
// when r[0x520] > 0 and lowered by m / 8 when r[0x520] < 0; B[0x34] < m gives B[0x9C] += p * 0x3EE00000 and
// A[0x9C] -= p * 0x3F100000, m < B[0x34] gives B[0x9C] -= p * 0x3F100000 and A[0x9C] += p * 0x3EE00000.
// v0 ends as 2 (the loop test's `addiu v0, zero, 2`), the value the compared cases of batch 96 left.
GT_FUNCTION(0x0895C140u, split_torque_between_paired_wheels, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarRecord> q = self->record;
    const Ptr<CarState> r = self->state;
    GT_FRAME(0x40u);
    const Ptr<Object_0893EB08> block = address_of(q->vehicle_state);
    if (block->drivetrain_type == 7u) (void)update_front_wheel_torques(game, self);
    GT_LOCAL(float, slot, 0u);
    for (u32 i = 0u; i != 2u; ++i) {
        const u32 a = 2u * i;
        const u32 b = a ^ 1u;
        if (block->axle_types[i] - 6u > 1u) continue;
        bits(slot) = 0u;
        if (r->speed < std::bit_cast<float>(0x4031C71Du)) continue;
        float g;
        if (get_third_feedback_value(game, self, &slot) != 0u) {
            g = slot;
        } else {
            if (std::bit_cast<float>(0x42480001u) < r->speed) continue;
            g = r->steering_angle;
            slot = g;
            if (g < 0.0f) {
                g = -g;
                slot = g;
            }
            g = hot::psp_mul(slot, std::bit_cast<float>(0x40747645u));
            slot = g;
            if (1.0f < g) {
                g = 1.0f;
                slot = g;
            }
        }
        const float amount = hot::psp_mul(block->torque_split[i], g);
        if (amount == 0.0f) continue;
        const Ptr<Object_0895C140_first> first = get_indexed_state_member(game, self, a);
        const Ptr<Object_0895C140_second> second = get_indexed_state_member(game, self, b);
        const float other = second->f34;
        const float side = r->steering_angle;
        float middle = hot::psp_mul(first->f34 + other, 0.5f);
        const float eighth = hot::psp_mul(middle, std::bit_cast<float>(0x3E000000u));
        if (0.0f < side)
            middle = middle + eighth;
        else if (side < 0.0f)
            middle = middle - eighth;
        const float big = hot::psp_mul(amount, std::bit_cast<float>(0x3F100000u));
        const float small = hot::psp_mul(amount, std::bit_cast<float>(0x3EE00000u));
        if (other < middle) {
            second->torque = small + second->torque;
            first->f9C -= big;
        } else if (middle < other) {
            second->torque -= big;
            first->f9C = small + first->f9C;
        }
    }
}

// step_drivetrain(car): engine torque into the differentials for one step (constants = car+8, state = car+0xC,
// drivetrain = state+0x270 with layout +0, driven axle +2, centre type +3/+4, gear ratios +0x58.., axle inertia
// +0xD8 / +0xDC). It flags the driven (bit 8) and coupled (bit 4) wheels, takes the engine torque (step_engine_and_get_torque, the
// launch / gearbox models update_launch_follow_factor .. scale_throttle_by_engine_speed, the clutch states 1 / 3 and the slip boost against the rev
// difference +0x5E4 / +0x5E8) and integrates the engine speed +0x590 (floored at the idle state+0x23E rpm). The axles'
// reaction torques (wheel +0x9C, the centre ratio +0xA8 / +0xB0) and the layout pick the coupling: open, locked,
// viscous (get_second_feedback_value), or one of the limited-slip models (get_level_table_override, the tables at 0x08CDE0A8.., sum_wheel_value_products,
// the yaw state +0x278 / +0x27C) that give a lock torque, 98000 meaning locked. Locked states +0x5FA integrate the
// shared spin +0x5FC / +0x600 (has_any_wheel_value clears reversals); open ones split the torque +0x604 / +0x608 by layout
// and integrate each axle; spins that cross over are merged by inertia. Finally the clutch torque filter +0x5AC / +0x5B0
// follows the drive torque (+0x5A8).
GT_FUNCTION(0x0895C394u, step_drivetrain, Void, (Game &game, Ptr<Car> car)) {
    GT_FRAME(0x80u);
    const auto wheel_of = [&](u32 index) { return get_indexed_state_member(game, car, index); };
    const Ptr<CarState> settings = car->state;
    const Ptr<CarRecord> state = car->record;
    const float dt = func_0895549C(game, car);
    const Ptr<Object_0893EB08> drive = address_of(state->vehicle_state);
    constexpr float kLocked = std::bit_cast<float>(0x47BF6800u);
    const auto flag_axle = [&](u32 axle, u32 bit) {
        for (u32 index = axle * 2u; index < axle * 2u + 2u; ++index) {
            const Ptr<Object_0895C394_wheel> wheel = wheel_of(index);
            wheel->f53 |= bit;
        }
    };
    if (settings->f5F9 != 0u) {
        const u32 driven = drive->driven_axle;
        flag_axle(driven, 8u);
        if (drive->f3 == 2u) flag_axle(1u - driven, 4u);
    }
    float torque = 0.0f;
    if (func_0893EB40(game, drive) != 0u) {
        const float engine = step_engine_and_get_torque(game, car);
        if (settings->f5F9 != 0u) torque = engine;
    } else if (settings->f5F9 != 0u) {
        float produced;
        if (func_0895BBC4(game, drive) != 0u) {
            produced = update_launch_follow_factor(game, car);
        } else if (drive->drivetrain_type == 7u) {
            const float boost = compute_clamped_throttle_ratio(game, car);
            const float base = update_smoothed_gauge(game, car, boost);
            produced = base + compute_gear_ratio_and_level(game, car);
        } else if (drive->profile_type == 4u) {  // +0x12, not the layout +0: the bnel's delay slot reloads v1
            const float throttle = settings->throttle_input;
            const float base = update_smoothed_gauge(game, car, throttle);
            produced = base + scale_throttle_by_engine_speed(game, static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(settings->rpm_limit)))), throttle);
        } else {
            produced = update_smoothed_gauge(game, car, settings->throttle_input);
        }
        const u32 clutch = settings->f5F9;
        torque = produced;
        if (clutch != 1u) {
            float load;
            if (clutch == 3u) {
                const u32 box = drive->gearbox_type;
                if (box == 6u) {
                    load = settings->throttle_input == 0.0f ? float(settings->engine_torque) : float(settings->extra_torque);
                } else if (box == 8u || box == 9u) {
                    load = settings->throttle_input == 0.0f ? float(settings->engine_torque) : 0.0f;
                } else {
                    load = 0.0f;
                }
            } else {
                load = hot::psp_mul(settings->engine_torque, std::bit_cast<float>(0x3D4CCCCDu));
                if (0.0f < produced) {
                    float gap = settings->engine_speed_upper - settings->engine_speed_current;
                    if (gap < 0.0f) gap = -gap;
                    const float over = gap - std::bit_cast<float>(0x42517084u);
                    float boost = 0.0f;
                    if (!(over < 0.0f)) boost = over / std::bit_cast<float>(0x44517084u);
                    float factor = boost + 1.0f;
                    if (std::bit_cast<float>(0x3F900000u) <= factor) factor = std::bit_cast<float>(0x3F900000u);
                    load = load + hot::psp_mul(produced, factor);
                }
            }
            if (settings->engine_speed_upper < settings->engine_speed_current) load = -load;
            const float rpm = settings->engine_speed + hot::psp_mul(dt, hot::psp_mul(produced - load, drive->rpm_rate));
            settings->engine_speed = rpm;
            const float idle = hot::psp_mul(static_cast<float>(signed_of(state->engine.fCE)), std::bit_cast<float>(0x3DD67750u));
            if (rpm < idle) settings->engine_speed = idle;
            torque = load;
        }
    }
    if (drive->drivetrain_type != 7u) settings->drive_torque = torque < 0.0f ? -torque : torque;
    u32 gear = settings->gear;
    if (func_0895BBB4(game, drive) != 0u) gear = std::min(gear, 1u);
    const float axle_torque = hot::psp_mul(torque, drive->gear_ratios[gear]);
    // The axles' reaction pair lives in the guest frame (+0xC front, +0x10 rear) as in the original: the drivetrain's axle byte
    // indexes it unchecked, and a host array would be read outside its bounds for a byte above 1.
    const auto reaction = [&](u32 axle) { return frame.at(0xCu) + axle * 4u; };
    put_float(game, reaction(0u), 0.0f);
    put_float(game, reaction(1u), 0.0f);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 axle = index >> 1;
        const float before = float_at(game, reaction(axle));
        put_float(game, reaction(axle), before + float_at(game, wheel_of(index) + 0x9Cu));
    }
    if (drive->override_flag != 0u) {
        const u32 driven = drive->driven_axle;
        const u32 other = 1u - driven;
        put_float(game, reaction(other), hot::psp_mul(float_at(game, reaction(other)), hot::psp_mul(drive->axle_torque_factors[other], drive->inverse_spring[driven])));
    }
    const float front = float_at(game, reaction(0u));
    const float rear = float_at(game, reaction(1u));
    float total = front + rear;
    const u32 layout = drive->drivetrain_type;
    float lock = 0.0f;
    float viscous = 0.0f;
    bool coupled = false;
    u32 mode = 0u;
    bool use_lock = false;
    float lock_torque = 0.0f;
    switch (layout) {
    case 0u:
    case 7u: total = rear; break;
    case 1u: total = front; break;
    case 2u: mode = 1u; break;
    case 3u: mode = 2u; break;
    case 10u: {
        put_float(game, frame.at(0u), 0.0f);
        float engage;
        if (get_second_feedback_value(game, car, frame.at(0u)) != 0u) {
            engage = float_at(game, frame.at(0u));
        } else {
            float steer = settings->steering_angle;
            const float brake = settings->throttle;
            const float pedal = settings->brake;
            if (steer < 0.0f) steer = -steer;
            float cut = hot::psp_mul(steer, std::bit_cast<float>(0x40747645u));
            if (1.0f < cut) cut = 1.0f;
            put_float(game, frame.at(0u), brake);
            if (brake < pedal) put_float(game, frame.at(0u), pedal);
            engage = float_at(game, frame.at(0u)) - cut;
            put_float(game, frame.at(0u), engage);
            if (engage < 0.0f) {
                engage = 0.0f;
                put_float(game, frame.at(0u), 0.0f);
            }
        }
        viscous = hot::psp_mul(drive->viscous_coupling, engage);
        coupled = true;
        if (settings->f5FA == 0u) {
            mode = 2u;
        } else {
            float split = front - rear;
            if (split < 0.0f) split = -split;
            if (viscous < split) {
                mode = 2u;
                settings->f5FA = 0u;
            } else {
                mode = 3u;
            }
        }
        break;
    }
    case 4u:
    case 5u:
    case 6u:
    case 8u:
    case 9u:
    case 11u: {
        use_lock = true;
        const float ratio = drive->ratio;
        float result = kLocked;
        bool to_result = false;
        if (layout == 4u) {
            const float share = get_level_table_override(game, car, ratio);  // a1 still holds the switch value
            if (share == 1.0f) {
                to_result = true;
            } else if (!(settings->brake_input <= 0.2f)) {
                result = 0.0f;
            } else if (axle_torque <= 0.0f) {
                result = kLocked;
            } else if (u16_at(game, settings + 0x5F8u) != 0x100u) {
                result = hot::psp_mul(axle_torque, share);
            }
        } else if (layout == 5u) {
            const Ptr<CarRecord> lsd_state = car->record;
            const u32 kind = lsd_state->vehicle_state.f1;
            const u32 model = table_drivetrain_models[kind];
            const Ptr<CarState> lsd = car->state;
            float sense;
            if (model == 1u) {
                sense = lsd->wheel_sum_ratio;
            } else if (model == 0u) {
                sense = hot::psp_mul(lsd->lateral_acceleration, 4.0f);
                sense = sense / sum_wheel_value_products(game, car);
            } else if (model == 2u) {
                sense = hot::psp_mul(hot::psp_mul(lsd->speed, lsd->sensitivity), 4.0f);
                sense = sense / sum_wheel_value_products(game, car);
            } else if (model == 3u) {
                sense = hot::psp_mul(hot::psp_mul(lsd->speed, lsd->sensitivity), 4.0f);
                sense = sense / sum_wheel_value_products(game, car);
                sense = hot::psp_mul(lsd->wheel_sum_ratio, table_drivetrain_wheel_weight[kind]) + hot::psp_mul(sense, table_drivetrain_sense_weight[kind]);
            } else {
                sense = 0.0f;
            }
            const bool one_way = hot::psp_mul(sense, lsd->steering_angle) < 0.0f && table_one_way_flags[kind] != 0u;
            if (sense < 0.0f) sense = -sense;
            const float threshold = table_drivetrain_threshold[kind];
            float preload = 1.0f;
            if (!(sense <= threshold) && !one_way) {
                const float floor = table_drivetrain_floor[kind];
                if (1.0f <= sense) {
                    preload = floor;
                } else {
                    preload = 1.0f - hot::psp_mul(1.0f - floor, sense - threshold) / (1.0f - threshold);
                }
            }
            float spin = lsd->driven_wheel_speeds[1u] - lsd->driven_wheel_speeds[0u];
            if (spin < 0.0f) spin = -spin;
            const float yaw = hot::psp_mul(spin, lsd_state->vehicle_state.ratio);
            float signed_torque = lsd->gear == 0u ? -axle_torque : axle_torque;
            const float yaw_lock = lsd_state->vehicle_state.viscous_coupling;
            bool locked = false;
            bool done = false;
            result = hot::psp_mul(preload, yaw);
            if (table_08CDE0CC[kind] != 0u && signed_torque < 0.0f) {
                result = -kLocked;
                to_result = true;
                done = true;
            }
            if (!done && !(yaw_lock == 0.0f)) {
                const float sum = rear + (signed_torque + front);
                if (u16_at(game, lsd + 0x5F8u) == 0x100u || lsd->f5F9 == 0u) {
                    locked = true;
                } else if (preload == 1.0f) {
                    const u32 clutch = lsd->f5F9;
                    if (clutch == 2u || 0.75f < lsd->brake) {
                        locked = true;
                    } else if (0.0f < signed_torque) {
                        locked = 0.0f < sum;
                    } else if (signed_torque < 0.0f) {
                        locked = sum < 0.0f;
                    }
                }
                if (locked) {
                    result = kLocked;
                    done = true;
                }
            }
            if (!done) {
                if (1.0f <= result) {
                    if (!(yaw_lock == 0.0f)) {
                        result = kLocked;
                        to_result = true;
                    } else {
                        result = hot::psp_mul(hot::psp_mul(axle_torque, 1.0f), 0.5f);
                    }
                } else if (result == kLocked || result == -kLocked) {
                    to_result = true;
                } else {
                    result = hot::psp_mul(hot::psp_mul(axle_torque, result), 0.5f);
                }
            }
        } else if (layout == 6u) {
            if (!(settings->brake_input <= 0.2f)) {
                result = hot::psp_mul(hot::psp_mul(0.0f, axle_torque), 0.5f);
            } else if (u16_at(game, settings + 0x5F8u) == 0x100u) {
                result = kLocked;
            } else {
                float steer = settings->steering_angle;
                if (steer < 0.0f) steer = -steer;
                const float open = 1.0f - hot::psp_mul(steer, ratio);
                if (open < 0.0f) {
                    result = hot::psp_mul(hot::psp_mul(0.0f, axle_torque), 0.5f);
                } else if (!(open < std::bit_cast<float>(0x3F7D70A4u))) {
                    result = kLocked;
                } else if (open == kLocked || open == -kLocked) {
                    result = open;
                } else {
                    result = hot::psp_mul(hot::psp_mul(open, axle_torque), 0.5f);
                }
            }
        } else if (layout == 8u || layout == 9u) {
            result = hot::psp_mul(axle_torque, ratio);
        } else {
            float slip = settings->f564 - std::bit_cast<float>(0x3D9374BCu);
            const float scaled = hot::psp_mul(axle_torque, ratio);
            if (slip < 0.0f) slip = 0.0f;
            slip = slip - settings->throttle_input;
            float ramp;
            bool use_ramp = true;
            if (slip < 0.0f) {
                ramp = 1.0f;
            } else if (1.0f < slip) {
                const float over = slip - 1.0f;
                const float band = std::bit_cast<float>(0x3E4CCCD0u);
                use_ramp = false;
                result = band <= over ? 0.0f : hot::psp_mul(scaled, (band - over) / band);
            } else {
                ramp = 1.0f - slip;
            }
            if (use_ramp) {
                const float share = ramp / std::bit_cast<float>(0x3E99999Au);
                if (1.0f <= share) {
                    result = kLocked;
                    to_result = true;
                } else {
                    result = hot::psp_mul(axle_torque, hot::psp_mul(ratio, 1.0f - share) + hot::psp_mul(share, 0.5f));
                }
            }
        }
        (void)to_result;
        lock_torque = result;
        break;
    }
    default: break;
    }
    if (use_lock) {
        const u32 driven = drive->driven_axle;
        bool locked_state = settings->f5FA != 0u;
        bool free_spin = false;
        if (locked_state) {
            if (lock_torque == kLocked) {
                mode = 3u;
                flag_axle(1u - driven, 4u);
                free_spin = true;
            } else if (lock_torque == -kLocked) {
                settings->f5FA = 0u;
                locked_state = false;
            } else {
                float slip = (float_at(game, reaction(1u - driven)) - float_at(game, reaction(driven))) - axle_torque;
                if (slip < 0.0f) slip = -slip;
                const float limit = lock_torque < 0.0f ? -lock_torque : lock_torque;
                if (limit < slip) {
                    settings->f5FA = 0u;
                    locked_state = false;
                } else {
                    mode = 3u;
                    flag_axle(1u - driven, 4u);
                    free_spin = true;
                }
            }
        }
        if (!free_spin) {
            float coupling = 0.0f;
            if (!(lock_torque == -kLocked)) {
                if (lock_torque == kLocked) {
                    coupling = drive->viscous_coupling;
                } else {
                    coupling = lock_torque < 0.0f ? -lock_torque : lock_torque;
                }
            }
            if (!(lock_torque == -kLocked) && !(coupling == 0.0f)) {
                mode = 1u;
                flag_axle(1u - drive->driven_axle, 4u);
            } else {
                total = float_at(game, reaction(drive->driven_axle));
                mode = 0u;
            }
            lock = coupling;
        }
        viscous = 0.0f;
        coupled = false;
    }
    float input = 0.0f;
    if (func_0893EB40(game, drive) == 0u && settings->f5F9 == 1u) {
        u32 gear_index = settings->gear;
        if (func_0895BBB4(game, drive) != 0u && !(signed_of(gear_index) < 2)) gear_index = 1u;
        input = hot::psp_mul(drive->input, drive->gear_ratios[gear_index]);
        if (settings->gear == 0u) input = -input;
        if (func_0895BBC4(game, drive) != 0u) input = hot::psp_mul(input, settings->drive_factor);
    }
    float spin_gap = 0.0f;
    if (mode == 3u) {
        const float spin = settings->driven_wheel_speeds[0u];
        const float inertia = input + (drive->inertia[0u] + drive->inertia[1u]);
        float value = hot::psp_mul(dt, (rear + (axle_torque + front)) / inertia) + spin;
        settings->driven_wheel_speeds[0u] = value;
        if (has_any_wheel_value(game, car) != 0u) {
            value = settings->driven_wheel_speeds[0u];
            if (hot::psp_mul(spin, value) < 0.0f || spin == 0.0f) {
                value = 0.0f;
                settings->driven_wheel_speeds[0u] = 0.0f;
            }
        } else {
            value = settings->driven_wheel_speeds[0u];
        }
        const float half = hot::psp_mul(axle_torque, 0.5f);
        settings->driven_wheel_speeds[1u] = value;
        settings->f604[1u] = half;
        settings->f604[0u] = half;
    } else if (mode == 2u) {
        const float inertia = input + (drive->inertia[0u] + drive->inertia[1u]);
        const float mean = hot::psp_mul(settings->driven_wheel_speeds[0u] + settings->driven_wheel_speeds[1u], 0.5f);
        float shared = mean + hot::psp_mul(dt, (rear + (axle_torque + front)) / inertia);
        float split_spin;
        if (has_any_wheel_value(game, car) != 0u) {
            if (hot::psp_mul(mean, shared) < 0.0f || mean == 0.0f) shared = 0.0f;
        }
        split_spin = settings->driven_wheel_speeds[0u] - settings->driven_wheel_speeds[1u];
        float couple;
        if (coupled) {
            couple = 0.0f < split_spin ? viscous : -viscous;
        } else {
            couple = hot::psp_mul(split_spin, drive->ratio);
        }
        const float half_split = hot::psp_mul(split_spin, 0.5f);
        float delta = hot::psp_mul(dt, hot::psp_mul((front - rear) - couple, drive->coupling_rate)) + half_split;
        const float half = hot::psp_mul(axle_torque, 0.5f);
        if (hot::psp_mul(half_split, delta) < 0.0f) {
            delta = 0.0f;
            settings->f5FA = 1u;
        }
        settings->f604[1u] = half;
        settings->driven_wheel_speeds[0u] = shared + delta;
        settings->driven_wheel_speeds[1u] = shared - delta;
        settings->f604[0u] = half;
    } else {
        const u32 inertia_front = frame.at(4u);
        const u32 inertia_rear = frame.at(8u);
        const float d8 = drive->inertia[0u];
        const float dc = drive->inertia[1u];
        const u32 kind = drive->drivetrain_type;  // read again: the calls above may have changed it
        if (kind < 12u) {
            switch (kind) {
            case 1u:
                put(game, inertia_rear, 0u);
                put_float(game, inertia_front, input + d8);
                settings->f604[0u] = axle_torque;
                settings->f604[1u] = 0.0f;
                break;
            case 2u: {
                put_float(game, inertia_front, input + d8);
                put_float(game, inertia_rear, dc);
                const float couple = hot::psp_mul(drive->ratio, settings->driven_wheel_speeds[0u] - settings->driven_wheel_speeds[1u]);
                settings->f604[1u] = couple;
                settings->f604[0u] = axle_torque - couple;
                break;
            }
            case 0u:
            case 7u:
                put(game, inertia_front, 0u);
                put_float(game, inertia_rear, input + dc);
                settings->f604[1u] = axle_torque;
                settings->f604[0u] = 0.0f;
                break;
            case 4u:
            case 5u:
            case 6u:
            case 8u:
                put_float(game, inertia_front, d8);
                put_float(game, inertia_rear, input + dc);
                if (settings->driven_wheel_speeds[1u] < settings->driven_wheel_speeds[0u]) {
                    settings->f604[1u] = lock + axle_torque;
                    settings->f604[0u] = -lock;
                } else {
                    settings->f604[0u] = lock;
                    settings->f604[1u] = axle_torque - lock;
                }
                break;
            case 9u:
            case 11u:
                put_float(game, inertia_front, input + d8);
                put_float(game, inertia_rear, dc);
                if (settings->driven_wheel_speeds[1u] < settings->driven_wheel_speeds[0u]) {
                    settings->f604[1u] = lock;
                    settings->f604[0u] = axle_torque - lock;
                } else {
                    settings->f604[0u] = lock + axle_torque;
                    settings->f604[1u] = -lock;
                }
                break;
            default: break;
            }
        }
        if (mode == 1u) spin_gap = settings->driven_wheel_speeds[0u] - settings->driven_wheel_speeds[1u];
        for (u32 axle = 0u; axle < 2u; ++axle) {
            if (drive->axle_types[axle] == 0u) continue;
            const Ptr<float> spin_address = address_of(settings->driven_wheel_speeds[axle]);
            const float inertia = float_at(game, frame.at(4u) + axle * 4u);
            const float old = *spin_address;
            float step = 0.0f;
            if (!(inertia == 0.0f)) {
                step = hot::psp_mul(dt, (settings->f604[axle] + float_at(game, reaction(axle))) / inertia);
            }
            *spin_address = step + old;
            const u32 first = axle * 2u;
            if (Ptr<Object_0895C394_given>(wheel_of(first))->f90 == 0.0f && Ptr<Object_0895C394_given_v2>(wheel_of(first + 1u))->f90 == 0.0f) continue;
            if (hot::psp_mul(old, *spin_address) < 0.0f || old == 0.0f) *spin_address = 0.0f;
        }
        if (mode == 1u) {
            const float now = settings->driven_wheel_speeds[0u] - settings->driven_wheel_speeds[1u];
            const bool crossed = spin_gap <= 0.0f ? (spin_gap < 0.0f && 0.0f <= now) : now <= 0.0f;
            if (crossed) {
                const u32 driven = drive->driven_axle;
                const u32 other = 1u - driven;
                const float own = drive->inertia[driven] + hot::psp_mul(drive->gear_ratios[settings->gear], drive->input);
                float far = drive->inertia[other];
                if (drive->override_flag != 0u) far = hot::psp_mul(far, drive->axle_torque_factors[other]) / drive->axle_torque_factors[driven];
                const float merged = (hot::psp_mul(own, settings->driven_wheel_speeds[driven]) + hot::psp_mul(far, settings->driven_wheel_speeds[other])) / (far + own);
                settings->driven_wheel_speeds[0u] = merged;
                settings->driven_wheel_speeds[1u] = merged;
                const u32 kind = drive->drivetrain_type;
                if (((kind - 4u) & 0xFFu) < 3u || kind == 9u || kind == 10u || kind == 11u) settings->f5FA = 1u;
            }
        }
    }
    float drag = 0.0f;
    if (((settings->f5F9 - 1u) & 0xFFu) < 2u) {
        u32 gear_index = settings->gear;
        float ratio;
        if (func_0895BBC4(game, drive) != 0u) {
            if (func_0895BBB4(game, drive) != 0u) gear_index = std::min(gear_index, 1u);
            ratio = hot::psp_mul(drive->gear_ratios[gear_index], settings->drive_factor);
        } else {
            ratio = drive->gear_ratios[gear_index];
        }
        drag = -total / ratio;
        if (hot::psp_mul(drag, settings->drag_factor) < 0.0f) drag = 0.0f;
    }
    const float position = settings->offset_position;
    float velocity = settings->offset_velocity;
    const float sixtieth = std::bit_cast<float>(0x3C88AB7Cu);
    velocity = velocity + hot::psp_mul(hot::psp_mul(drag - position, 1000.0f) + hot::psp_mul(velocity, -50.0f), sixtieth);
    settings->offset_velocity = velocity;
    settings->offset_position = position + hot::psp_mul(velocity, sixtieth);
}

// Two passes over the pairs of 0x9C-float records of `self` (slots 0/1, then 2/3): by the mode byte of the pass it moves their +0x9C apart
// or together, then limits, sets from the table or blends their +0x34.
GT_FUNCTION(0x0895D7CCu, couple_wheel_pairs, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x60u);
    const float half = 0.5f;
    const Ptr<Object_0893EB08> base = address_of(self->record->vehicle_state);
    const Ptr<CarState> state = self->state;
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x10u), base);
    const float factor = func_0895549C(game, self);
    put(game, frame.at(0x18u), state);
    put(game, frame.at(0x14u), state);
    // Word +0xA8 of the pass, or of the entry that byte +2 of the base selects when byte +4 is set.
    const auto table_value = [&](u32 scale_base, Ptr<Object_0895D7CC_base_table_value> base) {
        float value = float_at(game, scale_base + 0xA8u);
        if (base->f4 != 0u) value = base->fA8[base->f2];
        return value;
    };
    // The index, the base and the two cursors into the state live in the frame and are read back from it after the calls.
    u32 entry_cursor = word(game, frame.at(0x10u));
    u32 scale_base = entry_cursor;
    do {
        const u32 mode = u8_at(game, entry_cursor + 0x14u);
        const u32 slot = word(game, frame.at(0x1Cu)) * 2u;
        const u32 other_slot = slot == 0x7Eu ? slot : slot ^ 1u;
        const Ptr<Object_0895D7CC_first> first = get_indexed_state_member(game, self, slot);
        put(game, frame.at(0x0u), first);
        const Ptr<Object_0895D7CC_second> second = get_indexed_state_member(game, self, other_slot);
        put(game, frame.at(0x4u), second);
        float difference = Ptr<Object_0895D7CC_given>(get_indexed_state_member(game, self, slot))->f34;
        difference = difference - Ptr<Object_0895D7CC_given_v2>(get_indexed_state_member(game, self, other_slot))->f34;

        bool use_table = mode == 1u;
        bool limit_records = mode == 0u;
        if (mode == 3u || mode == 4u) {
            float amount = float_at(game, word(game, frame.at(0x18u)) + 0x604u);
            float push;
            if (0.0f <= amount) {
                push = psp_mul(amount, float_at(game, scale_base + 0x24u));
            } else {
                amount = -amount;
                push = psp_mul(float_at(game, scale_base + 0x2Cu), amount);
            }
            const float least = float_at(game, scale_base + 0x1Cu);
            if (push < least) push = least;
            if (u8_at(game, word(game, frame.at(0x14u)) + 0x60Cu) != 0u) {
                const float gap = first->torque - second->torque;
                const float twice = push + push;
                if (twice < gap || gap < -twice) {
                    put8(game, word(game, frame.at(0x14u)) + 0x60Cu, 0u);
                } else {
                    use_table = true;
                }
            }
            if (!use_table) {
                if (0.0f < difference) {
                    first->torque -= push;
                    second->torque = push + second->torque;
                } else if (difference < 0.0f) {
                    first->torque = push + first->torque;
                    second->torque -= push;
                }
            }
        } else if (mode == 5u) {
            float push = psp_mul(difference, difference);
            const float most = float_at(game, scale_base + 0x1Cu);
            if (most < push) push = most;
            push = psp_mul(push, float_at(game, scale_base + 0x24u));
            if (0.0f < difference) {
                first->torque -= push;
                second->torque = push + second->torque;
            } else if (difference < 0.0f) {
                first->torque = push + first->torque;
                second->torque -= push;
            }
        }

        if (limit_records) {
            for (u32 pass = 0u; pass < 2u; ++pass) {
                const Ptr<Object_0895D7CC_target> target = get_indexed_state_member(game, self, pass == 0u ? slot : other_slot);
                const Ptr<Object_0895D7CC_record> record = word(game, frame.at(pass * 4u));
                const float scale = float_at(game, scale_base + 0xD0u);
                float value = record->f9C;
                const float switch_value = record->switch_value;
                const float current = target->f34;
                value = psp_mul(value, scale);
                value = psp_mul(factor, value);
                value = value + current;
                if (!(switch_value == 0.0f)) {
                    if (0.0f < current) {
                        if (value < 0.0f) value = 0.0f;
                    } else if (current < 0.0f) {
                        if (0.0f < value) value = 0.0f;
                    } else {
                        value = 0.0f;
                    }
                }
                target->f34 = value;
            }
        } else if (use_table) {
            const float entry = table_value(scale_base, word(game, frame.at(0x10u)));
            const Ptr<Object_0895D7CC_one> one = get_indexed_state_member(game, self, slot);
            const Ptr<Object_0895D7CC_two> two = get_indexed_state_member(game, self, other_slot);
            const float result = psp_mul(entry, float_at(game, word(game, frame.at(0x18u)) + 0x5FCu));
            two->f34 = result;
            one->f34 = result;
        } else {
            const float second_value = second->torque;
            float blend = float_at(game, word(game, frame.at(0x0u)) + 0x9Cu);
            const float scale = float_at(game, scale_base + 0xD0u);
            const float half_difference = psp_mul(difference, half);
            blend = blend - second_value;
            blend = psp_mul(blend, scale);
            blend = psp_mul(blend, half);
            blend = psp_mul(factor, blend);
            float offset = blend + half_difference;
            if (psp_mul(difference, offset) < 0.0f) {
                offset = 0.0f;
                if (mode - 3u < 2u) put8(game, word(game, frame.at(0x14u)) + 0x60Cu, 1u);
            }
            const float entry = table_value(scale_base, word(game, frame.at(0x10u)));
            float middle = float_at(game, word(game, frame.at(0x18u)) + 0x5FCu);
            middle = psp_mul(entry, middle);
            const Ptr<Object_0895D7CC_one_v2> one = get_indexed_state_member(game, self, slot);
            const float raised = offset + middle;
            middle = middle - offset;
            one->f34 = raised;
            const Ptr<Object_0895D7CC_two_v2> two = get_indexed_state_member(game, self, other_slot);
            two->f34 = middle;
        }
        const u32 next_index = word(game, frame.at(0x1Cu)) + 1u;
        const u32 next_words = word(game, frame.at(0x18u)) + 4u;
        ++entry_cursor;
        put(game, frame.at(0x1Cu), next_index);
        const u32 next_flags = word(game, frame.at(0x14u)) + 1u;
        put(game, frame.at(0x18u), next_words);
        put(game, frame.at(0x14u), next_flags);
        scale_base += 4u;
    } while (word(game, frame.at(0x1Cu)) != 2u);
}

GT_FUNCTION(0x0895DC6Cu, func_0895DC6C, Word, (Game &game)) {
    return g_08CDE234;
}

// True when the member's kind byte is in the set 0x7A.
GT_FUNCTION(0x0895DC78u, is_kind_in_set_2, Word, (Game &game, Ptr<Object_0895DC78> self)) {
    const Ptr<Object_0895DC78_member> member = self->f8;
    const u32 kind = member->kind;
    const u32 bit = (1u << (kind & 31u)) & 0x7Au;
    return (kind < 7u && bit != 0u) ? 1u : 0u;
}

// func_0895DCAC(this, value): the byte at +0x5F8 of the object at +0x8 (func_0895534C reads it).
GT_FUNCTION(0x0895DCACu, func_0895DCAC, Void, (Game &game, Ptr<Car> self, u32 value)) {
    const Ptr<CarState> object = self->state;
    object->gear = static_cast<u8>(value);
}

// get_gear_for_engine_speed(this, sport, rpm) -> the gear for the engine speed: 0 when negative, 1 when func_0893EB40 or
// func_0895BBA4 says so; else the first gear (from 1, of the count at +0x10 of +0xC's +0x270) whose shift
// point (get_scaled_gear_value_a less 2000 / 500 — 1500 / 0 in sport — x 0.1047 over the ratio +0x80) exceeds rpm,
// the count when none does.
GT_FUNCTION(0x0895DD80u, get_gear_for_engine_speed, Word, (Game &game, Ptr<Car> self, u32 sport_word, float rpm)) {
    const u32 sport = sport_word & 0xFFu;
    const Ptr<Object_0893EB08> box = address_of(self->record->vehicle_state);
    if (rpm < 0.0f) return 0u;
    GT_FRAME(0x40u);
    if (func_0893EB40(game, box) != 0u) return 1u;
    if (func_0895BBA4(game, box) != 0u) return 1u;
    const u32 count = box->gear_count;
    if (static_cast<s32>(count) < 2) return count;
    for (u32 gear = 1u; static_cast<s32>(gear) < static_cast<s32>(count); ++gear) {
        const u32 margin = gear == 1u ? (sport != 0u ? 1500u : 2000u) : (sport != 0u ? 0u : 500u);
        const u32 point = get_scaled_gear_value_a(game, self, gear);
        const float shift = hot::psp_mul(static_cast<float>(static_cast<s32>(point - margin)), std::bit_cast<float>(0x3DD67750u)) /
                            box->gear_speeds[gear];
        if (rpm < shift) {
            return gear;
        }
    }
    return count;
}

// A menu-cursor step for the object `self` (record at +8, list at +0xC): by the record's state byte either hands over to
// choose_gear or returns the next item index (-1 for none), arming or counting down the repeat timer at record +0x512.
GT_FUNCTION(0x0895E3F4u, get_requested_gear, Word, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x10u);
    const Ptr<CarState> record = self->state;
    const u32 wait = u16_at(game, record + 0x50Cu) != 3u ? 1u : 0xCu;
    if (record->override_flag != 0u) {
        frame.close();
        return choose_gear(game, self, 0u);
    }
    const u32 state = record->transmission_type;
    if (state >= 7u) return 0xFFFFFFFFu;
    const Ptr<CarRecord> list = self->record;
    if (state == 0u || state == 2u) {
        frame.close();
        return choose_gear(game, self, state == 2u ? 1u : 0u);
    }
    const u32 item = record->gear;
    if (state == 1u) {
        if (record->drive_direction != 0) return item != 0u ? 0u : 0xFFFFFFFFu;
        if (item == 0u && 0.0f < record->throttle) {
            const u32 answer = get_gear_for_engine_speed(game, self, 0u, record->speed);
            return answer != 0u ? answer : 1u;
        }
    }
    if (record->f512 != 0u) {
        const u32 timer = (record->f512 - 1u) & 0xFFu;
        record->f512 = timer;
        if (timer == 0u) {
            const bool rearm = state == 1u || state == 5u ? record->rearm_flag != 0 : u16_at(game, record + 0x510u) != 0u;
            if (rearm) record->f512 = 1u;
        }
        return 0xFFFFFFFFu;
    }
    if (state != 1u && state != 5u && record->drive_direction != 0) {
        if (item == 0u) return 0xFFFFFFFFu;
        record->f512 = wait;
        return 0u;
    }
    const s32 direction = record->rearm_flag;
    if (direction > 0 && item < u32(list->vehicle_state.gear_count)) {
        record->f512 = wait;
        return item + 1u;
    }
    if (direction >= 0) return 0xFFFFFFFFu;
    if (state == 5u ? item == 0u : item < 2u) return 0xFFFFFFFFu;
    record->f512 = wait;
    return item - 1u;
}

// clear_world_record_members(this): the words and bytes of the record cleared.
GT_FUNCTION(0x0895E63Cu, clear_world_record_members, Void, (Game &game, Ptr<Object_0895E63C> self)) {
    self->end_factor = 0.0f;
    self->f68 = 0u;
    for (const u32 offset : {24u, 28u, 32u, 0u, 4u, 8u, 12u, 16u, 20u, 36u, 40u, 44u}) put(game, self + offset, 0u);
    self->f69 = 0u;
    for (const u32 offset : {48u, 52u, 56u, 60u, 68u, 72u, 76u, 84u, 80u, 88u, 92u}) put(game, self + offset, 0u);
}

// func_0895EA38(this) -> whether the byte at +0x68 is set.
GT_FUNCTION(0x0895EA38u, func_0895EA38, Word, (Game &game, Ptr<Object_0895E63C> self)) {
    return self->f68 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0895EA44u, func_0895EA44, Word, (Game &game, Ptr<Object_0895E63C> self)) {
    return self->f69 != 0u ? 1u : 0u;
}

// ---- 0x0895EA50: v0 = 0x0895EA38(this) != 0 || 0x0895EA44(this) != 0 (the second call only when the first is 0). ----
GT_FUNCTION(0x0895EA50u, is_either_check_true_2, Word, (Game &game, Ptr<Object_0895E63C> self)) {
    GT_FRAME(0x10u);
    u32 result = 1u;
    if (func_0895EA38(game, self) == 0u && func_0895EA44(game, self) == 0u) result = 0u;
    return result;
}

// Fills a nine-byte preset for mode 1 or 2, clears it otherwise; true when the mode is not 0.
GT_FUNCTION(0x0895EA94u, fill_mode_preset, Word, (Game &game, Ptr<u8> out, u32 mode)) {
    const auto set = [&](u32 offset, u32 value) { out[offset] = static_cast<u8>(value); };
    u32 result = 1u;
    if (mode == 1u) {
        set(2u, 12u);
        set(5u, 4u);
        set(3u, mode);
        set(8u, 5u);
        set(0u, 8u);
        set(1u, 40u);
        set(4u, 5u);
        set(6u, 0u);
        set(7u, 5u);
    } else if (mode == 2u) {
        set(2u, 12u);
        set(3u, 1u);
        set(5u, 3u);
        set(7u, 4u);
        set(8u, 5u);
        set(0u, 6u);
        set(1u, 40u);
        set(4u, 5u);
        set(6u, 0u);
    } else {
        set(2u, 0u);
        result = mode != 0 ? 1u : 0u;
        set(3u, 0u);
        set(4u, 0u);
        set(5u, 0u);
        set(7u, 0u);
        set(8u, 0u);
        set(0u, 0u);
        set(1u, 0u);
    }
    return result;
}

// update_wheel_wear(this): each wheel's (get_indexed_state_member) wear +0xA4 moves by dt (func_0895549C) x its rate —
// up from |slip| (+0x34) x the surface factor (+0xD4 + 4 x surface of the course +0xE4 block; x +0x134 on
// surface 4) when sliding (+0xED), down by |slip| x +0x13C + +0x40 x +0x140 otherwise (while positive) —
// kept in [0, 1]; wheels without load (+0x54 == 0) are skipped.
GT_FUNCTION(0x0895EC4Cu, update_wheel_wear, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x30u);
    const float dt = func_0895549C(game, self);
    const u32 surface = self->state->grounded_count;
    const Ptr<Object_0893D188_surfaces> course = self->world + 228u;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0895EC4C_wheel> wheel = get_indexed_state_member(game, self, i);
        if (wheel->f54 == 0.0f) continue;
        float slip = wheel->slip;
        if (slip < 0.0f) slip = -slip;
        float rate;
        float wear;
        if (wheel->fED != 0u) {
            float up = hot::psp_mul(slip, course->wear_coefficients[wheel->surface_index]);
            if (surface == 4u) up = hot::psp_mul(up, course->surface_four_factor);
            rate = up + 0.0f;
            wear = wheel->wear;
        } else {
            wear = wheel->wear;
            rate = 0.0f;
            if (0.0f < wear)
                rate = (0.0f - hot::psp_mul(slip, course->slip_wear_factor)) - hot::psp_mul(wheel->f40, course->wheel_wear_factor);
        }
        wear = wear + hot::psp_mul(rate, dt);
        wheel->wear = wear;
        if (1.0f < wear) wheel->wear = 1.0f;
        else if (wear < 0.0f) wheel->wear = 0.0f;
    }
}

// Forwards object with a constant table and the counts 4 and 2.
GT_FUNCTION(0x0895F0C8u, func_0895F0C8, Word, (Game &game, Ptr<Object_0895EEF8> object)) {
    static_cast<void>(game.rt);
    return build_parameters_from_record(game, object, pointer_cast<Object_0895EEF8_1>(&g_wheel_angle_params), 0x4u, 0x2u);
}

// func_0895F0C8 with other constants:
GT_FUNCTION(0x0895F0DCu, func_0895F0DC, Word, (Game &game, Ptr<Object_0895EEF8> object)) {
    static_cast<void>(game.rt);
    return build_parameters_from_record(game, object, pointer_cast<Object_0895EEF8_1>(&g_wheel_angle_params), 0x4u, 0x2u);
}

GT_FUNCTION(0x0895F0F0u, func_0895F0F0, Float, (Game &game, Ptr<Object_0895F0F0> self)) {
    return self->f18;
}

// 0x0895F0F8 (a0 = object): input_value = 0x089468C0(a0 + 0x24) * the float at +0x10; v0 stays the call's answer.
GT_FUNCTION(0x0895F0F8u, evaluate_scaled_curve, Float, (Game &game, Ptr<Object_0895F0F8> self, float input_value)) {
    GT_FRAME(0x10u);
    const float result = evaluate_curve_by_bisection(game, address_of(self->curve), input_value);
    return hot::psp_mul(result, self->scale_factor);
}

// init_static_global with other constants:
GT_FUNCTION(0x0895F128u, run_static_initializer, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) return func_0895F0C8(game, &g_wheel_angle_limits);
    return 0xFFFFu;
}

// Copies the three floats at +0x10/+0x14/+0x18 of word(self + 8) into destination's first three words;
// v0 is that base, f0 the third float and f1 the second, as the last loads leave them.
GT_FUNCTION(0x0895F174u, copy_three_floats, Void, (Game &game, Ptr<Object_0895F174> self, Ptr<float> destination)) {
    const Ptr<Object_0895F174_source> source = self->source;
    const float first = source->first_component;
    bits(*destination) = bits_of(first);
    const float second_component = source->second_component;
    bits(destination[1u]) = bits_of(second_component);
    const float third_component = source->third_component;
    bits(destination[2u]) = bits_of(third_component);
}

// ---- 0x0895F194 ----
// a0 = the object whose word at +8 is the track data, a1 = the segment index, a2 = the out xyz, a3 = a float out:
// samples the 12-byte point records at data + 0x610. With the state byte at +0x67A equal to 20 it copies the record of
// (byte + 0x678 - index, wrapped by 5) and returns (4 - index) * 20 / 80; with index 0 it runs 0x0895F174(a0, out) and
// returns 1; past index 4 it interpolates the records of (byte + 0x678 - index + 2, wrapped by 7) and (byte + 0x679) by
// state / 20 and returns 0; otherwise it copies the record of (byte + 0x678 - index + 1, wrapped by 6) and returns
// ((4 - index) * 20 + state) / 80. The float out is state / 60 (1/3 in the copy paths). v0 is never set: the result is
// in f0.
GT_FUNCTION(0x0895F194u, sample_position_history, Float, (Game &game, Ptr<Object_08955774> object, u32 index, Ptr<float> out, Ptr<float> out_float)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08955774_q> data = object->entity;
    const u32 state = data->state;
    const auto record = [&](u32 slot) { return data + 0x610u + slot * 12u; };
    float result;
    if (state == 0x14u) {
        u32 slot = u32(data->sample_count) - index;
        if (static_cast<s32>(slot) < 0) slot += 5u;
        *out = data->position_history[slot].f0;
        out[1u] = data->position_history[slot].f4;
        out[2u] = data->position_history[slot].f8;
        *out_float = std::bit_cast<float>(0x3EAAAAABu);
        result = static_cast<float>(static_cast<s32>((4u - index) * 20u)) / 80.0f;
    } else if (index == 0u) {
        copy_three_floats(game, pointer_cast<Object_0895F174>(object), out);
        const u32 fresh = data->state;
        *out_float = static_cast<float>(static_cast<s32>(0x14u - fresh)) / 60.0f;
        result = 1.0f;
    } else if (static_cast<s32>(index) >= 5) {  // `slti`: a huge index takes the last branch
        const u32 offset = u32(data->sample_count) - index;
        u32 slot = offset + 2u;
        if (static_cast<s32>(slot) < 0) slot = offset + 7u;
        const u32 second = record(data->f679);
        const float ratio = static_cast<float>(static_cast<s32>(state)) / 20.0f;
        *out = data->position_history[slot].f0 +
                              hot::psp_mul(ratio, float_at(game, second + 8u) - data->position_history[slot].f0);
        out[1u] = data->position_history[slot].f4 +
                                    hot::psp_mul(ratio, float_at(game, second + 0xCu) - data->position_history[slot].f4);
        out[2u] = data->position_history[slot].f8 +
                                    hot::psp_mul(ratio, float_at(game, second + 0x10u) - data->position_history[slot].f8);
        *out_float = static_cast<float>(static_cast<s32>(data->state)) / 60.0f;
        result = 0.0f;
    } else {
        const u32 offset = u32(data->sample_count) - index;
        u32 slot = offset + 1u;
        if (static_cast<s32>(slot) < 0) slot = offset + 6u;
        *out = data->position_history[slot].f0;
        out[1u] = data->position_history[slot].f4;
        out[2u] = data->position_history[slot].f8;
        *out_float = std::bit_cast<float>(0x3EAAAAABu);
        result = static_cast<float>(static_cast<s32>((4u - index) * 20u + state)) / 80.0f;
    }
    return result;
}

// record_position_history(this): counts this->ptr8's byte at +0x67A down; at 0 it restarts it at 20, steps
// the index at +0x679 (0..4, wrapping), keeps the previous index at +0x678 and applies that entry
// (12-byte entries at +0x618) with copy_three_floats.
GT_FUNCTION(0x0895F3BCu, record_position_history, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> q = self->state;
    const u32 countdown = (q->history_countdown - 1u) & 0xFFu;
    q->history_countdown = static_cast<u8>(countdown);
    if (countdown != 0u) return;
    const u32 index = q->read_index;
    q->history_countdown = 0x14u;
    const Ptr<float> entry = index * 12u + q + 0x618u;
    const u32 next = (index + 1u) & 0xFFu;
    q->read_index = static_cast<u8>(next);
    if (next >= 5u) q->read_index = 0u;
    q->write_index = static_cast<u8>(index);
    copy_three_floats(game, pointer_cast<Object_0895F174>(self), entry);
}

// reset_position_history(this): resets the car's (+0x8) position history — 4 entries back (+0x678), length 20
// (+0x67A), cursor +0x679 — five 12-byte points (+0x618 + 12 x index) stepped back from the current
// position (copy_three_floats) by a third of the velocity (+0x6CC..+0x6D4) each.
GT_FUNCTION(0x0895F41Cu, reset_position_history, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> car = self->state;
    constexpr float kThird = std::bit_cast<float>(0x3EAAAAABu);
    car->write_index = 4u;
    car->history_countdown = 20u;
    car->read_index = 0u;
    GT_FRAME(0x20u);
    (void)copy_three_floats(game, pointer_cast<Object_0895F174>(self), frame.at(0u));
    for (u32 i = 0u; i < 5u; ++i) {
        const Ptr<float> slot = car + 1552u + (u32(car->write_index) - i) * 12u + 8u;
        for (u32 k = 0u; k < 3u; ++k) bits(slot[k]) = word(game, frame.at(k * 4u));
        for (u32 k = 0u; k < 3u; ++k)
            put_float(game, frame.at(k * 4u), float_at(game, frame.at(k * 4u)) - hot::psp_mul(car->velocity.velocity[k], kThird));
    }
}

// ---------------------------------------------------------------------------------------------------------------------------
// 0x0895F4EC (a0 = body, a1 = track object): impact accumulation along the track's 4 or 5 segments. 0x0895F174 copies the
// body's position into sp+0x10 and 0x0895F194(body, i, sp+4, sp) samples segment i into sp+4/+8/+0xC, its scalar into sp+0
// and returns that sample's own scalar. For each segment the step length is compared with the previous scalar, the
// segment's position is projected on the step (sp+0x10..+0x18, parameter t in [0, 1.1]), the impact scaled by
// t*(current-base) must stay positive, and the cross product's norm against the step feeds a falloff
// 1.1 - 0.6*(1-impact)^2 clamped to 1, scaled by the reach (half the sums of both +8 fields), then 1.2 - 1.2*x^2 clamped
// to 1, and added to float(word(body+8)+0x67C). Ends the first time it applies; v0 = 1 while looping, else the body word.
GT_FUNCTION(0x0895F4ECu, accumulate_slipstream, Void, (Game &game, Ptr<Object_08955774> body, Ptr<Object_08955774> track)) {
    GT_FRAME(0x70u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float[3], local_4, 4u);
    GT_LOCAL(float[3], local_10, 0x10u);
    const Ptr<Object_0895F4EC_body_parts> body_parts = body->body_parts;
    const Ptr<Object_0895F4EC_body_parts> track_parts = track->body_parts;
    const float reach = hot::psp_mul(body_parts->reach + track_parts->reach, 0.5f);
    copy_three_floats(game, pointer_cast<Object_0895F174>(body), &local_10[0]);
    const s32 segments = static_cast<s32>(get_code_from_type_byte(game, track));
    float base = sample_position_history(game, track, 0u, &local_4[0], &local_0);
    if (segments <= 0) return;
    for (u32 index = 1u;; ++index) {
        const float old_x = local_4[0];
        const float old_y = local_4[1];
        const float old_z = local_4[2];
        float old_scale = local_0;
        const float current = sample_position_history(game, track, index, &local_4[0], &local_0);
        const float dx = local_4[0] - old_x;
        const float dy = local_4[1] - old_y;
        const float dz = local_4[2] - old_z;
        const float length = sqrt_or_zero(game, hot::psp_mul(dx, dx) + hot::psp_mul(dy, dy) + hot::psp_mul(dz, dz));
        if (index != 1u) old_scale = local_0;
        const float ratio = length / old_scale;
        if (!(ratio < float_of(0x4131C71Du))) {
            const float ex = local_10[0] - old_x;
            const float ey = local_10[1] - old_y;
            const float ez = local_10[2] - old_z;
            const float dot = hot::psp_mul(dx, ex) + hot::psp_mul(dy, ey) + hot::psp_mul(dz, ez);
            const float t = dot / hot::psp_mul(length, length);
            if (!(t < 0.0f) && !(float_of(0x3F8CCCCDu) < t)) {
                const float impact = base + hot::psp_mul(t, current - base);
                if (!(impact <= 0.0f)) {
                    const float c0 = hot::psp_mul(dy, ez) - hot::psp_mul(dz, ey);
                    const float c1 = hot::psp_mul(dz, ex) - hot::psp_mul(dx, ez);
                    const float c2 = hot::psp_mul(dx, ey) - hot::psp_mul(dy, ex);
                    const float cross = sqrt_or_zero(game, hot::psp_mul(c0, c0) + hot::psp_mul(c1, c1) + hot::psp_mul(c2, c2));
                    const float side = cross / length;
                    const float one = 1.0f;
                    const float rest = one - impact;
                    float falloff = hot::psp_mul(hot::psp_mul(rest, rest), float_of(0xBF19999Au)) + float_of(0x3F8CCCCDu);
                    if (one < falloff) falloff = one;
                    const float scaled = hot::psp_mul(reach, falloff);
                    if (!(scaled < side)) {
                        const float amount = side / scaled;
                        float curve = hot::psp_mul(hot::psp_mul(amount, amount), float_of(0xBF99999Au)) + float_of(0x3F99999Au);
                        if (one < curve) curve = one;
                        const Ptr<Object_08955774_q> entity = body->entity;
                        const float total = hot::psp_mul(curve, falloff) + entity->slipstream_total;
                        entity->slipstream_total = total;
                        return;
                    }
                }
            }
        }
        if (segments == static_cast<s32>(index)) break;
        base = current;
    }
}

// Zeroes the weight (float at +0x67C of its block) of every present entry of `group`. When func_0894D040 allows it, calls accumulate_slipstream
// for the near pairs of present entries (at most 200.0f apart), then clamps every present entry's weight down to 1.0f.
GT_FUNCTION(0x0895F7C0u, update_slipstream_weights, Word, (Game &game, Ptr<World> group)) {
    GT_FRAME(0x40u);
    const s32 count = signed_of(group->car_slot_count);
    if (count > 0) {
        u32 index = 0u;
        do {
            const u32 present = Ptr<Object_08BDFFB0>(func_0894CF40(game, group, index))->present;
            const u32 current = index++;
            if (present != 0u) Ptr<Object_0895F7C0_given>(get_entry_member_14e0_2(game, group, current))->f67C = 0u;
        } while (index != static_cast<u32>(count));
    }
    const u32 enabled = func_0894D040(game, group);
    if (enabled == 0u) return enabled;
    if (count <= 0) return enabled;
    for (s32 outer = 0; outer < count; ++outer) {
        if (Ptr<Object_08BDFFB0>(func_0894CF40(game, group, static_cast<u32>(outer)))->present == 0u) continue;
        const Ptr<Object_08955774> first = get_entry_member_2010(game, group, static_cast<u32>(outer));
        for (s32 inner = outer + 1; inner < count; ++inner) {
            if (Ptr<Object_08BDFFB0>(func_0894CF40(game, group, static_cast<u32>(inner)))->present == 0u) continue;
            const Ptr<Object_08955774> second = get_entry_member_2010(game, group, static_cast<u32>(inner));
            const Ptr<Object_08955774_q> first_body = first->entity;
            const Ptr<Object_08955774_q> second_body = second->entity;
            if (is_flagged_or_negative(game, first) != 0u) continue;
            if (is_flagged_or_negative(game, second) != 0u) continue;
            if ((first_body->flags & 0x10u) != (second_body->flags & 0x10u)) continue;
            float delta[3];
            for (u32 axis = 0u; axis < 3u; ++axis) {
                delta[axis] = second_body->position[axis] - first_body->position[axis];
            }
            const float squared = (psp_mul(delta[0], delta[0]) + psp_mul(delta[1], delta[1])) + psp_mul(delta[2], delta[2]);
            const float distance = sqrt_or_zero(game, squared);
            if (200.0f < distance) continue;
            if (first->entity->f3 != 4) accumulate_slipstream(game, first, second);
            if (second->entity->f3 != 4) accumulate_slipstream(game, second, first);
        }
    }
    u32 index = 0u;
    Ptr<Object_08BDFFB0> left = 0u;
    do {
        left = func_0894CF40(game, group, index);
        const u32 present = left->present;
        const u32 current = index++;
        if (present != 0u) {
            left = get_entry_member_14e0_2(game, group, current);
            if (1.0f < left->slipstream_weight) left->slipstream_weight = 1.0f;
        }
    } while (index != static_cast<u32>(count));
    return left;
}

// initialize_tables_and_settings(this): initialize_lookup_tables(this); a non-null this also load_scaled_table_values(this); then a tail call of load_scaled_settings(this).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null this (the second call is skipped; a0 = this still goes to the tail call from the delay slot; the routes always pass a set this).
GT_FUNCTION(0x0895FE28u, initialize_tables_and_settings, Void, (Game &game, Ptr<World> self)) {
    {
        GT_FRAME(0x10u);
        initialize_lookup_tables(game);
        if (self != 0u) load_scaled_table_values(game, self);
    }
    load_scaled_settings(game);
}

// update_wheel_drive_brake_factors(car, aids, active): the per-wheel drive / brake factors +0x84 (course = car->0, constants = car+8,
// state = car+0xC). When has_balance_or_override(car) is clear each factor only takes scale_grip_by_balance_level(car, axle, 1.0) (capped at 1).
// Otherwise (unless func_089557BC(car)) each wheel starts from its tyre's +0x168 (get_slot_by_row_and_column), blended toward the
// course grip (+0x3B4 / +0x3B8, through evaluate_positive_curve_at / get_balance_level_factor) for tyres with +0x250 set; per-axle factors come
// from the steering (constants+0x520 against course +0x3C8 / +0x3C0, only with get_mode_code and byte 0x08CDE639) and
// state+0x13BC (through scale_grip_by_balance_level unless byte 0x08CF2B28). With `active` the aid record (TCS: +0x30/+0x31 with the
// slip thresholds +0..+0xF; stability: +0x32/+0x33 with +0x10..+0x1F) cuts or brakes single wheels from
// get_slip_feedback_outputs's brake requests and the throttle / brake pedals (+0x538 / +0x530, slips +0x558 / +0x550), may cut the
// throttle +0x534 (0x08CF2F90), and sets +0x730 (2 engaged, 1 armed by is_ready). Finally +0x84 is clamped to 1
// and reshaped by the wheel's slip against the tyre curve (0.001 instead of 0).
GT_FUNCTION(0x0895FFBCu, update_wheel_drive_brake_factors, Void, (Game &game, Ptr<Car> car, Ptr<Object_08945630> aids, u32 active_word)) {
    const u32 active = active_word & 0xFFu;
    GT_FRAME(0xD0u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const auto wheel_of = [&](u32 index) { return get_indexed_state_member(game, car, index); };
    const Ptr<World> course = car->world;
    const Ptr<CarState> constants = car->state;
    const Ptr<CarRecord> state = car->record;
    const auto tyre_of = [&](Ptr<Object_0895FFBC_wheel> wheel, u32 index) {
        return get_slot_by_row_and_column(game, state, index, wheel->fE9);
    };
    if (has_balance_or_override(game, car) == 0u) {
        for (u32 index = 0u; index < 4u; ++index) {
            const Ptr<Object_0895FFBC_wheel_v2> wheel = wheel_of(index);
            const float factor = wheel->f84;
            const float value = hot::psp_mul(factor, scale_grip_by_balance_level(game, car, index >> 1, 1.0f));
            wheel->f84 = value;
            if (1.0f < value) wheel->f84 = 1.0f;
        }
        return;
    }
    if (func_089557BC(game, car) != 0u) return;
    float steer_axle[2] = {1.0f, 1.0f};
    float grip_axle[2] = {1.0f, 1.0f};
    float cut[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float lock[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float brake[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float grip[4];
    for (u32 index = 0u; index < 4u; ++index) grip[index] = Ptr<Object_0895FFBC_given>(tyre_of(wheel_of(index), index))->f168;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0895FFBC_wheel> wheel = wheel_of(index);
        const Ptr<Object_0895FFBC_tyre> tyre = tyre_of(wheel, index);
        if (tyre->f250 != 1u) continue;
        float target = 0.0f;
        u32 source = 2u;
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8(constants->balance_mode))))) == 2 || constants->override_flag != 0u) {
            source = 1u;
            target = hot::psp_mul(evaluate_positive_curve_at(game, address_of(tyre->f1AC), wheel->f6C), course->multiplier);
        }
        if (!(target < grip[index])) continue;
        float blend = course->axle_blend[index >> 1];
        blend = blend + get_balance_level_factor(game, car, blend);
        if (source != 2u) {
            grip[index] = hot::psp_mul(target, blend) + hot::psp_mul(1.0f - blend, grip[index]);
            continue;
        }
        if (blend == 0.0f) continue;
        const Ptr<Object_0895FFBC_contact> contact = get_indexed_member(game, car, index);
        float speed = hot::psp_mul(contact->f10, wheel->f2C) + hot::psp_mul(contact->fC, wheel->f30);
        if (speed < 0.0f) speed = -speed;
        float amount = hot::psp_mul(speed, std::bit_cast<float>(0x3D9374BCu));
        if (1.0f < amount) amount = 1.0f;
        float keep = 1.0f - hot::psp_mul(amount, blend);
        if (1.0f < keep) {
            keep = 1.0f;
        } else if (keep < 0.0f) {
            keep = 0.0f;
        }
        grip[index] = hot::psp_mul(keep, grip[index]);
    }
    if (get_mode_code(game, car->world) != 0u && g_08CDE639 != 0u) {
        float steering = constants->steering_angle;
        if (steering < 0.0f) steering = -steering;
        const float full = course->full_value;
        const float share = full <= steering ? 1.0f : steering / full;
        for (u32 axle = 0u; axle < 2u; ++axle) {
            steer_axle[axle] = hot::psp_mul(1.0f - hot::psp_mul(share, course->steer_factor[axle]), steer_axle[axle]);
        }
    }
    const Ptr<CarState> settings = car->state;
    const Ptr<CarRecord> axle_state = car->record;
    for (u32 axle = 0u; axle < 2u; ++axle) {
        float value = axle_state->brake_value[axle];
        if (g_balance_mode == 0u) value = scale_grip_by_balance_level(game, car, axle, value);
        grip_axle[axle] = hot::psp_mul(value, grip_axle[axle]);
    }
    if (active != 0u) {
        bool assisted = true;
        bool armed = true;
        if (!(signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8(settings->balance_mode))))) == 2 || settings->override_flag != 0u)) {
            assisted = false;
            armed = signed_of(is_action_allowed(game, car, 3u)) > 0 &&
                    signed_of(get_balance_and_limits(game, car, 3u, 0u, 0u)) > 0;
        }
        const float drive_slip = settings->drive_slip_position;
        const float brake_slip = settings->brake_slip_position;
        const u32 lead = 0.0f < settings->body_yaw_rate ? 0u : 1u;
        const u32 other = 1u - lead;
        u32 engaged = 0u;
        if (settings->brake == 0.0f) {
            if (get_slip_feedback_outputs(game, car, &local_0, &local_4, &local_8, &local_C) != 0u) {
                const float first = local_0;
                brake[lead] = brake[lead] + first;
                if (local_8 != 0u) brake[lead + 2u] = first + brake[lead + 2u];
                const float second = local_4;
                brake[other] = brake[other] + second;
                if (local_C != 0u) brake[other + 2u] = second + brake[other + 2u];
            }
            if (aids->f30 != 0u && armed) {
                const float push = hot::psp_mul(drive_slip - aids->drive_slip_threshold, aids->drive_slip_gain);
                if (0.0f < push) {
                    if (aids->drive_slip_flags[0u] != 0u) brake[other] = push + brake[other];
                    engaged = 1u;
                    if (aids->drive_slip_flags[1u] != 0u) brake[other + 2u] = push + brake[other + 2u];
                }
            }
            if ((g_08CDE70C != 0u || settings->throttle == 0.0f) && aids->f32 != 0u && armed) {
                const float push = hot::psp_mul(brake_slip - aids->brake_slip_threshold, aids->brake_slip_gain);
                if (0.0f < push) {
                    if (g_wheel_drive_brake_flag != 0u) engaged |= 2u;
                    if (aids->brake_slip_flags[0u] != 0u) brake[lead] = push + brake[lead];
                    if (aids->brake_slip_flags[1u] != 0u) brake[lead + 2u] = push + brake[lead + 2u];
                }
            }
        } else {
            if (aids->f31 != 0u && armed) {
                float keep = 1.0f - hot::psp_mul(drive_slip - 0.1f, aids->drive_keep_factor);
                bool apply = true;
                if (keep < 0.0f) {
                    keep = 0.0f;
                } else if (!(keep < 1.0f)) {
                    apply = false;
                }
                if (apply) {
                    if (aids->drive_slip_flags[2u] != 0u) {
                        cut[lead] = hot::psp_mul(keep, cut[lead]);
                        lock[lead] = hot::psp_mul(keep, lock[lead]);
                    }
                    engaged = 1u;
                    if (aids->drive_slip_flags[3u] != 0u) {
                        cut[lead + 2u] = hot::psp_mul(cut[lead + 2u], keep);
                        lock[lead + 2u] = hot::psp_mul(lock[lead + 2u], keep);
                    }
                }
            }
            if (aids->f33 != 0u && armed) {
                float keep = 1.0f - hot::psp_mul(brake_slip - 0.1f, aids->brake_keep_factor);
                bool apply = true;
                if (keep < 0.0f) {
                    keep = 0.0f;
                } else if (!(keep < 1.0f)) {
                    apply = false;
                }
                if (apply) {
                    if (g_wheel_drive_brake_flag != 0u && g_wheel_drive_brake_disabled == 0u) engaged |= 2u;
                    if (aids->brake_slip_flags[2u] != 0u) {
                        cut[other] = hot::psp_mul(cut[other], keep);
                        lock[other] = hot::psp_mul(lock[other], keep);
                    }
                    if (aids->brake_slip_flags[3u] != 0u) {
                        cut[other + 2u] = hot::psp_mul(cut[other + 2u], keep);
                        lock[other + 2u] = hot::psp_mul(lock[other + 2u], keep);
                    }
                }
            }
        }
        if ((engaged & 2u) != 0u && g_tuning_tenths != 0u && !assisted) {
            float keep = 1.0f - hot::psp_mul(brake_slip, g_brake_slip_factor);
            if (keep < 0.0f) keep = 0.0f;
            settings->throttle_input = hot::psp_mul(keep, settings->throttle_input);
        }
        if (engaged != 0u) {
            settings->assist_mode = 2u;
        } else if (is_ready(game, pointer_cast<Object_0895FF70>(aids)) != 0u && armed) {
            settings->assist_mode = 1u;
        }
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0895FFBC_wheel_v3> wheel = wheel_of(index);
        const u32 axle = index >> 1;
        const float factor = hot::psp_mul(steer_axle[axle], wheel->f84);
        wheel->f84 = factor;
        grip[index] = hot::psp_mul(hot::psp_mul(grip_axle[axle], grip[index]), cut[index]);
        const float value = hot::psp_mul(lock[index], wheel->f84) + brake[index];
        wheel->f84 = value;
        if (1.0f < value) wheel->f84 = 1.0f;
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0895FFBC_wheel> wheel = wheel_of(index);
        float curve = state->brake_curve[index >> 1];
        float limit = hot::psp_mul(wheel->f58, state->brake_limit[index >> 1]);
        const float factor = wheel->f84;
        if (g_balance_mode == 1u) limit = scale_grip_by_balance_level(game, car, index >> 1, limit);
        if (factor == 0.0f) continue;
        const float scale = hot::psp_mul(curve, wheel->f38);
        float slip = wheel->f3C;
        const Ptr<Object_0895FFBC_tyre_v2> tyre = tyre_of(wheel, index);
        if (tyre->f250 != 0u) {
            const float slide = hot::psp_mul(wheel->f40, state->slip_factor);
            slip = slip < 0.0f ? -slide : slide;
        }
        float value = hot::psp_mul(limit, 1.0f - hot::psp_mul(scale, slip - grip[index]));
        if (value < 0.0f) {
            value = 0.0f;
        } else if (1.0f < value) {
            value = 1.0f;
        }
        const float result = hot::psp_mul(value, factor);
        wheel->f84 = result == 0.0f ? std::bit_cast<float>(0x3A83126Fu) : result;
    }
}

} // namespace gt::game
