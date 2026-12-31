// Structured rewrites of functions from 08B4655C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// The destructor shared by 0x08B46984 and 0x08B469E0: sets the table, tears the parts down and hands the object to 0x08B486A8.
static u32 destroy_object_642(Game &game, u32 self) {
    {
        GT_FRAME(0x10u);
        put(game, self, methods_08CDAAB8);
        remove_adhocctl_handler(game, self);
        // The original leaves in v0 the end of its empty wait loop, or self + 0x494C when self + 0x489C is null.
        LightMutex_delete_mutex(game, self + 0x48u);
    }
    return teardown_embedded_members(game, self);
}

// When 0x08B47C50 accepts self, reads 6 bytes into self + 0x70 and passes them to self's virtual +0x38.
// Returns 1 when that happened (and sets the flag at self + 0x8C), else 0.
GT_FUNCTION(0x08B4655Cu, Class_08CDAAB8_start_with_mac_address, Word, (Game &game, Ptr<Object_08B46270> self, u32 a1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (Class_08CDAB78_reset_state(game, pointer_cast<Object_08B47C50>(self), a1) != 0u) {
        const Ptr<Object_08838DA8_1> buffer = self + 0x70u;
        if (Class_08CDA730_is_network_up(game, &g_network_manager) != 0u) {
            for (u32 i = 0u; i < 6u; ++i) put8(game, buffer + i, 0u);
            if (Class_08CDA730_get_mac_address(game, &g_network_manager, buffer, 6u) != 0u) {
                const u32 value = unaligned_word(game, buffer);
                const u32 fifth = buffer->fifth_key_byte;
                const u32 sixth = buffer->sixth_key_byte;
                const Ptr<Object_08B400F0_table> table = self->method_table;
                put(game, frame.at(4u), 0u);
                local_0 = value;
                put8(game, frame.at(4u), fifth);
                put8(game, frame.at(5u), sixth);
                const u32 handler = table->start_handler;
                call_pointer(game, handler, {self, table, local_0, word(game, frame.at(4u)), 0u, 0u});
                put8(game, self + 0x8Cu, 1u);
                return 1u;
            }
        }
    }
    return 0u;
}

// Prepares self, then asks platform::net_adhocctl_add_handler for a handle with 0x08B46868 as its function. A non-negative one goes to self + 0x4898
// and the answer is 1, else 0.
GT_FUNCTION(0x08B468BCu, register_adhocctl_handler, Word, (Game &game, Ptr<Object_08B46270> self)) {
    GT_FRAME(0x10u);
    remove_adhocctl_handler(game, self);
    const s32 handle = platform::net_adhocctl_add_handler(game, 0x08B46868u, self);
    if (handle < 0) {
        return 0u;
    }
    self->handler_handle = static_cast<u32>(handle);
    return 1u;
}

// Between self's virtuals +0x14 and +0x18, allocates a 0x10-byte record, builds it from `value` and adds it to the
// container at self + 0x2C.
GT_FUNCTION(0x08B46904u, append_new_record, Void, (Game &game, Ptr<Object_08B46270> self, u32 value)) {
    u32 table;
    u32 finish;
    {
        GT_FRAME(0x10u);
        call_virtual(game, self, 0x14u, {self, value});
        const Ptr<Object_0886B5A4> record = allocate_aligned_block_3(game, self->f28, 0xCu, 0x10u);
        if (record != 0u) func_08C52354(game, record, value);
        append_node_to_doubly_linked_list(game, address_of(self->record_map), record);
        table = self->method_table;
        finish = Ptr<Object_08B400F0_table>(table)->service_callback;
    }
    call_address(game, finish, {self});
}

// Destructor of the object in a0.
GT_FUNCTION(0x08B46984u, func_08B46984, Word, (Game &game, Ptr<Object_08B46270> self)) {
    return destroy_object_642(game, self);
}

// Destructor of the object in a0, the same as 0x08B46984.
GT_FUNCTION(0x08B469E0u, Class_08CDAAB8_destroy, Word, (Game &game, Ptr<Object_08B46270> self)) {
    return destroy_object_642(game, self);
}

// Copies up to `wanted` bytes from offset `offset` of a counted buffer (length u16 at +0, data at +0x18) to `destination`,
// clamped to what the buffer holds.
GT_FUNCTION(0x08B47B7Cu, copy_payload_from_offset, Word, (Game &game, Ptr<Object_08B47B7C> self, Ptr<Object_0880D054_2> destination, u32 offset, u32 wanted)) {
    const u32 length = self->payload_size;
    const u32 start = offset < length ? offset : length;
    const bool too_long = length < start + wanted;
    const u32 count = too_long ? length - start : wanted;
    return gt_libc_memcpy(game, destination, address_of(self->payload_buffer[start]), count);
}

// Chain of virtuals on self: +0x84 turns `key` into an index (negative: stop), +0x80 turns the index into an item
// (null: stop), then +0x94 and +0xA8 are run on the item.
GT_FUNCTION(0x08B47E9Cu, process_item_by_key, Word, (Game &game, Ptr<Object_08B47E9C> self, u32 key)) {
    u32 result = 0u;
    u32 item;
    u32 finish;
    {
        GT_FRAME(0x10u);
        const u32 index = call_virtual(game, self, 0x84u, {self, 0u, key, 0u}).v0;
        if (signed_of(index) < 0) return index;
        item = (result = call_virtual(game, self, 0x80u, {self, index}).v0);
        if (item == 0u) return result;
        call_virtual(game, self, 0x94u, {self, item});
        finish = self->f0->fA8;
    }
    return call_address(game, finish, {self, item}).v0;
}

// Dispatches a queue entry: a non-negative index at +0 goes to self's virtual +0xA4; otherwise 0x08B2CE7C releases the
// entry's pending value at +0x40 (if any) and then the entry itself.
GT_FUNCTION(0x08B4845Cu, dispatch_or_free_entry, Void, (Game &game, Ptr<Object_08B4845C> self, Ptr<Object_08B4845C_1> entry)) {
    u32 index;
    u32 handler = 0u;
    {
        GT_FRAME(0x10u);
        index = entry->index;
        if (signed_of(index) >= 0) {
            const Ptr<Object_08B4845C_table> table = self->f0;
            handler = table->handler;
        } else {
            const u32 pending = entry->f40;
            if (pending != 0u) free_block_3(game, self->f28, pending);
        }
    }
    if (signed_of(index) >= 0) {
        call_address(game, handler, {self, index});
        return;
    }
    free_block_3(game, self->f28, entry);
}

// Binary search for `key` in the table that self points at: 0x10-byte entries from table + 0x10, their count at +0xC.
// Returns null when there is no table.
GT_FUNCTION(0x08B48814u, find_entry_pointer_by_key, Word, (Game &game, Ptr<Object_08B487AC> self, u32 key)) {
    const Ptr<Object_08B489D0> table = self->owned_buffer;
    if (table == 0u) {
        return 0u;
    }
    return gt_libc_bsearch(game, key, table + 0x10u, table->count, 0x10u, 0x08B4880Cu);
}

// Linear interpolation of two 2D points: out (a0) = from (a1) * (1 - t) + to (a2) * t, with t in f12.
GT_FUNCTION(0x08B4AE1Cu, lerp_vector2, Void, (Game &game, Ptr<Object_08B4AE1C> out, Ptr<Object_08B4AE1C_1> from, Ptr<Object_08B4AE1C_2> to, float t)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float[2], to_part, 0u);
    GT_LOCAL(float[2], from_part, 8u);
    GT_LOCAL(float[2], sum, 0x10u);
    const float from_y = from->y;
    const float from_x = from->x;
    from_part[1] = from_y;
    from_part[0] = from_x;
    scale_vector2(game, &from_part[0], 1.0f - t);
    const float to_y = to->y;
    const float to_x = to->f0;
    to_part[1] = to_y;
    to_part[0] = to_x;
    scale_vector2(game, &to_part[0], t);
    const float x = from_part[0];
    const float y = from_part[1];
    sum[0] = x;
    sum[1] = y;
    add_vector2(game, &sum[0], &sum[0], &to_part[0]);
    const float result_y = sum[1];
    const float result_x = sum[0];
    out->y = result_y;
    out->x = result_x;
}

// Builds a temporary with 0x08B4BDB0 and passes it to 0x08B4B6B0 with self as both of the other arguments.
GT_FUNCTION(0x08B4BE00u, rotate_about_x_3, Void, (Game &game, Ptr<Vector4> self, float f0)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local_0, 0u);
    set_rotation_about_x(game, &local_0, f0);
    multiply_quaternions(game, self, self, address_of(local_0));
}

// Builds a temporary with 0x08B4BEC8 and passes it to 0x08B4B6B0 with self as both of the other arguments.
GT_FUNCTION(0x08B4BF18u, rotate_about_y_3, Void, (Game &game, Ptr<Vector4> self, float f0)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local_0, 0u);
    set_rotation_about_y(game, &local_0, f0);
    multiply_quaternions(game, self, self, address_of(local_0));
}

} // namespace gt::game
