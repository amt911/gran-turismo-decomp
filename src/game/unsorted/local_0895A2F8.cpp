// Functions that share the helpers of this file.
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_word(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

bool jump_too_far(u32 current, u32 reference) {
    const s32 a = static_cast<s32>(current & 0xFFu);
    const s32 b = static_cast<s32>(reference & 0xFFu);
    if (a == b) return false;
    if (b > a) return (b - a) >= 3;
    return (a - b) == 1;
}

} // namespace

GT_FUNCTION(0x0895A2F8u, follow_recorded_pose_samples, Void, (Game &game, Ptr<Car> object, u32 now)) {
    constexpr u32 kPoseA = 0x28u;
    constexpr u32 kPoseB = 0x5Cu;
    GT_FRAME(0xF0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);

    constexpr float kTwoPi = float_of(0x40C90FDBu);   // 6.2831855
    constexpr float kPi = float_of(0x40490FDBu);      // 3.1415927
    constexpr float kHalfPi3 = float_of(0x40060A92u); // 2.0943952
    constexpr float kStep = float_of(0x3CD6AE37u);      // 0.0261799
    constexpr float kDegree = float_of(0x3C0EFA35u);    // 0.0087266
    constexpr float kPiOver30 = float_of(0x3DD67750u);  // 0.1047198
    constexpr float kRate = float_of(0x3C88AB7Cu);    // 1/60
    constexpr float kGravity = float_of(0x411CCCCDu); // 9.8
    constexpr u32 kGain1 = data_spring_gain_position;            // the spring gains, written by 0x089594D8
    constexpr u32 kGain2 = data_spring_gain_rate;
    constexpr u32 kTable = &g_recorded_pose_table;            // the byte block the same function fills

    // 0x0895A340: the first record and the two fields the state machine compares.
    Ptr<CarState> state = object->state;
    Ptr<Object_089593B8> record = get_indexed_entry_block(game, object->world, state->slot_state[0u]);
    const Ptr<Object_0895A0D8_1> first_sample = address_of(record->first_sample);
    const Ptr<Object_08959704_2> second_sample = address_of(record->second_sample);

    if (record->state == 2u && record->count != 0u) {
        const s32 since_first = static_cast<s32>(now - record->first_sample.sample_time);
        record->since_first = static_cast<u32>(since_first > 0 ? since_first : 0);
    }
    const u32 stop = record->stop;
    if (stop != 0xFFFFFFFFu) {
        if (static_cast<s32>(stop) < static_cast<s32>(record->second_sample.sample_time)) {
            record->stop = 0xFFFFFFFFu;
        }
    }
    if (record->first_sample.sample_time == 0xFFFFFFFFu) {
        if (record->f74 == 0u) {
            return;
        }
        pack_car_state_record(game, object, first_sample, now);
        record->f74 = 0u;
    }

    // 0x0895A3E0: the record's byte +0x76 against the next record's byte +7; a jump the wrong way drops the
    // pose and zeroes the two velocity components and the yaw value (0x0895A424).
    {
        const u32 current = record->f76;
        const u32 reference = first_sample->f7;
        if (current != reference && jump_too_far(current, reference)) {
            const u32 enabled = state->engine_stopped;
            if (enabled == 0u) {
                return;
            }
            state->body_yaw_rate = 0.0f;
            state->velocity.velocity[0u] = 0.0f;
            state->velocity.velocity[1u] = 0.0f;
            return;
        }
    }

    // 0x0895A440: sample the pose track at the first record and clamp the time since the second record.
    s32 elapsed_ticks;
    {
        extrapolate_motion_from_sample(game, state, frame.at(kPoseA), pointer_cast<Object_08959704_2>(first_sample), now - first_sample->sample_time);
        const u32 cap_count = u8_at(game, kTable + 2u);
        const u32 kind = u8_at(game, kTable + 4u);
        const s32 since_second = static_cast<s32>(now - record->second_timestamp);
        const s32 cap = 300 * static_cast<s32>(cap_count);
        elapsed_ticks = since_second < 0 ? 0 : since_second;
        if (cap < elapsed_ticks) elapsed_ticks = cap;

        if (kind != 0u) {
            const u32 started = record->start_time;
            bool blend = started != 0xFFFFFFFFu;
            if (blend) {
                const u32 current = record->f76;
                const u32 reference = second_sample->animation_reference;
                if (jump_too_far(current, reference)) {
                    blend = false;
                } else {
                    const s32 gap = static_cast<s32>(record->second_timestamp) - static_cast<s32>(started);
                    const s32 span = 50 * static_cast<s32>(u8_at(game, kTable + 5u));
                    if (span < gap) {
                        blend = false;
                    } else {
                        const u32 stop_index = record->stop;
                        const bool past_span = span < elapsed_ticks;
                        if (stop_index == 0xFFFFFFFFu) {
                            blend = !past_span;
                        } else {
                            blend = static_cast<s32>(stop_index) < static_cast<s32>(record->second_sample.sample_time) && !past_span;
                        }
                    }
                }
            }
            if (blend) {
                // 0x0895A544: sample the second record's pose and blend the two by the time passed (0.5 or 1.0
                // added for the two marked kinds, as 0x0895A5AC does).
                extrapolate_motion_from_sample(game, state, frame.at(kPoseB), second_sample, now - second_sample->sample_time);
                float weight_a = static_cast<float>(elapsed_ticks) / static_cast<float>(50 * static_cast<s32>(u8_at(game, kTable + 5u)));
                local_8 = weight_a;
                const u32 blend_kind = u8_at(game, kTable + 4u);
                if (blend_kind == 2u) weight_a = weight_a + 0.5f;
                else if (blend_kind == 3u) weight_a = weight_a + 1.0f;
                local_8 = weight_a;
                const float weight_b = 1.0f - weight_a;
                local_4 = weight_b;
                for (u32 i = 0; i < 2u; ++i) {
                    const u32 to = frame.at(kPoseA + 8u) + 4u * i;
                    const u32 from = frame.at(kPoseB + 8u) + 4u * i;
                    put_float(game, to, float_at(game, to) * weight_a + float_at(game, from) * weight_b);
                }
                put_float(game, frame.at(kPoseA + 0x18u), float_at(game, frame.at(kPoseA + 0x18u)) * weight_a +
                              float_at(game, frame.at(kPoseB + 0x18u)) * weight_b);
                put_float(game, frame.at(kPoseA + 0x14u), float_at(game, frame.at(kPoseA + 0x14u)) * weight_a +
                              float_at(game, frame.at(kPoseB + 0x14u)) * weight_b);
                const float blended_angle = blend_two_angles(game, &local_8, frame.at(kPoseA + 0x10u), &local_4, frame.at(kPoseB + 0x10u));
                put_float(game, frame.at(kPoseA + 0x10u), blended_angle);
                put_float(game, frame.at(kPoseA + 0x1Cu), float_at(game, frame.at(kPoseA + 0x1Cu)) * local_8 +
                              float_at(game, frame.at(kPoseB + 0x1Cu)) * local_4);
            }
        }
    }

    // 0x0895A678: the record the state now points at.
    state = object->state;
    record = get_indexed_entry_block(game, object->world, state->slot_state[0u]);
    const u32 used_before = record->used_before;
    const u32 stop_index = record->stop;
    record->used_before = 1u;
    u32 copy_pose = used_before < 1u ? 1u : 0u;
    u32 past_stop = 0u;
    if (stop_index != 0xFFFFFFFFu) {
        // 0x0895A6B0: the flag stays 1 when the stop index is NOT below the sample's index.
        past_stop = 1u;
        if (static_cast<s32>(stop_index) < static_cast<s32>(word(game, frame.at(kPoseA)))) past_stop = 0u;
    }
    const u32 next_state = u8_at(game, frame.at(kPoseA + 7u));

    // 0x0895A6CC: the byte advanced normally, so the pose is recomputed here (0x0895B3C0); a jump the wrong
    // way or no change leaves the pose as it is.
    bool pose_valid = false;
    {
        const u32 current = record->f76;
        if (current != next_state && !jump_too_far(current, next_state)) {
            record->f76 = next_state;
            const float z = state->position[2u];
            const u32 first = state->first_wheel_surface;
            const u32 second = state->second_wheel_surface;
            place_at_pose(game, object, next_state, first, second, 0u, float_at(game, frame.at(kPoseA + 8u)), float_at(game, frame.at(kPoseA + 0xCu)), z,
                          float_at(game, frame.at(kPoseA + 0x10u)));
            const Ptr<Object_0895A2F8_entry> entry = func_0893C780(game, object, 0u);
            const float x = float_at(game, frame.at(kPoseA + 8u));
            if (entry->f2C != 0u) {
                place_at_pose(game, object, 0u, first, second, 0u, x, float_at(game, frame.at(kPoseA + 0xCu)), 100.0f + z,
                              float_at(game, frame.at(kPoseA + 0x10u)));
            }
            // 0x0895A744: the sampled velocity, and the vertical part that keeps it on the plane whose normal is f64.
            const float normal_z = state->ground_normal.f0[2u];
            state->velocity.velocity[0u] = float_at(game, frame.at(kPoseA + 0x14u));
            state->velocity.velocity[1u] = float_at(game, frame.at(kPoseA + 0x18u));
            const float along_normal = state->ground_normal.f0[0u] * state->velocity.velocity[0u] + state->ground_normal.f0[1u] * state->velocity.velocity[1u];
            const float scaled = normal_z * along_normal;
            if (0.5f <= normal_z) state->velocity.velocity[2u] = -scaled / (normal_z * normal_z);
            // 0x0895A7A4: the new yaw value is the sampled float at pose +0x1C.
            copy_pose = 1u;
            pose_valid = true;
            state->body_yaw_rate = float_at(game, frame.at(kPoseA + 0x1Cu));
            save_interpolation_snapshot(game, object);
            advance_and_wrap_angles(game, object);
        }
    }

    // 0x0895A7D8: the input command bytes of the first sample.
    const u32 mode = (u8_at(game, frame.at(kPoseA + 4u)) >> 5) & 3u;
    state->f5F9 = mode;
    if (mode == 1u) state->f5EC = 1.0f;
    else state->f5EC = 0.0f;
    func_0895DCAC(game, object, u8_at(game, frame.at(kPoseA + 4u)) & 0xFu);
    {
        const float throttle = static_cast<float>(u8_at(game, frame.at(kPoseA + 5u)) >> 4) / 15.0f;
        state->throttle_input = throttle;
        state->throttle = throttle;
        state->brake = static_cast<float>(u8_at(game, frame.at(kPoseA + 5u)) & 0xFu) / 15.0f;
        const float wanted = static_cast<float>(static_cast<s32>(static_cast<s8>((u8_at(game, frame.at(kPoseA + 6u)))))) * kDegree;
        float command = state->steering_angle;
        if (command < wanted) {
            const float shifted = command + kStep;
            command = wanted < shifted ? wanted : shifted;
        } else if (wanted < command) {
            const float shifted = command - kStep;
            command = shifted < wanted ? wanted : shifted;
        }
        state->steering_angle = command;
        state->scaled_input = scale_and_clamp_unit(game, command);
    }
    update_wheel_angles(game, object);

    // 0x0895A8EC: two totals, one for each pair of wheels.
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    const Ptr<CarRecord> car = object->record;
    {
        const float speed = state->speed;
        const float speed_squared = speed * speed;
        for (u32 i = 0; i < 4u; ++i) {
            const Ptr<Object_0895A2F8_lane> wheel = get_indexed_state_member(game, object, i);
            const u32 column = wheel->fE9;
            const Ptr<float> factor = get_slot_by_row_and_column(game, car, i, column);
            const u32 offset = (i >> 1) << 2;
            const Ptr<Object_0895A2F8_base> base = offset + car;
            const float per_speed_squared = base->per_speed_squared;
            const float constant = base->constant;
            const float weight = *factor;
            const u32 slot = frame.at(0x10u) + offset;
            put_float(game, slot, float_at(game, slot) + weight * (constant + speed_squared * per_speed_squared));
        }
    }
    // 0x0895A95C: the two pose floats into the working target position.
    for (u32 i = 0; i < 2u; ++i) {
        put_float(game, frame.at(0x18u) + 4u * i, float_at(game, frame.at(kPoseA + 8u) + 4u * i));
    }

    // 0x0895A984: with no fresh pose the target position is moved by the sampled velocity, turned into the frame of
    // the sampled angle, and the gains; otherwise it keeps the sampled values.
    float target_x = 0.0f;
    float target_y = 0.0f;
    if (!pose_valid) {
        compute_sine_cosine(game, address_of(local_8), frame.at(0xCu), float_at(game, frame.at(kPoseA + 0x10u)));
        const float cosine = float_at(game, frame.at(0xCu));
        const float sine = local_8;
        const float velocity_x = float_at(game, frame.at(kPoseA + 0x14u));
        const float neg_cosine = -cosine;
        const float velocity_y = float_at(game, frame.at(kPoseA + 0x18u));
        const float backward_speed = velocity_x * sine + neg_cosine * velocity_y;
        const float back_gain = float_at(game, kGain2 + 0xCu);
        const float back_divisor = float_at(game, kGain1 + 0xCu);
        put_float(game, frame.at(0xCu), neg_cosine);
        const float back_offset = backward_speed * back_gain;
        target_x = float_at(game, frame.at(0x18u));
        target_y = float_at(game, frame.at(0x1Cu));
        const float back = back_offset / back_divisor;
        const u32 back_count = u8_at(game, kTable + 0xEu);
        const float back_y = neg_cosine * back;
        const float back_x = sine * back;
        target_y = target_y + back_y;
        target_x = target_x + back_x;
        put_float(game, frame.at(0x1Cu), target_y);
        if (back_count != 0u && !(static_cast<s32>(300u * back_count) < elapsed_ticks)) {
            const float side_offset = (cosine * velocity_x + sine * velocity_y) * float_at(game, kGain2 + 0x10u) / float_at(game, kGain1 + 0x10u);
            target_y = target_y + sine * side_offset;
            target_x = target_x + cosine * side_offset;
            put_float(game, frame.at(0x1Cu), target_y);
            put_float(game, frame.at(0x18u), target_x);
        } else {
            put_float(game, frame.at(0x18u), target_x);
        }
    } else {
        target_x = float_at(game, frame.at(0x18u));
        target_y = float_at(game, frame.at(0x1Cu));
    }

    // 0x0895AA68: the correction of the target angle by the sampled yaw value.
    const float sampled_angle = float_at(game, frame.at(kPoseA + 0x10u));
    local_4 = sampled_angle;
    if (!pose_valid) {
        const u32 lead_count = u8_at(game, kTable + 0xFu);
        if (lead_count != 0u && !(static_cast<s32>(300u * lead_count) < elapsed_ticks)) {
            local_4 = sampled_angle +
                      float_at(game, kGain2 + 0x14u) * float_at(game, frame.at(kPoseA + 0x1Cu)) / float_at(game, kGain1 + 0x14u);
        }
    }
    {
        const float x = state->position[0u];
        const float y = state->position[1u];
        const float dx = target_x - x;
        const float dy = target_y - y;
        const float state_distance = sqrt_or_zero(game, dx * dx + dy * dy);
        const Ptr<Object_0895A0D8_1> sample = address_of(record->first_sample);
        const float ex = target_y - sample->position[1u];
        const float ey = target_x - sample->position[0u];
        const float sample_distance = sqrt_or_zero(game, ey * ey + ex * ex);

        // 0x0895AB10: unless some time has passed, or the target is close to the state or no farther from it than
        // from the sample, the pose comes from the sample directly. The second argument of the two 0x0894106C
        // calls is 8 when the pose was recomputed above and the gain table's address otherwise.
        const bool keep_state = elapsed_ticks != 0 || state_distance <= 8.0f || state_distance <= sample_distance;
        const u32 selector = pose_valid ? 8u : kGain1;
        if (!keep_state) {
            const float z = state->position[2u];
            const u32 first = state->first_wheel_surface;
            const u32 second = state->second_wheel_surface;
            put(game, frame.at(0x90u), first);
            put(game, frame.at(0x94u), second);
            place_at_pose(game, object, selector, first, second, 0u, sample->position[0u], sample->position[1u], z, sample->f10);
            const Ptr<Object_0895A2F8_entry_v3> entry = func_0893C780(game, object, 0u);
            if (entry->f2C != 0u) {
                place_at_pose(game, object, 0u, first, second, 0u, sample->position[0u], sample->position[1u], 100.0f + z, sample->f10);
            }
            // 0x0895ABC0: the same velocity update as 0x0895A744, with the sample's own float +0x1C.
            const float normal_z = state->ground_normal.f0[2u];
            state->velocity.velocity[0u] = float_at(game, frame.at(kPoseA + 0x14u));
            state->velocity.velocity[1u] = float_at(game, frame.at(kPoseA + 0x18u));
            const float along_normal = state->ground_normal.f0[0u] * state->velocity.velocity[0u] + state->ground_normal.f0[1u] * state->velocity.velocity[1u];
            const float scaled = normal_z * along_normal;
            state->body_yaw_rate = sample->body_yaw_rate;
            if (0.5f <= normal_z) state->velocity.velocity[2u] = -scaled / (normal_z * normal_z);
            save_interpolation_snapshot(game, object);
            advance_and_wrap_angles(game, object);
        }

        // 0x0895AC38: once enough time has passed, the target angle is chosen again.
        const bool past_window = !(static_cast<s32>(elapsed_ticks) < static_cast<s32>(300u * u8_at(game, kTable + 0xDu)));
        pose_valid = past_window;
        if (past_window) {
            const Ptr<Object_08898FF8> holder = object->world->manager;
            if (holder == 0u || state->engine_stopped != 0u) {
                // 0x0895AD54: no correction, the state's own angle is the target.
                local_4 = state->euler[2u];
            } else {
                put_float(game, frame.at(kPoseB), state->position[0u]);
                put_float(game, frame.at(kPoseB + 4u), state->position[1u]);
                put_float(game, frame.at(kPoseB + 8u), state->position[2u] + 1.0f);
                const u32 method = holder->method_table->f14;
                const u32 answered = call_pointer(game, method, {holder, state->slot_state[0u], frame.at(kPoseB), frame.at(0x20u), frame.at(0xCu)}).v0;
                if (answered != 0u) {
                    const float direction = compute_arctangent2(game, -float_at(game, frame.at(0x20u)), float_at(game, frame.at(0x24u)));
                    local_8 = direction;
                    float difference = get_angle_difference(game, &local_8, address_of(state->euler[2u]));
                    if (difference < 0.0f) difference = -difference;
                    if (kHalfPi3 < difference) {
                        put_float(game, frame.at(0u), local_8 + kPi);
                        const float wrapped = normalize_angle_2(game, frame.at(0u));
                        local_8 = wrapped;
                    }
                    local_4 = local_8;
                }
            }
        }
    }

    // 0x0895AD5C / 0x0895AEBC: with the first sample in use the pose is copied through; otherwise the target
    // drives the state's own velocity.
    if (copy_pose != 0) {
        state->body_yaw_rate = float_at(game, frame.at(kPoseA + 0x1Cu));
        state->velocity.velocity[0u] = float_at(game, frame.at(kPoseA + 0x14u));
        state->velocity.velocity[1u] = float_at(game, frame.at(kPoseA + 0x18u));
    } else {
        const float angle_error = get_angle_difference(game, &local_4, address_of(state->euler[2u]));
        const float angle_gain = float_at(game, kGain1 + 0x14u);
        const float yaw_rate = state->body_yaw_rate;
        float yaw_accel = angle_error * angle_gain - float_at(game, kGain2 + 0x14u) * yaw_rate;
        const float car_scale = car->f10[0u];
        if (u8_at(game, kTable + 0x23u) != 0u) {
            const float limit = float_at(game, frame.at(0x10u)) * car_scale * car->inverse_first_inertia * g_pose_limit_23;
            if (limit < yaw_accel) yaw_accel = limit;
            else if (yaw_accel < -limit) yaw_accel = -limit;
        }
        const float car_factor = car->first_inertia;
        const float mass = car->mass;
        float turning = yaw_accel * car_factor / (car_scale * mass);
        if (past_stop != 0u) turning = 0.0f;

        state->body_yaw_rate = yaw_rate + yaw_accel * kRate;
        compute_sine_cosine(game, address_of(local_8), frame.at(0xCu), state->euler[2u]);
        const float velocity_x = state->velocity.velocity[0u];
        const float velocity_y = state->velocity.velocity[1u];
        const float cosine = float_at(game, frame.at(0xCu));
        const float sine = local_8;
        const float dx = target_x - state->position[0u];
        const float dy = target_y - state->position[1u];
        // the offset to the target and the velocity, turned by the state's angle into side and ahead
        const float neg_sine = -sine;
        float side_offset = dx * cosine + dy * sine;
        const float ahead_offset = dx * neg_sine + dy * cosine;
        const float twice_side = side_offset + side_offset;
        const float distance = sqrt_or_zero(game, twice_side * twice_side + ahead_offset * ahead_offset);
        const float side_speed = cosine * velocity_x + sine * velocity_y;
        const float ahead_speed = neg_sine * velocity_x + cosine * velocity_y;

        // 0x0895AEA8: a hysteresis flag on the distance to the target.
        if (record->f77 == 0u) {
            if (5.0f < distance) record->f77 = 1u;
        } else if (distance < 1.0f) {
            record->f77 = 0u;
        }

        // 0x0895AF10: clamp the sideways offset.
        const float offset_limit = g_pose_offset_limit;
        if (offset_limit < side_offset) side_offset = offset_limit;
        else if (side_offset < -offset_limit) side_offset = -offset_limit;

        // 0x0895AF40: the sideways acceleration; the offset is left out when the angle was chosen again, and all of it
        // is zero past the stop.
        const float side_damping = float_at(game, kGain2 + 0x10u);
        const float damping = side_speed * side_damping;
        const float spring = side_offset * float_at(game, kGain1 + 0x10u);
        float pull;
        if (!pose_valid) pull = spring - damping;
        else pull = side_speed * (-side_damping);
        const float turning_part = turning * g_pose_turning_factor;
        float side_accel = past_stop != 0u ? 0.0f : pull - turning_part;
        {
            const float total_per_mass = (float_at(game, frame.at(0x10u)) + float_at(game, frame.at(0x14u))) / car->mass;
            if (u8_at(game, kTable + 0x22u) != 0u) {
                const float limit = total_per_mass * g_pose_limit_22;
                if (limit < side_accel) side_accel = limit;
                else if (side_accel < -limit) side_accel = -limit;
            }
            // 0x0895AFD8: the ahead offset, clamped to its own limit.
            const float reach = g_pose_reach;
            const float side_turn = side_accel * state->side_axis.z;
            const float next_side_speed = side_speed + side_accel * kRate;
            float clamped_ahead;
            float turn_accel = side_turn + 0.0f;
            if (reach < ahead_offset) {
                clamped_ahead = reach;
            } else if (ahead_offset < -reach) {
                clamped_ahead = -reach;
            } else {
                clamped_ahead = ahead_offset;
            }
            // 0x0895B01C: the acceleration ahead.
            float ahead_accel = float_at(game, kGain1 + 0xCu) * clamped_ahead - ahead_speed * float_at(game, kGain2 + 0xCu);
            if (pose_valid) ahead_accel = 0.0f;
            if (past_stop != 0u) ahead_accel = 0.0f;
            const float power = ahead_accel * ahead_speed;
            if (0.0f < power) {
                if (u8_at(game, kTable + 0x20u) != 0u) {
                    const float limit = total_per_mass * g_pose_limit_20;
                    if (limit < ahead_accel) ahead_accel = limit;
                    else if (ahead_accel < -limit) ahead_accel = -limit;
                }
            } else if (u8_at(game, kTable + 0x21u) != 0u) {
                const float limit = total_per_mass * g_pose_limit_21;
                if (limit < ahead_accel) ahead_accel = limit;
                else if (ahead_accel < -limit) ahead_accel = -limit;
            }
            // 0x0895B0C8: integrate the velocity and its turning and vertical parts.
            const float next_ahead_speed = ahead_speed + ahead_accel * kRate;
            const float next_velocity_x = next_side_speed * float_at(game, frame.at(0xCu)) - local_8 * next_ahead_speed;
            state->velocity.velocity[0u] = next_velocity_x;
            turn_accel = turn_accel + ahead_accel * state->forward_axis.z;
            state->velocity.velocity[1u] = next_ahead_speed * float_at(game, frame.at(0xCu)) + next_side_speed * local_8;
            if (turn_accel <= 0.0f) {
                state->velocity.velocity[2u] += turn_accel * kRate;
            }
            state->speed = next_ahead_speed;
            state->lateral_speed = next_side_speed;
        }
    }

    // 0x0895B144: the height block of the second sample goes to the state, then the wheels.
    const float height = float_at(game, frame.at(kPoseA + 0x20u));
    if (pose_valid && state->engine_stopped != 0u) {
        state->velocity.velocity[0u] = 0.0f;
        state->velocity.velocity[1u] = 0.0f;
        state->body_yaw_rate = 0.0f;
    }
    const Ptr<Object_0893EB08> wheels = address_of(car->vehicle_state);
    state->f6B4 = height;
    state->lateral_acceleration = float_at(game, frame.at(kPoseA + 0x24u));
    state->f6A4 = height * car->mass;
    state->yaw_torque = float_at(game, frame.at(kPoseA + 0x28u));
    const u32 shown = u16_at(game, frame.at(kPoseA + 0x30u));
    if (func_0895BBC4(game, wheels) != 0u || func_0893EB40(game, wheels) != 0u ||
        state->f5F9 != 1u) {
        // 0x0895B1C0: the gear comes from the block's own speed.
        state->rpm_limit = shown;
        update_smoothed_engine_speed(game, object, 1u);
        const float angular_speed = state->f594 * kPiOver30;
        state->engine_speed = angular_speed;
        state->rpm_limit = static_cast<u32>(trunc_word(angular_speed * 60.0f / kTwoPi));
    } else {
        // 0x0895B214: the gear comes from the wheels' own table.
        const u32 slot = wheels + 4u * state->gear;
        float angular_speed = state->speed * float_at(game, slot + 0x80u);
        state->engine_speed = angular_speed;
        const float minimum = static_cast<float>(car->engine.fCE) * kPiOver30;
        if (angular_speed < minimum) {
            angular_speed = minimum;
            state->engine_speed = angular_speed;
        }
        state->rpm_limit = static_cast<u32>(trunc_word(angular_speed * 60.0f / kTwoPi));
        update_smoothed_engine_speed(game, object, 0u);
    }

    // 0x0895B294: the pitch, the two vertical speeds and the four wheel records.
    update_smoothed_gauge(game, object, state->throttle_input);
    const s32 wanted_byte = static_cast<s32>(static_cast<s8>((u8_at(game, frame.at(0x5Au)))));
    const float offset = state->offset_position;
    float offset_speed = state->offset_velocity;
    offset_speed = offset_speed + (((static_cast<float>(wanted_byte) * 0.015625f - offset) * 200.0f - offset_speed * 20.0f) * kRate);
    state->offset_velocity = offset_speed;
    state->offset_position = offset + offset_speed * kRate;
    put_float(game, frame.at(0x20u), static_cast<float>(static_cast<s32>(static_cast<s16>((u16_at(game, frame.at(kPoseA + 0x2Cu)))))) * kGravity);
    put_float(game, frame.at(0x24u), static_cast<float>(static_cast<s32>(static_cast<s16>((u16_at(game, frame.at(kPoseA + 0x2Eu)))))) * kGravity);
    const float quarter_load = car->mass * float_at(game, frame.at(kPoseA + 0x24u)) * 0.5f * 0.5f;
    for (u32 i = 0; i < 4u; ++i) {
        const u32 wheel = get_indexed_state_member(game, object, i);
        const u32 slot = frame.at(0x20u) + ((i >> 1) << 2);
        Ptr<Object_0895A2F8_wheel>(wheel)->f8C = 0u;
        Ptr<Object_0895A2F8_wheel>(wheel)->f80 = quarter_load;
        Ptr<Object_0895A2F8_wheel>(wheel)->f88 = float_at(game, slot) * 0.5f;
        if (pose_valid) Ptr<Object_0895A2F8_wheel>(wheel)->f53 = 0u;
    }
}

} // namespace gt::game
