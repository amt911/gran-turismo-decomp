// Functions that share the helpers of this file.
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value != value) return 0x7FFFFFFF;
    if (value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return float_of(0x7FC00000u);
    return a / b;
}

} // namespace

// --- 0x088C5BF0 (a0 = owner, a1 = a "NLDA" track block, a2 = a context for 0x088C5834 / 0x088C58F0, a3 = an optional object with a vtable
// (+8 count, +0xC fetch a point)): for each of the ten mode bytes at 0x08CDD1AC..0x08CDD1B6 it fetches the mode's table (0x088C544C),
// walks its 64-byte entries fixing their positions, spacing and turn angles, and stores the results. v0 = 1 once a mode 6 table was
// handled, else 0 (also 0 for a null or foreign block).
GT_FUNCTION(0x088C5BF0u, prepare_track_line_tables, Word, (Game &game, Ptr<Object_088C544C> owner, Ptr<Object_088C5BF0_1> source, Ptr<Object_088C5834> scene, Ptr<Object_088C5BF0_3> probe)) {
    Frame frame(game, 0xD0u);
    const float frame_time = owner->frame_time;
    if (source == 0u) { return 0u;  }
    if (source->magic != 0x4E4C4441u) { return 0u;  }
    constexpr float kPi = std::bit_cast<float>(0x40490FDBu);
    relocate_and_rotate_records(game, source, source);
    owner->count = source->count;
    const float half_time = hot::psp_mul(frame_time, 0.5f);
    owner->array = source->array;
    u32 result = 0u;
    for (u32 mode_address = data_track_line_mode_start; mode_address != data_track_line_mode_end; ++mode_address) {
        const u32 mode = *Ptr<u8>{mode_address};
        const Ptr<Object_088C544C_result> table = get_array_entry(game, owner, mode);
        if (table == 0u) continue;
        const s32 count = static_cast<s32>(table->count);
        if (count <= 0) {
            owner->array[mode] = 0u;
            continue;
        }
        const bool track = ((mode ^ 4u) < 1u);
        float previous_distance = 0.0f;   // f25: the previous entry's e[0x14]
        float previous_x = 0.0f;          // f1
        float previous_z = 0.0f;          // f2
        float spacing = 1000.0f;          // f24
        bool wrapped = false;             // sp5C
        bool descending = false;          // sp60
        for (s32 index = 0; index < count; ++index) {
            const Ptr<Object_088C5BF0_entry> entry = address_of(table->entries[index]);
            float x = entry->x;   // f23
            float z = entry->z;   // f22
            put(game, frame.at(0x14u), 0u);
            if (index > 0) {
                const float dx = x - previous_x;
                const float dz = z - previous_z;
                const float distance = sqrt_or_zero(game, hot::psp_mul(dx, dx) + hot::psp_mul(dz, dz));
                const float reach = spacing + (hot::psp_mul(distance, std::bit_cast<float>(0x3DCCCCCDu)) + 1.0f);
                put(game, frame.at(0x28u), 0xFFFFFFFFu);
                put(game, frame.at(0x2Cu), 0xFFFFFFFFu);
                float answer = query_surface_height(game, scene, frame.at(0x28u), frame.at(0x18u), x, z, reach);
                s32 whole = trunc_w_s(answer);
                if (word(game, frame.at(0x18u)) != 0u) {
                    answer = query_surface_height(game, scene, frame.at(0x28u), frame.at(0x18u), x, z, reach + 100.0f);
                    whole = trunc_w_s(answer);
                    if (word(game, frame.at(0x18u)) != 0u) whole = trunc_w_s(spacing + 3.0f);
                }
                spacing = static_cast<float>(whole + 2);
            }
            const u32 kind = entry->kind;
            const u32 stored_a = entry->f38;   // s2
            const u32 stored_b = entry->f3C;   // s3
            if (kind != 0u) entry->kind = entry->f18 > 0.0f ? 1u : 2u;
            float ref_z = z;      // f20
            float ref_x = x;      // f21
            if (probe != 0u && track && index >= 3 && !((count - 4) < index)) {
                const u32 total = static_cast<u32>(call_pointer(game, probe->f0->f8, {probe}).v0);
                if (static_cast<s32>(total) > 0) {
                    float best = 100000.0f;
                    s32 best_index = -1;
                    u32 candidate = 0u;
                    do {
                        const u32 found = call_pointer(game, probe->f0->fC, {probe, candidate, frame.at(0x30u)}).v0;
                        if (found != 0u) {
                            const float rx = float_at(game, frame.at(0x30u)) - x;
                            const float rz = -float_at(game, frame.at(0x38u)) - z;
                            const float d = sqrt_or_zero(game, hot::psp_mul(rx, rx) + hot::psp_mul(rz, rz));
                            if (!(5.0f < d)) {
                                if (d < best) { best = d; best_index = static_cast<s32>(candidate); }
                                else if (best_index == -1) { best = d; best_index = static_cast<s32>(candidate); }
                            }
                        }
                        ++candidate;
                    } while (candidate != total);
                    if (best_index != -1) {
                        call_pointer(game, probe->f0->fC, {probe, static_cast<u32>(best_index), frame.at(0x30u)});
                        ref_x = float_at(game, frame.at(0x30u));
                        entry->x = ref_x;
                        ref_z = -float_at(game, frame.at(0x38u));
                        entry->z = ref_z;
                        put_float(game, frame.at(0x10u), float_at(game, frame.at(0x3Cu)) + kPi);
                        entry->angle = normalize_angle_2(game, frame.at(0x10u));
                    }
                }
            }
            const u32 lane_object = owner->lane_object;
            put_float(game, frame.at(0x38u), ref_x);
            put_float(game, frame.at(0x40u), -ref_z);
            put_float(game, frame.at(0x3Cu), spacing);
            put(game, frame.at(0x30u), stored_a);
            put(game, frame.at(0x34u), stored_b);
            entry->f14 = call_slot(game, lane_object, 8u, {lane_object, frame.at(0x30u)}).f0;
            entry->fC = 0.0f;
            entry->f1C = 0u;
            entry->f20 = 0u;
            entry->f12 = 0u;
            entry->f13 = 0u;
            put(game, frame.at(0x0u), stored_a);
            put(game, frame.at(0x4u), stored_b);
            const u32 resolved = probe_surface_height_and_slopes(game, scene, frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u), frame.at(0x24u), frame.at(0x28u), frame.at(0x14u), entry->x, entry->z, spacing, entry->angle);
            if (resolved != 0u) {
                spacing = float_at(game, frame.at(0x18u));
                entry->fC = spacing;
                entry->f1C = word(game, frame.at(0x1Cu));
                entry->f20 = word(game, frame.at(0x20u));
                entry->f12 = word(game, frame.at(0x24u)) & 0xFFu;
                entry->f13 = word(game, frame.at(0x28u)) & 0xFFu;
            }
            float distance = entry->f14;
            if (track) {
                if (distance < half_time) {
                    distance = frame_time + distance;
                    wrapped = true;
                    entry->f14 = distance;
                } else if (wrapped) {
                    distance = frame_time + distance;
                    entry->f14 = distance;
                }
            }
            if (distance <= previous_distance) descending = true;
            previous_x = x;
            previous_z = z;
            previous_distance = distance;
        }
        // Second pass: segment lengths and turn angles between each entry and the next (the last wraps to the first).
        const s32 last = count - 1;
        for (s32 index = 0; index < count;) {
            const Ptr<Object_088C5BF0_entry> entry = address_of(table->entries[index]);
            const s32 next_index = index < last ? index + 1 : 0;
            ++index;
            const Ptr<Object_088C5BF0_entry> next = address_of(table->entries[next_index]);
            const float dx = next->x - entry->x;
            entry->f28 = 0u;
            const float dz = next->z - entry->z;
            entry->f29 = 0u;
            entry->f2A = 0u;
            entry->f2B = 0u;
            const float length = sqrt_or_zero(game, hot::psp_mul(dx, dx) + hot::psp_mul(dz, dz));
            const u32 kind = entry->kind;
            entry->length = length;
            if (((kind - 1u) & 0xFFu) < 2u) {
                float slope = entry->f18;
                if (slope < 0.0f) slope = -slope;
                float other = next->angle;
                float own = entry->angle;
                float turn;
                if (kind == 1u) {
                    if (other < own) own = own - std::bit_cast<float>(0x40C90FDBu);
                    turn = other - own;
                } else {
                    if (own < other) other = other - std::bit_cast<float>(0x40C90FDBu);
                    turn = other - own;
                }
                if (turn < 0.0f) turn = -turn;
                entry->length = hot::psp_mul(slope, turn);
            }
            const float rise = next->fC - entry->fC;
            const float arc = entry->length;
            entry->rise = rise;
            if (0.0f < arc) entry->slope_angle = compute_arctangent2(game, rise, arc);
        }
        {
            const u32 previous_of_first = static_cast<u32>(last);
            Ptr<Object_088C5BF0_entry> entry = address_of(table->entries[0u]);
            for (s32 index = 0; index < count; ++index, ++entry) {
                const u32 before = index > 0 ? static_cast<u32>(index - 1) : previous_of_first;
                const float before_value = table->entries[before].slope_angle;
                const float step = entry->slope_angle - before_value;
                if (step < std::bit_cast<float>(0xBC8EFA35u)) entry->f28 = 1u;
            }
        }
        if (descending) {
            if (((mode - 1u) < 2u) || mode == 7u) owner->array[mode] = 0u;
        }
        if (mode == 6u) result = 1u;
    }
    return result;
}

