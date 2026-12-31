// Structured rewrites of functions from 088AC5AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CE3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Float of the object a0: 0.0 unless its settings block (+0x24) is enabled (+0x13) and the float at +0x6C4 of the object
// at +8 is above the block's limit (+0x1C); then the result of 0x088BD288 passed through 0x088BD23C.
GT_FUNCTION(0x088BD574u, get_braking_distance, Float, (Game &game, Ptr<Object_088BBC40> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088C50B8, local_0, 0u);
    const Ptr<Object_088BC9A8> links = address_of(self->links);
    const Ptr<Object_088BBC70_inner> block = self->inner;
    const u32 enabled = block->enabled;
    const float limit = block->limit;
    if (enabled == 0u) return 0.0f;
    if (links->scale_object->limit <= limit) return 0.0f;
    const u32 flag = block->f10;
    const Ptr<Object_088BBC40_object> field_1C = self->f1C;
    const Ptr<Object_088BB664_1> field_18 = self->f18;
    func_088C50B8(game, &local_0, field_1C, flag);
    const Ptr<Object_088BD288> state = find_next_unmarked_record(game, self);
    const Ptr<Object_088984E4> head = self->head;
    const Ptr<Object_088BC31C_scale_object> linked = links->scale_object;
    const Ptr<Object_088BB4B8_1> field_14 = self->f14;
    const float current = linked->limit;
    const u32 answer = func_088B1A0C(game, head);
    const u32 mode = answer == 2u ? 1u : answer == 3u ? 2u : 0u;
    const float computed = compute_braking_distance(game, state, links, field_18, field_14, mode, current, limit);
    return scale_by_percent_adjustment(game, pointer_cast<Object_088BD23C>(state), computed);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Builds the object at self from source through 0x08B93CD8 (with a stack dummy as third argument) and returns self.
GT_FUNCTION(0x088B04F4u, construct_string_2, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    String_construct_characters(game, self, source, frame.at(0u));
}

// Returns the index 0x088B16A4 gives for the key a1. When out (a2) and the entry at self[index] + 0x2CC exist, copies
// the entry's settings bytes to out (the byte at +0x18 becomes 100 when it is zero).
GT_FUNCTION(0x088B16E0u, copy_class_entry_settings, Word, (Game &game, Ptr<Object_088B16E0> self, u32 key, Ptr<Object_088B16E0_2> out)) {
    GT_FRAME(0x10u);
    const u32 index = get_class_of_kind(game, key);
    if (out != 0u) {
        const Ptr<Object_088B16E0_entry> entry = self->entry_indices[index];
        if (entry != 0u) {
            out->f0 = entry->fB;
            out->f1 = entry->fC;
            out->f2 = entry->fD;
            out->f3 = entry->f18;
            if (entry->f18 == 0u) out->f3 = 100u;
            out->f5 = entry->f13;
            out->f8 = entry->f9;
            out->f9 = entry->fA;
            out->fA = entry->f14;
            out->fC = entry->f15;
            out->fD = entry->f16;
            out->fE = entry->f17;
        }
    }
    return index;
}

// Resets the two buffer records at self (+0: data, +4: count; +8: data, +0xC: count) and the flags at +0x10..+0x13,
// then allocates them for `count` elements: `count` bytes for the first, one bit per element in words for the second.
GT_FUNCTION(0x088B3FC4u, allocate_byte_and_bit_arrays, Void, (Game &game, Ptr<Object_088B3D38> self, u32 count)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088B3FC4_bits> bits = address_of(self->bits);
    self->f0 = 0u;
    self->size = 0u;
    bits->f4 = 0u;
    const Ptr<s8> old_data = self->f0;
    bits->f0 = 0u;
    self->length = 0u;
    put8(game, self + 0x12u, 0u);
    put8(game, self + 0x13u, 0u);
    if (old_data != 0u) operator_delete_array(game, old_data);
    self->size = 0u;
    self->f0 = 0u;
    if (count != 0u) {
        self->size = count;
        const Ptr<s8> data = static_cast<u32>(operator_new_array(game, count));
        self->f0 = data;
    }
    const Ptr<Object_0880D054_2> old_bits = self->bits.f0;
    if (old_bits != 0u) operator_delete_array(game, old_bits);
    const u32 size = ((count + 0x1Fu) >> 5) * 4u;
    bits->f4 = 0u;
    self->bits.f0 = 0u;
    if (count != 0u) {
        bits->f4 = count;
        const Ptr<Object_0880D054_2> data = static_cast<u32>(operator_new_array(game, size));
        self->bits.f0 = data;
    }
}

// Loads the object from the stream a1: a count, then one signed byte per element (stored in the array at +0, the last
// non-negative position in +0x10), a bit set of that many bits copied into the one at +8, and the bytes at +0x12 and +0x13.
GT_FUNCTION(0x088B4178u, read_from_stream, Void, (Game &game, Ptr<Object_088B3D38> self, u32 stream)) {
    GT_FRAME(0x20u);
    reset_buffer_if_dirty(game, self, 1u);
    read_four_bytes(game, stream, frame.at(4u));
    if (word(game, frame.at(4u)) != 0u) {
        u32 index = 0u;
        u32 total;
        do {
            read_record_byte_returning_reader(game, stream, frame.at(0u));
            if (index < self->size) {
                const Ptr<s8> data = self->f0;
                data[index] = u8_at(game, frame.at(0u));
                if (s8_at(game, frame.at(0u)) >= 0) self->length = index + 1u;
            }
            total = word(game, frame.at(4u));
            ++index;
        } while (index < total);
        if (total != 0u) {
            put(game, frame.at(0xCu), total);
            put(game, frame.at(8u), 0u);
            const Ptr<Object_088BA534_1> buffer = static_cast<u32>(operator_new_array(game, ((total + 0x1Fu) >> 5) * 4u));
            const u32 bit_count = word(game, frame.at(0xCu));
            put(game, frame.at(8u), buffer);
            const u32 size = ((bit_count + 0x1Fu) >> 5) * 4u;
            read_bytes_and_advance(game, stream, buffer, size);
            if (self + 8u != frame.at(8u)) {
                const u32 loaded_count = word(game, frame.at(0xCu));
                const u32 own_size = ((self->bits.f4 + 0x1Fu) >> 5) * 4u;
                const Ptr<Object_0880D054_2> own_data = self->bits.f0;
                const u32 loaded_size = ((loaded_count + 0x1Fu) >> 5) * 4u;
                const u32 copy_size = own_size < loaded_size ? own_size : loaded_size;
                gt_libc_memcpy(game, own_data, word(game, frame.at(8u)), copy_size);
            }
            const u32 loaded = word(game, frame.at(8u));
            if (loaded != 0u) operator_delete_array(game, loaded);
            put(game, frame.at(8u), 0u);
            put(game, frame.at(0xCu), 0u);
        }
    }
    const u32 reader = read_record_byte_returning_reader(game, stream, self + 0x12u);
    read_record_byte_void(game, reader, self + 0x13u);
}

// Applies the message a1 (kind at +4, value at +8) to the state block at object +0x28, once all the object's pointers
// are set. Returns 1 when the kind stored something that counts as handled, else 0.
GT_FUNCTION(0x088B4F3Cu, apply_message, Word, (Game &game, Ptr<Object_088B4894> object, Ptr<Object_088B2DB0_2> message)) {
    GT_FRAME(0x10u);
    if (word(game, object + 4u) == 0u || word(game, object + 8u) == 0u || word(game, object + 0xCu) == 0u ||
        word(game, object + 0x10u) == 0u || word(game, object + 0x18u) == 0u || word(game, object + 0x1Cu) == 0u ||
        object->tracking_state.rail == 0u) {
        return 0u;
    }
    const Ptr<Object_088B4F3C_state> state = pointer_cast<Object_088B4F3C_state>(object->tracking_state.tracking_state);
    if (state == 0u || object->tracking_state.last_object == 0u || object->tracking_state.source_object == 0u) {
        return 0u;
    }
    const u32 kind = message->kind;
    u32 handled = 0u;
    switch (kind) {
    case 1u:
        state->f94 = message->f8;
        handled = 1u;
        break;
    case 2u: {
        const u32 enable = message->f8;
        u32 flags = state->flags;
        if (enable != 0u) {
            flags |= 4u;
        } else {
            flags = with_bit_field(flags, 0u, 2u, 1u);
        }
        state->flags = flags;
        if (s8_at(game, word(game, object + 0xCu) + 3u) != 2) break;
        if (enable == 0u) {
            state->flags = with_bit_field(flags, 0u, 0u, 1u);
            break;
        }
        const u32 key = word(game, object + 0x14u);
        const Ptr<Object_088B4F3C_found> found = get_entry_data(game, word(game, object + 0x10u), key);
        if (found->f18 == 0u) state->flags |= 1u;
        break;
    }
    case 3u: {
        const Ptr<Object_088B4894_value> mode_block = word(game, object + 0xCu);
        const u32 low = word(game, message + 8u);
        const u32 high = message->high;
        handled = 1u;
        if (mode_block->mode != 2) break;
        u32 amount = 0u;
        if (high == 0u && low <= 0x36EE80u) amount = low * 3u;
        state->negative_amount = 0u - amount;
        break;
    }
    case 4u: {
        const u32 added = message->f8;
        state->accumulated_flags = added | state->accumulated_flags;
        handled = 1u;
        break;
    }
    case 5u: {
        const u32 flags = state->flags | 0x10u;
        const s32 amount = s32_at(game, message + 8u);
        state->flags = flags;
        if (amount >= 0) {
            state->flags = flags | 0x20u;
            state->amount = static_cast<u32>(amount);
        } else {
            state->flags = with_bit_field(flags, 0u, 5u, 1u);
        }
        handled = 1u;
        break;
    }
    case 6u: {
        const s32 amount = s32_at(game, message + 8u);
        if (amount >= 0) {
            state->capped_amount = static_cast<u32>(amount < 0x50 ? amount : 0x50);
        } else {
            state->capped_amount = 0xFFFFFFFFu;
        }
        handled = 1u;
        break;
    }
    case 7u: {
        const u32 flags = state->flags | 0x40u;
        const u32 enable = message->f8;
        state->flags = flags;
        if (enable != 0u) {
            state->flags = flags | 0x80u;
        } else {
            state->flags = with_bit_field(flags, 0u, 7u, 1u);
        }
        handled = 1u;
        break;
    }
    default:
        break;
    }
    return handled;
}

// Static constructor/destructor hook (a0 = 1 construct, 0 destroy; a1 = priority, only 0xFFFF acts): sets the vtable word
// at 0x08CE3034, counts constructions and on the first one builds the object at 0x08D75F5C and registers its destructor.
GT_FUNCTION(0x088B5414u, construct_static_object_and_register_destructor, Word, (Game &game, u32 construct, u32 priority)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        if (construct != 1u) {
            if (construct == 0u && priority == 0xFFFFu) {
                g_static_object_method_table = methods_08CC3200;
                return methods_08CC3200;
            }
            return 0xFFFFu;
        }
        if (priority != 0xFFFFu) return 0xFFFFu;
        const u32 low = g_static_objects_low;
        const u32 high = g_static_objects_high;
        const u32 next_low = low + 1u;
        const u32 next_high = high + (next_low < low ? 1u : 0u);
        g_static_object_method_table = methods_08CC3288;
        g_static_objects_low = next_low;
        g_static_objects_high = next_high;
        if (next_low != construct || next_high != 0u) return methods_08CC3288;
        const Ptr<s8> guard = pointer_cast<s8>(&g_pool_state_is_ready);
        if (*guard != 0) return 0x08D70000u;
        if ((result = static_cast<u32>(cxa_guard_acquire(game, guard))) == 0u) return result;
        const Ptr<Object_088B5414_object> object = pointer_cast<Object_088B5414_object>(&g_pool_state);
        const u32 list = &g_pool_list_sentinel;
        object->f18 = 0x1001u;
        object->fC = list;
        object->f10 = 0u;
        object->f4 = 0u;
        object->f8 = 0u;
        object->f14 = list;
        object->f1C = 0u;
        object->f20 = 0u;
        object->f24 = 0u;
        object->f0 = 0u;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    return libc_atexit(game, 0x088B4E94u);
}

// True when 0x088B67DC(a, b, record) hits any of the table's 0x48-byte records (from +0xA4, count at +0x188) other than
// the one at index `skip` (a3).
GT_FUNCTION(0x088B6908u, does_segment_cross_other_polygon, Word, (Game &game, Ptr<Object_088B5DA4> table, Ptr<float> first, u32 second, u32 skip)) {
    GT_FRAME(0x20u);
    u32 count = table->record_count;
    if (count != 0u) {
        u32 index = 0u;
        Ptr<Object_088B67DC_2> record = address_of(table->polygon_records[0u]);
        do {
            if (index != skip) {
                if (does_segment_cross_polygon(game, pointer_cast<Object_088B67DC>(first), second, record) != 0u) {
                    return 1u;
                }
                count = table->record_count;
            }
            ++index;
            ++record;
        } while (index < count);
    }
    return 0u;
}

// True when 0x088B67DC(a, b, record) hits any of the table's 0x48-byte records (from +0xA4, count at +0x188).
GT_FUNCTION(0x088B69ACu, does_segment_cross_any_polygon, Word, (Game &game, Ptr<Object_088B5DA4> table, u32 first, u32 second)) {
    GT_FRAME(0x20u);
    if (table->record_count != 0u) {
        u32 index = 0u;
        Ptr<Object_088B67DC_2> record = address_of(table->polygon_records[0u]);
        do {
            if (does_segment_cross_polygon(game, first, second, record) != 0u) {
                return 1u;
            }
            ++index;
            ++record;
        } while (index < table->record_count);
    }
    return 0u;
}

// Index of the first of the table's 0x48-byte records (from +0xA4, count at +0x188) that 0x088B6A3C(point, record)
// accepts, or -1.
GT_FUNCTION(0x088B6AC8u, find_polygon_containing_point, Word, (Game &game, Ptr<Object_088B5DA4> table, Ptr<Object_088B6A3C> point)) {
    GT_FRAME(0x20u);
    if (table->record_count != 0u) {
        u32 index = 0u;
        Ptr<Object_088B67DC_2> record = address_of(table->polygon_records[0u]);
        do {
            if (is_point_in_polygon(game, point, record) != 0u) {
                return index;
            }
            ++record;
            ++index;
        } while (index < table->record_count);
    }
    return 0xFFFFFFFFu;
}

// Probes (once if the radius f12 is zero, else up to ten times with a radius of at least 5, growing by 1) the object at
// self + 0x1C for a position at least 5 away from the reference point (a3). Writes the x/y offset to t0, returns the radius.
GT_FUNCTION(0x088BF1FCu, probe_offset_away_from_point, Float, (Game &game, Ptr<Object_088BBA00_1> self, u32 mode, u32 extra, Ptr<Vector3> reference, Ptr<Object_088BF1FC_4> output, float radius)) {
    GT_FRAME(0x90u);
    s32 probes = 1;
    if (radius != 0.0f) {
        probes = 10;
        if (radius < 5.0f) radius = 5.0f;
    }
    const Ptr<Object_088BC9A8> links = address_of(self->f4);
    const u32 key = links->index;
    const Ptr<Object_08865F04_2> holder = links->data_table;
    put(game, frame.at(0u), 1u);
    put(game, frame.at(0xCu), extra);
    put(game, frame.at(8u), mode);
    const Ptr<Object_088BB664_1> settings = self->point;
    const Ptr<Object_088BBED4> object = self->f1C;
    const Ptr<float> found = get_entry_data(game, holder, key);
    const float found_value = *found;
    const float start_x = reference->x;
    const float start_y = reference->y;
    const float start_z = reference->z;
    put_float(game, frame.at(0x10u), found_value);
    put_float(game, frame.at(0x28u), start_x);
    put_float(game, frame.at(0x2Cu), start_y);
    put_float(game, frame.at(0x30u), start_z);
    put_float(game, frame.at(0x14u), radius);
    if (mode != 4u) {
        put(game, frame.at(4u), settings->probe_flag == 1 ? 1u : 0u);
    } else {
        put(game, frame.at(4u), 2u);
    }
    float dx = 0.0f;
    float dy = 0.0f;
    for (s32 probe = 0; probe < probes; ++probe) {
        const u32 source = call_virtual(game, object, 0x1Cu, {object}).v0;
        call_virtual(game, source, 8u, {source, object, frame.at(0u)});
        dx = float_at(game, frame.at(0x28u)) - reference->x;
        dy = float_at(game, frame.at(0x2Cu)) - reference->y;
        if (25.0f <= psp_mul(dx, dx) + psp_mul(dy, dy)) break;
        if (probe < probes - 1) {
            radius = radius + 1.0f;
            put_float(game, frame.at(0x14u), radius);
        }
    }
    output->y_component = dy;
    output->x_component = dx;
    return radius;
}

} // namespace gt::game
