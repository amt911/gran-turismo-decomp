// Structured rewrites of functions from 08862A90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9F.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08862A90 {

using namespace gt::game::structured;

} // namespace st_08862A90
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08862A90;

// Checks every item of the owner's group against the holder found for it in the table at word(owner)+0x5AC.
// Argument 0 is the owner; returns 1 when the counts agree and every item is accepted, else 0.
GT_FUNCTION(0x08862A90u, is_replay_matching_entries, Word, (Game &game, Ptr<Object_08862A90> owner)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08862A90_base> base = owner->base;
    const Ptr<Object_08891534> group = address_of(base->group);
    const Ptr<Object_08865F04_2> table = base->table;
    if (has_valid_replay_header_2(game, pointer_cast<Object_08891608>(group)) == 0u || attach_held_replay_buffer(game, group) == 0u) {
        return 0u;
    }
    const u32 source = func_088915C8(game, pointer_cast<Object_088915C8>(group));
    GT_LOCAL(Object_08861CB0_1, scratch, 0u);
    Class_08CC36F8_construct(game, &scratch);
    read_header_front_part(game, source, &scratch);
    u32 result = 0u;
    if (is_same_course(game, address_of(table->course_codes[0u]), pointer_cast<Object_088D6114_1>(&scratch)) != 0u) {
        const u32 raw = Ptr<Object_08862A90_given>(func_088915D4(game, group))->fD8;
        const u32 count = __builtin_bswap32(raw);
        if (count == count_valid_type_one_entries(game, table)) {
            if (signed_of(count) <= 0) {
                result = 1u;
            } else {
                GT_LOCAL(Object_0881AFA0_1, item, 8u);
                u32 index = 0u;
                for (;;) {
                    create_car_parameter(game, &item, 0u);
                    send_entry_value_by_id(game, source, index, &item);
                    const Ptr<Object_088909BC_result> entry = get_entry_address_for_group_check(game, source, index);
                    const u32 key = __builtin_bswap32(entry->key);
                    ++index;
                    const Ptr<Object_088A41CC> holder = get_entry_vehicle_2(game, table, key);
                    const bool accepted = holder != 0u && has_same_car_code_2(game, holder, address_of(item)) != 0u;
                    release_info_and_object(game, &item);
                    if (!accepted) break;
                    if (count == index) {
                        result = 1u;
                        break;
                    }
                }
            }
        }
    }
    release_owned_object(game, &scratch);
    return result;
}

// When 0x08891124(first, last) agrees, refreshes the owner's group and applies the range to it.
// Arguments: object, first, last; returns 1 when 0x08891798 accepted the range, else 0.
GT_FUNCTION(0x08864AC8u, load_replay_data_range, Word, (Game &game, Ptr<Object_0885E4AC> object, u32 first, u32 last)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (is_replay_data_valid(game, first) != 0u) {
        tear_down_state(game, object);
        func_08891C54(game, address_of(object->state->f3F80), last);
        if (copy_in_held_replay_data(game, address_of(object->state->f3F80), first, last) != 0u) {
            result = 1u;
        } else {
            func_088916C0(game, address_of(object->state->f3F80));
        }
    }
    return result;
}

