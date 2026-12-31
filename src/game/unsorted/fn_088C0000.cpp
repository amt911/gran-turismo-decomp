// Functions from 088C0000 on, in address order.
#include "gt/globals/08CE3.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// One step of the direction light toward `target` {x, y, ..., passed word at +0x18}. `self` holds the scene (+0), parameters (+4),
// car (+8), input object (+0x1C), gate (+0x18) and state record (+0x24, countdown bytes +0x6D..+0x6F, phase bytes +0xF/+0x10).
GT_FUNCTION(0x088C0738u, update_direction_light, Void, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Object_088C0738_1> target)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    const Ptr<Object_088BB57C> state = self->state;
    const float small_bearing = float_of(0x3EB2B8C2u);  // 0.34906584
    const float half_bearing = float_of(0x3F490FDBu);   // 0.7853982
    {
        const Ptr<Object_088BC000_result> car = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
        if (car->mode != 2 && car->fE == 0u) {
            state->f6F = 0u;
            state->f6D = 0u;
            state->distance_count = 0u;
            return;
        }
    }
    const u32 phase = state->phase;
    if (phase == 3u || phase == 4u) {
        state->f6F = 0u;
        state->f6D = 0u;
        state->distance_count = 0u;
        return;
    }

    // The bearing of the target from the car, then how many of the four wheels are not raised.
    const float turn = compute_arctangent2(game, -target->x, target->f4);
    local_8 = turn;
    const float bearing = get_angle_difference(game, &local_8, address_of(self->f2C->f10));
    const float bearing_abs = std::fabs(bearing);
    u32 grounded = 4u;
    const Ptr<Object_088BC000_result> wheels = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    for (u32 wheel = 0u; wheel < 4u; ++wheel) {
        if (wheels->wheels[wheel].fED != 0u) --grounded;
    }

    // Common end: one tick off +0x6F, from a counter of 60 on keep it alive, then hand the light (-1: none) to the input object.
    const auto finish = [&](u32 light, u32 flag, u32 counter) {
        const u32 tick = state->f6F;
        if (tick != 0u) state->f6F = tick - 1u;
        if ((counter & 0xFFu) >= 0x3Cu) {
            const u32 scene_now = func_088B1A0C(game, self->f0);
            if (!((scene_now - 2u) < 2u) && 0.0f < state->level_threshold) {
                const Ptr<Object_088BBED4> input = self->f1C;
                if (call_virtual(game, input, 0x18u, {input, 6u}).v0 != 0u) {
                    const u32 block = frame.at(0x10u);
                    put(game, block, 5u);
                    put(game, block + 8u, 6u);
                    put(game, block + 4u, 0u);
                    const u32 element_count = self->f4.index;
                    const Ptr<Object_08865F04_2> element_table = self->f4.data_table;
                    put(game, block + 0xCu, state->index);
                    const Ptr<float> element = get_entry_data(game, element_table, element_count);
                    const float element_value = *element;
                    put_float(game, block + 0x14u, 0.0f);
                    put_float(game, block + 0x10u, element_value);
                    put_float(game, frame.at(0x40u), 0.0f);
                    put_float(game, frame.at(0x3Cu), 0.0f);
                    put_float(game, frame.at(0x38u), 0.0f);
                    put_float(game, frame.at(0x44u), 1.0f);
                    put_float(game, frame.at(0x4Cu), 0.0f);
                    put_float(game, frame.at(0x48u), 0.0f);
                    const u32 outer = call_virtual(game, input, 0x1Cu, {input}).v0;
                    call_virtual(game, outer, 8u, {outer, input, block});
                    const Ptr<Object_088BC000_result> car_now = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
                    const float offset_y = float_at(game, frame.at(0x38u)) - car_now->x;
                    const float offset_z = float_at(game, frame.at(0x3Cu)) - car_now->y;
                    const float distance = psp_mul(offset_y, offset_y) + psp_mul(offset_z, offset_z);
                    const float first = compute_arctangent2(game, -float_at(game, frame.at(0x44u)), float_at(game, frame.at(0x48u)));
                    const Ptr<Object_088BC000_result> car_second = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
                    local_4 = first;
                    const float second = compute_arctangent2(game, -car_second->f1C, car_second->f20);
                    local_0 = second;
                    const float difference = get_angle_difference(game, &local_4, &local_0);
                    const Ptr<CarRecord> parameters = self->f4.car_record;
                    float angle = parameters->max_steering_angle;
                    if (angle <= 0.0f) angle = half_bearing;
                    const float span = parameters->wheel_base;
                    const float share = span / compute_cosine(game, angle);
                    const float shaped = compute_sine(game, difference);
                    const Ptr<Object_088BC000_result> car_last = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
                    const float remaining = 1.0f - shaped;
                    const float speed = car_last->speed;
                    const float squared = psp_mul(speed, speed);
                    const float margin = psp_mul(squared, 0.08f);
                    const float reached = psp_mul(share, remaining) + 4.0f;
                    const float limit = reached + margin;
                    if (distance <= 4.0f) {
                        state->f6F = 0u;
                    } else if (distance <= psp_mul(limit, limit)) {
                        float ticks = psp_mul(squared, 0.005f);
                        ticks += 1.0f;
                        ticks = psp_mul(ticks, 60.0f);
                        const float two_power_31 = float_of(0x4F000000u);
                        u32 count = truncated_word(ticks);
                        if (two_power_31 <= ticks) count = truncated_word(ticks - two_power_31) | 0x80000000u;
                        state->f6F = count;
                    }
                }
            }
        }
        if (light == 0xFFFFFFFFu) return;
        const Ptr<Object_088BBED4> input = self->f1C;
        const u32 handler = call_virtual(game, input, 0x24u, {input, light}).v0;
        select_entry_by_index(game, handler, flag, self);
    };

    // Scenes 2 and 3 reset the countdown and end with no light.
    const u32 scene = func_088B1A0C(game, self->f0);
    if ((scene - 2u) < 2u) {
        state->distance_count = 0u;
        state->f6D = 0u;
        finish(0xFFFFFFFFu, 0u, 0u);
        return;
    }
    // Countdown running: the counter at +0x6E advances (past 59 it wraps to 180).
    if (state->f6D != 0u) {
        const u32 current = state->distance_count;
        u32 counter = current;
        if (current != 0xFFu) {
            counter = (current + 1u) & 0xFFu;
            state->distance_count = counter;
            if (counter >= 0x3Cu) {
                counter = 0xFFFFFFB4u;
                state->distance_count = counter;
            }
        }
        u32 light = 0xFFFFFFFFu;
        if (grounded == 4u && !(small_bearing <= bearing_abs) && state->mode != 1u) {
            const u32 next_phase = state->phase;
            state->f6D = 0u;
            light = next_phase == 9u ? 2u : next_phase == 8u ? 1u : 6u;
        }
        finish(light, 0u, counter);
        return;
    }
    // No countdown: the light stays off unless the car is far from the target with a large bearing.
    state->distance_count = 0u;
    if (grounded != 0u) {
        if (signed_of(state->distance) < 0x3A98 || bearing_abs <= small_bearing) {
            finish(0xFFFFFFFFu, 0u, 0u);
            return;
        }
        const float y = target->f4;
        const float x = target->x;
        if (!(400.0f < psp_mul(x, x) + psp_mul(y, y))) {
            finish(0xFFFFFFFFu, 0u, 0u);
            return;
        }
    }
    // Two points from the input object decide `inside`; a near enough pass at the gate marks the target as passed.
    u32 inside = bearing < 0.0f ? 1u : 0u;
    const Ptr<Object_088BBED4> input = self->f1C;
    if (call_virtual(game, input, 0x18u, {input, 9u}).v0 != 0u && call_virtual(game, input, 0x18u, {input, 8u}).v0 != 0u) {
        const u32 block = frame.at(0x10u);
        put(game, block + 8u, 9u);
        put(game, block, 1u);
        put(game, block + 4u, 0u);
        const u32 element_count = self->f4.index;
        const Ptr<Object_08865F04_2> element_table = self->f4.data_table;
        put(game, block + 0xCu, state->index);
        const Ptr<float> element = get_entry_data(game, element_table, element_count);
        const float element_value = *element;
        put_float(game, block + 0x14u, 0.0f);
        put_float(game, block + 0x10u, element_value);
        put_float(game, frame.at(0x40u), 0.0f);
        put_float(game, frame.at(0x3Cu), 0.0f);
        put_float(game, frame.at(0x38u), 0.0f);
        const u32 outer = call_virtual(game, input, 0x1Cu, {input}).v0;
        call_virtual(game, outer, 8u, {outer, input, block});
        const Ptr<Object_088BC000_result> car_near = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
        const float near_y = float_at(game, frame.at(0x38u)) - car_near->x;
        const float near_z = float_at(game, frame.at(0x3Cu)) - car_near->y;
        put(game, block + 8u, 8u);
        const u32 outer_second = call_virtual(game, input, 0x1Cu, {input}).v0;
        call_virtual(game, outer_second, 8u, {outer_second, input, block});
        const Ptr<Object_088BC000_result> car_far = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
        const float far_z = float_at(game, frame.at(0x3Cu)) - car_far->y;
        const float far_y = float_at(game, frame.at(0x38u)) - car_far->x;
        const float near_distance = psp_mul(near_y, near_y) + psp_mul(near_z, near_z);
        const float far_distance = psp_mul(far_y, far_y) + psp_mul(far_z, far_z);
        inside = near_distance < far_distance ? 1u : 0u;
        const Ptr<Object_088BB664_1> gate = self->point;
        if (1.0f < gate->f8) {
            if (0.0f < psp_mul(near_y, far_y) + psp_mul(near_z, far_z)) target->is_facing = 1u;
        }
    }
    // The light only comes on past 45 degrees of bearing; the side picks 9 or 8.
    if (!(half_bearing < bearing_abs)) {
        finish(0xFFFFFFFFu, 0u, state->distance_count);
        return;
    }
    const u32 marker = inside != 0u ? 1u : 2u;
    state->f6D = marker;
    finish(marker == 1u ? 9u : 8u, 1u, state->distance_count);
}

