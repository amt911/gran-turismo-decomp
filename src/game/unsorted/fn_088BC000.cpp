// Functions from 088BC000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088BC0BCu, func_088BC0BC, Word, (Game &game, Ptr<Object_088BBA00_1> self, float target)) {
    return approach_target_value(game, self, target);
}

// Samples the curve of `self` for (mode, lane) from t in steps of 0.5 (at most 10 more samples) until the point has moved away from the first one,
// writes the first point to `output` (if not null) and returns compute_arctangent2 of the direction.
GT_FUNCTION(0x088BC0C4u, get_curve_point_and_heading, Float, (Game &game, Ptr<Object_088BBED4> self, u32 mode, u32 lane, Ptr<Vector3> output, float start)) {
    GT_FRAME(0xA0u);
    const SavedAndReloaded saved(game, frame, {{31u, 0x70u}, {19u, 0x6Cu}, {18u, 0x68u}, {17u, 0x64u}, {16u, 0x60u}});
    const SavedFloats floats(game, frame, 0x80u, 6u);
    put(game, frame.at(0xCu), lane);
    put(game, frame.at(4u), mode == 4u ? 2u : 0u);
    put(game, frame.at(8u), mode);
    put_float(game, frame.at(0x10u), start);
    put(game, frame.at(0u), 1u);
    put(game, frame.at(0x14u), 0u);
    const u32 curve = call_virtual(game, self, 0x1Cu, {self, mode, lane, output}, {start}).v0;
    call_virtual(game, curve, 8u, {curve, self, frame.at(0u), output}, {start});
    const float first_x = float_at(game, frame.at(0x28u));
    const float first_y = float_at(game, frame.at(0x2Cu));
    const float first_z = float_at(game, frame.at(0x30u));
    float t = start + 0.5f;
    float dx = start;
    float dy = 0.0f;
    for (u32 samples = 10u;;) {
        put_float(game, frame.at(0x10u), t);
        if (samples == 10u) {
            call_virtual(game, curve, 8u, {curve, self, frame.at(0u), output}, {dx});
        } else {
            call_virtual(game, curve, 8u, {curve, self, frame.at(0u), output}, {dx, dy});
        }
        samples -= 1u;
        dx = float_at(game, frame.at(0x28u)) - first_x;
        dy = float_at(game, frame.at(0x2Cu)) - first_y;
        if (std::bit_cast<float>(0x3D23D70Bu) <= psp_mul(dx, dx) + psp_mul(dy, dy)) break;
        if (samples == 0u) break;
        t += 0.5f;
    }
    if (output != 0u) {
        output->z = first_z;
        output->x = first_x;
        output->y = first_y;
    }
    return compute_arctangent2(game, -dx, dy);
}

// A float from the state record at word(self+0x24): state 3/9 gives 5.0; state 4 with +0x14 set compares word(self+8)+0x6C4
// with 5.6666; modes +0x0F/+0x6D tail-call 0x088BB704/0x088BB780 with that float and object=self+0x18; otherwise the +0x08
// countdown and +0x0E kind add a bonus, and a nonzero +0x52 byte accepted by 0x088B1A18 adds byte * 0.33333f.
GT_FUNCTION(0x088BC31Cu, get_state_dependent_value, Float, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088BC9A8> relative = address_of(self->f4);
    const Ptr<Object_088BB664_1> object = self->point;
    const Ptr<Object_088BB57C> record = self->state;
    const u32 state = record->fA5;
    if (state == 3u || state == 9u) {
        return float_of(0x40A00000u);
    }
    if (state == 4u && record->f14 != 0u) {
        const Ptr<Object_088BC31C_scale_object> scale_object = relative->scale_object;
        const float limit = scale_object->limit;
        return limit < float_of(0x41055556u) ? float_of(0x40A00000u) : float_of(0x41200000u);
    }
    const u32 mode = record->mode;
    if (mode != 0u) {
        if (mode == 1u) {
            return float_of(0x41200000u);
        }
        const s32 flag = object->state_flag;
        const Ptr<Object_088BC31C_scale_object> scale_object = relative->scale_object;
        frame.close();
        return flag != 0 ? evaluate_ramp(game, object, scale_object->limit)
                         : evaluate_clamped_ramp(game, object, scale_object->limit);
    }
    if (record->f6D != 0u) {
        const s32 flag = object->state_flag;
        const Ptr<Object_088BC31C_scale_object> scale_object = relative->scale_object;
        frame.close();
        return flag != 0 ? evaluate_ramp(game, object, scale_object->limit)
                         : evaluate_clamped_ramp(game, object, scale_object->limit);
    }
    const s32 flag = object->state_flag;
    const Ptr<Object_088BC31C_scale_object> scale_object = relative->scale_object;
    float result = flag != 0 ? evaluate_ramp(game, object, scale_object->limit)
                             : evaluate_clamped_ramp(game, object, scale_object->limit);
    const s32 gate = signed_of(record->distance);
    const s32 remaining = gate < 0x7531 ? (gate > 0 ? gate : 0) : 0x7530;
    if (record->fE == 0u) {
        if (remaining > 0) {
            const s32 value = 5000 - remaining / 3;
            if (value > 0) result = result + (static_cast<float>(value) * 200.0f) / float_of(0x459C4000u);
        }
    } else {
        if (remaining > 0) {
            const s32 value = 2000 - remaining / 3;
            if (value > 0) result = result + (static_cast<float>(value) * 40.0f) / float_of(0x44FA0000u);
        }
    }
    const u32 amount = record->countdown;
    if (amount == 0u) {
        return result;
    }
    const u32 accepted = func_088B1A18(game, self->f0);
    if (accepted != 0u) {
        return result;
    }
    const u32 bonus = record->countdown;  // read again after the call
    return result + static_cast<float>(bonus) * float_of(0x3EAAD65Cu);
}

GT_FUNCTION(0x088BC56Cu, func_088BC56C, Float, (Game &game, Ptr<Object_088BBA00_1> self)) {
    return get_state_dependent_value(game, self);
}

