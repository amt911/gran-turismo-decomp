// Structured rewrites of functions from 088BF82C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Picks the entry of the list built by 0x088C50B8 for `self` (a0): the first whose float at +0x14 exceeds the scale sets the
// selection at owner+0x11, then the entry at (count + selection - 1) mod count is applied to the owner record.
GT_FUNCTION(0x088BF82Cu, select_next_target_point, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088C50C4, list, 0u);
    const Ptr<Object_088BB57C> owner = self->state;
    func_088C50B8(game, pointer_cast<Object_088C50B8>(&list), self->f1C, owner->phase);
    const Ptr<Object_08865F04_2> first_field = self->f4.data_table;
    const u32 second_field = self->f4.index;
    const s32 count = s32_at(game, address_of(list));
    const float scale = *Ptr<float>{get_entry_data(game, first_field, second_field)};
    owner->index = static_cast<u32>(count);
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            const Ptr<Object_088BF82C_candidate> candidate = func_088C50C4(game, &list, static_cast<u32>(index));
            if (scale < candidate->scale) {
                owner->index = static_cast<u32>(index);
                break;
            }
        }
    }
    s32 position = signed_of(static_cast<u32>(count) + owner->index - 1u);
    while (position >= count) position = signed_of(static_cast<u32>(position) - static_cast<u32>(count));
    const u32 entry = skip_marked_records_backward(game, pointer_cast<u32>(&list), static_cast<u32>(position));
    const Ptr<u8> item = func_088C50C4(game, &list, entry);
    const u32 kind = *item;
    owner->kind = kind;
    if (kind == 0u) {
        const Ptr<CarRecord> holder = self->f4.car_record;
        owner->target_value = holder->target_speed;
    } else {
        owner->target_value = compute_target_speed_at_index(game, self, entry);
    }
    advance_target_speed_sequence(game, self);
}

// For the argument pair (a0, a1) == (1, 0xFFFF): counts a call in the 64-bit counter at 0x08D75F48 and, on the first one, fills
// the record at 0x08D75F5C under the guard byte at 0x08D75F50 and tail-calls 0x08B77B1C with 0x088C3548.
GT_FUNCTION(0x088C35F0u, init_global_statics, Word, (Game &game, u32 key, u32 priority)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        if (key != 1u) {
            return 1u;
        }
        if (priority != 0xFFFFu) {
            return 0xFFFFu;
        }
        const u32 old_low = g_static_objects_low;
        const u32 old_high = g_static_objects_high;
        const u32 low = old_low + 1u;
        bits(g_speed_control_global_term) = 0x3F0E38E4u;  // a float
        const u32 carry = low < old_low ? 1u : 0u;
        const u32 high = carry + old_high;
        g_static_objects_low = low;
        g_static_objects_high = high;
        if (low != key || high != 0u) {
            return carry;
        }
        const Ptr<s8> guard = pointer_cast<s8>(&g_pool_state_is_ready);
        const s32 initialised = *guard;
        if (initialised != 0) {
            return static_cast<u32>(initialised);
        }
        if ((result = static_cast<u32>(cxa_guard_acquire(game, guard))) == 0u) return result;
        const Ptr<Object_088C35F0_record> record = pointer_cast<Object_088C35F0_record>(&g_pool_state);
        const u32 buffer = &g_pool_list_sentinel;
        record->f18 = 0x1001u;
        record->fC = buffer;
        record->f10 = 0u;
        record->f4 = 0u;
        record->f8 = 0u;
        record->f14 = buffer;
        record->f1C = 0u;
        record->f20 = 0u;
        record->f24 = 0u;
        record->f0 = 0u;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    return libc_atexit(game, 0x088C3548u);
}

// Calls virtual +8 of `object` (a0) on a frame query built from (f12, f14, -f13) and the two words at a1; stores the flag byte
// it leaves to a2 and, when clear, writes the two words back to a1. Returns the frame float at +0xC, or 0 when the flag is set.
GT_FUNCTION(0x088C5834u, query_surface_height, Float, (Game &game, Ptr<Object_088C5834> object, Ptr<Object_088C5834_1> pair, Ptr<Object_088C5834_2> flag_out, float x, float planar_y, float z)) {
    const float y = -planar_y;
    GT_FRAME(0x60u);
    const u32 query = frame.at(0u);
    reset_surface_query_record(game, query);
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    const u32 table = object->table;
    put_float(game, query, x);
    put(game, frame.at(0x34u), second);
    put_float(game, query + 4u, z);
    put_float(game, query + 8u, y);
    put(game, frame.at(0x30u), first);
    call_virtual(game, object, 8u, {object, query, table});
    const u32 flag = u8_at(game, frame.at(0x2Cu));
    float height = 0.0f;
    flag_out->f0 = flag;
    if (flag == 0u) {
        const u32 new_first = word(game, frame.at(0x30u));
        const u32 new_second = word(game, frame.at(0x34u));
        height = float_at(game, frame.at(0xCu));
        pair->f0 = new_first;
        pair->f4 = new_second;
    }
    return height;
}

