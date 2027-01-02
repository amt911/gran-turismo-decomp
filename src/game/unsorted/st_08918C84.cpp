// Structured rewrites of functions from 08918C84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08918C84 {

using namespace gt::game::structured;

namespace {

// Sets the diagonal of the 4x4 float matrix to 1 and the rest of its first three columns to 0; the translation column stays.
static void set_unit_axes_332(Game &game, u32 matrix) {
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put_float(game, matrix + offset, offset % 0x14u == 0u ? 1.0f : 0.0f);
    put_float(game, matrix + 0x3Cu, 1.0f);
}

} // namespace

} // namespace st_08918C84
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08918C84;

// Returns the first 0x7C-byte entry of the table in argument 1 (count at +0x20, entries at +0x24) whose range [+4, +8)
// holds the float argument, or 0.
GT_FUNCTION(0x08918C84u, find_entry_containing_position, Word, (Game &game, u32, Ptr<Object_08907AA0> header, float position)) {
    const s32 count = header->count;
    if (count > 0) {
        Ptr<Object_08918D88_2> entry = header->entries;
        for (s32 index = 0; index < count; ++index, ++entry) {
            if (entry->start_time <= position && position < entry->end_time) {
                return entry;
            }
        }
    }
    return 0u;
}

// Destructor: releases the object owned at +0x204 through its second virtual, puts the base vtable on the members, then runs
// 0x08925FF8 and tail-calls 0x08B64654 on the object.
GT_FUNCTION(0x0891A3C8u, Class_08CC5AE8_destroy_and_free, Void, (Game &game, Ptr<Object_08918B40> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0891A698> owned = self->block;
        self->method_table = methods_08CC5AE8;
        if (owned != 0u) {
            const Ptr<Object_0891A2C0_vt> table = owned->method_table;
            low_word_before(game, table);
            call_address(game, table->destroy_method, {owned});
            self->block = 0u;
        }
        constexpr u32 base_table = methods_08CC6130;
        for (const u32 offset : {0x20Cu, 0x3CCu, 0x3A0u, 0x374u, 0x348u, 0x31Cu, 0x2F0u, 0x2C4u, 0x294u, 0x268u, 0x238u}) {
            put(game, self + offset, base_table);
        }
        func_08925FF8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// Stores the value (argument 1) at +0x1FC and drives the child at +0x1F8: with a positive value 0x0891A7CC(child, 1, 5);
// otherwise 0x0891A7CC(child, 3, 25), then 0x0891A6A0(child, 0x0891A698(child), 0).
GT_FUNCTION(0x0891A7D8u, Class_08CC5C48_set_value_and_drive_child, Void, (Game &game, Ptr<Object_0891A6BC> self, u32 value)) {
    self->kind = value;
    if (signed_of(value) > 0) {
        func_0891A7CC(game, self->child, 1.0f, 5.0f);
        return;
    }
    u32 child;
    float current;
    {
        GT_FRAME(0x10u);
        func_0891A7CC(game, self->child, 3.0f, 25.0f);
        child = self->child;
        current = func_0891A698(game, child);
    }
    // A call, not tail_call: the callee takes two float arguments.
    set_pair_keeping_previous(game, child, current, 0.0f);
}

// Writes to the 3-float output (argument 0) the origin moved by a matrix built from what 0x088D390C gives for the matrix of the
// holder (argument 1) and the floats at argument 2: a position and three angles, then an offset along the first axis.
GT_FUNCTION(0x0891B64Cu, compute_offset_track_point, Void, (Game &game, Ptr<Object_0891B64C> output, Ptr<Object_0891A698> holder, Ptr<Object_0891B64C_2> source)) {
    GT_FRAME(0xF0u);
    const u32 position = frame.at(0u);
    GT_LOCAL(Vector3, angles, 0xCu);
    const u32 origin = frame.at(0x18u);
    const u32 result = frame.at(0x28u);
    const u32 matrix = frame.at(0x40u);
    const u32 local = frame.at(0x80u);
    const Ptr<Object_088C9544_1> path = pointer_cast<Object_088C9544_1>(holder->f8->race_session.channel.tail);
    compute_view_from_track(game, path, position, &angles, 6u, source->f4, 0.0f);
    func_08B4E648(game, matrix);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, local + 0x30u + offset, word(game, position + offset));
    set_unit_axes_332(game, local);
    func_08B4E9D4(game, matrix, local);
    rotate_about_y(game, matrix, angles.y);
    rotate_about_x(game, matrix, angles.x);
    rotate_about_z(game, matrix, angles.z);
    put(game, local + 0x30u, source->f0);
    set_unit_axes_332(game, local);
    put(game, local + 0x34u, 0u);
    put(game, local + 0x38u, 0u);
    func_08B4E9D4(game, matrix, local);
    put_float(game, origin + 0xCu, 1.0f);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, origin + offset, 0u);
    transform_vector4_by_matrix(game, result, matrix, origin);
    const u32 x = word(game, result);
    const u32 y = word(game, result + 4u);
    const u32 z = word(game, result + 8u);
    output->z = z;
    output->f4 = y;
    output->x = x;
}

