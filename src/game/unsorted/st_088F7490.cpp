// Structured rewrites of functions from 088F7490 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-jumps through the 8-byte entry (target, flags) of the table 0x08CDD78C indexed by the byte at self + 0x100: a zero
// target returns; otherwise self moves by flags >> 1 and, with flags bit 0 set, the target is read at self + target.
GT_FUNCTION(0x088F7490u, dispatch_first_draw_node, Void, (Game &game, Ptr<Object_088F5BB8_2> self, u32 state)) {
    const Ptr<Object_088F7490_entry> entry = u8_at(game, self + 0x100u) * 8u + method_08CDD78C;
    const u32 target = entry->f0;
    const u32 flags = entry->flags;
    if (target == 0u) return;
    const Ptr<Object_088F7490_offset> offset = self + static_cast<u32>(signed_of(flags) >> 1);
    u32 next = target;
    if ((flags & 1u) != 0u) {
        next = word(game, offset->base_offset + target);
    }
    call_address(game, next, {self, state});
}

// Tail-jumps through the 8-byte entry (target, flags) of the table 0x08CDD784 indexed by the byte at self + 0x100: a zero
// target returns; otherwise self moves by flags >> 1 and, with flags bit 0 set, the target is read at self + target.
GT_FUNCTION(0x088F74DCu, dispatch_second_draw_node, Void, (Game &game, Ptr<Object_088F5BB8_2> self, u32 state)) {
    const Ptr<Object_088F74DC_entry> entry = u8_at(game, self + 0x100u) * 8u + method_08CDD784;
    const u32 target = entry->target;
    const u32 flags = entry->f4;
    if (target == 0u) return;
    const Ptr<Object_088F74DC_offset> offset = self + static_cast<u32>(signed_of(flags) >> 1);
    u32 next = target;
    if ((flags & 1u) != 0u) {
        next = word(game, offset->base_offset + target);
    }
    call_address(game, next, {self, state});
}

// Builds a record at self: vtables, a 0x4C-byte sub-record (0x08B62344) cleared and initialised with the owner stored at
// sub-record + 0x10, and the lazily initialised global 0x08D76148 stored at self + 0xC; v0 = the sub-record.
GT_FUNCTION(0x088F9B68u, construct_owner_record, Word, (Game &game, Ptr<Object_088F957C> self, u32 owner)) {
    constexpr u32 kGuard = &g_owner_record_is_ready;
    constexpr u32 kGlobal = &g_owner_record;
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    self->method_table = methods_08CC3F38;
    self->f4 = 0u;
    const Ptr<Object_08BBA578> record = static_cast<u32>(operator_new(game, 0x4Cu));
    record->method_table = pointer_cast<Object_08BBA578_0>(methods_08CC3F68);
    record->method_table_2 = methods_08CC3FA0;
    record->method_table_3 = methods_08CC3FBC;
    record->f8 = 0u;
    record->fC = 0u;
    record->helper = 0u;
    record->f14 = 0u;
    for (Ptr<Object_08BBA6AC> at = address_of(record->entries[0u]); at != record + 0x40u; ++at) {
        at->begin = 0u;
        at->end = 0u;
        at->capacity = 0u;
    }
    func_08B1C2BC(game, address_of(record->group_entries));
    self->state = record;
    if (u8_at(game, kGuard) == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, kGuard)) != 0u) {
            put(game, kGlobal, methods_08CC4060);
            cxa_guard_release(game, kGuard);
        }
    }
    const Ptr<Object_08BBA578> sub_record = self->state;
    self->owner = kGlobal;
    sub_record->helper = owner;
    return sub_record;
}

