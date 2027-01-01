// Structured rewrites of functions from 08937918 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08937918 {

using namespace gt::game::structured;

} // namespace st_08937918
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08937918;

// Address of string `index` in the table at this+4 (count at +4, offsets from +0x10, each string after a 2-byte header), or 0 when
// the index is out of range.
GT_FUNCTION(0x08937D90u, get_string_by_index, Word, (Game &game, Ptr<Object_08937B28> self, u32 index)) {
    const Ptr<Object_08937B60_member> table = self->string_table;
    const u32 count = table->string_count;
    const u32 strings = table + 0x10u + count * 4u;
    u32 result = 0u;
    if (index < count) result = strings + table->string_offsets[index] + 2u;
    return result;
}

// Looks `key` up in the table at this+4 (count at +4, 8-byte entries {offset, key} from +0x10) and gives the address of its string
// (after the entries, past a 2-byte header), or 0 when the key is not there.
GT_FUNCTION(0x08938018u, find_string_by_key, Word, (Game &game, Ptr<Object_08937DE8> self, u32 key)) {
    const Ptr<Object_08937E20_member> table = self->name_table;
    const s32 count = signed_of(table->count);
    for (s32 index = 0; index < count; ++index) {
        if (table->entries[index].f4 == key) {
            const u32 offset = table->entries[index].f0;
            return table + 0x10u + static_cast<u32>(count) * 8u + offset + 2u;
        }
    }
    return 0u;
}