// 0x088C10B0 (a0 = a wheel-like object: +8 is a settings block, +0x24 a state block; a1 = an output block: word +0xC
// and +0x10 cleared, the float answer at +8): 0x08B4A430(self, out, -a1[0], a1[4]) answers a float that 0x0893C60C
// (sp + 4, sp) turns into the stored value. With the state block's byte +0xF equal to 1 the settings' +0x6C4 picks a
// steering angle (0.1745, or 0.1745 - x*0.8727/8.3333 when it is below -8.3333, with the output word at +0xC = -1 or
// the settings pointer); otherwise the magnitude of the answer against 1.0472 and the byte +0xF == 2 select a branch
// that sets +0xC / +0x10 from the same value's sign. A non-zero counter at state +0x6C is decremented and returned;
// else 0x088C0DCC(self, 0, state[0x97] & 1, state[0x97] & 2) with the angle in f13 decides, and v0 = -0x4C.
GT_FUNCTION(0x088C10B0u, update_heading_error_state, Word, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Object_088C10B0_1> out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const Ptr<Object_088BB57C> state = self->state;
    const float input = out->input;
    const float other = out->f4;
    out->fC = 0u;
    out->f10 = 0u;
    const float accumulated = compute_arctangent2(game, -input, other);
    local_4 = accumulated;
    local_0 = self->f4.scale_object->angle;
    const float answer_3 = get_angle_difference(game, &local_4, &local_0);
    out->answer = answer_3;
    const float magnitude = std::fabs(answer_3);
    const Ptr<Object_088BC000_result> settings = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    const u32 mode = state->mode;
    const float measured = settings->speed;
    const float kHigh = std::bit_cast<float>(0x3F860A92u);
    const float kLow = std::bit_cast<float>(0x3E32B8C2u);
    float angle;
    if (mode == 1u) {
        // v0 = -1 is set in the delay slot at 0x088C1144 and stays through the whole branch.
        if (0.0f <= measured) {
            angle = kLow;
            out->fC = 0xFFFFFFFFu;
        } else if (!(std::bit_cast<float>(0xC1055556u) < measured)) {
            angle = kHigh;  // mtc1 at 0x088C115C runs before the likely branch
            out->fC = 0xFFFFFFFFu;
        } else {
            angle = kLow - hot::psp_mul(measured, std::bit_cast<float>(0x3F5F66F3u)) / std::bit_cast<float>(0x41055556u);
            out->fC = 0xFFFFFFFFu;
        }
    } else {
        angle = kHigh;  // mtc1 at 0x088C11A8
        if (!(magnitude < kHigh) && mode != 2u) {
            if (std::bit_cast<float>(0x3F0E38E4u) < measured) {
                out->f10 = 1u;
            } else {
                out->fC = 0xFFFFFFFFu;
            }
        } else if (!(std::bit_cast<float>(0xBF0E38E4u) < measured)) {
            out->f10 = 1u;
        } else {
            out->fC = 1u;  // the delay slot of the next test, always
            if (!(0.0f <= measured) && u8_at(game, self->f4.scale_object + 0x5F9u) == 0u) out->f10 = 1u;
        }
    }
    const u32 counter = state->counter;
    if (counter != 0u) {
        state->counter = counter - 1u;
        return counter - 1u;
    }
    const u32 bits = state->f97;
    const u32 answer_2 = classify_state_by_mode(game, self, 0u, bits & 1u, bits & 2u, magnitude, angle);
    const u32 previous = state->mode;
    if (answer_2 != previous) {
        state->counter = 0xFFFFFFB4u;  // the asm's v0 = -0x4C, stored as a byte
        state->mode = answer_2;
    }
    return 0xFFFFFFB4u;
}

GT_FUNCTION(0x088C12A8u, func_088C12A8, Word, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Object_088C10B0_1> out)) {
    return update_heading_error_state(game, self, out);
}

