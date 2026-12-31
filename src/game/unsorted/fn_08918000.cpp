// Functions from 08918000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x089180E8: k = 0; loop { n = 0x08917938(a0); if (!(k < n)) return 1; r = 0x08918068(a0, k); k++; if (r == 0) return 0; }
GT_FUNCTION(0x089180E8u, do_all_entries_pass, Word, (Game &game, Ptr<Object_08917938> self)) {
    GT_FRAME(0x10u);
    s32 k = 0;
    for (;;) {
        const s32 count = static_cast<s32>(func_08917938(game, self));
        if (!(k < count)) {
            return 1u;
        }
        const u32 r = test_entry_outside_set_or_null(game, self, static_cast<u32>(k));
        ++k;
        if (r == 0u) {
            return 0u;
        }
    }
}

// Calls set_flags_and_reset_state(the object at +0x8, first, second, third) with the low bytes of the three, then set_record_list(that object, 0, table), where the
// table is 0x08CDDAD0 when func_08917840(self) is below 2 and 0x08CDDAA8 otherwise, stores the three bytes at +0x18, +0x19, +0x1A and ends in
// func_089178A0(self).
GT_FUNCTION(0x08918298u, set_flags_and_record_list, Void, (Game &game, Ptr<Object_0888E77C_2> self, u32 first, u32 second, u32 third)) {
    const u32 first_byte = first & 255u;
    const u32 second_byte = second & 255u;
    const u32 third_byte = third & 255u;
    {
        GT_FRAME(0x20u);
        (void)set_flags_and_reset_state(game, self->element_refs[0u], first_byte, second_byte, third_byte);
        const u32 level = func_08917840(game, pointer_cast<Object_08917840>(self));
        const Ptr<Object_08927350_2> table = static_cast<s32>(level) < 2 ? (&g_low_level_record_table).address : data_high_level_record_table.address;
        (void)set_record_list(game, self->element_refs[0u], 0u, table);
        self->f18 = first_byte;
    }
    self->f19 = second_byte;
    self->f1A = third_byte;
    func_089178A0(game, self);
}

// Puts the four values together in the frame and passes them to forward_value_to_current_object with the object's second member.
GT_FUNCTION(0x08918340u, Class_08CC58E0_forward_four_floats, Word, (Game &game, Ptr<Object_0888E77C_2> object, float first, float second, float third, float fourth)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0891FC34_3> member = object->element_refs[1u];
    put_float(game, frame.at(0x0u), first);
    put_float(game, frame.at(0x4u), second);
    put_float(game, frame.at(0x8u), third);
    put_float(game, frame.at(0xCu), fourth);
    return forward_value_to_current_object(game, member, frame.at(0u));
}

// Class_08CC58E0_update_scene_with_step(this, x, const float *step): the step at 0x08CDDD68 = *step (0.0167 by default), the freeze
// flag at 0x08CF28AC = func_088D9CC4(x); update_scene_for_online_race(this, x) when race_parameter::online_on(x + 4) holds; then
// update_scene_state(+0x8, x, step) when the +0x8 object's byte +0x2180 is set.
GT_FUNCTION(0x08918370u, Class_08CC58E0_update_scene_with_step, Void, (Game &game, Ptr<Object_0888E77C_2> self, Ptr<Object_08865F04_2> x, Ptr<u32> step)) {
    bits(g_frame_step) = step != 0u ? u32(*step) : 0x3C88AB86u;
    g_frozen_flag = 0u;
    {
        GT_FRAME(0x20u);
        if (func_088D9CC4(game) != 0u) g_frozen_flag = 1u;
        if (RaceParameter_online_on(game, x + 0x4u) != 0u) (void)update_scene_for_online_race(game, self, x);
    }
    const Ptr<Object_0891FC34_3> object = self->element_refs[0u];
    const u32 answer = object->answer_flag;
    if (answer != 0u) update_scene_state(game, object, x, step);
}