// Loads the resource `key` of this (a1) into `destination` (a2) under the lock at this+0x3C, using the cache at this+0x28: a cached
// entry gives the cache's +4 word; otherwise the element is copied or unpacked, recorded in the cache, and its table's +0xC given.
GT_FUNCTION(0x08938CB4u, load_resource_by_key, Word, (Game &game, Ptr<Object_089382B0> self, u32 key, Ptr<Object_0880D054_2> destination)) {
    GT_FRAME(0x20u);
    const u32 lock = self + 0x3Cu;
    const Ptr<Object_08939F4C> cache = address_of(self->f28);
    u32 size = 0u;
    gt_libc_page_heap_heap_lock(game, lock);
    if (update_entry_by_key(game, cache, key, destination) != 0u) {
        size = cache->entry_size;
    } else {
        const u32 index = find_index_by_key(game, self, key);
        const Ptr<Object_08938AA4_1> table = self->f4;
        if (index < table->entry_count) {
            const u32 offset = table->entries[index].f4;
            const u32 flags = table->flags;
            const Ptr<u8> source = self->resource_base + offset;
            size = table->data_size;
            if ((flags & 1u) != 0u) {
                read_and_decode_row(game, self, source, destination);
            } else {
                gt_libc_memcpy(game, destination, source, size);
            }
            replace_least_used_entry(game, cache, key, index, address_of(destination->buffer[0u]));
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return size;
}

// Counts the consecutive entries of this that answer `wanted` (a1), starting at the one 0x089399B8 finds; -1 when it finds none.
GT_FUNCTION(0x08939A50u, count_consecutive_matching_entries, Word, (Game &game, Ptr<Object_08938E50> self, u32 wanted)) {
    GT_FRAME(0x20u);
    u32 index = find_lowest_index_of_key(game, self, wanted);
    if (index == 0xFFFFFFFFu) {
        return 0xFFFFFFFFu;
    }
    u32 length = 1u;
    for (;;) {
        const u32 next = index + 1u;
        if (get_entry_first_word(game, self, next) != wanted) break;
        if (!(index < self->f4->entry_index)) break;
        index = next;
        ++length;
    }
    return length;
}

// When this has no block at +4, takes one from 0x08939178 and, if it starts with the 'GTST' tag, sets it up. Gives 1 when set up.
GT_FUNCTION(0x08939D50u, load_gtst_if_empty, Void, (Game &game, Ptr<Object_08938E50> self, u32 attribute)) {
    GT_FRAME(0x10u);
    if (self->f4 == 0u) {
        const Ptr<Object_08938F18_member> block = load_file_data(game, self, attribute);
        self->f4 = block;
        if (block != 0u && block->magic == 0x54535447u) {
            set_section_pointers(game, self);
            allocate_buffer_if_kind_one(game, self);
            return;
        }
    }
}

// Loads entry `index` (a1) of this into `destination` (a2): kind 1 (low nibble of header+0xC) goes through 0x08939828 and the cache
// at this+0xA0, the others are copied. Gives the size loaded, or 0 when the index is out of range.
GT_FUNCTION(0x08939DB8u, load_entry_by_index, Word, (Game &game, Ptr<Object_089382B0> self, u32 index, Ptr<Object_0880D054_2> destination)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08938AA4_1> header = self->f4;
    if (!(index < header->entries[0u].f4)) {
        return 0u;
    }
    const u32 offset = get_entry_second_word(game, self, index);
    const u32 kind = header->data_size & 0xFu;
    const Ptr<u8> source = self->chain + offset;
    u32 size = word(game, header + 0x18u);
    if (kind == 1u) {
        const u32 key = get_entry_first_word(game, pointer_cast<Object_08938E50>(self), index);
        const bool cached = header->entry_count == 1u &&
                            copy_entry_by_two_keys(game, self + 0xA0u, key, index, destination) != 0u;
        if (!cached) {
            read_and_decode_record(game, self, source, destination);
            const Ptr<Object_08938AA4_1> current = self->f4;
            if (current->entry_count == 1u && (current->data_size & 0xFu) == 1u) {
                replace_least_used_entry(game, self + 0xA0u, key, index, address_of(destination->buffer[0u]));
            }
        }
    } else {
        if (header->entry_count == 2u) size = Ptr<Object_08939DB8_given>(func_08938EF0(game, pointer_cast<Object_08938E50>(self), index))->f8;
        gt_libc_memcpy(game, destination, source, size);
    }
    return size;
}

// Sets to -1 the word 0x0893A104 gives for each of the this+8 entries, between 0x08939F4C(this) and 0x08939F54(this).
GT_FUNCTION(0x0893A2ACu, reset_entry_values, Void, (Game &game, Ptr<Object_08939F4C> self)) {
    u32 index = 0u;
    {
        GT_FRAME(0x10u);
        func_08939F4C(game, self);
        const s32 count = signed_of(self->entry_count);
        if (count > 0) {
            do {
                const Ptr<u32> entry = get_element_at_offset_four(game, self, index);
                *entry = 0xFFFFFFFFu;
                ++index;
            } while (signed_of(index) < signed_of(self->entry_count));
        }
    }
    if (index == 0u) {
        func_08939F54(game, self);
    } else {
        func_08939F54(game, self);
    }
}

// Ratio of the state's (this+8) +0x5AC value to its +0x57C limit (+0x580 when negative), the limit floored at 9.8. a1, a2, a3, t0
// and t1 are optional outputs for +0x5AC, +0x5A8, +0x57C, -(+0x580) and +0x594 scaled.
GT_FUNCTION(0x0893AD80u, get_value_limit_ratio, Float,
            (Game &game, Ptr<Object_0893AD80> child, Ptr<float> out_value, Ptr<Object_0893AD80_2> out_second, Ptr<Object_0893AD80_3> out_upper, Ptr<float> out_lower, Ptr<float> out_scaled)) {
    const Ptr<Object_0893AD80_state> state = child->f8;
    const float value = state->f5AC;
    if (out_value != 0u) *out_value = value;
    if (out_second != 0u) out_second->f0 = state->f5A8;
    if (out_upper != 0u) out_upper->f0 = bits(state->f57C);
    if (out_lower != 0u) *out_lower = -state->f580;
    if (out_scaled != 0u) *out_scaled = state->f594 * float_of(0x3915656Cu);
    float limit = 0.0f <= value ? float(state->f57C) : float(state->f580);
    const float floor_limit = float_of(0x411CCCCDu);
    if (limit <= floor_limit) limit = floor_limit;
    return value / limit;
}

// Wraps the angle at *angle_source (radians) into the range -pi..pi by taking whole turns off it.
GT_FUNCTION(0x0893C4F0u, wrap_angle_2, Float, (Game &game, Ptr<float> angle_source)) {
    const float angle = *angle_source;
    const float pi = float_of(0x40490FDBu);
    const float two_pi = float_of(0x40C90FDBu);
    const float turns = static_cast<float>(signed_of(gt::trunc_word((std::fabs(angle) + pi) / two_pi)));
    const float step = angle < 0.0f ? two_pi : float_of(0xC0C90FDBu);
    return angle + step * turns;
}

// Sets bit i of `mask` (a1), i = 0..3, when the +0xC8 value of part i (0x08955300(this, i)) is below the +0x364 value of
// entry i/2 (0x74 bytes each) of the table at this+0xC. Gives the mask.
GT_FUNCTION(0x0893C870u, flag_wheels_below_limit, Word, (Game &game, Ptr<Car> self, u32 mask)) {
    GT_FRAME(0x20u);
    const Ptr<CarRecord> table = self->record;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_0893C870_part> part = get_indexed_state_member(game, self, index);
        if (part->position < table->axles[index / 2u].position_thresholds[1u]) mask |= 1u << index;
    }
    return mask;
}

} // namespace gt::game