// 0x088BC9A8 (inner = an object; v0 = 1 when both distances are under their thresholds, f0 = the last threshold):
// squares the three floats at +0x6F4.. and the three at +0x6CC.. of the object at inner + 4, takes the first sum's square
// root (0x08B49D7C) and answers 1 only when the second sum is below 0x3B9E0653 and that root below 0x3D567750.
GT_FUNCTION(0x088BC9A8u, are_vector_magnitudes_small, Word, (Game &game, Ptr<Object_088BC9A8> inner)) {
    const Ptr<Object_088BC31C_scale_object> object = inner->scale_object;
    GT_FRAME(0x20u);
    const float x = object->vector_x, y = object->vector_y;
    const float z = object->vector_z;
    const float a = object->second_x, b = object->second_y;
    const float c = object->second_z;
    const float second = hot::psp_mul(a, a) + hot::psp_mul(b, b) + hot::psp_mul(c, c);
    const float squared_magnitude = hot::psp_mul(y, y) + hot::psp_mul(x, x) + hot::psp_mul(z, z);
    const float answer_2 = sqrt_or_zero(game, squared_magnitude);
    u32 answer = 1u;
    const float answer_3 = std::bit_cast<float>(0x3B9E0653u);
    if (answer_3 <= second) {
        answer = 0u;
    } else {
        const float answer_4 = std::bit_cast<float>(0x3D567750u);
        if (answer_4 <= answer_2) answer = 0u;
    }
    return answer;
}

// Turns a distance into a 0..1 fade: the incoming float is offset by 0x3E0E38E4 and, when the bias at +0x57C plus
// the scale at +0x580 is positive, divided by a factor read from the table at object + 0 and indexed by the +0x5F8
// byte; the limit at +0x6C4 (negated when that byte is clear) and the base at +0x6AC feed it. The answer is clamped
// to 0..1, and the output pointer (when given) gets the leftover over 0x3FB1C71D, divided by 0x4031C71D and clamped.
GT_FUNCTION(0x088BCB80u, compute_distance_fade, Float, (Game &game, Ptr<Object_088BC9A8> object, Ptr<float> output, float distance)) {
    const Ptr<Object_088BC31C_scale_object> block = object->scale_object;
    const float one = std::bit_cast<float>(0x3F800000u);
    const float zero = 0.0f;
    const float reference = std::bit_cast<float>(0x3FB1C71Du);
    const float offset_distance = distance + std::bit_cast<float>(0x3E0E38E4u);
    float value = offset_distance;
    const u32 flags = block->flags;
    float limit = block->limit;
    if (flags == 0u) limit = -limit;
    const float scale = block->scale;
    const float bias = block->bias + scale;
    float fade = one;
    if (!(bias <= zero)) {
        const float base = block->base;
        const float factor = object->car_record->vehicle_state.gear_speeds[flags];
        value = limit - value;
        fade = (base + hot::psp_mul(scale, factor)) / hot::psp_mul(bias, factor) - value / reference;
        if (one < fade) fade = one;
        else if (fade < zero) fade = zero;
        if (output != 0u) {
            value = value - reference;
            if (value < zero) {
                *output = zero;
            } else {
                value = value / std::bit_cast<float>(0x4031C71Du);
                *output = value;
                if (one < value) *output = one;
            }
        }
    }
    return fade;
}