// 0x088C12B0.
GT_FUNCTION(0x088C12B0u, update_target_speed, Word, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Object_088C12B0_1> arg, u32 flags, float factor_in, float blend)) {
    const u32 mode = flags & 0xFFu;
    GT_FRAME(0x70u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);

    const Ptr<Object_088BC9A8> part = address_of(self->f4);
    const Ptr<Object_088BB57C> record = self->state;
    const Ptr<Object_088BB664_1> params = self->point;

    float base = 0.0f;
    float target = 0.0f;
    u32 follow_up = 0u;
    u32 action = 0u;
    u32 counter = 0u;

    if (arg->fC == 1u) {
        // ---- the long body ----
        if (arg->f10 == 1u) record->f2C = float_of(0x3DB851ECu);
        const u32 state = record->phase;
        record->f14 = 0u;  // runs for every state

        // The byte at +0xF of the record selects the follow-up block: the states other than 3 and 4 may there replace the base
        // by one of the record's own factors; states 3 and 4 keep the base as their block left it.
        bool from_1458 = false;

        if (state == 4u) {
            // base and target 6.944, action 3
            base = float_of(0x40DE38E4u);
            target = base;
            follow_up = record->mode;
            action = 3u;
            record->f14 = 1u;
        } else if (state == 3u) {
            const Ptr<Object_088BBED4> object = self->f1C;
            const float length = call_pointer(game, object->method_table->f14, {object}).f0;
            const Ptr<float> entry = get_entry_data(game, self->f4.data_table, self->f4.index);
            float position = *entry;
            if (position < hot::psp_mul(length, float_of(0x3F000000u))) position = position + length;
            const u32 answered =
                call_pointer(game, object->method_table->f3C, {object, address_of(local_8)}).v0;
            if (answered == 0u) {
                bits(local_8) = 0u;
                bits(local_10) = 0u;
                bits(local_C) = 0u;
            } else {
                call_pointer(game, object->method_table->f34, {object, address_of(local_C)});
                call_pointer(game, object->method_table->f38, {object, address_of(local_10)});
            }
            const float limit = local_C;
            if (position < limit) {
                base = record->base_value;
                action = record->action;
                target = record->target_value;
                follow_up = record->mode;
            } else {
                const float blended = hot::psp_mul(local_10, float_of(0x3F19999Au)) +
                                      hot::psp_mul(limit, float_of(0x3ECCCCCDu));
                if (position < blended) {
                    base = record->base_value;
                    action = record->action;
                    target = record->target_value;
                    follow_up = record->mode;
                } else if (!(position < local_8)) {
                    base = record->base_value;
                    target = record->target_value;
                    action = record->action;
                    follow_up = record->mode;
                } else {
                    // action 1, unless the record's own factor is smaller
                    const float global_term = g_speed_control_global_term;
                    const float margin = params->margin;
                    base = margin + global_term;
                    record->f14 = 1u;
                    action = 1u;
                    if (record->base_value < base) {
                        base = record->base_value;
                        action = record->action;
                        record->f14 = 0u;
                    }
                    target = record->target_value;
                    const float sum = global_term + margin;
                    if (target >= sum) target = sum;
                    follow_up = record->mode;
                }
            }
        } else {
            // ---- neither state 3 nor 4 ----
            from_1458 = true;
            const s32 index_51 = record->entry_index;
            base = record->base_value;
            target = record->target_value;
            action = record->action;
            if (index_51 != -1 && s16(record->level_count) < 0x78 && mode == 0u) {
                const Ptr<Object_088C12B0_engine> engine = func_088B29FC(game, self->f0, static_cast<u32>(index_51));
                float speed = 0.0f;
                if (engine != 0u) speed = engine->fC->f6C4;
                float limit;
                if (record->state_kind == 0) {
                    limit = (float_of(0x3F000000u) < arg->ratio) ? speed - float_of(0x4031C71Du)
                                                                         : speed - float_of(0x3FB1C71Du);
                } else {
                    limit = speed - float_of(0x40B1C71Du);
                }
                if (limit < float_of(0x41055556u)) limit = float_of(0x41055556u);
                action = 4u;
                if (limit < target) target = limit;
            }
            follow_up = record->mode;
        }

        // ---- the byte at +0xF of the record picks the follow-up ----
        bool direct = false;
        if ((follow_up & 0xFFu) == 2u) {
            if (from_1458) {
                // the only path that replaces the base here
                base = (std::fabs(float(arg->f8)) < float_of(0x3FB2B8C2u)) ? float_of(0x415E38E4u)
                                                                             : float_of(0x40B1C71Du);
            }
            direct = true;
        } else if (record->distance_count >= 0x3Cu) {
            // clamped, then the same call as for a byte of 2
            if (float_of(0x41B1C71Du) < base) base = float_of(0x41B1C71Du);
            direct = true;
        }

        if (direct) {
            // skips the counter clamp
            update_speed_control_inputs(game, self, base, float_of(0xBF000000u));
            record->f16 = 0u;
        } else {
            // ---- one case for each action ----
            switch (action) {
            case 0u: {
                    record->level = 1.0f;
                    record->f16 = 0u;
                    GT_LOCAL(Object_088C50B8, scratch, 0x14u);
                    func_088C50B8(game, &scratch, self->f1C, record->phase);
                    const u32 count = scratch.count;
                    const u32 index = record->index;
                    const u32 slot = (index != 0u) ? (index - 1u) : (count - 1u);
                    const Ptr<Object_088C12B0_found> found = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), slot);
                    if (found->f0 == 0u) {
                        // the byte at +0x95 is replaced only by a positive next byte
                        const s32 following = found->following;
                        if (following > 0) record->follow_count = static_cast<u32>(following);
                    }
                    counter = record->f16;
                    break;
                }
            case 1u:
            case 2u: {
                    const float distance = std::fabs(float(arg->f8));
                    const float range = params->range;
                    bool proceed = false;
                    float proximity = 0.0f;
                    if (distance < range) {
                        proximity = (range - distance) / range;
                        proceed = !(proximity <= 0.0f) && record->index != 0u && !(target <= base) &&
                                  arg->f18 == 0u;
                    }
                    if (!proceed) {
                        target = base;
                    } else {
                        // the two neighbouring entries of the table of the object at +0x1C
                        GT_LOCAL(Object_088C50B8, scratch, 0x14u);
                        func_088C50B8(game, &scratch, self->f1C, record->phase);
                        const u32 count = scratch.count;
                        const u32 index = record->index;
                        const u32 picked = ((count ^ index) == 0u) ? 0u : index;
                        const u32 first = skip_marked_records_forward(game, &scratch.count, picked);
                        const Ptr<Object_088C12B0_first_slot> first_slot = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), first);
                        float end = first_slot->end;
                        const u32 back = record->index - 1u;
                        const u32 wrapped = (static_cast<s32>(back) < 0) ? (back + count) : back;
                        const u32 second = skip_marked_records_backward(game, &scratch.count, wrapped);
                        const Ptr<Object_088C12B0_second_slot> second_slot = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), second);
                        const float start = second_slot->start;
                        if (end < start) {
                            const Ptr<Object_088BBED4> object = self->f1C;
                            end = end + call_pointer(game, object->method_table->f14, {object}).f0;
                        }
                        bool boost = false;
                        if (!(end <= start)) {
                            const Ptr<float> at = get_entry_data(game, self->f4.data_table, self->f4.index);
                            boost = !(*at < start);
                        }
                        if (!boost) {
                            target = base;
                        } else {
                            const Ptr<float> at = get_entry_data(game, self->f4.data_table, self->f4.index);
                            const float fraction = (*at - start) / (end - start);
                            float weight;
                            if (float_of(0x3F800000u) < fraction) {
                                weight = float_of(0x3E99999Au) / float_of(0x3E99999Au);  // 0.3 / 0.3
                            } else if (fraction < float_of(0x3F333333u)) {
                                weight = 0.0f;
                            } else {
                                weight = (fraction - float_of(0x3F333333u)) / float_of(0x3E99999Au);
                            }
                            target = base + hot::psp_mul(hot::psp_mul(weight, proximity), target - base);
                        }
                    }

                    // ---- the speed blend ----
                    const Ptr<Object_088C12B0_entry_v2> entry = get_entry_data(game, self->f4.data_table, self->f4.index);
                    const u32 extra = arg->f18;
                    if (entry->f54 != 0u) {
                        if (extra != 0u) target = hot::psp_mul(target, float_of(0x3F733333u));
                    } else if (static_cast<s32>(record->f16) < static_cast<s32>(params->threshold) ||
                               extra != 0u) {  // a set +0x18 word takes the scaling, never the addition
                        if (extra != 0u) target = hot::psp_mul(target, float_of(0x3F733333u));
                    } else {
                        target = target + params->target_offset;
                        if (params->f4C != 0u) {
                            const float travel = std::fabs(float(arg->f8));
                            const float limit = params->range;
                            if (travel < limit) {
                                target = target + hot::psp_mul(params->travel_gain, limit - travel) / limit;
                            }
                        }
                    }
                    const float gain = target - base;

                    if (!(gain <= 0.0f) && params->high_flag != 0u) {
                        // ---- the wheel-slip correction ----
                        const Ptr<Object_088C12B0_engine_v2> engine = func_088B29FC(game, self->f0, self->f4.index);
                        const u32 first_wheel = ((engine->f3FC ^ 1u) != 0u ? 1u : 0u) << 1;
                        const Ptr<Object_088BC000_result> table = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
                        const Ptr<Object_088C12B0_wheel0> wheel0 = address_of(table->wheels[first_wheel]);
                        const Ptr<Object_088C12B0_wheel0> wheel1 = address_of(table->wheels[first_wheel + 1u]);
                        const float product0 = hot::psp_mul(wheel0->f58, wheel0->f68);
                        const float product1 = hot::psp_mul(wheel1->f58, wheel1->f68);
                        const float spin0 = std::fabs(float(table->wheels[first_wheel].f74));
                        const float spin1 = std::fabs(float(table->wheels[first_wheel + 1u].f74));
                        float slip0 = 0.0f;
                        float slip1 = 0.0f;
                        if (0.0f < product0) slip0 = spin0 / product0;
                        if (0.0f < product1) slip1 = spin1 / product1;
                        const Ptr<Object_088BB4B8_1> body = self->settings;
                        const float slip = hot::psp_mul(slip0 + slip1, float_of(0xBF000000u)) + 1.0f;
                        if (slip < body->f258) {
                            const u32 steps = params->high_flag - 1u;
                            const float curve = evaluate_curve_by_bisection(game, address_of(body->f240), static_cast<float>(steps) / 100.0f);
                            const float threshold = body->f258;
                            const float raised = curve + hot::psp_mul(slip / threshold, hot::psp_mul(curve - 1.0f, float_of(0xC0000000u)));
                            const float share = hot::psp_mul(curve, raised);
                            target = base + hot::psp_mul(gain, share);
                        }
                    }
                    update_speed_control_inputs(game, self, target, float_of(0xBF000000u));

                    if (u8(record->state_kind) != 0u) {
                        counter = record->f16 + 1u;
                    } else {
                        // four wheel entries: the byte at +0x96 comes from the table's value against their average
                        float total = 0.0f;
                        u32 index = 0u;
                        u32 offset = 0x70u;
                        do {
                            const Ptr<Object_088C12B0_node> node = self->f4.scale_object + offset;
                            const u32 value =
                                get_slot_by_row_and_column(game, self->f4.car_record, index, node->column);
                            index += 1u;
                            offset += 0x118u;
                            total = total + float_at(game, value);
                        } while (index != 4u);
                        const Ptr<Object_088BC000_result> table = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
                        float ratio = table->f720 / hot::psp_mul(total, float_of(0x3E800000u));  // 0.25
                        if (ratio < 0.0f) ratio = -ratio;
                        if (float_of(0x3F666666u) < ratio) record->state_kind = 5u;
                        else if (float_of(0x3F000000u) < ratio) record->state_kind = (action == 1u) ? 4u : 3u;
                        counter = record->f16 + 1u;
                    }
                    record->f16 = counter;
                    break;
                }
            case 3u: {
                    update_speed_control_inputs(game, self, target, float_of(0xC0000000u));
                    record->f16 = 0u;
                    counter = 0u;
                    break;
                }
            case 4u: {
                    update_speed_control_inputs(game, self, target, float_of(0xBF800000u));
                    counter = record->f16 + 1u;
                    record->f16 = counter;
                    break;
                }
            default:
                // any other action only keeps the counter
                counter = record->f16;
                break;
            }
            // ---- the counter clamp ----
            if ((counter & 0xFFFFu) >= 0x1771u) record->f16 = 0x1770u;
        }

        record->level = hot::psp_mul(record->level, factor_in);

        if (params->high_flag != 0u) {
            const u32 steps = params->high_flag - 1u;
            record->curve_value = evaluate_curve_by_bisection(game, address_of(self->settings->f24C), static_cast<float>(steps) / 100.0f);
        }
        // ---- five gates, then the "extend" block ----
        bool extend = false;
        if (record->mode == 0u && record->f6D == 0u &&
            record->blend == 0.0f && u8(record->state_kind) != 0u &&
            ((record->phase - 3u) & 0xFFu) >= 2u) {
            extend = true;
        }
        if (extend) {
            const u32 result = get_value_capped_at_100(game, self);
            // the result is converted as unsigned
            float limit = float_of(0x41200000u);  // 10.0
            if (result != 0u) {
                limit = hot::psp_mul(hot::psp_mul(static_cast<float>(result), float_of(0x3C23D70Au)), float_of(0x41200000u)) +
                        float_of(0x41200000u);
            }
            const u32 selector = record->action;
            if (selector == 2u) {
                const float held = record->margin_b;
                if (!(float_of(0x40A00000u) <= held)) {
                    const s32 bound = gt::trunc_word(limit + hot::psp_mul(held, float_of(0x41F00000u)));
                    if (!(static_cast<s32>(record->f4B) < bound)) {
                        const u32 current_state = record->phase;
                        if (current_state == 1u) select_entry_by_index(game, 6u, 0u, self);
                        else if (current_state == 6u) select_entry_by_index(game, 2u, 0u, self);
                    }
                }
            } else if (selector == 1u) {
                const float held = record->margin_a;
                if (held < float_of(0x40A00000u)) {
                    const s32 bound = gt::trunc_word(limit + hot::psp_mul(held, float_of(0x41F00000u)));
                    if (!(static_cast<s32>(record->f4A) < bound)) {
                        const u32 current_state = record->phase;
                        if (current_state == 2u) select_entry_by_index(game, 6u, 0u, self);
                        else if (current_state == 6u) select_entry_by_index(game, 1u, 0u, self);
                    }
                }
            }
        }

        {
            const s32 divided = static_cast<s32>(record->distance) / 3;
            const u32 result = find_position_of_id(game, self->f4.data_table, self->f4.index);
            const u32 threshold = (result + 1u) * 100u + 0x1388u;
            if (static_cast<s32>(threshold) < divided) update_level_and_select_entry(game, self, mode);
        }
    } else {
        // ---- the short path (a word of -1 at +0xC also sets +0x3A of the record) ----
        if (arg->fC == 0xFFFFFFFFu) {
            record->f3A = 1u;
            record->level = 1.0f;
        } else {
            record->level = 0.0f;
        }
        if (arg->f10 == 0u) record->f2C = 0.0f;
        else record->f2C = 1.0f;
        record->f16 = 0u;
    }

    // ---- blend the two factors, then the rate damping ----
    if (!(blend <= 0.0f)) {
        if (self->f4.scale_object->flags >= 2u) {
            const float over = blend - 1.0f;
            float keep = 1.0f - hot::psp_mul(over, params->keep_factor);
            if (keep < 0.0f) keep = 0.0f;
            record->level = hot::psp_mul(keep, record->level);
            const float rise = hot::psp_mul(over, params->rise_factor) + record->f2C;
            record->f2C = rise;
            if (1.0f < rise) record->f2C = 1.0f;
        }
    }

    // ---- the timer / recovery states ----
    const u32 timer_state = record->fA5;
    if (timer_state == 5u) {
        const u32 value = record->fA7;
        const bool instant = (value ^ 0xFFu) < 1u;
        float rate = float_of(0x41B1C71Du);  // 22.22
        if (!instant) rate = hot::psp_mul(static_cast<float>(value), float_of(0x3E8E38E4u));
        float scale = 1.0f;
        const u32 held = record->countdown;
        if (held != 0u) {
            if (!instant) {
                record->countdown = held - 1u;
            } else {
                const Ptr<Object_088BC000_result> body = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
                rate = body->speed - float_of(0x3E8E38E4u);
                if (held < 0x1Eu) scale = hot::psp_mul(static_cast<float>(held), float_of(0x3D08AB7Cu));
                record->countdown = held - 1u;
            }
        }
        const float answered = compute_distance_fade(game, part, 0u, rate);
        const float bounded = hot::psp_mul(scale, answered);
        if (bounded < record->level) record->level = bounded;
    } else if (timer_state == 6u || record->f6F != 0u) {
        update_record_fade_levels(game, self, 0.0f);
    }

    // ---- only two kinds of caller continue, and only with the block free ----
    const u32 kind = func_088B1A0C(game, self->f0);
    if (!(kind - 2u < 2u)) {
        return 0u;
    }
    const Ptr<CarRecord> block = self->f4.car_record;
    if (block->vehicle_state.drivetrain_type != 0u) {
        return block;
    }
    if (arg->f1C == 0u || arg->fC != 1u) {
        const u32 cleared = record->state_flags & ~0x100u;
        record->state_flags = cleared;
        return cleared;
    }

    // ---- bit 8 of the halfword at +2 of the record tracks the stability test ----
    const u32 tag = record->state_flags;
    const Ptr<Object_088BC000_result> body = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    bool flag = ((tag >> 8) & 1u) != 0u;
    float least = body->wheels[2u].f3C;
    const float other = body->wheels[3u].f3C;
    if (!(least < other)) least = other;
    local_4 = body->f704;
    local_0 = body->f6D8;
    const float measured = get_angle_difference(game, &local_4, &local_0);
    const float magnitude = std::fabs(measured);

    const bool guard = (float_of(0xBECCCCCDu) <= least) || (magnitude <= float_of(0x3E32B8C2u));
    float factor = record->level;  // the running value of the field
    if (!guard || flag) {
        // ---- the damping ----
        const Ptr<Object_088BC000_result> rate_body = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
        const float wheel_rate = rate_body->wheel_rate;
        const float push = hot::psp_mul(wheel_rate, rate_body->push_factor);
        bool damp = false;
        if (least < float_of(0xBD4CCCCDu)) damp = true;
        else if (float_of(0x3E860A92u) <= magnitude) damp = true;
        else {
            // a `push` that is not negative clears the flag
            damp = push < 0.0f;
            if (!damp) flag = false;
        }
        if (damp) {
            if (least < float_of(0xBECCCCCDu)) {
                factor = factor - (float_of(0xBECCCCCDu) - least);
                record->level = factor;
            }
            // the average of the two sensor values, damped by the first threshold
            const Ptr<Object_088BC000_result> body2 = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
            const float average =
                std::fabs(hot::psp_mul(body2->wheels[2u].f24 + body2->wheels[3u].f24, float_of(0x3F000000u)));
            if (float_of(0x3E32B8C2u) < average) {
                factor = factor - (average - float_of(0x3E32B8C2u)) / float_of(0x3DB2B8C2u);
                record->level = factor;
            }
            const float turn = body2->push_factor;
            const float signed_push = hot::psp_mul(turn, body2->wheel_rate);
            flag = true;
            if (signed_push < 0.0f) {
                float size = turn;
                if (size < 0.0f) size = -size;
                const float excess = size - float_of(0x3DB2B8C2u);
                flag = true;
                if (excess > 0.0f) {
                    factor = factor - excess / float_of(0x3E32B8C2u);
                    record->level = factor;
                }
            }
        }
    }

    // ---- clamp the value into [0, 1] ----
    if (1.0f < factor) {
        factor = 1.0f;
        record->level = 1.0f;
    }
    if (factor < 0.0f) record->level = 0.0f;
    u32 updated = record->state_flags;
    if (flag) updated |= 0x100u;
    else updated &= ~0x100u;
    record->state_flags = updated;
    return updated;
}