// --- 0x0894E9C0 (`object` = scene object; object + 8 a table of floats, object + 0xC the per-lane arrays): the per-frame update of the four lane items
// (object + 08955300 / 089554A8): a first pass stores the lane timing, a second moves each item towards a target with a speed and
// clamps it, a third (when the byte at 0x08CDE700 is set) integrates a second set of values, then each lane's pose is
// rebuilt (positions through 0x08B498AC, an angle through 0x0893C60C) and the last pass stores a vector length (0x08B49D7C).
GT_FUNCTION(0x0894E9C0u, update_wheel_angles, Void, (Game &game, Ptr<Car> object)) {
    const Ptr<CarState> state = object->state;
    const Ptr<CarRecord> record = object->record;
    constexpr float kPi = std::bit_cast<float>(0x40490FDBu);
    GT_FRAME(0x70u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    float lead = 0.0f;
    u32 has_lead = 0u;
    if (is_feedback_flag_set(game, object) != 0u) {
        update_feedback_offset(game, object);
        lead = get_feedback_offset(game, object);
        has_lead = 1u;
    }
    for (u32 lane = 0u; lane != 4u; ++lane) {
        const Ptr<Object_0894E9C0_item> item = get_indexed_state_member(game, object, lane);
        const float timing = compute_indexed_side_value(game, record, lane, has_lead, state->steering_angle, lead);
        item->f10 = timing;
    }
    step_damped_value(game, object);
    if (func_0894E714(game) != 0u) {
        const u32 kTable = &g_wheel_angle_state;
        const float half = 0.5f;
        for (u32 lane = 0u; lane != 4u; ++lane) {
            const Ptr<Object_0894E9C0_item_v2> item = get_indexed_state_member(game, object, lane);
            const float step = func_0895549C(game, object);
            const u32 kind = table_record_kind_map[item->fE9];
            const bool direct = (kind ^ 1u) < 1u;
            const u32 pair_offset = static_cast<u32>(static_cast<s32>(lane) >> 1) << 2;
            const u32 mode = func_0894E714(game);
            float target;
            float position;
            if (mode != 2u) {
                if (direct) {
                    target = 0.0f;
                    position = item->f14;
                } else if (item->f70 == 0.0f) {
                    const float own = item->f10;
                    const Ptr<Object_0894E9C0_other> other = func_089551B0(game, object);
                    const float difference = own - other->wheel_angles[lane];
                    const float limit = float_at(game, pair_offset + kTable + 8u);
                    position = item->f14;
                    target = position - hot::psp_mul(difference, half);
                    const float lower = -limit;
                    if (target < lower) target = lower;
                    else if (limit < target) target = limit;
                } else if (item->f30 < 0.0f) {
                    local_C = item->f28 - kPi;
                    target = hot::psp_mul(get_angle_difference(game, &local_C, address_of(item->f10)), half);
                    position = item->f14;
                } else {
                    position = item->f14;
                    target = hot::psp_mul(item->f28 - item->f10, half);
                }
            } else {
                if (direct) {
                    target = item->f10;
                    position = item->f14;
                } else if (item->f70 == 0.0f) {
                    position = item->f14;
                    target = position;
                } else if (item->f30 < 0.0f) {
                    local_8 = half;
                    local_0 = half;
                    local_4 = item->f28 - kPi;
                    target = blend_two_angles(game, &local_8, &local_4, &local_0, address_of(item->f10));
                    position = item->f14;
                } else {
                    const float angle = item->f28;
                    const float base = item->f10;
                    position = item->f14;
                    target = hot::psp_mul(angle + base, half);
                }
            }
            const float error = target - position;
            const Ptr<Object_0894E9C0_entry> gains = pair_offset + kTable;
            const float velocity = item->f18;
            const float pull = hot::psp_mul(gains->pull_gain, error);
            const float damping = hot::psp_mul(gains->f18, velocity);
            float limit = gains->limit;
            float scale = 1.0f;
            const u32 style = word(game, kTable + 4u);
            const float correction = pull - damping;
            if (style != 0u) {
                const float twice = item->f58 + item->f58;
                scale = psp_div(twice, float_at(game, record + pair_offset + 0x13D8u));
            }
            float change;
            if (style == 2u) {
                change = hot::psp_mul(hot::psp_mul(correction, scale), step);
            } else if (style == 3u) {
                limit = hot::psp_mul(limit, scale);
                change = hot::psp_mul(hot::psp_mul(correction, scale), step);
            } else if (style == 1u) {
                change = hot::psp_mul(correction, step);
                limit = hot::psp_mul(limit, scale);
            } else {
                change = hot::psp_mul(correction, step);
            }
            const float next_velocity = velocity + change;
            const float next_position = position + hot::psp_mul(step, next_velocity);
            item->f18 = next_velocity;
            item->f14 = next_position;
            if (func_0894E714(game) == 2u) {
                const float reference = item->f10;
                const float offset = next_position - reference;
                if (limit < offset) {
                    item->f14 = limit + reference;
                    item->f18 = 0.0f;
                } else if (offset < -limit) {
                    item->f18 = 0.0f;
                    item->f14 = reference - limit;
                }
            } else if (limit < next_position) {
                item->f14 = limit;
                item->f18 = 0.0f;
            } else if (next_position < -limit) {
                item->f14 = -limit;
                item->f18 = 0.0f;
            }
        }
    }
    if (g_wheel_angle_params != 0u) {
        const u32 kLimits = &g_wheel_angle_limits;
        for (u32 lane = 0u; lane != 4u; ++lane) {
            const Ptr<Object_0894E9C0_item_v3> item = get_indexed_state_member(game, object, lane);
            const u32 pair = static_cast<u32>(static_cast<s32>(lane) >> 1);
            float wanted = hot::psp_mul(item->f74, record->angle_factor[pair]);
            const float input_base = record->base_angle[pair];
            func_08945ECC(game, object);
            const float input = input_base + evaluate_curve_by_bisection(game, &g_wheel_angle_input_curve, 0.0f);
            const float reduction = evaluate_curve_by_bisection(game, &g_wheel_angle_reduction_curve, input);
            // towards zero by the reduction, stopping there
            bool settled = false;
            if (0.0f <= wanted) {
                wanted = wanted - reduction;
                if (wanted < 0.0f) { wanted = 0.0f; settled = true; }
            } else {
                wanted = wanted + reduction;
                if (0.0f < wanted) { wanted = 0.0f; settled = true; }
            }
            if (!settled && wanted != 0.0f) {
                const float factor = evaluate_curve_by_bisection(game, &g_wheel_angle_factor_curve, input);
                wanted = hot::psp_mul(wanted, factor);
                const float bound = float_at(game, kLimits + 4u);
                if (bound < wanted) wanted = bound;
                else if (wanted < -bound) wanted = -bound;
                if (pair == 1u) wanted = -wanted;
            }
            // a damped spring takes fF0 towards the wanted value; the result is added to f10
            const float step = func_0895549C(game, object);
            const float offset = item->fF0;
            const float spring = float_at(game, kLimits + 8u);
            const float drag = float_at(game, kLimits + 0xCu);
            const float error = wanted - offset;
            const float velocity = item->fF4;
            const float total = item->f10;
            const float next_velocity = velocity + hot::psp_mul(step, hot::psp_mul(spring, error) - hot::psp_mul(drag, velocity));
            const float moved = hot::psp_mul(step, next_velocity);
            item->fF4 = next_velocity;
            const float next_offset = offset + moved;
            const float next_total = next_offset + total;
            item->fF0 = next_offset;
            item->f10 = next_total;
        }
    }
    u32 lane_record = record;
    for (u32 lane = 0u; lane != 4u; ++lane) {
        const Ptr<Object_0894E9C0_source> source = get_indexed_state_member(game, object, lane);
        const Ptr<Object_0894E9C0_pose> pose = get_indexed_member(game, object, lane);
        const u32 mode = func_0894E714(game);
        if (mode == 1u) pose->f8 = source->f10 + source->f14;
        else if (mode != 2u) pose->f8 = source->f10;
        else pose->f8 = source->f14;
        compute_sine_cosine(game, pose, pose + 4u, source->f10);
        compute_sine_cosine(game, pose + 0xCu, pose + 0x10u, pose->f8);
        pose->f14 = float_at(game, lane_record + 0x30u);
        pose->f18 = float_at(game, lane_record + 0x40u);
        lane_record += 4u;
        source->f24 = 0.0f;
        if (source->f70 != 0.0f) {
            const float angle = pose->f8;
            local_10 = angle;
            if (source->f30 < 0.0f) local_10 = angle + kPi;
            const float wrapped = get_angle_difference(game, &local_10, address_of(source->f28));
            local_10 = wrapped;
            source->f24 = wrapped;
        }
    }
    for (u32 lane = 0u; lane != 4u; ++lane) {
        const Ptr<Object_0894E9C0_source_v2> source = get_indexed_state_member(game, object, lane);
        const Ptr<Object_0894E9C0_pose_v2> pose = get_indexed_member(game, object, lane);
        const float sine = pose->fC;
        const float cosine = pose->f10;
        const float scale = source->f34;
        const float base_x = source->f2C;
        const float base_y = source->f30;
        const float x = hot::psp_mul(sine, scale) + base_x;
        const float y = base_y - hot::psp_mul(scale, cosine);
        source->f44 = x;
        const float length = sqrt_or_zero(game, hot::psp_mul(x, x) + hot::psp_mul(y, y));
        source->f48 = y;
        source->f40 = length;
    }
}

} // namespace gt::game
