// Structured rewrites of functions from 08B904D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D75.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Heap push (sift up) of (float key, signed tag) pairs: from index `hole` towards `top`, parents smaller than *value move
// down, then *value is stored. Arguments: base, hole, top, value.
GT_FUNCTION(0x08B92790u, sift_up_heap, Void, (Game &game, Ptr<Object_08B92790> base, s32 hole, s32 top, Ptr<Object_08B92790_3> source)) {
    const u32 below = static_cast<u32>(hole) - 1u;
    const u32 rounded = below + (below >> 31);
    s32 parent = signed_of(rounded) >> 1;
    const float key = source->f0;
    const s32 tag = source->f4;
    if (top < hole) {
        for (;;) {
            const Ptr<Object_08B92790> above = base + static_cast<u32>(parent) * 8u;
            const float parent_key = above->key;
            if (!(parent_key < key)) {
                if (key < parent_key) {
                    break;
                }
                if (!(signed_of(above->tag) < tag)) {
                    break;
                }
            }
            const Ptr<Object_08B92790> slot = base + static_cast<u32>(hole) * 8u;
            const u32 moved_tag = above->tag;
            const u32 moved_key = bits(above->key);
            slot->tag = moved_tag;
            bits(slot->key) = moved_key;
            const bool more = top < parent;
            hole = parent;
            parent = signed_of(static_cast<u32>(parent) - 1u) / 2;
            if (!more) {
                break;
            }
        }
    }
    const Ptr<Object_08B92790> slot = base + static_cast<u32>(hole) * 8u;
    slot->key = key;
    slot->tag = static_cast<u32>(tag);
}

// Heap adjust of (float key, signed tag) pairs: the hole at index `start` sinks through the larger children of the `length`
// entries, then 0x08B92790 pushes *value up from there. Arguments: base, start, length, value.
GT_FUNCTION(0x08B92850u, adjust_float_tag_heap, Void, (Game &game, Ptr<Object_08B92790> base, u32 start, s32 length, Ptr<Object_08B92850_3> source)) {
    GT_FRAME(0x20u);
    const u32 value_tag = source->tag;
    const float value_key = source->key;
    put(game, frame.at(4u), value_tag);
    put_float(game, frame.at(0u), value_key);
    u32 hole = start;
    s32 right = signed_of(start * 2u + 2u);
    while (right < length) {
        const u32 left = static_cast<u32>(right) - 1u;
        const Ptr<Object_08B92790> left_entry = base + left * 8u;
        const Ptr<Object_08B92790> right_entry = base + static_cast<u32>(right) * 8u;
        const float left_key = left_entry->key;
        const float right_key = right_entry->key;
        bool take_left = right_key < left_key;
        if (!take_left && !(left_key < right_key)) take_left = signed_of(right_entry->tag) < signed_of(left_entry->tag);
        const u32 child = take_left ? left : static_cast<u32>(right);
        const Ptr<Object_08B92790> child_entry = take_left ? left_entry : right_entry;
        const u32 moved_tag = child_entry->tag;
        const u32 moved_key = bits(child_entry->key);
        base[hole].tag = moved_tag;
        bits(base[hole].key) = moved_key;
        hole = child;
        right = signed_of(child * 2u + 2u);
    }
    if (length == right) {
        const u32 last = static_cast<u32>(right) - 1u;
        const u32 moved_tag = base[last].tag;
        const u32 moved_key = bits(base[last].key);
        base[hole].tag = moved_tag;
        bits(base[hole].key) = moved_key;
        hole = last;
    }
    sift_up_heap(game, base, hole, start, frame.at(0u));
}

// Partial sort of (float key, signed tag) pairs: makes a heap of [first, middle), lets every smaller pair of [middle, last)
// replace the top, then tail calls 0x08B92DB0 on the heap. Arguments: first, middle, last.
GT_FUNCTION(0x08B92E58u, partial_sort_float_tag_pairs, Void, (Game &game, Ptr<Object_08B929A0> first, Ptr<Object_08B929A0_1> middle, Ptr<Object_08B929A0_1> last)) {
    {
        GT_FRAME(0x30u);
        GT_LOCAL(Object_08B92850_3, local_0, 0u);
        make_heap(game, first, middle);
        if (middle < last) {
            const u32 count = static_cast<u32>(signed_of(middle - first) >> 3);
            for (Ptr<Object_08B929A0_1> cursor = middle; cursor < last; ++cursor) {
                const float key = cursor->key;
                const float top_key = first->key;
                bool smaller = key < top_key;
                if (!smaller && !(top_key < key)) smaller = signed_of(cursor->tag) < signed_of(first->tag);
                if (!smaller) continue;
                local_0.tag = cursor->tag;
                local_0.key = key;
                const u32 top_low = bits(first->key);
                const u32 top_high = first->tag;
                bits(cursor->key) = top_low;
                cursor->tag = top_high;
                adjust_float_tag_heap(game, pointer_cast<Object_08B92790>(first), 0u, count, &local_0);
            }
        }
    }
      // the failed `cursor < last` test
    sort_float_tag_heap(game, first, middle);
}

// Copy-on-write string (length, capacity, references before the characters): resizes the gap of `old_count` characters at
// `position` to `new_count`, in a new block if it does not fit or is shared. Returns the new end of the characters.
GT_FUNCTION(0x08B943A0u, resize_string_gap, Void, (Game &game, Ptr<Object_08B943A0> self, u32 position, u32 old_count, u32 new_count)) {
    GT_FRAME(0x30u);
    Ptr<Object_0880D054_2> data = self->f0;
    const u32 length = word(game, data - 0xCu);
    const u32 capacity = word(game, data - 8u);
    const u32 new_length = length + new_count - old_count;
    const u32 tail = length - position - old_count;
    if (capacity < new_length || s32_at(game, data - 4u) > 0) {
        const Ptr<Object_08B943A0_block> block = func_08B93B20(game, new_length, capacity);
        data = address_of(block->fC);
        if (position != 0u) {
            const Ptr<Object_0880D054_2> source = self->f0;
            if (position == 1u) {
                data->buffer[0u] = source->buffer[0u];
            } else {
                gt_libc_memcpy(game, data, address_of(source->buffer[0u]), position);
            }
        }
        if (tail != 0u) {
            const Ptr<Object_0880D054_2> target = data + position + new_count;
            const Ptr<u8> source = position + self->f0 + old_count;
            if (tail == 1u) {
                target->buffer[0u] = *source;
            } else {
                gt_libc_memcpy(game, target, source, tail);
            }
        }
        const Ptr<Object_0880D054_2> old_data = self->f0;
        const u32 old_block = old_data - 0xCu;
        // 0x08D75298 is the shared empty string, which is never released.
        if (old_block != data_shared_empty_cell) {
            const s32 references = signed_of(exchange_and_add(game, old_data - 4u, 0xFFFFFFFFu));
            if (references <= 0) free_memory_3(game, old_block);
        }
        self->f0 = data;
    } else if (tail != 0u && new_count != old_count) {
        const u32 gap = data + position;
        const Ptr<u8> source = gap + old_count;
        const Ptr<u8> target = gap + new_count;
        if (tail == 1u) {
            *target = *source;
        } else {
            gt_libc_memmove(game, target, source, tail);
        }
        data = self->f0;
    }
    put(game, data - 4u, 0u);
    put(game, data - 0xCu, new_length);
    put8(game, data + new_length, 0u);
}

} // namespace gt::game