// Forwards with the third argument cut to a byte.
GT_FUNCTION(0x088C22C0u, func_088C22C0, Word, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Object_088C12B0_1> arg, u32 value, float first, float second)) {
    const u32 low_byte = value & 0xFFu;
    return update_target_speed(game, self, arg, low_byte, first, second);
}

// func_08837498 with other constants:
GT_FUNCTION(0x088C2A94u, func_088C2A94, Void, (Game &game, Ptr<u32>, Ptr<Object_088BBA00_1> a1)) {
    refresh_target_point_record(game, a1);
}

// The per-frame state machine of a track/camera object: self+4 holds two words and self+0x24 the state
// object (its +2 halfword is the flag word, +0xA5 the state). The state picks one of the ten handlers,
// which run the object's virtuals (slots 0x14 / 0x48 / 0x4C) and the 088BF978 callback; everything ends
// by clearing flag bits 4 and 6, storing the state back and returning the new flags.
GT_FUNCTION(0x088C2A9Cu, update_state_machine_2, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_088BB57C> state = self->state;
    const Ptr<Object_088BC000_result> holder = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    const u32 entry_state = state->fA5;
    const auto finish = [&](u32 flags, u32 value) {
        flags &= 0xFFAFu;
        state->state_flags = flags;
        state->fA5 = value;
    };
    u32 object;
    u32 new_state = entry_state;
    if (holder->fE == 0u) {
        const u32 initial = state->state_flags;
        if ((initial & 4u) == 0u) {
            finish(initial & ~8u, 0u);
            return;
        }
        object = self->f1C;
    } else {
        object = self->f1C;
    }
    // 08AC2DC4: object's virtual at +0x14 gives the height; the two 088DF13C lookups (word(a0+0xC) and
    // word(a0+0x10), since the original's s0 is a0 + 4) give the coordinates that the wrap test may
    // push by that height.
    const GuestResult level = call_virtual(game, object, 0x14u, {object});
    const float height = level.f0;
    const Ptr<Object_08865F04_2> first = self->f4.data_table;
    const u32 second = self->f4.index;
    const Ptr<float> first_point = get_entry_data(game, first, second);
    float first_coord = *first_point;
    const Ptr<Object_088C2A9C_second_point> second_point = get_entry_data(game, self->f4.data_table, self->f4.index);
    float second_coord = second_point->second_coord;
    const float half = height * 0.5f;
    if (first_coord < half) first_coord += height;
    if (second_coord < half) second_coord += height;
    const u32 flags = state->state_flags;
    // 08C2B24: with bit 0x40 set and bit 8 clear, bit 0x80 picks between state 6 (and 0x52 = 0x78, the
    // same code as case 6 below) and pre-setting 0x94 so case 7 closes with state 7.
    if ((flags & 0x40u) != 0u && (flags & 8u) == 0u) {
        if ((flags & 0x80u) != 0u) {
            state->countdown = 0x78u;
            finish(flags, 6u);
            return;
        }
        state->f94 = 1u;
        finish(flags, 7u);
        return;
    }
    if (new_state >= 10u) {
        finish(flags, new_state);
        return;
    }
    // The jump table at 0x08C89E24 for states 0..9.
    switch (new_state) {
    case 0u:
    case 1u: {
        // 08B94: the flag block, then either 088BF978(3, 1, self) or the 0xA7 flag.
        if ((flags & 0x10u) == 0u) {
            if (state->fA7 == 0u) {
                finish(flags, 1u);
                return;
            }
            state->countdown = 0x78u;
            finish(flags, 5u);
            return;
        }
        u32 value = 2u;
        // movz s0, v0, v1 sits in the jal's delay slot: it runs before the callee, with v0 = 4.
        if ((flags & 0x20u) == 0u) value = 4u;
        select_entry_by_index(game, 3u, 1u, self);
        finish(state->state_flags, value);
        return;
    }
    case 2u: {
        // CBE4: with flag 0x20, the object's virtuals at +0x48 (range) and +0x4C (height) gate it.
        if ((flags & 0x20u) == 0u) {
            finish(flags, 4u);
            return;
        }
        const GuestResult range = call_virtual(game, object, 0x48u, {object});
        if (static_cast<s32>(range.v0) <= 0) {
            finish(state->state_flags, 4u);
            return;
        }
        const GuestResult level_result =
            call_virtual(game, object, 0x4Cu, {object, static_cast<u32>(state->fA6)});
        const float adjusted = level_result.f0 - 25.0f;  // 0x41C8
        if (!(second_coord < adjusted) || !(adjusted <= first_coord)) {
            finish(state->state_flags, 2u);
            return;
        }
        const float limit = self->f4.scale_object->limit;
        if (float_of(0x41DE38E4u) <= limit) {
            finish(state->state_flags, 4u);
            return;
        }
        select_entry_by_index(game, 4u, 1u, self);
        finish(state->state_flags, 3u);
        return;
    }
    case 3u: {
        // C88: the height virtual at +0x4C (v0 = the slot, v1 = the table); a small result takes
        // 088BF978(3, 1, self).
        const GuestResult level_result =
            call_virtual(game, object, 0x4Cu, {object, static_cast<u32>(state->fA6)});
        const float value = level_result.f0;
        if (value <= second_coord || first_coord < value) {  // both branches reach 08C2CCC
            if (value + 0.5f <= first_coord) {
                select_entry_by_index(game, 3u, 1u, self);
                finish(state->state_flags, 4u);
                return;
            }
            finish(state->state_flags, 3u);
            return;
        }
        state->f94 = 1u;
        finish(state->state_flags, 9u);
        return;
    }
    case 4u:
        finish(flags, 4u);
        return;
    case 5u:
        if (state->fA7 != 0u) {
            finish(flags, 5u);
            return;
        }
        state->countdown = 0u;
        finish(flags, 1u);
        return;
    case 6u:
        if ((flags & 8u) == 0u) {
            finish(flags, 6u);
            return;
        }
        state->f94 = 1u;
        finish(flags, 8u);
        return;
    case 7u:
    case 8u: {
        // D28: clear bits 3 and 6 unless 0x94 is set.
        if (state->f94 != 0u) {
            finish(flags, new_state);
            return;
        }
        const u32 cleared = flags & ~8u & ~0x40u;
        state->state_flags = cleared;
        finish(cleared, 1u);
        return;
    }
    case 9u: {
        // D50: clear bit 3, then the same 088BF978(3, 1, self) path as 08C2CCC.
        if (state->f94 != 0u) {
            finish(flags, 9u);
            return;
        }
        const u32 cleared = flags & ~8u;
        state->state_flags = cleared;
        select_entry_by_index(game, 3u, 1u, self);
        finish(state->state_flags, 4u);
        return;
    }
    default:
        // States >= 10 (and anything the table does not name) close the frame as they are.
        finish(state->state_flags, new_state);
        return;
    }
}