// Copies 0x1D0 bytes of the list at +0x1FC into the object, transforms the point at +0x1E4 with them, then calls
// 0x089281E4(+0x1E0, 0) if the record 0x088DA5F4(argument 1, argument 3) has 0 at +0x10, or, without a record, if the count at
// +0x1F4 times the float at argument 2 reaches 5.
GT_FUNCTION(0x0891C920u, Class_08CC5D18_transform_point_and_check_due, Word, (Game &game, Ptr<Object_0891C614> self, Ptr<Object_08865F04_2> key, Ptr<float> scale, u32 index)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0891C920_copy> copy = address_of(self->copy);
    const Ptr<Object_0891FC34_3> list = self->member_list;
    const u32 end = list + 0x1E0u;
    Ptr<Object_08BDCDC4_result> from = address_of(list->area);
    Ptr<Object_0891C920_copy> to = copy;
    do {
        const u32 first = from->f0;
        const u32 second = from->f4;
        const u32 third = from->f8;
        const u32 fourth = from->fC;
        to->f0 = first;
        to->f4 = second;
        to->f8 = third;
        to->fC = fourth;
        ++from;
        ++to;
    } while (from != end);
    const u32 origin = frame.at(0u);
    put_float(game, origin + 0xCu, 1.0f);
    put(game, origin, 0u);
    put(game, origin + 4u, 0u);
    put(game, origin + 8u, 0u);
    transform_vector4_by_matrix(game, self + 0x1E4u, copy, origin);
    const Ptr<Object_0891C920_record> record = find_selected_object_in_range(game, key, index);
    bool due;
    if (record != 0u) {
        due = static_cast<float>(record->f10) == 0.0f;
    } else {
        const float elapsed = static_cast<float>(self->elapsed_ticks) * *scale;
        due = 5.0f <= elapsed;
    }
    if (due) return set_mode_and_apply(game, self->target_object, 0u);
    return record;
}

// Destructor: releases and clears the thirteen objects at +0x250 through their second virtual, then tail-calls 0x08925FF8.
GT_FUNCTION(0x0891FD68u, destroy_thirteen_objects_and_base, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    {
        GT_FRAME(0x20u);
        self->method_table = pointer_cast<Object_0891C64C_table>(methods_08CC5DC8);
        for (u32 index = 0u; index < 13u; ++index) {
            const Ptr<Object_0891FD68_slot> slot = address_of(self->slots[index]);
            const Ptr<Object_0891FD68_object> object = slot->f0;
            if (object != 0u) {
                const Ptr<Object_0891FD68_table> table = object->table_pointer;
                low_word_before(game, table);
                call_address(game, table->call_target, {object});
                slot->f0 = 0u;
            }
        }
    }
    return func_08925FF8(game, pointer_cast<u32>(self));
}

// Clears the word at +0xAC, and makes it 0x500 when the state at +0x1FC is below 30 and in the set 0x3003C198.
GT_FUNCTION(0x0891FF58u, update_word_for_state, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    constexpr u32 states = 0x3003C198u;
    const u32 state = self->state;
    self->fAC = 0u;
    if (state >= 0x1Eu) {
        return states;
    }
    if ((states >> state & 1u) != 0u) self->fAC = 0x500u;
    return 0x500u;
}