// 0x088BCC9C (a0 = object): a float in [0, 1] moves toward the object's target by a step that depends on how far a position
// counter *(state + 8) is from 601. `count` = 1 + the value find_position_of_id(a0[3], a0[4]) returns, and the step is that count.
// state = *(a0 + 0x24): its byte +0x3B is the direction flag, its float +0x28 the value written back.
//  * -(state[2]) < 601 (state[2] positive and large): the value moves by -0.002 * count + 0.625 plus
//    -2 * (a1[0x58E] - a1[0x2A6]) / a1[0x23C], clamped to [0, 1] (a1 = *(a0 + 4)).
//  * otherwise the flag picks the direction: flag 0 and a1[0x58E] below 3 * *(a0[1]) / 4 raise the value by
//    a1[0x4F4] * (-0.2 * count + 5) and set the flag; a set flag with a1[0x58E] below 15 * *(a0[1]) / 16 keeps it and does the
//    same; otherwise the value falls by a1[0x4F4] * (-0.4 * count + 10) and the flag is cleared. Both clamp to [0, 1].
// v0 leaves this function as the original's: 1 on the flag path taken from the unset flag, 0 on the flag path taken from the set
// one, and *(a0 + 8) on the position path.
GT_FUNCTION(0x088BCC9Cu, update_position_based_ratio, Void, (Game &game, Ptr<Object_088BBA00_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088BB57C> state = object->state;
    const u32 inside = state->distance;  // loaded in the jal's delay slot, so before the call
    const u32 count = find_position_of_id(game, object->f4.data_table, object->f4.index) + 1u;
    const float step = static_cast<float>(static_cast<s32>(count));
    if (static_cast<s32>(0u - inside) < 0x259) {
        const Ptr<CarRecord> first = object->f4.car_record;
        const Ptr<Object_088BC000_result> other = pointer_cast<Object_088BC000_result>(object->f4.scale_object);
        const float span = static_cast<float>(other->position - static_cast<s32>(first->vehicle_state.rpm_offsets[0u]));
        const float total = static_cast<float>(first->engine.limit);
        const float value = (hot::psp_mul(step, -0.002f) + 0.625f) + hot::psp_mul(span / total, -2.0f);
        state->level = value;
        if (1.0f < value) {
            state->level = 1.0f;
        } else if (value < 0.0f) {
            state->level = 0.0f;
        }
        return;
    }
    const Ptr<CarRecord> first = object->f4.car_record;
    const float weight = float_at(game, object->f4.scale_object + 0x4F4u);
    const s32 level = s16_at(game, object->f4.scale_object + 0x58Eu);
    const u32 units = first->vehicle_state.rpm_offsets[0u];
    bool raise;
    if (state->f3B == 0u) {
        raise = level < (static_cast<s32>(units * 3u) >> 2);
        if (raise) state->f3B = 1u;
    } else {
        const s32 product = static_cast<s32>(units * 15u);
        const s32 rounded = (product < 0 ? product + 0xF : product) >> 4;
        raise = level < rounded;
        if (!raise) state->f3B = 0u;
    }
    const float value_at = state->level;
    if (raise) {
        const float value = value_at + hot::psp_mul(weight, hot::psp_mul(step, -0.2f) + 5.0f);
        state->level = value;
        if (1.0f < value) state->level = 1.0f;
    } else {
        const float value = value_at - hot::psp_mul(weight, hot::psp_mul(step, -0.4f) + 10.0f);
        state->level = value;
        if (value < 0.0f) state->level = 0.0f;
    }
}

GT_FUNCTION(0x088BCE94u, compute_speed_control_input, Float, (Game &game, Ptr<Object_088BBA00_1> follower, float speed)) {
    GT_FRAME(0x40u);
    const Ptr<Object_088BB57C> info = follower->state;
    GT_LOCAL(Object_088C50B8, iterator, 0u);
    func_088C50B8(game, &iterator, follower->f1C, info->phase);
    const u32 start = info->index;
    const u32 from = (iterator.count ^ start) == 0u ? 0u : start;
    const u32 next = skip_marked_records_forward(game, &iterator.count, from);
    const Ptr<Object_088BCE94_point> point = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), next);
    const Ptr<Object_088BC000_result> target = pointer_cast<Object_088BC000_result>(follower->f4.scale_object);
    const float dy = float_of(point->y) - float(target->y);
    const float dx = float_of(point->x) - float(target->x);
    float distance = sqrt_or_zero(game, dx * dx + dy * dy);
    const s32 level = static_cast<s8>(point->level);
    float scale = static_cast<float>(level) * 0.01f;
    scale = scale + 1.0f;
    const float scale_squared = scale * scale;
    if (1.0f < scale) distance = distance / scale_squared;
    const float two = func_088C4A30(game);
    const float reserve = static_cast<float>(info->boost_count);
    const float room = distance - two * reserve;
    float answer = 1.0f;
    if (!(room <= 0.0f)) {
        const float doubled = room + room;
        const float speed_squared = speed * speed;
        // The original loads the target again after the two float calls.
        const Ptr<Object_088BC000_result> current = pointer_cast<Object_088BC000_result>(follower->f4.scale_object);
        const float limit = float(current->speed);
        const Ptr<CarRecord> vehicle = follower->f4.car_record;
        float gain = float(vehicle->control_gain);
        float decel = (speed_squared - limit * limit) / doubled;
        gain = gain + gain;
        float first = gain * -decel;
        if (1.0f < first) first = 1.0f;
        else if (first < 0.0f) first = 0.0f;
        float shifted = float_of(current->f6B4) - decel;
        const float base = float_of(current->base);
        shifted = gain * shifted;
        shifted = shifted + 0.05f;
        shifted = shifted * 0.4f;
        float second = base + shifted;
        if (1.0f < second) second = 1.0f;
        else if (second < 0.0f) second = 0.0f;
        const float gap = first - second;
        if (0.35f < gap) answer = first;
        else if (gap < -0.35f) answer = first;
        else answer = second;
    }
    return answer;
}

// ---------------------------------------------------------------------------------------------------------------------------
// 0x088BDC24 (a0 = object, a1 = word, f12 = float stored for the callee, f13/f14 = a point, f15 = a limit): asks the object about
// the five ids of the table 0x08C89DE0, keeps the one whose point is nearest to (f13, f14), then settles the answer from
// the 9 / 8 / -1 fallbacks and a final distance check.
GT_FUNCTION(0x088BDC24u, choose_nearest_candidate_id, Word, (Game &game, Ptr<Object_088BBED4> self, u32 a1, float query_x, float px, float py, float limit)) {
    GT_FRAME(0xA0u);
    put(game, frame.at(4u), 1u);
    put(game, frame.at(0xCu), a1);
    put_float(game, frame.at(0x10u), query_x);
    put(game, frame.at(0u), 1u);
    put_float(game, frame.at(0x14u), 0.0f);
    float best = std::bit_cast<float>(0x7F7FFFFFu);
    float best_x = 0.0f;
    float best_y = 0.0f;
    s32 pick = -1;
    Ptr<u32> table = table_nearest_candidate_ids;
    do {
        const u32 id = *table;
        ++table;
        const u32 answer = call_virtual(game, self, 0x24u, {self, id}).v0;
        if (id != answer) continue;
        put(game, frame.at(8u), id);
        const u32 other = call_virtual(game, self, 0x1Cu, {self}).v0;
        if (call_virtual(game, other, 8u, {other, self, frame.at(0u)}).v0 == 0u) continue;
        const float dx = float_at(game, frame.at(0x28u)) - px;
        const float dy = float_at(game, frame.at(0x2Cu)) - py;
        const float distance = sqrt_or_zero(game, dx * dx + dy * dy);
        if (distance < best) {
            best = distance;
            best_x = float_at(game, frame.at(0x28u));
            best_y = float_at(game, frame.at(0x2Cu));
            pick = static_cast<s32>(id);
        }
    } while (table != data_nearest_candidate_table_end);
    if (pick == 9) {
        pick = static_cast<s32>(call_virtual(game, self, 0x24u, {self, 2u}).v0);
    } else if (pick == 8) {
        pick = static_cast<s32>(call_virtual(game, self, 0x24u, {self, 1u}).v0);
    }
    if (pick == -1) {
        pick = 6;
    } else if (best <= limit) {
        return static_cast<u32>(pick);
    }
    const u32 mode = call_virtual(game, self, 0x24u, {self, 3u}).v0;
    if (mode != 3u) {
        return static_cast<u32>(pick);
    }
    put(game, frame.at(8u), mode);
    const u32 other = call_virtual(game, self, 0x1Cu, {self}).v0;
    if (call_virtual(game, other, 8u, {other, self, frame.at(0u)}).v0 == 0u) {
        return static_cast<u32>(pick);
    }
    const float ex = float_at(game, frame.at(0x28u)) - px;
    const float ey = float_at(game, frame.at(0x2Cu)) - py;
    const float distance = sqrt_or_zero(game, ex * ex + ey * ey);
    if (!(limit < best - distance)) {
        return static_cast<u32>(pick);
    }
    if (distance < limit || 50.0f <= best) {
        return 3u;
    }
    const float along = ex * (best_x - px) + ey * (best_y - py);
    return (0.0f < along) ? 3u : static_cast<u32>(pick);
}