// Lays out a menu screen from five sizes (arguments 1-5, a zero one takes the default of the table at word(self)), with
// the row count of the group (at least 3). Returns 1, or 0 when the group is not ready.
GT_FUNCTION(0x08865A04u, lay_out_replay_menu, Void,
            (Game &game, Ptr<Object_0885E498> self, u32 bottom, u32 row_height, u32 field_6c_value, u32 field_70_value, u32 field_74_value)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08891534> group = address_of(self->shared_objects->f3F80);
    if (has_valid_replay_header_2(game, pointer_cast<Object_08891608>(group)) == 0u || attach_held_replay_buffer(game, group) == 0u) {
        return;
    }
    const u32 source = func_088915C8(game, pointer_cast<Object_088915C8>(group));
    s32 rows = signed_of(get_entry_count(game, source));
    if (rows < 3) rows = 3;
    const u32 count = static_cast<u32>(rows);
    const Ptr<Object_08863348> table = self->shared_objects;
    if (bottom == 0u) bottom = table->extent_a;
    if (row_height == 0u) row_height = table->step_a;
    if (field_6c_value == 0u) field_6c_value = table->f70;
    if (field_70_value == 0u) field_70_value = table->f74;
    if (field_74_value == 0u) field_74_value = table->f88;
    const u32 height = count * row_height;
    const u32 step = table->step_b;
    const u32 field_80 = table->f80;
    const u32 field_78 = table->extent_b;
    const u32 field_84 = table->f84;
    const u32 extra = step * count;
    const u32 rest = field_78 - extra;
    const u32 top = bottom - height;
    split_buffers_and_assign_holder(game, self, count, height, field_6c_value, extra, field_80);
    carve_buffers_and_share_members(game, self, count, field_70_value, field_84);
    create_shared_objects_and_copy(game, self, top, rest);
    func_088638A8(game, self, field_74_value);
    const Ptr<Object_08863348> owner = self->shared_objects;
    notify_menu_layout_change(game, owner->shared_object, top, height, field_6c_value, field_70_value, field_74_value, count);
    func_088921D8(game, address_of(self->shared_objects->f3F80));
}

// Lays out a list of `count` rows (argument 1); zero sizes (arguments 2-6) take the defaults of the table at word(self).
// A negative argument 7 is returned; otherwise it goes on to 0x0885E498(self, argument 7).
GT_FUNCTION(0x08865B98u, lay_out_list_screen, Void,
            (Game &game, Ptr<Object_0885E498> self, u32 count, u32 bottom, u32 row_height, u32 field_6c_value, u32 field_70_value, u32 field_74_value, u32 selection)) {
    u32 kept = 0u;
    {
        GT_FRAME(0x40u);
        GT_LOCAL(u32, local_0, 0u);
        local_0 = selection;
        const Ptr<Object_08863348> table = self->shared_objects;
        if (bottom == 0u) bottom = table->extent_a;
        if (row_height == 0u) row_height = table->step_a;
        if (field_6c_value == 0u) field_6c_value = table->f70;
        if (field_70_value == 0u) field_70_value = table->f74;
        if (field_74_value == 0u) field_74_value = table->f88;
        const u32 height = row_height * count;
        const u32 step = table->step_b;
        const u32 field_80 = table->f80;
        const u32 field_78 = table->extent_b;
        const u32 field_84 = table->f84;
        const u32 extra = step * count;
        const u32 top = bottom - height;
        const u32 rest = field_78 - extra;
        split_buffers_and_assign_holder(game, self, count, height, field_6c_value, extra, field_80);
        carve_buffers_and_share_members(game, self, count, field_70_value, field_84);
        create_shared_objects_and_copy(game, self, top, rest);
        func_088638A8(game, self, field_74_value);
        const Ptr<Object_08863348> owner = self->shared_objects;
        notify_menu_layout_change(game, owner->shared_object, top, height, field_6c_value, field_70_value, field_74_value, count);
        kept = local_0;
        if (signed_of(kept) < 0) return;
    }
    func_0885E498(game, self, kept);
}