// Stores the four values 0x088D6218(source a1, i) as floats in the four 0x84-byte blocks of `object` (a0), feeding the first one
// (when not negative) to 0x088C85E4; then hands values 0 and 1 to 0x088C8AE8, or only value 0 to 0x088C9088, when not negative.
GT_FUNCTION(0x088C93C4u, build_track_quads_from_table, Void, (Game &game, Ptr<Object_088C85E4> object, Ptr<Object_08861CB0_1> source)) {
    u32 target = 0u;
    float first = 0.0f;
    float second = 0.0f;
    {
        GT_FRAME(0x30u);
        for (u32 index = 0u; index != 4u; ++index) {
            const s32 value = signed_of(get_big_endian_table_value(game, source, index));
            object->table_values[index].f0 = static_cast<float>(value);
            if (index != 0u) continue;
            const float level = object->table_values[0u].f0;
            if (0.0f <= level) {
                build_oriented_track_quad(game, object, address_of(object->level_track_quad), 1u, level);
                build_oriented_track_quad(game, object, address_of(object->table_track_quad), 0u, object->table_values[0u].f0);
            }
        }
        if (signed_of(get_big_endian_table_value(game, source, 0u)) >= 0 &&
            signed_of(get_big_endian_table_value(game, source, 1u)) >= 0) {
            const s32 first_value = signed_of(get_big_endian_table_value(game, source, 0u));
            const s32 second_value = signed_of(get_big_endian_table_value(game, source, 1u));
            first = static_cast<float>(first_value);
            second = static_cast<float>(second_value);
            target = 0x088C8AE8u;
        } else if (signed_of(get_big_endian_table_value(game, source, 0u)) >= 0) {
            first = static_cast<float>(signed_of(get_big_endian_table_value(game, source, 0u)));
            target = 0x088C9088u;
        }
    }
    // Calls after the frame is closed, not tail_call: the callees take float arguments.
    if (target == 0x088C8AE8u) {
        call_address(game, target, {object}, {first, second});
    } else if (target != 0u) {
        call_address(game, target, {object}, {first});
    }
}