GT_FUNCTION(0x088C2E18u, func_088C2E18, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    update_state_machine_2(game, self);
}

// Class_08CC3288_update_driving_entry(this, other): unless the byte (other[2]->[3]) says kind 4 (v0 = other[2], v1 = 4): func_088C2E18(other); when other[9]->[2] > 0 also
// step_entry_selection(other); then update_driving_control(other) when the byte other[9]->[0x94] is 0, else step_driving_record_and_steer(other); the tail call update_level_and_timer(other) ends it.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the byte being 4 (the `beq` lands on the epilogue with v0 = other[2], v1 = 4; its
// delay slot only restores ra).
GT_FUNCTION(0x088C3088u, Class_08CC3288_update_driving_entry, Word, (Game &game, Ptr<u32>, Ptr<Object_088BBA00_1> other)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088BC000_result> pointer = pointer_cast<Object_088BC000_result>(other->f4.scale_object);
        if (static_cast<s8>(u8(pointer->mode)) == 4) {
            return pointer;
        }
        func_088C2E18(game, other);
        if (static_cast<s32>(other->state->distance) > 0) (void)step_entry_selection(game, other);
        if (other->state->f94 == 0u) {
            update_driving_control(game, other);
        } else {
            step_driving_record_and_steer(game, other);
        }
    }
    return update_level_and_timer(game, other);
}