// When the object at self+0x5AC is set, builds a record on the stack from fields of `self` and the float argument and
// hands it to 0x08889F64 and 0x08916EFC.
GT_FUNCTION(0x08866CD0u, apply_amount_to_race_record, Word, (Game &game, Ptr<Object_0885DD70> self, float amount)) {
    GT_FRAME(0x60u);
    const Ptr<Object_088FBB70> player = address_of(self->player);
    const Ptr<Object_08867D0C_1> slot = address_of(self->area);
    const Ptr<Object_08865F04_2> owner = self->f5AC;
    if (owner == 0u) {
        return 0u;
    }
    const Ptr<Object_0888E77C_2> entry = owner->observer;
    const u32 handle = get_accepted_record_member(game, pointer_cast<Object_088FC1B4>(player));
    put(game, frame.at(0xCu), handle);
    const Ptr<Object_08867DE8_2> record = address_of(entry->name);
    put(game, frame.at(0u), self + 0x44A0u);
    put(game, frame.at(4u), self + 0x44DCu);
    put(game, frame.at(8u), self + 0x44BCu);
    put_float(game, frame.at(0x1Cu), amount);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x20u), 0u);
    put8(game, frame.at(0x24u), 0u);
    put8(game, frame.at(0x25u), 0u);
    const float level = func_088936C0(game, address_of(self->session));
    apply_value_to_accepted_record(game, player, level);
    bind_member_slot_twenty_four(game, address_of(self->node_list), frame.at(0u), slot);
    return update_cached_nodes(game, self + 0x45DCu, frame.at(0u), slot, record);
}

// Projects the 3-float point at argument 2 with the index-th matrices of `self`. Stores its depth at argument 4 (if set)
// and its screen position (0..1) at argument 3; returns 0 and a zero position when the depth is negative, else 1.
GT_FUNCTION(0x08867150u, project_point_to_screen, Word, (Game &game, u32 self, u32 index, Ptr<Vector3> source, Ptr<Object_08867150_3> screen, Ptr<float> depth)) {
    GT_FRAME(0x40u);
    const u32 point = frame.at(0u);
    const u32 middle = frame.at(0x10u);
    const u32 offset = index * 64u;
    const float source_x = source->x;
    const float source_y = source->y;
    const float source_z = source->z;
    put_float(game, point, source_x);
    put_float(game, point + 4u, source_y);
    put_float(game, point + 8u, source_z);
    put_float(game, point + 0xCu, 1.0f);
    transform_vector4_by_matrix(game, middle, self + (offset + 0x4390u), point);
    transform_vector4_by_matrix(game, point, self + (offset + 0x4290u), middle);
    const float z = float_at(game, point + 8u);
    const float w = float_at(game, point + 0xCu);
    const float x = float_at(game, point);
    const float y = float_at(game, point + 4u);
    if (depth != 0u) *depth = z;
    if (z < 0.0f) {
        screen->f4 = 0.0f;
        screen->f0 = 0.0f;
        return 0u;
    }
    const float screen_x = (x / w) * 0.5f + 0.5f;
    const float screen_y = 0.5f - (y / w) * 0.5f;
    screen->f0 = screen_x;
    screen->f4 = screen_y;
    return 1u;
}

// Creates the two objects of `owner` (+0x1BC and +0x1C0, 0x100 passed to 0x08ABF3CC) and starts them through their
// virtuals +0xC and +0x30.
GT_FUNCTION(0x08869254u, create_and_start_child_objects, Void, (Game &game, Ptr<Object_08869254> owner)) {
    Ptr<Object_08869CCC_1> last = 0u;
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        owner->first_child = create_instance(game, text_08C9F618, 0x100u);
        const Ptr<Object_08869CCC_1> created = create_instance(game, text_08C9F628, 0x100u);
        const Ptr<Object_08869CCC_1> first = owner->first_child;
        owner->second_child = created;
        call_virtual(game, first, 0xCu, {first, first});
        const Ptr<Object_08869CCC_1> second = owner->second_child;
        call_virtual(game, second, 0xCu, {second});
        const Ptr<Object_08869CCC_1> again = owner->first_child;
        call_virtual(game, again, 0x30u, {again, 0u});
        last = owner->second_child;
        const Ptr<Object_08869254_table> table = last->method_table;
        target = table->target;
    }
    call_address(game, target, {last, 0u});
}