// Stores a1 at object+4; unless the ready byte at object+8 is set, runs 0x088C93C4(object, a2) under the lock at object+0x1C
// and sets the byte.
GT_FUNCTION(0x088C9544u, build_track_quads_once, Void, (Game &game, Ptr<Object_088C85E4> object, Ptr<Object_088C9544_1> value, Ptr<Object_08861CB0_1> source)) {
    const u32 mutex = object + 0x1Cu;
    {
        GT_FRAME(0x10u);
        const u32 ready = object->ready;
        object->handle = value;
        if (ready != 0u) {
            return;
        }
        gt_libc_page_heap_heap_lock(game, mutex);
        build_track_quads_from_table(game, object, source);
        object->ready = 1u;
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
}

// Queries from the point at t0 raised by 200, through virtual +0x18 of the object at self+0x14 (self = a0) when there is one.
// If the flag it leaves is clear, the point's y takes the query height and the pair (a2, a3) is replaced; returns the pair.
GT_FUNCTION(0x088C969Cu, snap_point_to_surface, DoubleWord, (Game &game, Ptr<Object_088C969C> self, u32, u32 first, u32 second, Ptr<Vector3> point)) {
    GT_FRAME(0x70u);
    const u32 query = frame.at(0u);
    float y = point->y;
    const float x = point->x;
    const float z = point->z;
    y = y + 200.0f;
    reset_surface_query_record(game, query);
    const u32 target = self->target;
    put8(game, frame.at(0x2Cu), 1u);
    put_float(game, query, x);
    put_float(game, query + 4u, y);
    put_float(game, query + 8u, z);
    put(game, frame.at(0x30u), first);
    put(game, frame.at(0x34u), second);
    if (target != 0u) call_virtual(game, target, 0x18u, {target, query});
    const u32 refused = u8_at(game, frame.at(0x2Cu));
    const float height = float_at(game, frame.at(0xCu));
    if (refused == 0u) {
        first = word(game, frame.at(0x30u));
        second = word(game, frame.at(0x34u));
        point->y = height;
    }
    return pair(first, second);
}

// For each of the self+0x28 entries (self = a0): takes two values of the object at self+0x10, applies each to two of the four
// 0x108-stride tables through 0x088CA740, and records them at +0x160 / +0x164 of the entry.
GT_FUNCTION(0x088CAB30u, apply_tagged_floats_to_tables, Void, (Game &game, Ptr<Object_088C969C> self)) {
    GT_FRAME(0x30u);
    const s32 count = signed_of(self->count);
    if (count <= 0) {
        return;
    }
    s32 index = 0;
    u32 offset = 0u;
    do {
        const float first = get_first_tagged_float(game, self->tagged_float_table, static_cast<u32>(index));
        const float second = get_second_tagged_float(game, self->tagged_float_table, static_cast<u32>(index));
        ++index;
        sample_surface_basis_and_transform(game, self, self + 0x60u + offset, 1u, first);
        sample_surface_basis_and_transform(game, self, self + 0xA0u + offset, 0u, first);
        sample_surface_basis_and_transform(game, self, self + 0xE0u + offset, 1u, second);
        sample_surface_basis_and_transform(game, self, self + 0x120u + offset, 0u, second);
        put_float(game, self + offset + 0x160u, first);
        put_float(game, self + offset + 0x164u, second);
        offset += 0x108u;
    } while (index < signed_of(self->count));
}

// For each of the self+0x28 entries (self = a0): takes two values of the object at self+0x10 and hands them to 0x088CAC4C
// as channels 0 and 1 of that entry.
GT_FUNCTION(0x088CB1CCu, fill_all_mesh_points, Void, (Game &game, Ptr<Object_088C969C> self)) {
    GT_FRAME(0x20u);
    const s32 count = signed_of(self->count);
    if (count <= 0) {
        return;
    }
    s32 index = 0;
    do {
        const u32 entry = static_cast<u32>(index);
        const float first = get_first_tagged_float(game, self->tagged_float_table, entry);
        const float second = get_second_tagged_float(game, self->tagged_float_table, entry);
        fill_spline_mesh_points(game, self, entry, 0u, first);
        fill_spline_mesh_points(game, self, entry, 1u, second);
        ++index;
    } while (index < signed_of(self->count));
}

// Normalises the four-float vector at a1 in a local copy (0x08B4A744 gives its squared length), then passes a copy of it
// scaled by 0.3 with the output (a2) to 0x08B4A890.
GT_FUNCTION(0x088CC058u, step_toward_target_2, Void, (Game &game, Ptr<Object_088CB910>, Ptr<u32> source, Ptr<float> output)) {
    GT_FRAME(0x30u);
    const u32 direction = frame.at(0x10u);
    const u32 offset = frame.at(0u);
    for (u32 i = 0u; i < 4u; ++i) put(game, direction + i * 4u, source[i]);
    subtract_vector4(game, direction, direction, output);
    const float length = std::sqrt(get_squared_length_vector4(game, direction));
    scale_vector4(game, direction, 1.0f / length);
    for (u32 i = 0u; i < 4u; ++i) put(game, offset + i * 4u, word(game, direction + i * 4u));
    scale_vector4(game, offset, 0.3f);
    add_vector4(game, output, output, offset);
}

// Returns the word at +0x38 of the object held at self+4, or 0 when there is none (the second result word is 0).
GT_FUNCTION(0x088CE544u, Class_08CC3528_get_record_word_value, DoubleWord, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    u32 value = 0u;
    if (object != 0u) value = object->f38;
    return pair(value, 0u);
}

// Fills two three-float records from the block at (*self)+0x61C (self = a0) with 0x088D390C (f13 = its float argument), then
// returns the magnitude of 0x088D2DE0(block, f12 - second record's middle float).
GT_FUNCTION(0x088CFA9Cu, get_track_view_angle_error, Float, (Game &game, Ptr<Object_088CEA34> self, float target, float other)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Vector3, local_C, 0xCu);
    const Ptr<Object_088C9544_1> block = pointer_cast<Object_088C9544_1>(self->context_object->race_session.channel.tail);
    compute_view_from_track(game, block, frame.at(0u), &local_C, 6u, other, 0.0f);
    float result = normalize_angle(game, target - local_C.y);
    if (result < 0.0f) result = -result;
    return result;
}

// For self (a0): looks up an entry with 0x088DA788; when its words +0x14 and +0x18 agree and its float +0 is not below +0xC,
// returns whether 0x088FB144 on it gives a positive value. Returns 0 otherwise.
GT_FUNCTION(0x088CFC48u, is_turn_orientation_positive, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    GT_FRAME(0x10u);
    const u32 key = self->slot_key;
    const Ptr<Object_0888C228_1> entry = get_slot_subobject(game, self->context_object, key);
    u32 result = 0u;
    if (entry->current_lap == entry->f18) {
        const float limit = entry->limit_position;
        const float value = entry->current_position;
        if (!(value < limit)) {
            const u32 found = func_088FE518(game, pointer_cast<Object_088FE518>(self->fourth_context));
            const float scale = self->f138;
            const float along = entry->current_position;
            const float across = entry->previous_position;
            result = signed_of(get_turn_orientation_2(game, found, scale, across, along)) > 0 ? 1u : 0u;
        }
    }
    return result;
}

} // namespace gt::game