// Returns a steering value for the object (argument 0) from the pad that 0x089260EC gives for +8: -pi/2 times its axis while
// button 0x19 is on, the float at +0xC while the latch byte at +0x10 is set, and 0 while the flag byte 0x08CF28A0 is set.
GT_FUNCTION(0x089202E4u, get_steering_value, Float, (Game &game, Ptr<Object_089202E4> self)) {
    GT_FRAME(0x20u);
    float steering = 0.0f;
    const Ptr<Object_089202E4_pad> pad = func_089260EC(game, self->pad_id);
    const Ptr<Object_089202E4_table> table = pad->table_pointer;
    const u32 method = table->method_index;
    low_word_before(game, method);
    const float axis = call_pointer(game, method, {pad, 8u}).f0;
    if (call_virtual(game, pad, 0x1Cu, {pad, 0x19u}).v0 != 0u) steering = axis * float_of(0xC0490FDBu) * 0.5f;
    if (call_virtual(game, pad, 0x28u, {pad, 0x1Cu}).v0 != 0u) self->use_steering_value = 1u;
    if (call_virtual(game, pad, 0x28u, {pad, 0x19u}).v0 != 0u) self->use_steering_value = 0u;
    if (self->use_steering_value != 0u) steering = self->steering_value;
    if (g_zero_steering_flag != 0u) steering = 0.0f;
    return steering;
}

// Reads the pad that 0x089260EC gives for +8 of the object and passes on to 0x089202A0 its virtual +0x10, -pi/3, the signed
// pi/3 of its buttons 8 / 0x10, and its virtual +0x14. The pi/3 constant at 0x08CF2898 is set up on first use.
GT_FUNCTION(0x0892052Cu, Class_08CC5F60_get_pad_dead_zone_value, Float, (Game &game, Ptr<Object_0892020C> self)) {
    constexpr Ptr<s8> guard = table_pad_dead_zone_guard;
    constexpr Ptr<float> limit = table_pad_dead_zone_limit;
    float first_axis, negative_limit, turn = 0.0f, second_axis;
    {
        GT_FRAME(0x20u);
        if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
            *limit = float_of(0x3F860A92u);
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
        const Ptr<Object_0892052C_pad> pad = func_089260EC(game, pointer_cast<Object_089260EC>(self->f8));
        if (call_virtual(game, pad, 8u, {pad, 8u}).v0 != 0u) turn = *limit;
        if (call_virtual(game, pad, 8u, {pad, 0x10u}).v0 != 0u) turn = -*limit;
        const Ptr<Object_0892052C_table> table = pad->table_pointer;
        const u32 method = table->f10;
        const float loaded = *limit;
        low_word_before(game, table);
        first_axis = call_address(game, method, {pad}).f0;
        negative_limit = -loaded;
        const u32 getter = pad->table_pointer->f14;
        low_word_before(game, getter);
        second_axis = call_pointer(game, getter, {pad}).f0;
    }
    return apply_dead_zone(game, first_axis, negative_limit, turn, second_axis);
}

// Resets the object: clears the fields at +0xB0..+0xB8, runs 0x08B4E648 on its four 0x40-byte entries from +0xC0, then sets
// the byte at +0xBC and clears +0x1C0. Returns 1.
GT_FUNCTION(0x08926008u, reset_state_and_entries, Void, (Game &game, Ptr<Object_08926008> self)) {
    {
        GT_FRAME(0x20u);
        self->fB0 = 0u;
        self->fB1 = 0u;
        self->fB4 = 0u;
        self->fB8 = 0u;
        for (u32 index = 0u; index < 4u; ++index) func_08B4E648(game, self + 0xC0u + index * 0x40u);
    }
    self->fBC = 1u;
    self->f1C0 = 0u;
}

// Returns 1 when the index (argument 2) is not negative, 0x088DC90C(argument 1, index) is 1 and the object from 0x088DCD90
// exists and its virtual +0x7C answers nonzero; otherwise 0.
GT_FUNCTION(0x089261BCu, is_entry_vehicle_with_flag, Word, (Game &game, u32, Ptr<Object_08865F04_2> owner, u32 index)) {
    GT_FRAME(0x10u);
    if (signed_of(index) >= 0 && get_entry_type(game, owner, index) == 1u) {
        const u32 object = get_entry_vehicle_2(game, owner, index);
        if (object != 0u && call_virtual(game, object, 0x7Cu, {object}).v0 != 0u) {
            return 1u;
        }
    }
    return 0u;
}

} // namespace gt::game