// Returns how far along the path `obj` has reached and writes to `out`, when it is set, the total minus that. With the path,
// the list, the geometry, the world, the parameter block and its two pointers all set, the total is block->f6C4. When one of
// the path bytes fF / f6D / fA5 is set, the result is world->f1360. Otherwise it starts at path->f18: for kinds 3 and 4 a
// walk over the path's stretches finds a position and the result is the smaller of the two; for other kinds the ends of the
// stretch before the selected one are used to add a part of path->f1C - path->f18. Zero when any pointer is missing.
GT_FUNCTION(0x088C3118u, Class_08CC3288_compute_path_progress_and_remaining, Float, (Game &game, Ptr<u32>, Ptr<Object_088C3118_1> obj, Ptr<float> out)) {
    GT_FRAME(0x60u);
    const Ptr<Object_088BC9A8> params = address_of(obj->params);
    const Ptr<Object_088C3118_path> path = obj->path;
    const u32 list = obj->list;
    const Ptr<Object_088BB664_1> geometry = obj->geometry;
    float reached = 0.0f;
    float total = 0.0f;
    bool usable = path != 0u && list != 0u && geometry != 0u;
    Ptr<Object_088C3118_world> world = 0u;
    Ptr<Object_088BC31C_scale_object> block = 0u;
    if (usable) {
        world = pointer_cast<Object_088C3118_world>(obj->params.car_record);
        usable = world != 0u;
    }
    if (usable) {
        block = params->scale_object;
        usable = block != 0u;
    }
    if (usable) {
        const Ptr<Object_08865F04_2> entries = params->data_table;
        usable = entries != 0u;
    }
    if (usable) {
        total = block->limit;
        u32 flag = path->fF;
        bool plain = flag != 0u;
        if (!plain) {
            flag = path->f6D;
            if (flag != 0u) {
                plain = true;
            } else {
                flag = path->fA5;
                plain = flag != 0u;
            }
        }
        if (plain) {
            reached = world->reached;
        } else {
            const u32 kind = path->kind;
            reached = path->reached;
            const bool walk = ((kind - 3u) & 0xFFu) < 2u;
            GT_LOCAL(Object_088C50B8, scratch, 0u);
            if (walk) {
                func_088C50B8(game, &scratch, list, path->f10);
                u32 selector = path->selector;
                if ((scratch.count ^ selector) == 0u) selector = 0u;
                const u32 cursor = skip_marked_records_forward(game, &scratch.count, selector);
                const Ptr<Object_088C3118_first> first = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), cursor);
                const float first_value = first->f4;
                const float first_delta = first_value - params->scale_object->x_coordinate;
                const Ptr<Object_088C3118_again> again = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), cursor);
                const float second_value = again->f8;
                const float first_squared = hot::psp_mul(first_delta, first_delta);
                const float second_delta = second_value - params->scale_object->z_coordinate;
                float left = sqrt_or_zero(game, first_squared + hot::psp_mul(second_delta, second_delta));
                const float end = path->end;
                float found;
                if (!(0.0f < left)) {
                    found = end;
                } else {
                    const float zero = 0.0f;
                    float mark = end;
                    const float spacing = std::bit_cast<float>(0x4031C71Du);
                    for (;;) {
                        const Ptr<Object_088BD288> holder = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), cursor);
                        const float next_mark = mark + spacing;
                        const Ptr<Object_088984E4> owner = obj->owner;
                        const Ptr<Object_088BB4B8_1> density_record = obj->density_record;
                        const u32 code = func_088B1A0C(game, owner);
                        const u32 mode = code == 2u ? 1u : (code == 3u ? 2u : 0u);
                        const float scale = compute_braking_distance(game, holder, params, geometry, density_record, mode, next_mark, mark);
                        const u32 item = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), cursor);
                        const float length = scale_by_percent_adjustment(game, item, scale);
                        if (length < left) {
                            left = left - length;
                            const bool more = zero < left;
                            mark = next_mark;
                            if (more) continue;
                            found = end;
                            break;
                        }
                        found = next_mark;
                        if (0.0f < length) found = mark + hot::psp_mul(left, spacing) / length;
                        break;
                    }
                }
                reached = path->reached;
                if (!(reached < found)) reached = found;
            } else if (reached < path->end) {
                func_088C50B8(game, &scratch, list, path->f10);
                const u32 count = scratch.count;
                u32 selector = path->selector;
                if ((count ^ selector) == 0u) selector = 0u;
                const u32 cursor = skip_marked_records_forward(game, &scratch.count, selector);
                const Ptr<Object_088C3118_first_v2> first = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), cursor);
                const u32 selected = path->selector;
                float upper = first->f14;
                const u32 previous_index = selected - 1u;
                const bool negative = signed_of(previous_index) < 0;
                const u32 from_end = count + previous_index;
                const u32 wrapped = skip_marked_records_backward(game, &scratch.count, negative ? from_end : previous_index);
                const Ptr<Object_088C3118_last> last = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), wrapped);
                const float lower = last->lower;
                if (upper < lower) {
                    const float wrap_length = call_virtual(game, list, 0x14u, {list}).f0;
                    upper = upper + wrap_length;
                }
                bool adjust = !(upper <= lower);
                if (adjust) {
                    const Ptr<float> entry = get_entry_data(game, params->data_table, params->index);
                    if (*entry < lower) adjust = false;
                }
                if (adjust) {
                    const Ptr<float> entry = get_entry_data(game, params->data_table, params->index);
                    const float span = upper - lower;
                    const float one = 1.0f;
                    const float offset = *entry - lower;
                    float above = std::bit_cast<float>(0x3E99999Au);
                    const float ratio = offset / span;
                    float weight = 0.0f;
                    bool scale = true;
                    if (!(one < ratio)) {
                        const float seven_tenths = std::bit_cast<float>(0x3F333333u);
                        if (ratio < seven_tenths) scale = false;
                        else above = ratio - seven_tenths;
                    }
                    // from 0 at seven tenths of the stretch to 1 at its end
                    if (scale) weight = above / std::bit_cast<float>(0x3E99999Au);
                    const float range = path->end - path->reached;
                    reached = reached + hot::psp_mul(weight, range);
                }
            }
        }
    } else {
        total = reached;
    }
    if (out != 0u) *out = total - reached;
    return reached;
}