// Per-frame update of a menu object (argument 0, float argument = time step): updates its parts and the child at +0x1BC
// (virtuals +0x30, +0x20, and +0x14 under the heap lock), then goes on to 0x088B0520(self+0x28).
GT_FUNCTION(0x08869444u, update_menu, Void, (Game &game, Ptr<Object_08869254> self, float step)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08869D1C_1> name = address_of(self->name);
        func_08AF2640(game, pointer_cast<Object_08AF2640>(name));
        self->f90.shared = pointer_cast<Object_08AF1274_1>(name);
        func_0886A280(game, address_of(self->f1B0), step);
        func_0887AC3C(game, address_of(self->f74), 0u, step);
        func_08B046B8(game, address_of(self->f80), step);
        Ptr<Object_08869CCC_1> child = self->first_child;
        call_virtual(game, child, 0x30u, {child, 0u});
        child = self->first_child;
        call_virtual(game, child, 0x20u, {child}, {step});
        gt_libc_page_heap_heap_lock(game, self);
        child = self->first_child;
        call_virtual(game, child, 0x14u, {child});
        gt_libc_page_heap_heap_unlock(game, self);
        child = self->first_child;
        call_virtual(game, child, 0x30u, {child, 0u});
    }
    purge_unlinked_entries(game, address_of(self->f28));
}

// Builds a 0x34-byte description from 0x08AFAA04(self), hands a copy of it to the part at self+0x90 and calls the
// virtuals of the two objects in its first two words.
GT_FUNCTION(0x0886968Cu, render_menu_view, Void, (Game &game, Ptr<Object_08869254> self)) {
    GT_FRAME(0x90u);
    const u32 source = func_08AFAA04(game);
    const u32 built = frame.at(0x40u);
    const u32 copy = frame.at(0u);
    construct_viewport_bounds(game, built, source, 0u);
    for (u32 offset = 0u; offset != 0x30u; offset += 0x10u) {
        const u32 word_0 = word(game, built + offset);
        const u32 word_1 = word(game, built + offset + 4u);
        const u32 word_2 = word(game, built + offset + 8u);
        const u32 word_3 = word(game, built + offset + 0xCu);
        put(game, copy + offset, word_0);
        put(game, copy + offset + 4u, word_1);
        put(game, copy + offset + 8u, word_2);
        put(game, copy + offset + 0xCu, word_3);
    }
    const u32 last = word(game, built + 0x30u);
    const Ptr<Object_08869D04_1> part = address_of(self->f90);
    put(game, copy + 0x30u, last);
    func_0890B4FC(game);
    part->fE0 = 0u;
    update_menu_view_from_source(game, self);
    const u32 skip = self->skip;
    if (skip == 0u) set_three_bytes(game, part->target_slot.f0, 0u, 1u, 1u);
    render_view(game, part, copy, 0u);
    const u32 first = word(game, copy);
    call_virtual(game, first, 0x18u, {first});
    const u32 second = word(game, copy + 4u);
    if (second != 0u) call_virtual(game, second, 0x1Cu, {second});
    flush_next_deferred_queue(game);
}

// Under the heap lock of `self`, looks up (argument 1, argument 2) in the list at self+0x1B0 and passes the float
// argument to 0x0887051C of the object behind member 4 of the entry.
GT_FUNCTION(0x08869BB4u, set_entry_rotation_by_key, Void, (Game &game, Ptr<Object_08869BB4> self, Ptr<u8> key, Ptr<u8> value, float amount)) {
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, self);
        const u32 found = func_0886A020(game, address_of(self->object_registry), key, value);
        if (found != 0u) {
            const u32 member = get_child(game, found, 4u);
            const u32 object = cast_to_static_type_2(game, member);
            if (object != 0u) set_rotation_from_angles(game, object, 0.0f, amount, 0.0f);
        }
    }
    gt_libc_page_heap_heap_unlock(game, self);
}

} // namespace gt::game

