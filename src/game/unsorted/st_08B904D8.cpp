// Structured rewrites of functions from 08B904D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B904D8 {

using namespace gt::game::structured;

// reserve(vector, count) for 16-byte elements (begin, end, capacity end): moves the elements to a new block of `count` if the
// capacity is smaller. More than 0x0FFFFFFF elements raises the length error.
void func_08B904D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < count) {
        call(rt, ctx, 0x08B5ADDCu, {0x08C9F59Cu});  // throws
        return;
    }
    const u32 begin = word(rt, self);
    if (static_cast<u32>(signed_of(word(rt, self + 8u) - begin) >> 4) >= count) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, self + 4u);
    const u32 used = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 16u;
        block = call(rt, ctx, guest::malloc, {bytes});
    }
    call(rt, ctx, 0x08B9045Cu, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(rt, self);
    const u32 old_end = word(rt, self + 4u);
    call(rt, ctx, 0x08B8FE44u, {old_begin, old_end, frame.at(1u)});
    const u32 old_block = word(rt, self);
    if (old_block != 0u) call(rt, ctx, guest::free, {old_block});
    put(rt, self + 8u, block + bytes);
    put(rt, self + 4u, block + used * 16u);
    put(rt, self, block);
    give(ctx, block + used * 16u);
}

// Heap push (sift up) of (float key, signed tag) pairs: from index `hole` towards `top`, parents smaller than *value move
// down, then *value is stored. Arguments: base, hole, top, value.
void func_08B92790(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    s32 hole = signed_of(argument(ctx, 1));
    const s32 top = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    const u32 below = static_cast<u32>(hole) - 1u;
    const u32 rounded = below + (below >> 31);
    s32 parent = signed_of(rounded) >> 1;
    const float key = float_at(rt, source);
    const s32 tag = s32_at(rt, source + 4u);
    give(ctx, rounded);
    if (top < hole) {
        for (;;) {
            const u32 above = base + static_cast<u32>(parent) * 8u;
            const float parent_key = float_at(rt, above);
            if (!(parent_key < key)) {
                if (key < parent_key) {
                    give(ctx, static_cast<u32>(hole) * 8u);
                    break;
                }
                if (!(s32_at(rt, above + 4u) < tag)) {
                    give(ctx, 0u);
                    break;
                }
            }
            const u32 slot = base + static_cast<u32>(hole) * 8u;
            const u32 moved_tag = word(rt, above + 4u);
            const u32 moved_key = word(rt, above);
            put(rt, slot + 4u, moved_tag);
            put(rt, slot, moved_key);
            const bool more = top < parent;
            hole = parent;
            parent = signed_of(static_cast<u32>(parent) - 1u) / 2;
            if (!more) {
                give(ctx, 0u);
                break;
            }
        }
    }
    const u32 slot = base + static_cast<u32>(hole) * 8u;
    put_float(rt, slot, key);
    put(rt, slot + 4u, static_cast<u32>(tag));
}

// Heap adjust of (float key, signed tag) pairs: the hole at index `start` sinks through the larger children of the `length`
// entries, then 0x08B92790 pushes *value up from there. Arguments: base, start, length, value.
void func_08B92850(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 start = argument(ctx, 1);
    const s32 length = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 value_tag = word(rt, source + 4u);
    const float value_key = float_at(rt, source);
    put(rt, frame.at(4u), value_tag);
    put_float(rt, frame.at(0u), value_key);
    u32 hole = start;
    s32 right = signed_of(start * 2u + 2u);
    while (right < length) {
        const u32 left = static_cast<u32>(right) - 1u;
        const u32 left_entry = base + left * 8u;
        const u32 right_entry = base + static_cast<u32>(right) * 8u;
        const float left_key = float_at(rt, left_entry);
        const float right_key = float_at(rt, right_entry);
        bool take_left = right_key < left_key;
        if (!take_left && !(left_key < right_key)) take_left = s32_at(rt, right_entry + 4u) < s32_at(rt, left_entry + 4u);
        const u32 child = take_left ? left : static_cast<u32>(right);
        const u32 child_entry = take_left ? left_entry : right_entry;
        const u32 moved_tag = word(rt, child_entry + 4u);
        const u32 moved_key = word(rt, child_entry);
        put(rt, base + hole * 8u + 4u, moved_tag);
        put(rt, base + hole * 8u, moved_key);
        hole = child;
        right = signed_of(child * 2u + 2u);
    }
    if (length == right) {
        const u32 last = static_cast<u32>(right) - 1u;
        const u32 moved_tag = word(rt, base + last * 8u + 4u);
        const u32 moved_key = word(rt, base + last * 8u);
        put(rt, base + hole * 8u + 4u, moved_tag);
        put(rt, base + hole * 8u, moved_key);
        hole = last;
    }
    call(rt, ctx, 0x08B92790u, {base, hole, start, frame.at(0u)});
}