// update_cars_ahead_count(state): +0x24's byte +0x50 = how many cars precede this one in the chain (func_088B29FC from
// +0x10, next car's byte +0x51, up to func_088B16D4 steps); its counter +0xA2 counts up to 255 (reset while
// byte +0xA1 is -1).
GT_FUNCTION(0x088C36E4u, update_cars_ahead_count, Void, (Game &game, Ptr<Object_088BBB98> self)) {
    const Ptr<Object_088984E4> race = self->race;
    const Ptr<Object_088C38AC_2> car = self->car;
    u32 key = self->car_id;
    u32 ahead = 0u;
    {
        GT_FRAME(0x20u);
        const auto steps = static_cast<s32>(func_088B16D4(game, race));
        for (s32 i = 0; i < steps; ++i) {
            const Ptr<Object_088C36E4_found> found = func_088B29FC(game, race, key);
            if (found == 0u) continue;
            key = static_cast<u32>(static_cast<s32>(static_cast<s8>(found->f28->f51)));
            if (key == 0xFFFFFFFFu) break;
            ++ahead;
        }
    }
    car->cars_ahead_count = static_cast<u8>(ahead);
    if (car->other_car_id == -1) {
        car->fA2 = 0u;
    } else if (const u32 count = car->fA2; count != 255u) {
        car->fA2 = static_cast<u8>(count + 1u);
    }
}

