// Structured rewrites of functions from 08B904D8 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08B92790u, func_08B92790, Void, (Game &game, u32 base, s32 hole, s32 top, u32 source)) {
    const u32 below = static_cast<u32>(hole) - 1u;
    const u32 rounded = below + (below >> 31);
    s32 parent = signed_of(rounded) >> 1;
    const float key = float_at(game, source);
    const s32 tag = s32_at(game, source + 4u);
    if (top < hole) {
        for (;;) {
            const u32 above = base + static_cast<u32>(parent) * 8u;
            const float parent_key = float_at(game, above);
            if (!(parent_key < key)) {
                if (key < parent_key) {
                    break;
                }
                if (!(s32_at(game, above + 4u) < tag)) {
                    break;
                }
            }
            const u32 slot = base + static_cast<u32>(hole) * 8u;
            const u32 moved_tag = word(game, above + 4u);
            const u32 moved_key = word(game, above);
            put(game, slot + 4u, moved_tag);
            put(game, slot, moved_key);
            const bool more = top < parent;
            hole = parent;
            parent = signed_of(static_cast<u32>(parent) - 1u) / 2;
            if (!more) {
                break;
            }
        }
    }
    const u32 slot = base + static_cast<u32>(hole) * 8u;
    put_float(game, slot, key);
    put(game, slot + 4u, static_cast<u32>(tag));
}

// Heap adjust of (float key, signed tag) pairs: the hole at index `start` sinks through the larger children of the `length`
// entries, then 0x08B92790 pushes *value up from there. Arguments: base, start, length, value.
GT_FUNCTION(0x08B92850u, func_08B92850, Void, (Game &game, u32 base, u32 start, s32 length, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 value_tag = word(game, source + 4u);
    const float value_key = float_at(game, source);
    put(game, frame.at(4u), value_tag);
    put_float(game, frame.at(0u), value_key);
    u32 hole = start;
    s32 right = signed_of(start * 2u + 2u);
    while (right < length) {
        const u32 left = static_cast<u32>(right) - 1u;
        const u32 left_entry = base + left * 8u;
        const u32 right_entry = base + static_cast<u32>(right) * 8u;
        const float left_key = float_at(game, left_entry);
        const float right_key = float_at(game, right_entry);
        bool take_left = right_key < left_key;
        if (!take_left && !(left_key < right_key)) take_left = s32_at(game, right_entry + 4u) < s32_at(game, left_entry + 4u);
        const u32 child = take_left ? left : static_cast<u32>(right);
        const u32 child_entry = take_left ? left_entry : right_entry;
        const u32 moved_tag = word(game, child_entry + 4u);
        const u32 moved_key = word(game, child_entry);
        put(game, base + hole * 8u + 4u, moved_tag);
        put(game, base + hole * 8u, moved_key);
        hole = child;
        right = signed_of(child * 2u + 2u);
    }
    if (length == right) {
        const u32 last = static_cast<u32>(right) - 1u;
        const u32 moved_tag = word(game, base + last * 8u + 4u);
        const u32 moved_key = word(game, base + last * 8u);
        put(game, base + hole * 8u + 4u, moved_tag);
        put(game, base + hole * 8u, moved_key);
        hole = last;
    }
    func_08B92790(game, base, hole, start, frame.at(0u));
}

// Partial sort of (float key, signed tag) pairs: makes a heap of [first, middle), lets every smaller pair of [middle, last)
// replace the top, then tail calls 0x08B92DB0 on the heap. Arguments: first, middle, last.
GT_FUNCTION(0x08B92E58u, func_08B92E58, Void, (Game &game, u32 first, u32 middle, u32 last)) {
    {
        Frame frame(game, 0x30u);
        func_08B929A0(game, first, middle);
        if (middle < last) {
            const u32 count = static_cast<u32>(signed_of(middle - first) >> 3);
            for (u32 cursor = middle; cursor < last; cursor += 8u) {
                const float key = float_at(game, cursor);
                const float top_key = float_at(game, first);
                bool smaller = key < top_key;
                if (!smaller && !(top_key < key)) smaller = s32_at(game, cursor + 4u) < s32_at(game, first + 4u);
                if (!smaller) continue;
                put(game, frame.at(4u), word(game, cursor + 4u));
                put_float(game, frame.at(0u), key);
                const u32 top_low = word(game, first);
                const u32 top_high = word(game, first + 4u);
                put(game, cursor, top_low);
                put(game, cursor + 4u, top_high);
                func_08B92850(game, first, 0u, count, frame.at(0u));
            }
        }
    }
      // the failed `cursor < last` test
    func_08B92DB0(game, first, middle);
}

// Copy-on-write string (length, capacity, references before the characters): resizes the gap of `old_count` characters at
// `position` to `new_count`, in a new block if it does not fit or is shared. Returns the new end of the characters.
GT_FUNCTION(0x08B943A0u, func_08B943A0, Void, (Game &game, u32 self, u32 position, u32 old_count, u32 new_count)) {
    Frame frame(game, 0x30u);
    u32 data = word(game, self);
    const u32 length = word(game, data - 0xCu);
    const u32 capacity = word(game, data - 8u);
    const u32 new_length = length + new_count - old_count;
    const u32 tail = length - position - old_count;
    if (capacity < new_length || s32_at(game, data - 4u) > 0) {
        const u32 block = func_08B93B20(game, new_length, capacity);
        data = block + 0xCu;
        if (position != 0u) {
            const u32 source = word(game, self);
            if (position == 1u) {
                put8(game, data, u8_at(game, source));
            } else {
                gt_libc_memcpy(game, data, source, position);
            }
        }
        if (tail != 0u) {
            const u32 target = data + position + new_count;
            const u32 source = position + word(game, self) + old_count;
            if (tail == 1u) {
                put8(game, target, u8_at(game, source));
            } else {
                gt_libc_memcpy(game, target, source, tail);
            }
        }
        const u32 old_data = word(game, self);
        const u32 old_block = old_data - 0xCu;
        // 0x08D75298 is the shared empty string, which is never released.
        if (old_block != 0x08D75298u) {
            const s32 references = signed_of(func_08B60804(game, old_data - 4u, 0xFFFFFFFFu));
            if (references <= 0) func_08B93554(game, old_block);
        }
        put(game, self, data);
    } else if (tail != 0u && new_count != old_count) {
        const u32 gap = data + position;
        const u32 source = gap + old_count;
        const u32 target = gap + new_count;
        if (tail == 1u) {
            put8(game, target, u8_at(game, source));
        } else {
            gt_libc_memmove(game, target, source, tail);
        }
        data = word(game, self);
    }
    put(game, data - 4u, 0u);
    put(game, data - 0xCu, new_length);
    put8(game, data + new_length, 0u);
}

} // namespace gt::game