GT_FUNCTION(0x088BE834u, func_088BE834, Float, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Vector4> input, Ptr<float> out)) {
    return compute_steering_angle(game, self, input, out);
}

GT_FUNCTION(0x088BEC3Cu, compute_path_speed_limit, Float, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x50u);
    const Ptr<Object_088BC9A8> links = address_of(self->f4);  // +0 the vehicle, +4 the world, +8 / +0xC the world table and index
    const Ptr<Object_088BB57C> state = self->state;
    const Ptr<Object_088BB664_1> record = self->point;
    GT_LOCAL(Object_088C50B8, iterator, 0u);
    const u32 mode = state->phase;
    state->state_kind = 0u;
    if (mode == 4u) {
        return 1.0f;
    }
    const Ptr<Object_088BBED4> provider = self->f1C;
    func_088C50B8(game, &iterator, provider, mode);
    const u32 count = iterator.count;
    const float length = call_pointer(game, provider->method_table->f14, {provider}).f0;
    const Ptr<u32> entry = get_entry_data(game, links->data_table, links->index);
    const float along = float_of(*entry);
    const u32 index = state->index;
    u32 current = index;
    bool step = false;
    bool settled = false;  // the index was set back to 0
    if (index == 0u) {
        if (!(along <= length * 0.5f)) {
            state->index = count;
            step = true;
        }
    }
    if (!step) {
        const bool in_range = static_cast<s32>(current) < static_cast<s32>(count);
        if (!in_range) {
            current = index;
        } else {
            const Ptr<Object_088BEC3C_point> point = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), current);
            const float key = float_of(point->f14);
            if (!(along < key)) {
                state->index += 1u;
                step = true;
            } else {
                current = state->index;
            }
        }
        if (!step) {
            if (count == current) {
                if (!(length * 0.5f <= along)) {
                    state->index = 0u;
                    settled = true;
                    current = 0u;
                }
            }
            if (!settled) {
                if (current != 0u) {
                    const Ptr<Object_088BEC3C_point_v2> point = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), current - 1u);
                    const float key = float_of(point->f14);
                    if (key <= along) {
                        current = state->index;
                    } else {
                        state->index -= 1u;
                        step = true;
                    }
                }
            }
        }
    }
    if (step) {
        advance_target_speed_sequence(game, self);
        current = state->index;
    }
    u32 slot = current & 0xFFu;
    if (count == slot) slot = 0u;
    const u32 flag = state->kind;
    const float reach = float(state->target_value);
    const u32 point_index = skip_marked_records_forward(game, &iterator.count, slot);
    float blend = 1.0f;
    Ptr<Object_088BC31C_scale_object> world = links->scale_object;
    if (((state->action - 3u) & 0xFFu) < 2u) {
        state->state_kind = 2u;
    } else if (flag != 0u && reach < float(world->limit)) {
        const s32 kind = world->category;
        const float record_scale = float_of(record->record_scale);
        float factor = float_of(record->record_factor);
        if (kind == 0) factor = 1.0f;
        const Ptr<Object_088BB4B8_1> follower = self->settings;
        if (follower->fF != 0u && kind == 2 && state->fA5 == 0u) {
            factor = apply_random_variation(game, self, factor);
            world = links->scale_object;
        }
        const float scale = factor * record_scale;
        const float measure = float(world->limit);
        const Ptr<Object_088BD288> holder = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), point_index);
        const Ptr<Object_088BB4B8_1> ahead = self->settings;
        const u32 phase = func_088B1A0C(game, self->f0);
        u32 phase_mode = 1u;
        if (phase != 2u) phase_mode = (phase ^ 3u) != 0u ? 0u : 2u;
        float amount = compute_braking_distance(game, holder, links, record, ahead, phase_mode, measure, reach);
        world = links->scale_object;
        if (world->category != 2 && world->fE == 0u) amount = amount + float(world->limit);
        const u32 target = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), point_index);
        const float base_limit = scale_by_percent_adjustment(game, target, amount);
        float limit;  // how far from the point is still inside
        if (1.0f < scale) {
            limit = base_limit / scale;
        } else {
            limit = base_limit;
            if (float_of(record->record_factor) < 1.0f && self->settings->f1 != 0u) {
                limit = base_limit * (1.0f / (scale + scale) + 0.5f);
            }
        }
        world = links->scale_object;
        if (world->category == 2) {
            const float boost_step = func_088C4A30(game);
            const float boost_count = static_cast<float>(static_cast<s32>(state->boost_count));
            limit = limit + boost_step * boost_count;
            const bool to_percent = s16(state->level_count) != 0 ||
                                    float(state->level_threshold) <= 0.0f;
            if (!to_percent) {
                const s32 holder_index = state->entry_index;
                limit = limit + 10.0f;
                if (holder_index != -1) {
                    const Ptr<Object_088BEC3C_holder> other = func_088B29FC(game, self->f0, static_cast<u32>(holder_index));
                    if (other != 0u) {
                        const Ptr<Object_088BEC3C_inner> inner = other->inner;
                        if (!(float_of(inner->f44) <= 0.0f)) limit = limit + 8.0f;
                    }
                }
            } else {
                const u32 flags = state->behavior_flags;
                if ((flags & 3u) == 0u && (flags & 0x3Eu) != 0u) {
                    const u32 percent = get_value_capped_at_100(game, self);
                    if (percent != 0u) limit = limit * compute_percent_reduction_factor(game, self, percent);
                }
            }
        }
        // squared distance in the x-z plane from the world position to the point
        const Ptr<Object_088BEC3C_p1> point_for_x = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), point_index);
        const float point_x = float_of(point_for_x->x);
        world = links->scale_object;
        const float dx = point_x - float(world->x_coordinate);
        const Ptr<Object_088BEC3C_p2> point_for_z = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), point_index);
        world = links->scale_object;
        const float point_z = float_of(point_for_z->z);
        const float dx_squared = dx * dx;
        const float limit_squared = limit * limit;
        const float dz = point_z - float(world->z_coordinate);
        const float distance_squared = dx_squared + dz * dz;
        if (!(limit_squared < distance_squared)) {
            state->action = state->action != 0u ? 4u : 3u;
            state->state_kind = 2u;
        } else {
            float near_range = 25.0f;
            float margin = 0.0f;
            if (scale < 1.0f) {
                margin = base_limit / scale - limit;
                if (margin < 0.0f) margin = 0.0f;
                else near_range = margin + 25.0f;
            }
            const float distance = sqrt_or_zero(game, distance_squared);
            const float excess = distance - limit;
            if (excess < near_range) state->state_kind = 1u;
            if (0.0f < margin && excess < margin) blend = excess / margin;
            else blend = 1.0f;
        }
    }
    float result = blend;
    if (state->phase != 3u) {
        const float multiplier = float_of(record->multiplier);
        if (!(multiplier < 1.0f)) {
            result = blend * multiplier;
        } else {
            // the multiplier and 1, as a weighted mean
            world = links->scale_object;
            const float one_weight = float(world->scale);
            const float multiplier_weight = float(world->bias);
            const float total_weight = multiplier_weight + one_weight;
            if (total_weight == 0.0f) {
                result = blend * multiplier;
            } else {
                const float mean = (one_weight + multiplier * multiplier_weight) / total_weight;
                result = blend * mean;
            }
        }
    }
    return result;
}