// reset_tracking_state(this): resets this->ptr24's tracking state (ids to 0xFF, distances to 1000.0f,
// counters cleared).
GT_FUNCTION(0x088C37C0u, reset_tracking_state, Void, (Game &game, Ptr<Object_088C37C0> self)) {
    const Ptr<Object_088C37C0_q> q = self->tracking_state;
    constexpr u32 kThousand = 0x447A0000u;  // 1000.0f
    q->fA1 = 0xFFu;
    q->f9C = kThousand;
    q->f44 = 0u;
    q->f48 = 0u;
    q->f4A = 0u;
    q->f4B = 0u;
    q->f50 = 0u;
    q->f51 = 0xFFu;
    q->f58 = kThousand;
    q->f5C = kThousand;
    q->f60 = kThousand;
    q->f98 = kThousand;
    q->fA0 = 0xFFu;
}

// get_distance_along_direction(a, b) -> |(b.x - a.x) * a.dx + (b.y - a.y) * a.dy|: b's distance along a's direction
// (positions at +0x10/+0x14 and direction at +0x1C/+0x20 of each ptr8).
GT_FUNCTION(0x088C3808u, get_distance_along_direction, Float, (Game &game, Ptr<Object_088BBB98> self, Ptr<Object_088BBB98> object)) {
    const Ptr<Object_088B476C_pointer> a = self->f8;
    const Ptr<Object_088B476C_pointer> b = object->f8;
    float dx = b->position_x - a->position_x;
    float dy = b->position_y - a->position_y;
    dy = dy * a->f20;
    dx = dx * a->f1C;
    float along = dx + dy;
    if (along < 0.0f) along = -along;
    return along;
}

// keep_nearest_along_direction(this, other): keeps the nearest — when get_distance_along_direction(this, other) is below
// this->ptr24's float at +0x98, stores it there and other's id byte (+0x10) at +0xA0.
GT_FUNCTION(0x088C3858u, keep_nearest_along_direction, Void, (Game &game, Ptr<Object_088BBB98> self, Ptr<Object_088BBB98> other)) {
    const Ptr<Object_088C38AC_2> best = self->car;
    GT_FRAME(0x10u);
    const float distance = get_distance_along_direction(game, self, other);
    if (distance < best->distance) {
        best->distance = distance;
        best->nearest_car_id = static_cast<u8>(other->car_id);
    }
}

// Leaf over two car-like records p and q: projects q - p on p's axes, takes the clearances between the boxes and either keeps
// the smallest in out +0x58/+0x5C/+0x60 with a byte at +0x4A/+0x4B, or raises out+0x44 (tag at +0x51 unless -1);
// quiet & 0xFF suppresses some of the raises.
GT_FUNCTION(0x088C3D5Cu, update_proximity_to_car, Void, (Game &game, Ptr<Object_088B7F74_1> p, Ptr<Object_088B7F74_1> q, u32 tag, u32 quiet, Ptr<Object_088C38AC_2> out)) {
    const bool silent = (quiet & 0xFFu) != 0u;
    const float dx = q->position.x_coordinate - p->position.x_coordinate;
    const float dy = q->position.y_coordinate - p->position.y_coordinate;
    const float dz = q->position.z_coordinate - p->position.z_coordinate;
    const float ax = p->position.fC.first_corner[0u].head;
    const float ay = p->position.fC.first_corner[0u].f4;
    const float az = p->position.fC.x1;
    const float bx = p->position.fC.y1;
    const float by = p->position.fC.x2;
    const float bz = p->position.fC.y2;
    const float along = dx * ax + dy * ay + dz * az;
    const float side = dx * bx + dy * by + dz * bz;
    float along_gap;
    if (0.0f < along) along_gap = along - (p->position.fC.x3 + float_at(game, q + 0x58u));
    else along_gap = -along - (float_at(game, p + 0x58u) + q->position.fC.x3);
    float side_gap;
    if (0.0f < side) side_gap = side - (float_at(game, p + 0x54u) + float_at(game, q + 0x60u));
    else side_gap = -side - (float_at(game, p + 0x60u) + float_at(game, q + 0x54u));
    const float closing = bx * (float_at(game, q + 0x64u) - float_at(game, p + 0x64u)) +
                          by * (float_at(game, q + 0x68u) - float_at(game, p + 0x68u)) +
                          bz * (float_at(game, q + 0x6Cu) - float_at(game, p + 0x6Cu));
    float predicted_gap = side_gap;
    if (-0.1f < along_gap) {
        if (0.0f < side) {
            if (closing < 0.0f) predicted_gap = side_gap + closing;
        } else if (0.0f < closing) {
            predicted_gap = side_gap + closing * -0.1f;
        }
    }
    if (predicted_gap < 0.3f && -0.1f < along_gap) {
        const u32 slot = 0.0f < along ? 0x58u : 0x5Cu;
        if (!(along_gap < float_at(game, out + slot))) return;
        put_float(game, out + slot, along_gap);
        u32 value = 0u;
        if (side_gap < 0.0f) {
            const u32 depth = truncated_word(side_gap * -100.0f);
            value = 0xFAu;
            if (depth < 0xFBu) value = depth & 0xFFu;
        }
        put8(game, out + (slot == 0x58u ? 0x4Au : 0x4Bu), value);
        return;
    }
    if (side < 0.0f) return;
    if (0.2f < along_gap) return;
    if (side_gap < out->side_gap) out->side_gap = side_gap;
    const auto raise = [&](float limit) {
        if (!(out->f44 < limit)) return;
        if (tag != 0xFFFFFFFFu) out->tag = tag;
        out->f44 = limit;
    };
    float limit = 0.0f;
    if (side_gap < 0.5f && along < 0.5f) {
        limit = 1.0f;
        if (-0.5f < along) {
            if (!silent) raise(limit);
            return;
        }
    }
    if (0.0f < closing) {
        if (side_gap < 0.5f) limit = 0.08f;
        else if (side_gap < 4.0f) limit = 0.02f;
        raise(limit);
        return;
    }
    float gap = side_gap;
    if (gap < 0.05f) gap = 0.05f;
    const float speed = -closing;
    const float time = gap / speed;
    if (5.0f < time) {
        limit = 0.1f;
        if (!(gap < 0.5f)) {
            limit = 0.05f;
            if (!(gap < 4.0f)) limit = 0.0f;
        }
    } else {
        limit = 1.0f;
        if (!(time < 1.0f) && !(5.55f < speed)) limit = 0.5f;
    }
    if (!silent) raise(limit);
}

} // namespace gt::game