// Partial sort of (float key, signed tag) pairs: makes a heap of [first, middle), lets every smaller pair of [middle, last)
// replace the top, then tail calls 0x08B92DB0 on the heap. Arguments: first, middle, last.
void func_08B92E58(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x30u);
        call(rt, ctx, 0x08B929A0u, {first, middle, last});
        if (middle < last) {
            const u32 count = static_cast<u32>(signed_of(middle - first) >> 3);
            for (u32 cursor = middle; cursor < last; cursor += 8u) {
                const float key = float_at(rt, cursor);
                const float top_key = float_at(rt, first);
                bool smaller = key < top_key;
                if (!smaller && !(top_key < key)) smaller = s32_at(rt, cursor + 4u) < s32_at(rt, first + 4u);
                if (!smaller) continue;
                put(rt, frame.at(4u), word(rt, cursor + 4u));
                put_float(rt, frame.at(0u), key);
                const u32 top_low = word(rt, first);
                const u32 top_high = word(rt, first + 4u);
                put(rt, cursor, top_low);
                put(rt, cursor + 4u, top_high);
                call(rt, ctx, 0x08B92850u, {first, 0u, count, frame.at(0u)});
            }
        }
    }
    give(ctx, 0u);  // the failed `cursor < last` test
    tail_call(ctx, 0x08B92DB0u, {first, middle});
}

// Copy-on-write string (length, capacity, references before the characters): resizes the gap of `old_count` characters at
// `position` to `new_count`, in a new block if it does not fit or is shared. Returns the new end of the characters.
void func_08B943A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 old_count = argument(ctx, 2);
    const u32 new_count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    u32 data = word(rt, self);
    const u32 length = word(rt, data - 0xCu);
    const u32 capacity = word(rt, data - 8u);
    const u32 new_length = length + new_count - old_count;
    const u32 tail = length - position - old_count;
    if (capacity < new_length || s32_at(rt, data - 4u) > 0) {
        const u32 block = call(rt, ctx, 0x08B93B20u, {new_length, capacity, frame.at(0u)});
        data = block + 0xCu;
        if (position != 0u) {
            const u32 source = word(rt, self);
            if (position == 1u) {
                put8(rt, data, u8_at(rt, source));
            } else {
                call(rt, ctx, guest::memcpy, {data, source, position});
            }
        }
        if (tail != 0u) {
            const u32 target = data + position + new_count;
            const u32 source = position + word(rt, self) + old_count;
            if (tail == 1u) {
                put8(rt, target, u8_at(rt, source));
            } else {
                call(rt, ctx, guest::memcpy, {target, source, tail});
            }
        }
        const u32 old_data = word(rt, self);
        const u32 old_block = old_data - 0xCu;
        // 0x08D75298 is the shared empty string, which is never released.
        if (old_block != 0x08D75298u) {
            const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {old_data - 4u, 0xFFFFFFFFu}));
            if (references <= 0) call(rt, ctx, 0x08B93554u, {old_block, frame.at(0u)});
        }
        put(rt, self, data);
    } else if (tail != 0u && new_count != old_count) {
        const u32 gap = data + position;
        const u32 source = gap + old_count;
        const u32 target = gap + new_count;
        if (tail == 1u) {
            put8(rt, target, u8_at(rt, source));
        } else {
            call(rt, ctx, guest::memmove, {target, source, tail});
        }
        data = word(rt, self);
    }
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, new_length);
    put8(rt, data + new_length, 0u);
    give(ctx, data + new_length);
}

} // namespace st_08B904D8
} // namespace gt::game

GT_DECOMP(0x08B904D8u, gt::game::st_08B904D8::func_08B904D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B92790u, gt::game::st_08B904D8::func_08B92790, gt::ReturnKind::Word);
GT_DECOMP(0x08B92850u, gt::game::st_08B904D8::func_08B92850, gt::ReturnKind::Word);
GT_DECOMP(0x08B92E58u, gt::game::st_08B904D8::func_08B92E58, gt::ReturnKind::Word);
GT_DECOMP(0x08B943A0u, gt::game::st_08B904D8::func_08B943A0, gt::ReturnKind::Word);