// Destroys the object at word(self): releases each element of its two vectors (words +0x10/+0x14 and +4/+8), destroys the
// ranges, moves them to the stack and clears them, then frees each old begin when non-null.
GT_FUNCTION(0x088F9F00u, release_all_entries, Void, (Game &game, Ptr<Object_088DAF78_1> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    Ptr<Object_088CE7F0_result> object = self->container;
    u32 element = object->f10.f0;
    if (element != object->f10.end) {
        do {
            func_08B03A40(game, object->f1C, Ptr<Object_088F9F00_element>(element)->f0[0u]);
            element += 4u;
            object = self->container;
        } while (element != object->f10.end);
    }
    erase_word_vector_entries(game, address_of(object->f10), object->f10.f0, object->f10.end);
    object = self->container;
    element = object->item_list.begin;
    if (element != object->item_list.end) {
        do {
            func_08B03A04(game, object->f1C, static_cast<u32>(s16(Ptr<Object_08BBB6F8_1>(element)->records[0u].pairs[0u].f0)));
            element += 4u;
            object = self->container;
        } while (element != object->item_list.end);
    }
    erase_halfword_pair_range(game, address_of(object->item_list), pointer_cast<Object_08BBB6F8_1>(object->item_list.begin), pointer_cast<Object_08BBB6F8_2>(object->item_list.end));
    object = self->container;
    local_14 = 0u;
    local_10 = 0u;
    local_18 = 0u;
    local_10 = object->f10.f0;
    object->f10.f0 = 0u;
    local_14 = object->f10.end;
    object->f10.end = 0u;
    local_18 = object->f18;
    object->f18 = 0u;
    func_08BBB838(game, local_10, local_14);
    const u32 first_begin = local_10;
    if (first_begin != 0u) gt_libc_free(game, first_begin);
    object = self->container;
    local_8 = 0u;
    local_4 = 0u;
    local_C = 0u;
    local_4 = object->item_list.begin;
    object->item_list.begin = 0u;
    local_8 = object->item_list.end;
    object->item_list.end = 0u;
    local_C = object->item_list.capacity;
    object->item_list.capacity = 0u;
    func_08BBBA34(game, local_4, local_8);
    const u32 second_begin = local_4;
    if (second_begin != 0u) gt_libc_free(game, second_begin);
}

// Walks the polygon edge list built by 0x088FAD1C (self + 4) and tests the point against each edge; on a hit writes the
// edge's plane to `out` and returns the id given in t0, else -1.
GT_FUNCTION(0x088FA8ACu, Class_08CC4160_find_crossed_edge_plane, Word, (Game &game, Ptr<Object_088FA8AC> self, Ptr<Object_088FA8AC_1> out, Ptr<Object_088FA8AC_2> point, Ptr<Object_088FA8AC_3> direction, u32 id)) {
    const float negated_x = -direction->x;
    const float z = direction->z;
    GT_FRAME(0xC0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Vector3, local_24, 0x24u);
    local_4 = direction;
    put_float(game, frame.at(0x38u), z);
    put_float(game, frame.at(0x3Cu), negated_x);
    put_float(game, frame.at(0x30u), z);
    put_float(game, frame.at(0x34u), negated_x);
    const Ptr<Object_088FAD1C_1> list = self->list;
    put(game, frame.at(0x10u), id);
    put(game, frame.at(0x14u), id);
    get_entry_index_range_2(game, frame.at(0x60u), list, frame.at(0x10u));
    const Ptr<Object_088FA8AC_vertices> vertices = word(game, frame.at(0x60u));
    Ptr<s16> cursor = word(game, frame.at(0x64u));
    const u32 end = word(game, frame.at(0x68u));
    put(game, frame.at(0x18u), vertices);
    put(game, frame.at(0x1Cu), cursor);
    put(game, frame.at(0x20u), end);
    u32 result = 0xFFFFFFFFu;
    while (cursor < end && vertices != 0u) {
        const s32 index = *cursor;
        ++cursor;
        const u32 first = vertices + (static_cast<u32>(index) << 4);
        const s32 link = vertices->f0[index].fC;
        u32 second = first + 0x10u;
        if (link < 0) second += static_cast<u32>(link) << 4;
        const float point_z = point->point_z;
        const float point_x = point->point_x;
        const float first_z = vertices->f0[index].f8;
        const float second_x = float_at(game, second);
        const float second_z = float_at(game, second + 8u);
        const float first_x = vertices->f0[index].f0;
        put_float(game, frame.at(0x44u), first_z - point_z);
        put_float(game, frame.at(0x40u), first_x - point_x);
        put_float(game, frame.at(0x48u), second_x - point_x);
        put_float(game, frame.at(0x4Cu), second_z - point_z);
        const u64 both = func_08BBBE54(game, frame.at(0x40u), frame.at(0x30u));
        const u32 low = static_cast<u32>(both);
        const u32 high = static_cast<u32>(both >> 32);
        put(game, frame.at(0x70u), low);
        put(game, frame.at(0x74u), high);
        local_8 = low;
        local_C = high;
        multiply_components(game, frame.at(0x50u), low, high);
        const float along_high = float_at(game, frame.at(0x54u));
        const float along_low = float_at(game, frame.at(0x50u));
        const float across_low = float_at(game, frame.at(0x58u));
        const float along = along_low + along_high;
        const float across = across_low + float_at(game, frame.at(0x5Cu));
        if (0.0f < along || across < 0.0f) continue;
        float cross = psp_mul(float_at(game, frame.at(0x40u)), float_at(game, frame.at(0x4Cu)));
        cross -= psp_mul(float_at(game, frame.at(0x44u)), float_at(game, frame.at(0x48u)));
        if (0.0f < cross) continue;
        const float end_x = float_at(game, second);
        const float start_z = vertices->f0[index].f8;
        const float end_z = float_at(game, second + 8u);
        const float start_x = vertices->f0[index].f0;
        local_24.y = 0.0f;
        local_24.x = end_z - start_z;
        local_24.z = start_x - end_x;
        const Ptr<Vector3> length = func_08BBBE8C(game, address_of(local_24));
        local_0 = length;
        normalize_vector(game, &local_24, length);
        const float normal_z = local_24.z;
        const float normal_x = local_24.x;
        const float normal_y = local_24.y;
        out->normal_z = normal_z;
        out->normal_x = normal_x;
        out->normal_y = normal_y;
        const float base_z = vertices->f0[index].f8;
        const float base_x = vertices->f0[index].f0;
        out->f18 = 0.0f;
        const float z_term = psp_mul(normal_z, base_z);
        const float x_term = psp_mul(normal_x, base_x);
        out->f14 = 0.5f;
        out->f10 = 0.5f;
        out->plane_constant = -(x_term + z_term);
        result = id;
        break;
    }
    return result;
}

// Box (three minimum floats at +0, three maximum at +0xC) against a point and direction: per axis 0x088FB274 writes the
// plane entering (or exiting) the slab into `near` / `far`, a point outside moving away answers 0, and the first case
// found continues in 0x088FB3D8(box, near, far, axis + 1); zero direction on all axes answers 0.
GT_FUNCTION(0x088FB728u, clip_line_to_box, Word, (Game &game, Ptr<float> box, Ptr<Object_088FB728_1> near, Ptr<Vector3> far, Ptr<Object_088FB728_3> point, Ptr<float> direction)) {
    GT_FRAME(0x40u);
    for (u32 axis = 0u;;) {
        const float at = float_at(game, point + axis * 4u);
        const float low = box[axis];
        if (at < low) {
            if (direction[axis] <= 0.0f) {
                return 0u;
            }
            compute_line_point_at_axis(game, address_of(near->point), address_of(point->point), pointer_cast<Vector3>(direction), axis, low);
            const float high = box[axis + 3u];
            compute_line_point_at_axis(game, far, address_of(point->point), pointer_cast<Vector3>(direction), axis, high);
            return is_segment_in_bounds(game, box, address_of(near->point.x), address_of(far->x), axis + 1u);
        }
        const float high = box[axis + 3u];
        if (high < at) {
            if (0.0f <= direction[axis]) {
                return 0u;
            }
            compute_line_point_at_axis(game, address_of(near->point), address_of(point->point), pointer_cast<Vector3>(direction), axis, high);
            const float minimum = box[axis];
            compute_line_point_at_axis(game, far, address_of(point->point), pointer_cast<Vector3>(direction), axis, minimum);
            return is_segment_in_bounds(game, box, address_of(near->point.x), address_of(far->x), axis + 1u);
        }
        if (direction[axis] != 0.0f) {
            gt_libc_memmove(game, pointer_cast<u8>(near), pointer_cast<u8>(point), 0xCu);
            const float heading = direction[axis];
            const float plane = heading < 0.0f ? box[axis]
                                               : float(box[axis + 3u]);
            compute_line_point_at_axis(game, far, address_of(point->point), pointer_cast<Vector3>(direction), axis, plane);
            return is_segment_in_bounds(game, box, address_of(near->point.x), address_of(far->x), axis + 1u);
        }
        axis += 1u;
        if (axis == 3u) {
            return 0u;
        }
    }
}

// Calls 0x08B1BE58 with the word at second + 0x10 and stores self + 0x10 + index * 8 at self + 0x2C, then tail-jumps to
// 0x088FBDC0 with (self, second, third).
GT_FUNCTION(0x088FBE28u, Class_08CC4280_select_slot_and_update_playback, Void, (Game &game, Ptr<Object_088FBC04> self, Ptr<Object_088FBDC0_1> second, u32 third)) {
    const Ptr<Object_088FBE28_slots> slots = address_of(self->slots);
    {
        GT_FRAME(0x20u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        const u32 index = func_08B1BE58(game, second->f10);
        const Ptr<Object_088FBE28_slot> slot = address_of(slots->slot_array[index]);
        slots->selected_slot = slot;
    }
    update_found_engine_playback(game, pointer_cast<Object_088FBC1C>(self), second, third);
}

// Looks up entry i in the table at word(word(self)+0x20)+0x48+0x18: i*2 must be below the halfword at +0x10, its index
// (signed halfword at entry + 0x2C) below the halfword at +0x28; returns the word at +0xA4 + index*4, else 0.
GT_FUNCTION(0x088FE5B4u, find_value_for_entry, Word, (Game &game, Ptr<Object_088CEF14_4> self, u32 i)) {
    const Ptr<Object_088FE3A4_owner> node = self->f0->owner;
    if (node == 0u) {
        return 0u;
    }
    const Ptr<Object_08899AB0_1> table = node->inner->f18;
    if (table == 0u) {
        return 0u;
    }
    if (!(signed_of(i * 2u) < static_cast<s32>(table->byte_count))) {
        return 0u;
    }
    const Ptr<Object_088FE5B4_entry> entry = address_of(table->entry_list->f0[i]);
    const u32 index = static_cast<u32>(entry->index);
    if (!(signed_of(index) < static_cast<s32>(table->entry_count))) {
        return 0u;
    }
    return table->fA4[index];
}

// Under the lock at self + 0x10: clears the byte at +0xB, runs 0x088FE6BC and 0x088FE308, unlocks, runs 0x08B28DC4, then
// releases the helper at +4 through its first virtual (helper, word(self)) and clears both words.
GT_FUNCTION(0x088FE99Cu, release_contents_and_buffer, Void, (Game &game, Ptr<Object_088CEF14_4> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 lock = self + 0x10u;
    gt_libc_page_heap_heap_lock(game, lock);
    self->shared_sources_ready = 0u;
    release_shared_slots(game, self);
    reset_contents_under_lock(game, self);
    gt_libc_page_heap_heap_unlock(game, lock);
    LightMutex_delete_mutex(game, lock);
    const Ptr<Object_088FE99C_helper> helper = self->helper;
    if (helper != 0u) {
        const Ptr<Object_088FE99C_table> table = helper->f0;
        call_pointer(game, table->function_pointer, {helper, self->f0});
        self->f0 = 0u;
        self->helper = 0u;
    }
}

} // namespace gt::game