// 0x08918734 (a0 = the object, a constructor): vtable 0x08CC58E0 at +0 and 0x08CC5AD0 at +0x1C, +0xC cleared, +0x20
// pointing at the object; operator_new(0x21B0) allocates the record stored at +8 and +0xC, construct_scene_object(record)
// constructs it, its byte at +0x2180 is set to 1, the words at +0x10 / +0x14 to 1 and the bytes at +0x18..+0x1B
// cleared; v0 = 1.
GT_FUNCTION(0x08918734u, func_08918734, Word, (Game &game, Ptr<Object_0888E77C_2> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_0888E77C_2_0>(methods_08CC58E0);
    self->name.holder = pointer_cast<Object_08867DE8_2_0>(methods_08CC5AD0);
    self->element_refs[1u] = 0u;
    self->self_ref = self;  // the jal's delay slot
    const Ptr<Object_0891FC34_3> record = static_cast<u32>(operator_new(game, 0x21B0u));
    construct_scene_object(game, record);
    self->element_refs[0u] = record;
    self->element_refs[1u] = record;
    record->answer_flag = 1u;
    self->f14 = 1u;
    self->f1B = 0u;
    self->f10 = 1u;
    self->f18 = 0u;
    self->f19 = 0u;
    self->f1A = 0u;
    return 1u;
}

// construct_large_object_member(this): vtable 0x08CC58E0, +0x1C = 0x08CC5AD0, +0xC = 0, +0x20 = this, a new 8624-byte object (operator_new)
// constructed by construct_scene_object becomes +0x8 and +0xC (its byte +0x2180 = 1); flags set.
GT_FUNCTION(0x089187BCu, construct_large_object_member, Void, (Game &game, Ptr<Object_0888E77C_2> self)) {
    self->method_table = pointer_cast<Object_0888E77C_2_0>(methods_08CC58E0);
    self->name.holder = pointer_cast<Object_08867DE8_2_0>(methods_08CC5AD0);
    self->element_refs[1u] = 0u;
    self->self_ref = self;
    GT_FRAME(0x10u);
    const Ptr<Object_0891FC34_3> object = static_cast<u32>(operator_new(game, 8624u));
    (void)construct_scene_object(game, object);
    self->element_refs[0u] = object;
    self->element_refs[1u] = object;
    object->answer_flag = 1u;
    self->f14 = 1u;
    self->f1B = 0u;
    self->f10 = 1u;
    self->f18 = 0u;
    self->f19 = 0u;
    self->f1A = 0u;
}

// 0x08918844 (a0 = object): sets its vtable; when the sub-object at +8 exists, sets its vtables and calls the constructors of
// its members, then clears the pointer at +8. Ends with v0 = 0x08CC5A98 and v1 = 0x08CC5A80 on both paths.
GT_FUNCTION(0x08918844u, destroy_owned_inner_object, Word, (Game &game, Ptr<Object_08918844> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC58E0;
    const Ptr<Object_0891FC34_3> inner = self->inner;
    if (inner != 0u) {
        inner->secondary_records.f0 = methods_08CC5950;
        inner->f216C = methods_08CC2760;
        inner->records.method_table = methods_08CC5978;
        inner->records.f0 = methods_08CBF428;
        inner->alternate_record.method_table = methods_08CC5990;
        func_08925AE4(game, address_of(inner->alternate_record));
        Class_08CC6078_destroy(game, address_of(inner->state_record));
        Class_08CC5D70_destroy(game, address_of(inner->f1D30));
        Class_08CC5C48_destroy(game, address_of(inner->state_machine));
        inner->f1920.method_table = methods_08CC5B40;
        func_08925FF8(game, address_of(inner->f1920.method_table));
        inner->f1720 = methods_08CC6020;
        func_08925FF8(game, address_of(inner->f1720));
        inner->f1520 = methods_08CC59D0;
        func_08925FF8(game, address_of(inner->f1520));
        inner->f1320 = methods_08CC5A28;
        func_08925FF8(game, address_of(inner->f1320));
        Class_08CC5AE8_destroy(game, address_of(inner->second_tables));
        inner->fD00.method_table = methods_08CC5D18;
        func_08925FF8(game, address_of(inner->fD00.method_table));
        Class_08CC5BF0_destroy(game, address_of(inner->fB00));
        Class_08CC5B98_destroy(game, address_of(inner->f900));
        Class_08CC5AE8_destroy(game, address_of(inner->first_tables));
        Class_08CC5CC0_destroy(game, address_of(inner->f290));
        Class_08CC5DC8_destroy(game, inner);
        operator_delete(game, inner);
        self->inner = 0u;
    }
    self->method_table = methods_08CC5A98;
    self->secondary_method_table = methods_08CC5A80;
    self->fC = 0u;
    return methods_08CC5A98;
}

GT_FUNCTION(0x08918AECu, Class_08CC5AD0_query_member_if_present, Word, (Game &game, Ptr<Object_08918AEC> self)) {
    const Ptr<Object_08917938> member = self->member;
    if (member == 0u) return 0u;
    return func_08917938(game, member);
}

// Class_08CC5AD0_get_indexed_member_subobject(this) -> func_08917940(this->ptr4) + 0x2174, or 0 without ptr4.
GT_FUNCTION(0x08918B0Cu, Class_08CC5AD0_get_indexed_member_subobject, Word, (Game &game, Ptr<Object_08918AEC> self, u32 index)) {
    const Ptr<Object_08917938> ptr = self->member;
    u32 result = 0u;
    if (ptr != 0u) {
        GT_FRAME(0x10u);
        result = func_08917940(game, ptr, index) + 0x2174u;
    }
    return result;
}

GT_FUNCTION(0x08918B40u, func_08918B40, Void, (Game &)) {
}

// Class_08CC5AE8_mark_active_and_reset_child(this): sets the byte at +0x3FC, call_method_along_chain(the object at +0x204), clears +0x208.
GT_FUNCTION(0x08918B84u, Class_08CC5AE8_mark_active_and_reset_child, Word, (Game &game, Ptr<Object_08918B40> self)) {
    u32 result = 0u;
    const Ptr<Object_0891A698> object = self->block;
    self->f3FC = 1u;
    {
        GT_FRAME(0x10u);
        result = call_method_along_chain(game, pointer_cast<Object_089262EC>(object));
    }
    self->timer = 0.0f;
    return result;
}

// Class_08CC5AE8_reset_filters_and_state(this): reset_eight_filters(this), the value +0x3CC reset to 0 (func_08926384), the scale +0x3F8
// = 1 with its flag +0x3FC, call_method_along_chain(+0x204) and +0x208 cleared.
GT_FUNCTION(0x08918C34u, Class_08CC5AE8_reset_filters_and_state, Void, (Game &game, Ptr<Object_08918B40> self)) {
    GT_FRAME(0x10u);
    (void)reset_eight_filters(game, self);
    (void)func_08926384(game, self + 972u, 0.0f);
    self->unit_value = 1.0f;
    self->f3FC = 1u;
    (void)call_method_along_chain(game, pointer_cast<Object_089262EC>(self->block));
    self->timer = 0.0f;
}

GT_FUNCTION(0x08918EA0u, func_08918EA0, Word, (Game &)) {
    return 3u;
}

// Float of the attached object, -1 without one.
GT_FUNCTION(0x08918EA8u, get_attached_float, Float, (Game &game, Ptr<Object_08918EA8> self)) {
    const Ptr<Object_08918EA8_attached> attached = self->attached;
    float value = -1.0f;
    if (attached != 0u) value = attached->attached_float;
    return value;
}

// Changes the range at +0x414 to f12, rescaling the value at +0x84, and stores f13 at +0x88.
GT_FUNCTION(0x08918EC4u, Class_08CC5AE8_set_range_and_rescale, Void, (Game &game, Ptr<Object_08918B40> self, float range, float value)) {
    const float old_range = self->near_limit;
    if (!(old_range == range)) {
        const float ratio = range / old_range;
        self->f10.f74 = hot::psp_mul(self->f10.f74, ratio);
    }
    self->f10.f78 = value;
    self->near_limit = range;
}

GT_FUNCTION(0x08918EF4u, func_08918EF4, Void, (Game &game, Ptr<Object_08918EF4> self)) {
    self->f1F8 = 0u;
}

// 0x08918EFC: 0x08926D60(a0), the vtable 0x08CC5B40 at +0, then a tail call of 0x08918EF4(a0) (clears the word at +0x1F8).
GT_FUNCTION(0x08918EFCu, Class_08CC5B40_construct, Void, (Game &game, Ptr<Object_08918EF4> self)) {
    GT_FRAME(0x10u);
    Class_08CC60B8_construct_2(game, address_of(self->method_table));
    self->method_table = methods_08CC5B40;
    frame.close();
    func_08918EF4(game, self + 0u);
}

// Class_08CC5B40_construct_2(this): Class_08CC60B8_construct_2(this), vtable 0x08CC5B40, func_08918EF4(this) (tail call).
GT_FUNCTION(0x08918F30u, Class_08CC5B40_construct_2, Void, (Game &game, Ptr<Object_08918EF4> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CC60B8_construct_2(game, address_of(self->method_table));
    }
    self->method_table = methods_08CC5B40;
    func_08918EF4(game, self);
}

// func_0889362C with other constants:
GT_FUNCTION(0x08918F64u, func_08918F64, Word, (Game &game, Ptr<Object_08918EF4> self)) {
    self->f1F8 = 1u;
    return 1u;
}

// 0x08919114 (a0 = this, a1 = signed index, f12 = float): s0 = max(a1, -1) (Allegrex MAX, signed); the count from
// 0x08907AA0(word(this+0x1F8)) wraps it modulo count+1 when s0 is past it; then the word at +0x24 of that object gives
// the range: f2 = s0 * float(+0x14) + f12 clamped to [+0x18, +4] with a wrap by -float(+0x14). v0 = word(+0x24).
GT_FUNCTION(0x08919114u, get_clamped_step_position, Float, (Game &game, Ptr<Object_08919114> self, s32 index, float addend)) {
    if (index < -1) index = -1;
    GT_FRAME(0x20u);
    const u32 counted = count_inner_steps(game, self->inner_steps);
    if (static_cast<s32>(counted) < index) {
        const u32 count = count_inner_steps(game, self->inner_steps) + 1u;
        if (count != 0u) index %= static_cast<s32>(count);
    }
    const Ptr<Object_08907AA0> object = self->inner_steps;
    const float scale = object->row_size;
    const Ptr<Object_08918D88_2> range = object->entries;
    float value = static_cast<float>(index) * scale;
    const float high = range->start_time;
    float sum = value + addend;
    if (sum < high) {
        value = high;
    } else {
        value = object->end;
        if (!(value < sum)) {
            return sum;
        }
        value = high;
    }
    value = scale + value;
    if (value < addend) {
        sum = addend - scale;
    } else {
        sum = addend;
    }
    return sum;
}

// Plays the replay camera `self` along its current shot for the car `car`; a negative `cut` with no timer restarts the chase camera,
// otherwise the shot's curves give position, target, angles, field of view, far plane, lens and the view matrix at self+0x10
// (flags go to self+0x410). The third argument is not read.
GT_FUNCTION(0x089193B8u, Class_08CC5AE8_update_replay_camera, Word, (Game &game, Ptr<Object_08918B40> self, Ptr<Object_08865F04_2> car, u32, u32 cut)) {
    GT_FRAME(0x160u);
    GT_LOCAL(float, local_24, 0x24u);
    const float kPi = float_of(0x40490FDBu);
    const float kTwoPi = float_of(0x40C90FDBu);
    const float kDegree = float_of(0x3C8EFA35u);
    const u32 director = get_entry_vehicle_2(game, car, cut);
    Ptr<Object_08918D88_2> list = self->list;
    for (u32 offset = 0x64u; offset <= 0x70u; offset += 4u) put(game, frame.at(offset), 0u);
    for (u32 offset = 0x84u; offset <= 0xA0u; offset += 4u) put(game, frame.at(offset), 0u);
    Ptr<Object_08918D88_2> result = list;
    Ptr<Object_08918D88_2> shot = 0u;
    if (list != 0u) {
        const Ptr<Object_08907AA0> timer = self->second_table;
        if (timer == 0u) {
            if (signed_of(cut) < 0) {
                self->block->f8 = car;
                self->timer += 0.2f;
                const float speed = wrap_by_selected_period(game, pointer_cast<Object_088C9544_1>(car->race_session.channel.tail), self->timer);
                self->f10.f70 = 38.0f;
                self->timer = speed;
                set_pair_keeping_previous(game, self->block, speed, 0.0f);
                return apply_argument_along_chain(game, pointer_cast<Object_0892632C>(self->block), self + 0x10u);
            }
            list = 0u;  // no timer and no cut: handled as an empty shot list
        } else {
            const float now = self->elapsed_time + timer->row_size;
            put_float(game, frame.at(0u), now);
            shot = find_entry_containing_position(game, self, timer, now);
            self->elapsed_time += 0.5f;
            const Ptr<Object_08907AA0> span = self->second_table;
            list = self->list;
            result = list;
            if (span->end - span->row_size < self->elapsed_time) self->elapsed_time = 0.0f;
        }
    }
    if (list == 0u) {
        if (director == 0u) return result;
        const Ptr<Object_08907AA0> automatic = self->first_table;
        if (automatic == 0u) return 0u;
        shot = find_entry_at_wrapped_position(game, self, car, cut, frame.at(0u));
        result = shot;
    }
    if (shot == 0u) {
        self->fCC = 0u;
        return result;
    }
    const Ptr<Object_08918D88_2> previous = self->previous;
    const u32 reset_slot = frame.at(0x104u);
    const u32 fresh_slot = frame.at(0x100u);
    put(game, reset_slot, 0u);
    put(game, fresh_slot, 0u);
    if (shot != previous) {
        self->previous = shot;
        reset_eight_filters(game, self);
        self->f10.fB0 = 1u;
        const u32 generator = step_random_state(game, &g_08CF28A8);
        self->unit_value = convert_bits_to_unit_float(game, generator);
        put(game, reset_slot, 1u);
        put(game, fresh_slot, 1u);
    }
    if (self->f3FC == 1u) {
        self->f3FC = 0u;
        put(game, reset_slot, 1u);
    }
    float t;
    const u32 timing = shot->flags & 0x30u;
    if (timing == 0u) {
        t = (float_at(game, frame.at(0u)) - shot->start_time) / (shot->end_time - shot->start_time);
    } else if (timing == 0x10u) {
        t = psp_mul(static_cast<float>(signed_of(self->f1F4)) / shot->end_time, 60.0f);
    } else {
        t = 0.0f;
    }
    self->f408 = 0u;
    if (t < 0.0f) self->f408 = 1u;
    if (1.0f < t) self->f408 = 1u;
    if (t < 0.0f) {
        t = 0.0f;
    } else if (1.0f < t) {
        t = 1.0f;
    }
    if (word(game, fresh_slot) != 0u && 0.5f < t) put(game, fresh_slot, 0u);
    const auto curve = [&](u32 offset) { return interpolate_by_key(game, word(game, shot + offset), g_interpolation_flag, t); };
    const float px = curve(0x34u);
    const float py = curve(0x38u);
    const float pz = curve(0x3Cu);
    put_float(game, frame.at(0x6Cu), pz);
    put_float(game, frame.at(0x64u), px);
    put_float(game, frame.at(0x68u), py);
    put(game, frame.at(0x70u), 0u);
    interpolate_values_by_key(game, frame.at(0x54u), self, address_of(shot->f64), 2u, t);
    for (u32 k = 0u; k < 16u; k += 4u) put(game, frame.at(0x84u) + k, word(game, frame.at(0x54u) + k));
    interpolate_values_by_key(game, frame.at(0x44u), self, address_of(shot->f50), 2u, t);
    for (u32 k = 0u; k < 16u; k += 4u) put(game, frame.at(0x94u) + k, word(game, frame.at(0x44u) + k));
    if (float_at(game, frame.at(0x84u)) < 0.0f) put_float(game, frame.at(0x84u), 0.0f);
    if (float_at(game, frame.at(0x88u)) < 0.0f) put_float(game, frame.at(0x88u), 0.0f);
    const float fov = curve(0x4Cu);
    const float fov_low = shot->fov_low;
    const float fov_high = shot->fov_high;
    const u32 springs[4] = {self + 0x31Cu, self + 0x348u, self + 0x374u, self + 0x3A0u};
    const u32 spring_values[4] = {frame.at(0x84u), frame.at(0x88u), frame.at(0x94u), frame.at(0x98u)};
    if (word(game, reset_slot) != 0u) {
        for (int k = 0; k < 4; ++k) func_08926384(game, springs[k], float_at(game, spring_values[k]));
    }
    float last_spring = 0.0f;
    for (int k = 0; k < 4; ++k) {
        last_spring = float_at(game, spring_values[k]);
        put_float(game, spring_values[k], step_toward_target_3(game, springs[k], last_spring));
    }
    for (u32 k = 0u; k < 16u; k += 4u) put_float(game, self + 0x50u + k, float_at(game, frame.at(0x64u) + k));
    const u32 target = frame.at(0xA4u);
    const u32 mode = shot->flags;
    if (((mode & 0x200u) != 0u && word(game, fresh_slot) != 0u) || (mode & 0xCu) == 0u) {
        const float tx = curve(0x40u);
        const float ty = curve(0x44u);
        const float tz = curve(0x48u);
        put_float(game, target + 8u, tz);
        put_float(game, target, tx);
        put_float(game, target + 4u, ty);
        put(game, target + 0xCu, 0u);
    } else {
        // f12 as the original leaves it at this call.
        const Ptr<Vector4> own = call_virtual(game, director, 0x38u, {director}, {(mode & 0x200u) != 0u ? t : last_spring}).v0;
        put_float(game, target, own->x);
        put_float(game, target + 4u, own->y + g_replay_camera_y_offset);
        put_float(game, target + 8u, own->z);
        put_float(game, target + 0xCu, own->w);
    }
    if ((shot->flags & 0x400u) != 0u) self->unit_value = 1.0f;
    const Ptr<Object_08918D88_1> view = address_of(self->f10);
    apply_shot_settings(game, self, view, shot);
    const u32 offset_vector = frame.at(4u);
    for (u32 k = 0u; k < 16u; k += 4u) put(game, offset_vector + k, word(game, frame.at(0x64u) + k));
    const u32 yaw_slot = frame.at(0x10Cu);
    const u32 roll_slot = frame.at(0x108u);
    put(game, yaw_slot, self + 0x64u);
    put(game, roll_slot, self + 0x68u);
    subtract_vector4(game, offset_vector, offset_vector, target);
    self->f10.f98 = std::sqrt(get_squared_length_vector4(game, offset_vector));
    const u32 look = frame.at(0x34u);
    for (u32 k = 0u; k < 16u; k += 4u) put(game, look + k, word(game, target + k));
    subtract_vector4(game, look, look, frame.at(0x64u));
    const u32 direction = frame.at(0x74u);
    for (u32 k = 0u; k < 16u; k += 4u) put(game, direction + k, word(game, look + k));
    const float distance = std::sqrt(get_squared_length_vector4(game, direction));
    const float length = std::sqrt(get_squared_length_vector4(game, direction));
    scale_vector4(game, direction, 1.0f / length);
    self->f10.f50 = compute_arcsine_checked(game, float_at(game, direction + 4u));
    self->f10.f54 = compute_arctangent2_checked(game, float_at(game, direction), float_at(game, direction + 8u)) - kPi;
    const float sway = self->unit_value;
    interpolate_values_by_key(game, &local_24, self, address_of(shot->f6C), 1u, t);
    self->f10.f58 = psp_mul(sway, psp_mul(local_24, kDegree));
    const float yaw = self->f10.f54;
    if (kPi < yaw) {
        self->f10.f54 = yaw - kTwoPi;
    } else if (yaw < -kPi) {
        self->f10.f54 = yaw + kTwoPi;
    }
    if ((shot->flags & 0x100u) != 0u) {
        const float half = compute_arctangent_2(game, 1.0f / ((distance + distance) / fov));
        const float degrees = psp_mul(half + half, float_of(0x42652EE1u));
        self->f10.f70 = degrees;
        if (degrees < fov_low) self->f10.f70 = fov_low;
        float clamped = self->f10.f70;
        if (fov_high < clamped) {
            clamped = fov_high;
            self->f10.f70 = fov_high;
        }
        self->f10.f70 = rescale_view_angle(game, clamped);
    } else {
        self->f10.f70 = fov;
    }
    if ((shot->flags & 0xCu) != 0u) {
        const u32 angles[4] = {self + 0x20Cu, self + 0x268u, self + 0x2C4u, self + 0x2F0u};
        const Ptr<float> pitch_field = address_of(self->f10.f50);
        if (word(game, reset_slot) != 0u) {
            func_08926384(game, angles[0], *pitch_field);
            func_08926384(game, angles[1], float_at(game, word(game, yaw_slot)));
            func_08926384(game, angles[2], float_at(game, word(game, roll_slot)));
            func_08926384(game, angles[3], self->f10.f70);
        }
        *pitch_field = Class_08CC6198_step_angle_follower(game, angles[0], *pitch_field, float_at(game, frame.at(0x84u)));
        const float yaw_next = Class_08CC6198_step_angle_follower(game, angles[1], float_at(game, word(game, yaw_slot)), float_at(game, frame.at(0x88u)));
        put_float(game, word(game, yaw_slot), yaw_next);
        const float roll_next = step_toward_target_3(game, angles[2], float_at(game, word(game, roll_slot)));
        put_float(game, word(game, roll_slot), roll_next);
        self->f10.f70 = step_toward_target_3(game, angles[3], self->f10.f70);
    }
    if ((shot->flags & 0xCu) == 4u) {
        const float pitch = self->f10.f50;
        const float lead = compute_half_scaled_cosine(game, pitch, psp_mul(self->f10.f70, kDegree), g_replay_camera_lead);
        self->f10.f50 = pitch + lead;
    }
    const float scale = g_replay_camera_scale;
    const float fov_now = self->f10.f70;
    const Ptr<float> heading = word(game, yaw_slot);
    *heading += psp_mul(psp_mul(psp_mul(float_at(game, frame.at(0x94u)), fov_now), 0.5f), kDegree);
    self->f10.f50 -= psp_mul(psp_mul(psp_mul(float_at(game, frame.at(0x98u)), fov_now), 0.5f), kDegree);
    const float near_limit = self->near_limit;
    const float angle = psp_mul(self->f10.f70, kDegree);
    const float far_plane = psp_mul(near_limit, scale) / compute_tangent_2(game, angle);
    self->f10.f74 = far_plane;
    if (far_plane < near_limit) self->f10.f74 = near_limit;
    if (1000.0f < self->f10.f74) self->f10.f74 = 1000.0f;
    const float tangent = compute_tangent_2(game, psp_mul(angle, 0.5f));
    const float lens = psp_mul(g_replay_camera_lens_numerator / (tangent + tangent), g_replay_camera_lens_factor);
    self->f10.f7C = truncated_word(lens);
    func_08B4E648(game, view);
    const u32 matrix = frame.at(0xC0u);
    for (u32 k = 0u; k < 0x40u; k += 4u) put(game, matrix + k, 0u);
    put_float(game, matrix + 0x30u, self->f10.f40);
    put_float(game, matrix + 0x34u, self->f10.f44);
    put_float(game, matrix + 0x38u, self->f10.f48);
    put_float(game, matrix, 1.0f);
    put_float(game, matrix + 0x14u, 1.0f);
    put_float(game, matrix + 0x28u, 1.0f);
    put_float(game, matrix + 0x3Cu, 1.0f);
    func_08B4E9D4(game, view, matrix);
    rotate_about_y(game, view, float_at(game, word(game, yaw_slot)));
    rotate_about_x(game, view, self->f10.f50);
    rotate_about_z(game, view, -float_at(game, word(game, roll_slot)));
    put_float(game, frame.at(0x20u), 1.0f);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    transform_vector4_by_matrix(game, self + 0x1E4u, view, frame.at(0x14u));
    const u32 flags = g_default_flags;
    self->flags = flags;
    if ((shot->flags & 0x1000u) != 0u) self->flags = flags | 0x80u;
    return flags | 0x80u;
}

// 0x08919E50 (a0 = object, 0x40-byte frame): constructor. Base 0x08926D60(this); the two vtable words at +0x20C /
// +0x268 and the derived ones at +0x238 / +0x294 / +0x3CC are stored right after their 0x089263EC call (+0x294 before the first
// 0x08926398, in its delay slot); the six
// 0x08926398 members are +0x2C4, +0x2F0, the two frame slots sp+4 / sp+0 (re-read from the stack for the calls, as the
// asm does) which hold +0x31C / +0x348, then +0x374 and +0x3A0. Six 0x08926488 / two 0x08926514 string setters follow
// (the byte global 0x08CF212C = 0 sits in the first one's delay slot), then 0x08B62344(0xF0), 0x0891C35C(that result) —
// its v0 is the function's — and the flags of 0x08C8A87C into +0x410.
GT_FUNCTION(0x08919E50u, func_08919E50, Word, (Game &game, Ptr<Object_08918B40> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08926514> member_20C = address_of(self->f20C);
    const Ptr<Object_08926514> member_268 = address_of(self->f268);
    const u32 member_2C4 = self + 0x2C4u;
    const u32 member_2F0 = self + 0x2F0u;
    const u32 member_374 = self + 0x374u;
    const u32 member_3A0 = self + 0x3A0u;
    const Ptr<Object_08926398> member_3CC = address_of(self->f3CC);
    Class_08CC60B8_construct_2(game, address_of(self->method_table));
    self->method_table = methods_08CC5AE8;
    self->first_table = 0u;
    self->second_table = 0u;
    local_4 = self + 0x31Cu;
    local_0 = self + 0x348u;
    self->previous = 0u;
    Class_08CC6130_construct_2(game, pointer_cast<Object_08926398>(member_20C));
    self->f20C.method_table = methods_08CC6198;
    Class_08CC6130_construct_2(game, self + 0x238u);
    self->f20C.extra_value.method_table = methods_08CC6150;
    Class_08CC6130_construct_2(game, pointer_cast<Object_08926398>(member_268));
    self->f268.method_table = methods_08CC6198;
    Class_08CC6130_construct_2(game, self + 0x294u);
    self->f268.extra_value.method_table = methods_08CC6150;
    Class_08CC6130_construct(game, member_2C4);
    Class_08CC6130_construct(game, member_2F0);
    Class_08CC6130_construct(game, local_4);
    Class_08CC6130_construct(game, local_0);
    Class_08CC6130_construct(game, member_374);
    Class_08CC6130_construct(game, member_3A0);
    Class_08CC6130_construct_2(game, member_3CC);
    self->f3CC.method_table = pointer_cast<Object_08926398_0>(methods_08CC61E0);
    g_interpolation_flag = 0u;
    Class_08CC6198_set_values_and_reset_extra(game, member_20C, &g_08CDDB38, 1u);
    Class_08CC6198_set_values_and_reset_extra(game, member_268, &g_08CDDB38, 1u);
    set_values_and_notify(game, member_2C4, &g_08CDDB68, 1u);
    set_values_and_notify(game, member_2F0, &g_08CDDB50, 1u);
    set_values_and_notify(game, local_4, &g_08CDDB98, 1u);
    set_values_and_notify(game, local_0, &g_08CDDB98, 1u);
    set_values_and_notify(game, member_374, &g_08CDDB80, 1u);
    set_values_and_notify(game, member_3A0, &g_08CDDB80, 1u);
    set_values_and_notify(game, pointer_cast<Object_08926488>(member_3CC), &g_08CDDB20, 1u);
    const u32 flags = g_default_flags;
    self->unit_value = 1.0f;
    self->flags = flags;
    self->f3FC = 1u;
    self->list = 0u;
    self->f404 = 0u;
    self->f408 = 0u;
    self->elapsed_time = 0.0f;
    const Ptr<Object_0891A698> made = static_cast<u32>(operator_new(game, 0xF0u));
    const u32 result = func_0891C35C(game, made);
    self->near_limit = 0.1f;
    self->block = made;
    self->timer = 0.0f;
    return result;
}

// construct_big_scene_subobject(this): a constructor. Class_08CC60B8_construct_2(this); this[0] = D_08CC5AE8; this[0x1F8] = this[0x1FC] = this[0x200] = 0; four sub-objects at this + 0x20C, 0x238, 0x268 and 0x294 are built by Class_08CC6130_construct_2 and take their vtable words (D_08CC6198 / D_08CC6150) in the delay slots; Class_08CC6130_construct builds the six at this + 0x2C4, 0x2F0, 0x31C, 0x348, 0x374 and 0x3A0 and Class_08CC6130_construct_2 the one at
// this + 0x3CC (this[0x3CC] = D_08CC61E0); Class_08CC6198_set_values_and_reset_extra(sub, D_08CDDB38, 1) for the first two, set_values_and_notify(sub, name, 1) for the other seven (names D_08CDDB68, D_08CDDB50, D_08CDDB98 twice, D_08CDDB80 twice and D_08CDDB20); the byte at D_08CF212C is cleared in the delay slot of the first Class_08CC6198_set_values_and_reset_extra; this[0x3F8] = 1.0f, this[0x3FC] = 1, this[0x400] = this[0x404] = 0,
// this[0x408] = 0, this[0x40C] = 0, this[0x410] = the word at D_08C8A87C; o = func_0891C35C(operator_new(0xF0)) is stored in this[0x204], this[0x208] = 0, this[0x414] = 0.1f. v0 = func_0891C35C's result.
GT_FUNCTION(0x0891A088u, construct_big_scene_subobject, Void, (Game &game, Ptr<Object_08918B40> self)) {
    GT_FRAME(0x40u);
    Class_08CC60B8_construct_2(game, address_of(self->method_table));
    self->method_table = methods_08CC5AE8;
    self->first_table = 0u;
    self->second_table = 0u;
    self->previous = 0u;  // the delay slot of the first Class_08CC6130_construct_2
    Class_08CC6130_construct_2(game, self + 0x20Cu);
    self->f20C.method_table = methods_08CC6198;
    Class_08CC6130_construct_2(game, self + 0x238u);
    self->f20C.extra_value.method_table = methods_08CC6150;
    Class_08CC6130_construct_2(game, self + 0x268u);
    self->f268.method_table = methods_08CC6198;
    Class_08CC6130_construct_2(game, self + 0x294u);
    self->f268.extra_value.method_table = methods_08CC6150;
    for (const u32 offset : {0x2C4u, 0x2F0u, 0x31Cu, 0x348u, 0x374u, 0x3A0u}) (void)Class_08CC6130_construct(game, self + offset);
    Class_08CC6130_construct_2(game, address_of(self->f3CC));
    self->f3CC.method_table = pointer_cast<Object_08926398_0>(methods_08CC61E0);
    g_interpolation_flag = 0u;  // the delay slot of the first Class_08CC6198_set_values_and_reset_extra
    Class_08CC6198_set_values_and_reset_extra(game, address_of(self->f20C), &g_08CDDB38, 1u);
    Class_08CC6198_set_values_and_reset_extra(game, address_of(self->f268), &g_08CDDB38, 1u);
    set_values_and_notify(game, self + 0x2C4u, &g_08CDDB68, 1u);
    set_values_and_notify(game, self + 0x2F0u, &g_08CDDB50, 1u);
    set_values_and_notify(game, self + 0x31Cu, &g_08CDDB98, 1u);
    set_values_and_notify(game, self + 0x348u, &g_08CDDB98, 1u);
    set_values_and_notify(game, self + 0x374u, &g_08CDDB80, 1u);
    set_values_and_notify(game, self + 0x3A0u, &g_08CDDB80, 1u);
    set_values_and_notify(game, self + 0x3CCu, &g_08CDDB20, 1u);
    self->unit_value = float_of(0x3F800000u);
    self->flags = g_default_flags;
    self->f3FC = 1u;
    self->list = 0u;
    self->f404 = 0u;
    self->f408 = 0u;
    self->elapsed_time = 0.0f;  // the delay slot of the jal
    const Ptr<Object_0891A698> raw = static_cast<u32>(operator_new(game, 0xF0u));
    func_0891C35C(game, raw);
    self->near_limit = float_of(0x3DCCCCCDu);
    self->block = raw;
    self->timer = 0.0f;
}

GT_FUNCTION(0x0891A2C0u, destroy_child_and_reset_tables, Word, (Game &game, Ptr<Object_08918B40> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC5AE8;
        const Ptr<Object_0891A698> child = self->block;
        if (child != 0u) {
            const Ptr<Object_0891A2C0_vt> vt = child->method_table;
            call_pointer(game, vt->destroy_method, {child});
            self->block = 0u;
        }
        const u32 table = pointer_cast<Object_08927350_2>(methods_08CC6130);
        self->f20C.method_table = table;
        self->f3CC.method_table = table;
        self->f3A0 = table;
        self->f374 = table;
        self->f348 = table;
        self->f31C = table;
        self->f2F0 = table;
        self->f2C4 = table;
        self->f268.extra_value.method_table = table;
        self->f268.method_table = table;
        self->f20C.extra_value.method_table = table;
    }
    return func_08925FF8(game, address_of(self->method_table));
}

// 0x0891A454: 0x08926D60(a0) then the vtable 0x08CC5B98 at +0.
GT_FUNCTION(0x0891A454u, Class_08CC5B98_construct, Word, (Game &game, Ptr<Object_0891A454> self)) {
    GT_FRAME(0x10u);
    Class_08CC60B8_construct_2(game, address_of(self->method_table));
    self->method_table = methods_08CC5B98;
    return methods_08CC5B98;
}

GT_FUNCTION(0x0891A484u, Class_08CC5B98_construct_2, Void, (Game &game, Ptr<Object_0891A454> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CC60B8_construct_2(game, address_of(self->method_table));
    }
    self->method_table = methods_08CC5B98;
}

GT_FUNCTION(0x0891A4B4u, func_0891A4B4, Word, (Game &game, Ptr<Object_0891A454> self)) {
    self->method_table = methods_08CC5B98;
    return func_08925FF8(game, address_of(self->method_table));
}

GT_FUNCTION(0x0891A4C4u, Class_08CC5B98_destroy, Word, (Game &game, Ptr<Object_0891A454> self)) {
    self->method_table = methods_08CC5B98;
    return func_08925FF8(game, address_of(self->method_table));
}

GT_FUNCTION(0x0891A4D4u, Class_08CC5B98_destroy_and_free, Void, (Game &game, Ptr<Object_0891A454> self)) {
    self->method_table = methods_08CC5B98;
    {
        GT_FRAME(0x10u);
        func_08925FF8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x0891A538u, func_0891A538, Void, (Game &)) {
}

GT_FUNCTION(0x0891A540u, func_0891A540, Void, (Game &)) {
}

GT_FUNCTION(0x0891A548u, func_0891A548, Void, (Game &game, Ptr<Object_0891A548> self, float value)) {
    self->f80 = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x0891A550u, func_0891A550, Void, (Game &game, Ptr<Object_0891A454> self, u32 value)) {
    self->f90 = value;
}

// func_08AF4458 with other constants:
GT_FUNCTION(0x0891A558u, func_0891A558, Void, (Game &game, Ptr<Object_0891A454> self, float value)) {
    self->ten = value;
}

GT_FUNCTION(0x0891A560u, func_0891A560, Word, (Game &)) {
    return 2049u;
}

// Object with a vtable word (0x08CC5BF0) at +0; child at +0x1F8: its vtable slot 4 is called with the child, the field cleared;
// then tail call 0x08925FF8 with this.
GT_FUNCTION(0x0891A568u, func_0891A568, Word, (Game &game, Ptr<Object_0891A568> self)) {
    GT_FRAME(0x10u);
    low_word_before(game, methods_08CC5BF0);
    self->method_table = methods_08CC5BF0;
    const Ptr<Object_0891A698> child = self->child;
    if (child != 0u) {
        call_slot(game, child, 0x4u, {child});
        self->child = 0u;
    }
    frame.close();
    return func_08925FF8(game, address_of(self->method_table));
}

GT_FUNCTION(0x0891A5B8u, Class_08CC5BF0_destroy, Word, (Game &game, Ptr<Object_0891A568> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0891A698> member = self->child;
        self->method_table = methods_08CC5BF0;
        if (member != 0u) {
            call_pointer(game, member->method_table->destroy_method, {member});
            self->child = 0u;
        }
    }
    return func_08925FF8(game, address_of(self->method_table));
}

GT_FUNCTION(0x0891A608u, Class_08CC5BF0_destroy_and_free, Void, (Game &game, Ptr<Object_0891A568> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0891A698> member = self->child;
        self->method_table = methods_08CC5BF0;
        if (member != 0u) {
            call_pointer(game, member->method_table->destroy_method, {member});
            self->child = 0u;
        }
        func_08925FF8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x0891A690u, func_0891A690, Void, (Game &)) {
}

GT_FUNCTION(0x0891A698u, func_0891A698, Float, (Game &game, Ptr<Object_0891A698> self)) {
    return self->fC;
}

// Sets the pair at +0xC, +0x10 and keeps the values it had at +0x24, +0x20.
GT_FUNCTION(0x0891A6A0u, set_pair_keeping_previous, Void, (Game &game, Ptr<Object_0891A698> self, float first, float second)) {
    const float previous_first = self->fC;
    const float previous_second = self->f10;
    bits(self->fC) = bits_of(first);
    bits(self->f10) = bits_of(second);
    bits(self->previous_second) = bits_of(previous_second);
    bits(self->previous_first) = bits_of(previous_first);
}

// func_0891A6BC(this): +0x204 = 0.08 (0x3DA3D70A), +0x200 = 0.
GT_FUNCTION(0x0891A6BCu, func_0891A6BC, Void, (Game &game, Ptr<Object_0891A6BC> self)) {
    self->pull_factor = float_of(0x3DA3D70Au);
    self->f200 = 0.0f;
}

// The same as func_0891A568 with the vtable word 0x08CC5C48.
GT_FUNCTION(0x0891A6D4u, func_0891A6D4, Word, (Game &game, Ptr<Object_0891A6BC> self)) {
    GT_FRAME(0x10u);
    low_word_before(game, methods_08CC5C48);
    self->method_table = methods_08CC5C48;
    const Ptr<Object_0891A698> child = self->child;
    if (child != 0u) {
        call_slot(game, child, 0x4u, {child});
        self->child = 0u;
    }
    frame.close();
    return func_08925FF8(game, address_of(self->method_table));
}

GT_FUNCTION(0x0891A724u, Class_08CC5C48_destroy, Word, (Game &game, Ptr<Object_0891A6BC> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0891A698> member = self->child;
        self->method_table = methods_08CC5C48;
        if (member != 0u) {
            call_pointer(game, member->method_table->destroy_method, {member});
            self->child = 0u;
        }
    }
    return func_08925FF8(game, address_of(self->method_table));
}

GT_FUNCTION(0x0891A774u, Class_08CC5C48_destroy_and_free, Void, (Game &game, Ptr<Object_0891A6BC> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0891A698> member = self->child;
        self->method_table = methods_08CC5C48;
        if (member != 0u) {
            call_pointer(game, member->method_table->destroy_method, {member});
            self->child = 0u;
        }
        func_08925FF8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x0891A7CCu, func_0891A7CC, Void, (Game &game, Ptr<Object_0891A698> self, float first, float second)) {
    bits(self->f18) = bits_of(second);
    bits(self->f14) = bits_of(first);
}

GT_FUNCTION(0x0891A854u, func_0891A854, Void, (Game &game, Ptr<Object_0891A854> self, u32 integer_value)) {
    const float float_value = static_cast<float>(static_cast<s32>(integer_value));
    self->float_bits = bits_of(float_value);
}

GT_FUNCTION(0x0891A864u, func_0891A864, Float, (Game &game, Ptr<Object_0891A698> self)) {
    return self->angle;
}

GT_FUNCTION(0x0891A86Cu, func_0891A86C, Float, (Game &game, Ptr<Object_0891A86C> self)) {
    return func_0891A864(game, self->f1F8);
}

GT_FUNCTION(0x0891A874u, func_0891A874, Float, (Game &game, Ptr<Object_0891A698> self)) {
    return self->f10;
}

// Float setters: this->[offset] = f12.
GT_FUNCTION(0x0891A87Cu, func_0891A87C, Void, (Game &game, Ptr<Object_0891A698> self, float value)) {
    self->angle = value;
}

GT_FUNCTION(0x0891A884u, func_0891A884, Void, (Game &game, Ptr<Object_0891A698> self, float first, float second, float third)) {
    bits(self->fE4) = bits_of(first);
    bits(self->fEC) = bits_of(third);
    bits(self->fE8) = bits_of(second);
}

// 0x0891A898: copy the four floats at source + 0xD4 to dest; f0 ends as the fourth, f1 as the third.
GT_FUNCTION(0x0891A898u, copy_second_vector, Void, (Game &game, u32 dest, Ptr<Object_0891A698> source_object)) {
    const u32 source = source_object + 0xD4u;
    for (u32 i = 0; i < 0x10u; i += 4u) {
        const float value = float_at(game, source + i);
        if (i == 8u) ;
        put(game, dest + i, bits_of(value));
    }
}

GT_FUNCTION(0x0891A8C4u, get_child_second_vector, Void, (Game &game, u32 value, Ptr<Object_0891A6BC> origin)) {
    GT_FRAME(0x10u);
    {
        const u32 self = value;
        copy_second_vector(game, self, origin->child);
    }
}

// set_vector with other constants:
GT_FUNCTION(0x0891A98Cu, set_vector_from_source, Word, (Game &game, Ptr<Object_0891A98C> self, Ptr<Object_0891A98C_1> source)) {
    const Ptr<Object_0891A98C_result> destination = address_of(self->f60);
    destination->f0 = source->f0;
    destination->f4 = source->f4;
    destination->f8 = source->f8;
    destination->fC = source->fC;
    return destination;
}

// 0x0891A9B4: copy the four floats at source + 0xC4 to dest; f0 ends as the fourth, f1 as the third.
GT_FUNCTION(0x0891A9B4u, copy_first_vector, Void, (Game &game, u32 dest, Ptr<Object_0891A698> source_object)) {
    const u32 source = source_object + 0xC4u;
    for (u32 i = 0; i < 0x10u; i += 4u) {
        const float value = float_at(game, source + i);
        if (i == 8u) ;
        put(game, dest + i, bits_of(value));
    }
}

GT_FUNCTION(0x0891A9E0u, get_child_first_vector, Void, (Game &game, u32 value, Ptr<Object_0891A6BC> origin)) {
    GT_FRAME(0x10u);
    {
        const u32 self = value;
        copy_first_vector(game, self, origin->child);
    }
}

GT_FUNCTION(0x0891AA0Cu, func_0891AA0C, Word, (Game &game, Ptr<Object_0891AA0C> self, Ptr<Object_0891AA0C_1> source)) {
    const Ptr<Object_0891AA0C_result> destination = address_of(self->f1E4);
    destination->f0 = source->f0;
    destination->f4 = source->f4;
    destination->f8 = source->f8;
    destination->fC = source->fC;
    return destination;
}

// 0x0891AB20 (a0 = object, a1 = value): advance the a0+0x1F8 object's timer by 0.2 and set its float, store a1 at its
// +8, then run 0x0892632C(a0+0x10) and 0x08B4A774(a0+0x1E4, a0+0x10, {0,0,0,1.0f}).
GT_FUNCTION(0x0891AB20u, Class_08CC5BF0_advance_timer_and_transform, Void, (Game &game, Ptr<Object_0891A568> self, Ptr<Object_08865F04_2> value)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0891A698> inner = self->child;
    const float timer = func_0891A698(game, inner);
    const float scale = std::bit_cast<float>(0x3E4CCCCDu);  // 0.2f
    set_pair_keeping_previous(game, inner, timer + scale, 0.0f);
    const Ptr<Object_0891A698> holder = self->child;
    holder->f8 = value;
    apply_argument_along_chain(game, pointer_cast<Object_0892632C>(self->child), self + 0x10u);
    put(game, frame.at(0), 0u);
    put(game, frame.at(4), 0u);
    put(game, frame.at(8), 0u);
    put_float(game, frame.at(0xCu), 1.0f);
    transform_vector4_by_matrix(game, self + 0x1E4u, self + 0x10u, frame.at(0));
}

// Per-frame control of the object from the pad: moves its position (+0x1E4) and angles (+0x60..+0x68),
// speed factor (+0xA4) and distance (+0x80), then rebuilds its matrix at +0x10.
GT_FUNCTION(0x0891B028u, Class_08CC5B98_update_transform_from_pad, Word, (Game &game, Ptr<Object_0891A454> self)) {
    GT_FRAME(0xB0u);
    const u32 pad = func_089260EC(game, pointer_cast<Object_089260EC>(self));
    const auto axis = [&](u32 index) { return call_virtual(game, pad, 0x30u, {pad, index}).f0; };
    const auto button = [&](u32 index) { return call_virtual(game, pad, 0x1Cu, {pad, index}).v0; };

    float stick_x = axis(0u);
    float stick_y = axis(4u);
    float side = -1.0f;
    if (button(1u) == 0u) side = 0.0f;
    float side_squared;
    if (button(2u) != 0u) {
        side_squared = 1.0f;
        side = 1.0f;
    } else {
        side_squared = psp_mul(side, side);
    }
    float vertical = -1.0f;
    if (button(3u) == 0u) vertical = 0.0f;
    float vertical_squared;
    if (button(4u) != 0u) {
        vertical_squared = 1.0f;
        vertical = 1.0f;
    } else {
        vertical_squared = psp_mul(vertical, vertical);
    }
    const u32 orbit = button(0x13u);
    const u32 modifier = button(0x12u);
    float x_curve;
    float y_curve;
    if (button(0x1Au) != 0u) {
        stick_y = 0.0f;
        stick_x = stick_y;
        x_curve = stick_y;
        y_curve = stick_y;
    } else {
        x_curve = psp_mul(stick_x, stick_x);
        y_curve = psp_mul(stick_y, stick_y);
    }
    if (vertical < 0.0f) vertical_squared = -vertical_squared;
    if (side < 0.0f) side_squared = -side_squared;
    if (stick_x < 0.0f) x_curve = -x_curve;
    if (stick_y < 0.0f) y_curve = -y_curve;
    float move_x = 0.0f;
    float move_y = 0.0f;
    if (modifier == 0u) {
        move_y = psp_mul(y_curve, 3.0f);
        move_x = psp_mul(x_curve, 3.0f);
    }
    const float side_speed = psp_mul(side_squared, 3.0f);
    const float vertical_speed = psp_mul(vertical_squared, 3.0f);
    const u32 reset = button(0x1Cu);
    const Ptr<Vector3> angles = address_of(self->angles);
    if (reset != 0u && orbit != 0u) {
        self->f80 = float_of(0x42180000u);
        angles->z = 0.0f;
    }

    GT_LOCAL(Vector4, right, 0x10u);
    const u32 matrix = self + 0x10u;
    bits(right.x) = 0u;
    right.y = 1.0f;
    bits(right.z) = 0u;
    bits(right.w) = 0u;
    transform_vector4_by_matrix(game, address_of(right), matrix, address_of(right));
    float length = get_squared_length_vector4(game, &right);
    scale_vector4(game, &right.x, 1.0f / std::sqrt(length));
    const u32 forward = frame.at(0x20u);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x24u), 0u);
    put_float(game, frame.at(0x28u), 1.0f);
    put(game, frame.at(0x2Cu), 0u);
    transform_vector4_by_matrix(game, forward, matrix, forward);
    length = get_squared_length_vector4(game, forward);
    scale_vector4(game, forward, 1.0f / std::sqrt(length));

    float delta_x;
    float delta_y;
    float delta_z;
    if (orbit != 0u) {
        const float yaw = angles->y;
        const float negated = -vertical_speed;
        const float wave = compute_cosine_2(game, yaw);
        const float along_x = psp_mul(vertical_speed, wave);
        const float other = compute_sine_2(game, yaw);
        const float along_z = psp_mul(negated, other);
        const float shifted_x = along_x + 0.0f;
        scale_vector4(game, &right.x, -side_speed);
        const float zoom_step = move_y / 3.0f;
        const float distance = self->f80;
        const float right_x = right.x;
        const float minimum = float_of(0x358637BDu);
        const float base_z = along_z + 0.0f;
        delta_x = std::isnan(right_x) ? right_x + right_x : shifted_x + right_x;  // two NaNs: the original keeps the payload of right_x
        const float right_y = right.y;
        const float right_z = right.z;
        delta_y = right_y + 0.0f;
        float zoomed = distance + zoom_step;
        delta_z = base_z + right_z;
        if (zoomed < minimum) {
            zoomed = minimum;
        } else if (180.0f < zoomed) {
            zoomed = 180.0f;
        }
        self->f80 = zoomed;
    } else {
        const float pitch = self->angles.x;
        const float back = -move_y;
        const float wave_pitch = compute_cosine_2(game, pitch);
        const float yaw = angles->y;
        const float scaled = psp_mul(move_y, wave_pitch);
        const float other_yaw = compute_sine_2(game, yaw);
        const float forward_x = psp_mul(scaled, other_yaw);
        const float other_pitch = compute_sine_2(game, pitch);
        const float height = psp_mul(back, other_pitch);
        const float forward_x_base = forward_x + 0.0f;
        const float strafe_z = psp_mul(move_x, other_yaw);
        const float wave_yaw = compute_cosine_2(game, yaw);
        const float forward_z = psp_mul(scaled, wave_yaw);
        const float strafe_x = psp_mul(move_x, wave_yaw);
        delta_y = height + 0.0f;
        const float forward_z_base = forward_z + 0.0f;
        delta_x = forward_x_base + strafe_x;
        delta_z = forward_z_base - strafe_z;
    }

    const Ptr<Vector3> position = address_of(self->position);
    put_float(game, frame.at(0x0u), delta_x);
    put_float(game, frame.at(0x4u), delta_y);
    put_float(game, frame.at(0x8u), delta_z);
    put(game, frame.at(0xCu), 0u);
    add_vector4(game, address_of(position->x), address_of(position->x), frame.at(0x0u));

    float wrapped;
    if (orbit == 0u) {
        const float rate = float_of(0xBC23D70Au);
        const float turn_pitch = psp_mul(side_speed, rate);
        const float turn_yaw = psp_mul(vertical_speed, rate);
        wrapped = self->angles.y;
        const float old_pitch = self->angles.x;
        wrapped = wrapped + turn_yaw;
        self->angles.y = wrapped;
        self->angles.x = old_pitch + turn_pitch;
    } else {
        const float roll = self->angles.z;
        const float turn_roll = psp_mul(move_x, float_of(0xBC23D70Au));
        wrapped = self->angles.y;
        self->angles.z = roll + turn_roll;
    }
    const Ptr<float> yaw_address = address_of(self->angles.y);
    if (float_of(0x40490FDBu) < wrapped) {
        wrapped = wrapped - float_of(0x40C90FDBu);
        self->angles.y = wrapped;
    } else if (wrapped < float_of(0xC0490FDBu)) {
        self->angles.y = wrapped + float_of(0x40C90FDBu);
    }
    float pitch_now = angles->x;
    if (pitch_now < float_of(0xC0490FDBu)) {
        pitch_now = float_of(0xC0490FDBu);
        angles->x = pitch_now;
    }
    if (float_of(0x40490FDBu) < pitch_now) angles->x = float_of(0x40490FDBu);

    if (modifier != 0u) {
        float factor = self->factor;
        const float push = -stick_y;
        if (factor == 0.0f) {
            factor = 1.0f;
            self->factor = factor;
        }
        float sign = 1.0f;
        if (!(0.0f <= push)) sign = -1.0f;
        const float squared = psp_mul(push, push);
        const float scale = raise_to_power_checked(game, float_of(0x3F828F5Cu), std::isnan(squared) ? squared : psp_mul(sign, squared));
        self->factor = psp_mul(factor, scale);
    }

    func_08B4E648(game, matrix);
    const float position_z = position->z;
    const float position_x = position->x;
    const float position_y = position->y;
    put_float(game, frame.at(0x50u), position_x);
    put_float(game, frame.at(0x54u), position_y);
    put_float(game, frame.at(0x58u), position_z);
    put_float(game, frame.at(0x5Cu), 1.0f);
    put_float(game, frame.at(0x20u), 1.0f);
    put_float(game, frame.at(0x34u), 1.0f);
    put_float(game, frame.at(0x48u), 1.0f);
    put(game, frame.at(0x30u), 0u);
    put(game, frame.at(0x40u), 0u);
    put(game, frame.at(0x24u), 0u);
    put(game, frame.at(0x44u), 0u);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x38u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x3Cu), 0u);
    put(game, frame.at(0x4Cu), 0u);
    func_08B4E9D4(game, matrix, forward);
    rotate_about_y(game, matrix, *yaw_address);
    rotate_about_x(game, matrix, angles->x);
    return rotate_about_z(game, matrix, angles->z);
}

// Per-frame orientation update for the driver state (state) and transform (world).
// The frame is 0x2E0 and the callees take addresses of its blocks, so every block is written where the original writes it.
GT_FUNCTION(0x0891B7D0u, Class_08CC5CA0_update_orientation_and_position, Void, (Game &game, Ptr<Object_0891A698> state, Ptr<Object_0886CBE8_1> world)) {
    GT_FRAME(0x2E0u);
    const Ptr<float> incoming = address_of(world->rotation_x);  // the incoming orientation
    const Ptr<Object_08926784> angle_x = address_of(state->angle_x);
    const Ptr<Object_08926784> angle_z = address_of(state->angle_z);
    const Ptr<float> angles = address_of(state->angles);
    const Ptr<Vector3> position = address_of(world->position);  // the incoming position
    const auto slot = [&](u32 offset) { return frame.at(offset); };
    const auto load = [&](u32 offset) { return word(game, slot(offset)); };
    const auto store = [&](u32 offset, u32 value) { put(game, slot(offset), value); };
    const auto load_f = [&](u32 offset) { return float_at(game, slot(offset)); };
    const auto store_f = [&](u32 offset, float value) { put_float(game, slot(offset), value); };
    const auto world_f = [&](u32 offset) { return float_at(game, world + offset); };

    // word(state + 8) is the object sweep_against_track_edges / cast_down_to_course_floor ask through +0x61C; the original reads the field at
    // each of the three places, so it is read again there.
    set_view_from_track_position(game, state, world, state->f8);
    func_08B4E648(game, world);
    if (state->f28 != 0u) {
        func_08926384(game, pointer_cast<Object_08926384>(angle_x), world_f(0x50u));
        func_08926384(game, state + 0x58u, world_f(0x54u));
        func_08926384(game, pointer_cast<Object_08926384>(angle_z), world_f(0x58u));
        *angles = world_f(0x50u);
        angles[1u] = world_f(0x54u);
        angles[2u] = world_f(0x58u);
        angles[3u] = world_f(0x5Cu);
        state->f28 = 0u;
    }

    // The transform's position as the fourth row of the matrix at 0x1C0.
    store(0x294u, world + 0x44u);
    store(0x290u, world + 0x48u);
    store_f(0x1F0u, world_f(0x40u));
    store_f(0x1F4u, world_f(0x44u));
    store_f(0x1F8u, world_f(0x48u));
    store_f(0x1FCu, 1.0f);
    store_f(0x1C0u, 1.0f);
    store(0x1D0u, 0u);
    store(0x1E0u, 0u);
    store(0x1C4u, 0u);
    store_f(0x1D4u, 1.0f);
    store(0x1E4u, 0u);
    store(0x1C8u, 0u);
    store(0x1D8u, 0u);
    store_f(0x1E8u, 1.0f);
    store(0x1CCu, 0u);
    store(0x1DCu, 0u);
    store(0x1ECu, 0u);
    func_08B4E9D4(game, world, slot(0x1C0u));

    // Keep the three orientation angles within pi of the incoming ones (the pi and 2*pi constants are the asm's).
    constexpr float kPi = 3.14159274f;     // 0x40490FDB
    constexpr float kTwoPi = 6.28318548f;  // 0x40C90FDB
    for (s32 i = 0; i != 3; ++i) {
        const Ptr<float> at = address_of(angles[i]);
        const float target = incoming[i];
        const float current = *at;
        const float distance = std::fabs(target - current);
        if (kPi < distance) *at = target < 0.0f ? current - kTwoPi : current + kTwoPi;
    }

    store_f(0x108u, *incoming);
    store_f(0x10Cu, incoming[1u]);
    store_f(0x110u, incoming[2u]);
    store_f(0x114u, incoming[3u]);
    subtract_vector4(game, slot(0x108u), slot(0x108u), angles);
    store_f(0x118u, load_f(0x108u));
    store_f(0x11Cu, load_f(0x10Cu));
    store_f(0x120u, load_f(0x110u));
    store_f(0x124u, load_f(0x114u));
    scale_vector4(game, slot(0x118u), state->scale);
    add_vector4(game, angles, angles, slot(0x118u));

    const float first = Class_08CC6178_turn_heading_toward_angle(game, angle_x, *incoming);
    store_f(0x78u, angles[1u]);
    store_f(0x74u, first);
    const float second = Class_08CC6178_turn_heading_toward_angle(game, angle_z, incoming[2u]);
    store_f(0x7Cu, second);
    rotate_about_y(game, world, load_f(0x78u));
    rotate_about_x(game, world, load_f(0x74u));
    rotate_about_z(game, world, load_f(0x7Cu));

    for (u32 at = 0x188u; at <= 0x19Cu; at += 4u) store(at, 0u);
    put8(game, slot(0x1B4u), 0u);
    if (!(state->f10 == 0.0f)) {  // `c.eq.s` against zero on the object's own +0x10 (bc1t skips)
        store_f(0x3Cu, state->previous_second);
        store_f(0x40u, state->previous_first);
        compute_offset_track_point(game, slot(0x68u), state, slot(0x3Cu));
        store_f(0x80u, load_f(0x68u));
        store_f(0x84u, load_f(0x6Cu));
        store_f(0x88u, load_f(0x70u));
        store_f(0x34u, state->f10);
        store_f(0x38u, state->fC);
        compute_offset_track_point(game, slot(0x5Cu), state, slot(0x34u));
        store_f(0x8Cu, load_f(0x5Cu));
        store_f(0x90u, load_f(0x60u));
        store_f(0x94u, load_f(0x64u));
        sweep_against_track_edges(game, slot(0x158u), pointer_cast<Object_088C9544_1>(state->f8->race_session.channel.tail), slot(0x80u), slot(0x8Cu));
        store_f(0x188u, load_f(0x158u));
        store_f(0x18Cu, load_f(0x15Cu));
        store_f(0x190u, load_f(0x160u));
        store_f(0x194u, load_f(0x164u));
        store_f(0x198u, load_f(0x168u));
        store_f(0x19Cu, load_f(0x16Cu));
        store_f(0x1A0u, load_f(0x170u));
        store_f(0x1A4u, load_f(0x174u));
        store_f(0x1A8u, load_f(0x178u));
        store_f(0x1ACu, load_f(0x17Cu));
        store_f(0x1B0u, load_f(0x180u));
        put8(game, slot(0x1B4u), u8_at(game, slot(0x184u)));
        if (u8_at(game, slot(0x184u)) == 1u) {
            store_f(0x50u, load_f(0x8Cu));
            store_f(0x54u, load_f(0x90u));
            store_f(0x58u, load_f(0x94u));
            subtract_vector3(game, slot(0x50u), slot(0x50u), slot(0x1A0u));
            store_f(0xA4u, load_f(0x50u));
            store_f(0xA8u, load_f(0x54u));
            store_f(0xACu, load_f(0x58u));
            func_08B4E648(game, slot(0x200u));
            rotate_about_z(game, slot(0x200u), -load_f(0x7Cu));
            rotate_about_x(game, slot(0x200u), -load_f(0x74u));
            rotate_about_y(game, slot(0x200u), -load_f(0x78u));
            // The matrix at 0x240: identity with the negated position in its fourth row.
            store_f(0x270u, -position->x);
            store_f(0x274u, -world_f(0x44u));
            store_f(0x278u, -world_f(0x48u));
            store_f(0x26Cu, 0.0f);
            store_f(0x240u, 1.0f);
            store(0x250u, 0u);
            store(0x260u, 0u);
            store(0x244u, 0u);
            store_f(0x254u, 1.0f);
            store(0x264u, 0u);
            store(0x248u, 0u);
            store(0x258u, 0u);
            store_f(0x268u, 1.0f);
            store(0x24Cu, 0u);
            store(0x25Cu, 0u);
            store_f(0x27Cu, 1.0f);
            func_08B4E9D4(game, slot(0x200u), slot(0x240u));
            store_f(0x128u, load_f(0xA4u));
            store_f(0x12Cu, load_f(0xA8u));
            store_f(0x130u, load_f(0xACu));
            store_f(0x134u, 1.0f);
            transform_vector4_by_matrix(game, slot(0x138u), slot(0x200u), slot(0x128u));
        }
        // The matrix at 0x240 again, this time with the angle in its fourth row.
        store_f(0x270u, state->f10);
        store_f(0x26Cu, 0.0f);
        store_f(0x240u, 1.0f);
        store(0x250u, 0u);
        store(0x260u, 0u);
        store(0x244u, 0u);
        store_f(0x254u, 1.0f);
        store(0x264u, 0u);
        store(0x274u, 0u);
        store(0x248u, 0u);
        store(0x258u, 0u);
        store_f(0x268u, 1.0f);
        store(0x278u, 0u);
        store_f(0x27Cu, 1.0f);
        store(0x24Cu, 0u);
        store(0x25Cu, 0u);
        func_08B4E9D4(game, world, slot(0x240u));
        store(0x1F4u, 0xFFFFFFFFu);
        store(0x1F0u, 0u);
        store(0xF8u, 0u);
        store(0xFCu, 0u);
        store(0x100u, 0u);
        store_f(0x104u, 1.0f);
        transform_vector4_by_matrix(game, position, world, slot(0xF8u));
        store_f(0x98u, position->x);
        store_f(0x9Cu, world_f(0x44u) + 100.0f);
        store_f(0xA0u, world_f(0x48u));
        if (cast_down_to_course_floor(game, pointer_cast<Object_088D2D10>(state->f8->race_session.channel.tail), slot(0x1C0u), slot(0x98u)) != 0u) {
            store_f(0xA4u, load_f(0x1C0u));
            store_f(0xA8u, load_f(0x1C4u));
            store_f(0xACu, load_f(0x1C8u));
            store_f(0x240u, load_f(0x1DCu));
            store_f(0x244u, load_f(0x1E0u));
            store_f(0x248u, load_f(0x1E4u));
            store_f(0x24Cu, load_f(0x1E8u));
            if (1.0f <= load_f(0x1E0u)) {
                store_f(0x148u, 0.0f);
                store_f(0x14Cu, 0.0f);
                store_f(0x150u, 0.0f);
                store_f(0x154u, 1.0f);
            } else {
                // The half-angle pair sqrt((1 - w) / 2), sqrt((w + 1) / 2) and the axis built from the matrix.
                const float low_half = std::sqrt(psp_mul(1.0f - load_f(0x1E0u), 0.5f));
                const float high_half = std::sqrt(psp_mul(load_f(0x1E0u) + 1.0f, 0.5f));
                store_f(0x44u, 0.0f);
                store_f(0x48u, 1.0f);
                store_f(0x4Cu, 0.0f);
                store(0x04u, slot(0x240u));
                const u64 by_value = func_08BDCC84(game, slot(0x44u), slot(0x04u));
                const u32 by_low = static_cast<u32>(by_value);
                const u32 by_high = static_cast<u32>(by_value >> 32);
                store(0x28u, by_high);
                store(0x284u, by_high);
                store(0x24u, by_low);
                store(0x280u, by_low);  // the delay slot of the next call
                const u32 second_pair = func_08BDCC98(game, slot(0x24u));
                store(0x08u, second_pair);
                const u64 with_float = func_08BDCCA0(game, slot(0x08u), low_half);
                const Ptr<Object_0891B7D0_with_low> with_low = static_cast<u32>(with_float);
                const u32 with_high = static_cast<u32>(with_float >> 32);
                store(0x30u, with_high);
                store(0x280u, with_low);
                store(0x284u, with_high);
                store(0x2Cu, with_low);
                const Ptr<Object_0891B7D0_pair_pointer> pair_pointer = with_low->f0;  // the pair above: 0x24, whose +4 holds 0x04
                const Ptr<Vector3> matrix_pointer = pair_pointer->f4->f0;  // 0x04 holds the matrix at 0x240
                store_f(0xB0u, matrix_pointer->x);
                store_f(0xB4u, matrix_pointer->y);
                store_f(0xB8u, matrix_pointer->z);
                compute_cross_product(game, slot(0xBCu), pair_pointer->f0, slot(0xB0u));
                normalize_vector(game, slot(0x138u), slot(0xBCu));
                scale_vector(game, slot(0x128u), slot(0x138u), slot(0x30u));
                store_f(0x148u, load_f(0x128u));
                store_f(0x14Cu, load_f(0x12Cu));
                store_f(0x150u, load_f(0x130u));
                store_f(0x154u, high_half);
            }
            // Both half-angle paths land here.
            const float angle = psp_mul(state->angle, 0.5f);
            const u64 rotation = float_to_double(game, angle);
            const u32 rot_low = static_cast<u32>(rotation);
            const u32 rot_high = static_cast<u32>(rotation >> 32);
            const u64 sine = reduce_to_quadrant_swapped(game, rot_low, rot_high);
            const u32 sine_low = static_cast<u32>(sine);
            const u32 sine_high = static_cast<u32>(sine >> 32);
            const float sin_half = double_to_float(game, sine_low, sine_high);
            const u64 cosine = reduce_to_quadrant(game, rot_low, rot_high);
            const u32 cos_low = static_cast<u32>(cosine);
            const u32 cos_high = static_cast<u32>(cosine >> 32);
            const float cos_half = double_to_float(game, cos_low, cos_high);
            store_f(0x20Cu, cos_half);
            store_f(0x204u, sin_half);
            store(0x208u, 0u);
            store_f(0x200u, 0.0f);
            const u64 axis = func_08BAC248(game, slot(0x148u), slot(0x200u));
            const Ptr<Vector4> a = static_cast<u32>(axis);
            const Ptr<Vector4> b = static_cast<u32>(axis >> 32);
            const float aw = a->x, ax = a->y, ay = a->z,
                        az = a->w;
            const float bw = b->x, bx = b->y, by = b->z,
                        bz = b->w;
            // The quaternion product, in the original's operation order (store order: w, x, y, z).
            const float p_aw_by = psp_mul(aw, by);
            const float p_aw_bw = psp_mul(aw, bw);
            const float p_ay_bx = psp_mul(ay, bx);
            const float p_ax_bw = psp_mul(ax, bw);
            const float p_ax_by = psp_mul(ax, by);
            const float p_az_bz = psp_mul(az, bz);
            const float p_ay_bw = psp_mul(ay, bw);
            const float p_aw_bx = psp_mul(aw, bx);
            float x = p_ax_by - p_ay_bx;
            float w = p_az_bz - p_aw_bw;
            const float p_aw_bz = psp_mul(aw, bz);
            float z = p_aw_bx - p_ax_bw;
            float y = p_ay_bw - p_aw_by;
            const float p_ax_bx = psp_mul(ax, bx);
            const float p_ax_bz = psp_mul(ax, bz);
            const float p_ay_bz = psp_mul(ay, bz);
            const float p_az_bw = psp_mul(az, bw);
            const float p_az_bx = psp_mul(az, bx);
            w = w - p_ax_bx;
            z = z + p_ay_bz;
            const float p_ay_by = psp_mul(ay, by);
            const float p_az_by = psp_mul(az, by);
            x = x + p_aw_bz;
            y = y + p_ax_bz;
            w = w - p_ay_by;
            z = z + p_az_by;
            x = x + p_az_bw;
            y = y + p_az_bx;
            store_f(0x154u, w);
            state->quaternion_x = x;
            state->quaternion_y = y;
            state->quaternion_z = z;
            state->quaternion_w = w;
            store_f(0xB0u, -state->fE4);
            store_f(0xB4u, -state->fE8);
            store_f(0xB8u, -state->fEC);
            store_f(0x148u, x);
            store_f(0x14Cu, y);
            store_f(0x150u, z);
            const u64 negated = func_08BAE278(game, slot(0x148u), slot(0xB0u));
            const Ptr<Vector4> neg_low = static_cast<u32>(negated);
            const Ptr<Vector3> neg_high = static_cast<u32>(negated >> 32);
            rotate_vector_by_quaternion(game, slot(0xBCu), neg_low, neg_high);
            const u64 turned = func_08BDCCB8(game, slot(0xA4u), slot(0xBCu));
            const Ptr<float> turned_low = static_cast<u32>(turned);
            const Ptr<float> turned_high = static_cast<u32>(turned >> 32);
            store(0x00u, slot(0x240u));
            add_vector3_2(game, slot(0x138u), turned_low, turned_high);
            // The pitch correction: world's height above the surface the matrix at 0x240 describes.
            store_f(0x128u, float_at(game, load(0x00u)));
            store_f(0x12Cu, float_at(game, load(0x00u) + 4u));
            store_f(0x130u, float_at(game, load(0x00u) + 8u));
            const float slope = func_08BBBEC4(game, slot(0x138u), slot(0x128u));
            const float numerator = slope + load_f(0x24Cu);
            const float height = load_f(0xA8u) - numerator / load_f(0x244u);
            world->rotation_w = 1.0f;
            world->rotation_vector.position[0u] = load_f(0xA4u);
            world->rotation_vector.position[2u] = load_f(0xACu);
            world->rotation_vector.position[1u] = height;
            store_f(0xA8u, height);
        }
    }
    // The tail: the world transform, the orientation, and the angle of the final matrix.
    store(0xE8u, 0u);
    store(0xECu, 0u);
    store(0xF0u, 0u);
    store_f(0xF4u, 1.0f);
    transform_vector4_by_matrix(game, position, world, slot(0xE8u));
    func_08916468(game, get_static_zero_flag_instance(game), position);
    const u32 orientation = get_static_zero_flag_instance(game);
    store_f(0xD8u, state->quaternion_x);
    store_f(0xDCu, state->quaternion_y);
    store_f(0xE0u, state->quaternion_z);
    store_f(0xE4u, state->quaternion_w);
    set_global_four_floats(game, orientation, slot(0xD8u));
    (void)get_static_zero_flag_instance(game);
    func_089161DC(game, state->fC, state->f10);
    state->position_x = position->x;
    state->position_y = world_f(0x44u);
    state->position_z = world_f(0x48u);
    state->position_w = 1.0f;
    if (state->marker != 0u) {
        store_f(0x274u, 20.0f);  // 0x41A0
        store_f(0x27Cu, 1.0f);
        store_f(0x240u, 1.0f);
        store(0x250u, 0u);
        store(0x260u, 0u);
        store(0x270u, 0u);
        store(0x244u, 0u);
        store_f(0x254u, 1.0f);
        store(0x264u, 0u);
        store(0x248u, 0u);
        store(0x258u, 0u);
        store_f(0x268u, 1.0f);
        store(0x278u, 0u);
        store(0x24Cu, 0u);
        store(0x25Cu, 0u);
        store(0x26Cu, 0u);
        func_08B4E9D4(game, world, slot(0x240u));
        rotate_about_x(game, world, -1.57079637f);  // 0xBFC90FDB
    } else {
        store_f(0x274u, state->f14);
        store_f(0x278u, state->f18);
        store_f(0x27Cu, 1.0f);
        store_f(0x240u, 1.0f);
        store(0x250u, 0u);
        store(0x260u, 0u);
        store(0x270u, 0u);
        store(0x244u, 0u);
        store_f(0x254u, 1.0f);
        store(0x264u, 0u);
        store(0x248u, 0u);
        store(0x258u, 0u);
        store_f(0x268u, 1.0f);
        store(0x24Cu, 0u);
        store(0x25Cu, 0u);
        store(0x26Cu, 0u);
        func_08B4E9D4(game, world, slot(0x240u));
    }
    store(0xC8u, 0u);
    store(0xCCu, 0u);
    store(0xD0u, 0u);
    store_f(0xD4u, 1.0f);
    transform_vector4_by_matrix(game, position, world, slot(0xC8u));
}

} // namespace gt::game