GT_FUNCTION(0x088BF3BCu, apply_lateral_offset, Void, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Vector3> key, Ptr<Object_088BC574_2> position)) {
    GT_FRAME(0x50u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(Object_088BF1FC_4, local_8, 8u);
    GT_LOCAL(Object_088BF1FC_4, local_10, 0x10u);
    auto byte_at = [&](Ptr<u8> address) { return u32(*address); };
    float sum = 0.0f;
    Ptr<Object_088BB4B8_1> params = self->settings;
    const Ptr<Object_088BB57C> state = self->state;
    if ((byte_at(address_of(params->flags)) & 1u) != 0u) {
        probe_offset_away_from_point(game, self, byte_at(address_of(state->phase)), byte_at(address_of(state->index)), key, &local_8, sum);
        const float blend = state->blend;
        if (!(blend == sum)) {
            probe_offset_away_from_point(game, self, byte_at(address_of(state->selected_index)), byte_at(address_of(state->index)), key, &local_10, sum);
            const float x0 = local_8.x_component;
            const float y0 = local_8.y_component;
            const float x1 = local_10.x_component;
            const float y1 = local_10.y_component;
            const float weight = state->blend;
            local_8.x_component = x0 + hot::psp_mul(x1 - x0, weight);
            local_8.y_component = hot::psp_mul(y1 - y0, weight) + y0;
        }
        compute_sine_cosine(game, address_of(local_0), &local_4, self->f4.scale_object->angle);
        const float projected = hot::psp_mul(local_8.x_component, local_4) +
                                hot::psp_mul(local_8.y_component, local_0);
        params = self->settings;
        float gain = params->gain;
        if (((byte_at(address_of(state->phase)) - 3u) & 0xFFu) < 2u) gain = params->alternate_gain;
        sum = hot::psp_mul(gain, projected) + sum;
    }
    if ((byte_at(address_of(params->flags)) & 2u) != 0u && byte_at(address_of(state->phase)) != 4u) {
        const float margin_a = state->margin_a;
        float extra = 0.0f;
        if (margin_a < 2.0f) extra = (2.0f - margin_a) + extra;
        const float margin_b = state->margin_b;
        if (margin_b < 2.0f) extra = extra - (2.0f - margin_b);
        sum = sum + extra;
    }
    const u32 kind = func_088B1A0C(game, self->f0);
    params = self->settings;
    const Ptr<Object_088BC000_result> world = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    if ((kind - 2u) >= 2u && (byte_at(address_of(params->flags)) & 4u) != 0u && self->f20 != 0u &&
        (byte_at(address_of(state->action)) == 0u || static_cast<s8>(byte_at(state + 0x96u)) == 0)) {
        // The wheels on the even / odd sides that touch (flag byte +0x15D): each side counts once.
        u32 even_side = 0u;
        u32 odd_side = 0u;
        for (u32 i = 0u; i < 4u; ++i) {
            if (byte_at(address_of(world->wheels[i].fED)) != 0u) {
                if ((i & 1u) == 0u) even_side = 1u;
                else odd_side = 1u;
            }
        }
        const s32 balance = static_cast<s32>(even_side - odd_side);
        if (balance != 0) sum = sum + hot::psp_mul(static_cast<float>(balance), 0.5f);
    }
    bool scale = false;
    if (0.0f <= sum) {
        if (!(sum <= 0.0f)) scale = byte_at(address_of(state->action)) == 1u;
    } else {
        scale = byte_at(address_of(state->action)) == 2u;
    }
    if (scale) sum = hot::psp_mul(sum, 0.75f);
    const Ptr<Object_088B8F38_1> band = self->f2C;
    const u32 mode = byte_at(address_of(state->phase));
    float limit_high = band->limit_high;
    float limit_low = band->limit_low;
    if (mode == 2u) {
        limit_low = hot::psp_mul(limit_low, 0.5f);
    } else if (mode == 1u) {
        limit_high = hot::psp_mul(limit_high, 0.5f);
    }
    const float negative_low = -limit_low;
    float target;
    if (sum < negative_low) {
        target = negative_low;
    } else {
        target = (limit_high < sum) ? limit_high : sum;
    }
    float current = state->current_offset;
    const float step = hot::psp_mul(params->step, world->step);
    if (current < target) {
        current = current + step;
        if (target < current) current = target;
    } else if (target < current) {
        current = current - step;
        if (current < target) current = target;
    }
    state->current_offset = current;
    const Ptr<Object_088BC000_result> world_x = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    const float px = position->x + hot::psp_mul(current, world_x->lateral_x_factor);
    const float py_base = position->y;
    position->x = px;
    const Ptr<Object_088BC000_result> world_y = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    position->y = py_base + hot::psp_mul(current, world_y->lateral_y_factor);
}

// 0x088BF94C (byte_word = a byte, a1 = object): the object at word(a1 + 0x24) gets the byte at +0x15 and +0x10, and zero words at
// +0x84, +0x20, +0x54, +0x7C and +0x80; then select_next_target_point runs with the object (tail call).
GT_FUNCTION(0x088BF94Cu, reset_and_select_target_point, Void, (Game &game, u32 byte_word, Ptr<Object_088BBA00_1> self)) {
    const u32 byte = byte_word & 0xFFu;
    const Ptr<Object_088BB57C> inner = self->state;
    inner->selected_index = byte;
    inner->aim_y = 0.0f;
    inner->phase = byte;
    inner->blend = 0.0f;
    inner->current_offset = 0.0f;
    inner->turn_back = 0.0f;
    inner->aim_x = 0.0f;  // the jump's delay slot runs before the tail call
    select_next_target_point(game, self);
}

// Per-frame tick for the object self with a byte flag: counts down the sub-object's halfword at +0xC, dispatches on
// its +0x10 mode, drives the float thresholds from +0x44/+0x60, clamps +0x28 into [0, 1], and may tail-call select_entry_by_index.
GT_FUNCTION(0x088BFA4Cu, update_level_and_select_entry, Void, (Game &game, Ptr<Object_088BBA00_1> self, u32 flag)) {
    const u32 flag_byte = flag & 0xFFu;
    const Ptr<Object_088BC9A8> object = address_of(self->f4);
    GT_FRAME(0x30u);
    const Ptr<Object_088BB57C> unit = self->state;
    s32 count = s16(unit->level_count);
    if (count > 0) {
        count -= 1;
        unit->level_count = static_cast<u32>(count);
    }
    const u32 mode = unit->phase & 0xFFu;
    u32 state = 0xFFFFFFFFu;
    if (flag_byte == 0u) state = 1u;
    if (((mode - 8u) & 0xFFu) < 2u) return;
    if (mode == 4u) return;
    u32 countdown = unit->level_count;
    if (mode == 3u) {
        const u32 flags = unit->behavior_flags;
        bool run;
        if ((flags & 0x18u) != 0u && (flags & 0x6u) != 0u) {
            run = true;
        } else {
            run = (flags & 0x30u) != 0u && (flags & 0xCu) != 0u;
        }
        if (run) {
            const float limit = float_of(0x41055556u);
            if (object->scale_object->limit < limit) {
                countdown = unit->level_count;
                state = 0u;
                const u32 next = countdown + 1u;
                countdown = next;
                unit->level_count = next;
            } else {
                countdown = unit->level_count;
                const float scaled = unit->level * 0.5f;
                state = 0u;
                unit->level = scaled;
            }
        } else {
            state = 0u;
        }
    }
    const u32 fast = unit->distance_count < 0x3Cu ? 1u : 0u;
    const u32 sub = u8(unit->state_kind);
    if (fast == 0u) state = 0u;
    if (sub < 6u) {
        const u32 bit = 1u << sub;
        if ((bit & 0x26u) != 0u) {
            state = 0u;
        } else if ((bit & 0x18u) != 0u && ((mode - 1u) & 0xFFu) < 2u) {
            state = 0xFFFFFFFFu;
        }
    }
    s32 signed_count = static_cast<s32>(static_cast<s16>(countdown));
    float level = unit->level_threshold;
    bool may_lower = false;
    if (signed_count > 0 || flag_byte != 0u) {
        if (float_of(0x3F666666u) < level) {
            const float second_level = unit->second_level;
            const s32 found_key = unit->entry_index;
            const Ptr<Object_088BFA4C_found> found = func_088B29FC(game, self->f0, static_cast<u32>(found_key));
            float gap = 0.0f;
            bool close = true;
            if (found != 0u) {
                const Ptr<Object_088BFA4C_inner> inner = found->inner;
                gap = inner->f6B4 - object->scale_object->f6B4;
                close = !(gap < float_of(0xC09CCCCDu));
            }
            if (close) {
                if (float_of(0x3E99999Au) < second_level) {
                    countdown = unit->level_count;
                    signed_count = static_cast<s32>(static_cast<s16>(countdown));
                    may_lower = true;
                }
            } else {
                const Ptr<CarRecord> base = object->car_record;
                const float factor = base->control_gain * -2.0f;
                float raised = gap * factor;
                if (1.0f < raised) raised = 1.0f;
                if (unit->f2C < raised) unit->f2C = raised;
                level = 1.0f;
            }
        } else {
            may_lower = true;
        }
    }
    if (may_lower && signed_count == 0) {
        level -= 0.5f;
        if (level < 0.0f) level = 0.0f;
    }
    const float target = unit->blend;
    float scale;
    if (0.0f < target) {
        scale = 1.0f - level;
        state = 0u;
    } else if (static_cast<s32>(state) > 0) {
        const u32 step = get_value_capped_at_100(game, self);
        if (step != 0u) {
            scale = static_cast<float>(0x64u - step) * float_of(0x3C23D70Au) * float_of(0x3ECCCCCDu);
        } else {
            scale = float_of(0x3ECCCCCDu);
        }
        if (scale < level) {
            const u32 mode_byte = unit->phase;
            const u32 reached = select_slot_by_thresholds(game, mode_byte, self);
            if (static_cast<s32>(reached) >= 0) {
                select_entry_by_index(game, reached, 0u, self);
                unit->level_count = 0xB4u;
                scale = 1.0f;
            } else {
                scale = 1.0f - level;
            }
        } else {
            scale = 1.0f - level;
        }
    } else {
        scale = 1.0f - level;
    }
    float scaled = unit->level * scale;
    unit->level = scaled;
    if (scaled < 0.0f) {
        scaled = 0.0f;
        unit->level = 0.0f;
    }
    if (1.0f < scaled) unit->level = 1.0f;
    if (state == 0u) return;
    if ((unit->behavior_flags & 0x3Fu) != 0u) return;
    if (unit->phase == 6u) return;
    if (unit->countdown != 0u) return;
    frame.close();
    return select_entry_by_index(game, 6u, 0u, self);
}

// The steering and obstacle pass of `self`; `position` is the two-float position that is read and steered.
// The record at self->f24 holds the axis state (bytes +0x10, +0x15, +0x51, +0x94, +0x96), the motion weight
// (float +0x20), the distance band (floats +0x58 / +0x5C), the turn-back rate (float +0x7C) and the last steering
// offsets (floats +0x80 / +0x84). self->f4.f4 is the motion holder (+0x10..+0x18 source point, +0x4F4 rate), self->f14
// the object whose bytes +8 / +9 gate the band and the reaction.
GT_FUNCTION(0x088BFE70u, steer_position_around_obstacles, Word, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Object_088BC574_2> position)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(Vector3, point, 0xCu);   // the source point, handed to both 0x088BF1FC calls
    GT_LOCAL(Object_088B5E68, target, 4u);    // two floats, filled by the second 0x088BF1FC call or by 0x088B5E68
    const Ptr<Object_088BB57C> inner = self->state;
    const Ptr<Object_088BC000_result> motion = pointer_cast<Object_088BC000_result>(self->f4.scale_object);

    point.x = motion->x;
    point.y = motion->y;
    point.z = motion->z;

    const float search_radius = get_state_dependent_value(game, self);
    GuestResult call = call_address(game, 0x088BF1FCu, {self, inner->phase, inner->index, address_of(point), position}, {search_radius});
    const float reach = call.f0;
    float weight = inner->blend;

    if (0.0f < weight) {
        probe_offset_away_from_point(game, self, inner->selected_index, inner->index, &point, pointer_cast<Object_088BF1FC_4>(&target), reach);
        const Ptr<Object_088BB4B8_1> followed = self->settings;
        if (followed->f8 == 1u) {
            const u32 remaining = get_value_capped_at_100(game, self);
            float limit = 2.0f;
            if (remaining != 0u) {
                // twice a hundredth of what `remaining` lacks to 100, taken as an unsigned number
                const s32 missing = static_cast<s32>(100u - remaining);
                float missing_value = static_cast<float>(missing);
                if (missing < 0) {
                    const u32 bits = static_cast<u32>(missing);
                    const u32 halved = (bits & 1u) | (bits >> 1);
                    missing_value = static_cast<float>(static_cast<s32>(halved)) * 2.0f;
                }
                const float share = hot::psp_mul(missing_value, 0.01f);
                limit = share + share;
            }
            const u32 axis = inner->phase;
            const float high = inner->margin_a;
            const float low = inner->margin_b;
            if ((!(limit < high) && axis == 2u) || (!(limit < low) && axis == 1u)) {
                // the band rejects the axis state; the 0.4 threshold picks whether there is a reaction
                const bool react = (!(0.4f <= high) && axis == 2u) || (!(0.4f <= low) && axis == 1u);
                if (react) {
                    const u32 code = inner->selected_index;
                    if (((code - 8u) & 0xFFu) >= 2u && remaining < 0x4Bu)
                        select_entry_by_index(game, code, 0u, self);
                }
                weight = inner->blend;
            } else {
                // the distance to the target decides how much weight is left
                const float offset_y = position->y - float_of(target.y_coordinate);
                const float offset_x = position->x - float_of(target.x_coordinate);
                const float distance_squared = hot::psp_mul(offset_x, offset_x) + hot::psp_mul(offset_y, offset_y);
                const float distance = sqrt_or_zero(game, distance_squared);
                const Ptr<Object_088BB4B8_1> stop = self->settings;
                const Ptr<Object_088BC000_result> holder = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
                const float range = hot::psp_mul(stop->range, holder->step);
                if (distance < range) {
                    weight = 0.0f;
                } else {
                    const float stepped = inner->blend - range / distance;
                    weight = stepped < 0.0f ? 0.0f : stepped;
                }
                inner->blend = weight;
            }
        } else {
            weight = inner->blend;
        }
        // steer the position toward the second call's target by the remaining weight
        const float x = position->x;
        const float y = position->y;
        position->x = hot::psp_mul(float_of(target.x_coordinate) - x, weight) + x;
        position->y = hot::psp_mul(float_of(target.y_coordinate) - y, weight) + y;
    }

    // the point to pull the position back toward: the position as it is now, unless an obstacle moves it below
    float aim_x = position->x;
    float aim_y = position->y;
    const Ptr<Object_088BC000_result> holder = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    const u32 flags = inner->state_flags;
    u32 moved = 0u;
    u32 result = 0u;
    bool obstacle = false;

    if (holder->mode == 2 || holder->fE != 0u) {
        if (inner->f94 == 0u && (flags & 2u) == 0u && inner->mode == 0u && inner->f6D == 0u) {
            const u32 state = inner->phase;
            if (state != 3u && state != 4u) obstacle = true;
        }
    }

    if (obstacle) {
        // the obstacle the object tracks at +0x28, with +0x2C as its context
        const Ptr<Object_088B5DA4> tracked = self->tracked;
        const Ptr<Object_088B8F38_1> owning = self->f2C;
        update_trail_path(game, tracked, owning);
        if (get_state_sign(game, tracked) != 0u) {
            if (tracked->f198 != 0u) {
                transform_point_by_matrix(game, &target, tracked);
                const float obstacle_y = float_of(target.y_coordinate);
                const float obstacle_x = float_of(target.x_coordinate);
                const float relative_x = obstacle_x - point.x;
                const float relative_y = -obstacle_y - point.y;
                const float distance_squared = hot::psp_mul(relative_x, relative_x) + hot::psp_mul(relative_y, relative_y);
                const float direction = compute_arctangent2(game, -relative_x, relative_y);
                local_0 = direction;
                const Ptr<Object_088B8F38_1> context = self->f2C;
                const float bearing = get_angle_difference(game, &local_0, address_of(context->f10));
                const u32 blocker = tracked->f198;
                if (distance_squared <= 16.0f || 0.17453292f <= std::fabs(bearing)) {
                    moved = 0u;
                } else if (!(distance_squared <= hot::psp_mul(reach, reach)) && !(reach <= 0.0f)) {
                    // outside the reach; blocker 1 only reacts inside 40000
                    if (blocker != 1u || distance_squared < 40000.0f) {
                        const float factor = reach / sqrt_or_zero(game, distance_squared);
                        aim_y = hot::psp_mul(relative_y, factor);
                        aim_x = hot::psp_mul(relative_x, factor);
                        moved = 1u;
                    } else {
                        moved = 0u;
                    }
                } else {
                    // inside the reach, or standing still; the numerator is the reach capped at 10 and the vector only
                    // turns when the squared distance is above 4
                    if (blocker == 1u || !(4.0f < distance_squared)) {
                        moved = 0u;
                    } else {
                        const float numerator = 10.0f < reach ? 10.0f : reach;
                        const float factor = numerator / sqrt_or_zero(game, distance_squared);
                        aim_y = hot::psp_mul(relative_y, factor);
                        aim_x = hot::psp_mul(relative_x, factor);
                        moved = 1u;
                    }
                }
            } else {
                moved = 0u;
            }
        } else {
            moved = 0u;
        }
        // the axis kind decides whether the move survives
        const s32 kind = inner->state_kind;
        if ((((static_cast<u32>(kind) - 1u) & 0xFFu) < 2u) || kind == 5) {
            moved = 0u;
            result = 0u;
        } else {
            result = moved;
        }
    }

    // the steering amount from the level byte at +0xA3: 0 below 120, else (level - 120) / 60
    const u32 level = inner->fA3;
    float steer = 0.0f;
    if (level >= 0x78u) steer = static_cast<float>(static_cast<s32>(level - 0x78u)) / 60.0f;
    const u32 flags_now = inner->state_flags;
    if ((flags_now & 1u) != 0u && !(0.4f <= steer)) steer = 0.4f;

    // the path lock at +0x90 is cleared only when 0x088BC574 is not called
    const Ptr<Object_088BC000_result> gate_holder = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    if (gate_holder->mode != 0 && moved == 0u && !(steer <= 0.0f) &&
        inner->entry_index == -1) {
        apply_lateral_steering_offset(game, self, pointer_cast<Object_088BC574_1>(&point), position, steer);
    } else {
        inner->accumulator = 0.0f;
    }

    // the followed object's flags pick the reaction; the turn-back rate at +0x7C drives it. The reaction call only
    // happens when steady (followed +9 set, +0xF and +0x6D clear) with no move.
    const Ptr<Object_088BB4B8_1> followed = self->settings;
    const bool steady = followed->flags != 0u && inner->mode == 0u &&
                        inner->f6D == 0u;
    if (moved != 0u) {
        // wind the turn-back rate down and pull the position back toward the aim
        const float turn_back = inner->turn_back;
        if (turn_back < 0.0f) {
            inner->turn_back = turn_back + 1.0f;
        } else if (0.0f < turn_back) {
            const float stepped = turn_back - float_at(game, self->f4.scale_object + 0x4F4u);
            inner->turn_back = stepped <= 0.0f ? 0.01f : stepped;
        } else {
            inner->turn_back = 1.0f;
        }
        inner->aim_x = aim_x;
        inner->aim_y = aim_y;
        const float blend = inner->turn_back;
        const float x = position->x;
        const float y = position->y;
        position->x = hot::psp_mul(x - aim_x, blend) + aim_x;
        position->y = hot::psp_mul(y - aim_y, blend) + aim_y;
    } else {
        if (steady) apply_lateral_offset(game, self, &point, position);
        // the turn-back rate climbs back; a positive rate re-asks the object at +0x1C
        const float turn_back = inner->turn_back;
        if (0.0f < turn_back) {
            inner->turn_back = -(1.0f - turn_back);  // a rate of 1.0 stores -0.0
            const Ptr<Object_088BBED4> object = self->f1C;
            const Ptr<float> first_at = get_entry_data(game, self->f4.data_table, self->f4.index);
            const Ptr<Object_088BC000_result> source = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
            const float first = *first_at;
            const float second = source->x;
            const float third = source->y;
            const u32 answer = find_nearest_point_id(game, object, 0u, first, second, third);
            if (answer != inner->phase) select_entry_by_index(game, answer, 0u, self);
        } else if (turn_back < 0.0f) {
            // a negative rate rises toward zero and pushes the position away from the offsets
            const float stepped = turn_back + float_at(game, self->f4.scale_object + 0x4F4u);
            inner->turn_back = 0.0f < stepped ? 0.0f : stepped;
            const float saved_x = inner->aim_x;
            const float saved_y = inner->aim_y;
            const float back = -inner->turn_back;
            const float x = position->x;
            const float y = position->y;
            position->y = hot::psp_mul(back, saved_y - y) + y;
            position->x = hot::psp_mul(back, saved_x - x) + x;
        }
    }

    // the source point plus the steered position is what the next frame reads back
    inner->point_x = point.x + position->x;
    inner->point_y = point.y + position->y;
    return result;
}

} // namespace gt::game
