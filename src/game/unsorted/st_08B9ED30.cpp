// Structured rewrites of functions from 08B9ED30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B9ED30 {

using namespace gt::game::structured;

// Clones the 0x20-byte object at `source` into a new block from 0x08B62344(0x20) with vtable 0x08CC05F8; fields +4..+0x1C
// are copied and the new block is returned in v0.
void func_08B9ED30(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {0x20u});
    put(rt, copy, 0x08CC05F8u);
    // All fields are read before the first is written: the new block may overlap the source.
    const u32 last_field = word(rt, source + 0x1Cu);
    u32 fields[6];
    for (u32 i = 0u; i < 6u; ++i) fields[i] = word(rt, source + 4u + i * 4u);
    put(rt, copy + 0x1Cu, last_field);
    for (u32 i = 0u; i < 6u; ++i) put(rt, copy + 4u + i * 4u, fields[i]);
}

// vector<4-byte item>::insert(position, count, *value); the vector is {begin, end, capacity end}. With room the tail moves up
// and the gap is filled; otherwise max(size, count) more items are allocated and the parts copied around the gap.
void func_08BA5470(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x10u), count);
    if (count == 0u) return;
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 end = word(rt, vector + 4u);
    if (static_cast<u32>(signed_of(capacity_end - end) >> 2) >= count) {
        const u32 value_word = word(rt, value);
        const u32 after = end - position;
        const u32 tail = static_cast<u32>(signed_of(after) >> 2);
        put(rt, frame.at(8u), value_word);
        give(ctx, after);
        if (count < tail) {
            call(rt, ctx, 0x08BA5264u, {end - count * 4u, end, end, frame.at(6u)});
            const u32 bytes = word(rt, frame.at(0x10u)) * 4u;
            const u32 old_end = word(rt, vector + 4u);
            const u32 moved = (end - bytes - position) & ~3u;
            put(rt, vector + 4u, old_end + bytes);
            give(ctx, bytes);
            call(rt, ctx, guest::memmove, {end - moved, position, moved});
            call(rt, ctx, 0x08BA5240u, {position, position + word(rt, frame.at(0x10u)) * 4u, frame.at(8u)});
        } else {
            call(rt, ctx, 0x08BA52E8u, {end, count - tail, frame.at(8u), frame.at(5u)});
            const u32 extra = (word(rt, frame.at(0x10u)) - tail) * 4u;
            const u32 gap_end = word(rt, vector + 4u) + extra;
            put(rt, vector + 4u, gap_end);
            give(ctx, extra);
            call(rt, ctx, 0x08BA52B8u, {position, end, gap_end, frame.at(4u)});
            put(rt, vector + 4u, word(rt, vector + 4u) + tail * 4u);
            give(ctx, tail * 4u);
            call(rt, ctx, 0x08BA5240u, {position, end, frame.at(8u)});
        }
        return;
    }
    u32 begin = word(rt, vector);
    u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    put(rt, frame.at(8u), size);
    if (0x3FFFFFFFu - size < count) {
        // The length error: should it return, the size, begin and count are what it leaves in their registers.
        call(rt, ctx, 0x08B5ADDCu, {0x08CA0570u, position, size, begin, count});
        size = argument(ctx, 2);
        begin = argument(ctx, 3);
        count = argument(ctx, 4);
    }
    const u32 grow = word(rt, size < count ? frame.at(0x10u) : frame.at(8u));
    const u32 capacity = size + grow;
    const bool overflow = capacity < size;
    const u32 new_bytes = overflow ? 0xFFFFFFFCu : capacity * 4u;
    u32 buffer = 0u;
    if (overflow || capacity != 0u) {
        buffer = call(rt, ctx, guest::malloc, {new_bytes});
        begin = word(rt, vector);
    }
    give(ctx, buffer);
    const u32 gap = call(rt, ctx, 0x08B9A594u, {begin, position, buffer, frame.at(3u)});
    call(rt, ctx, 0x08BA5290u, {gap, word(rt, frame.at(0x10u)), value, frame.at(2u)});
    const u32 inserted = word(rt, frame.at(0x10u));
    const u32 old_end = word(rt, vector + 4u);
    const u32 new_end = call(rt, ctx, 0x08B9A594u, {position, old_end, inserted * 4u + gap, frame.at(1u)});
    const u32 old_begin = word(rt, vector);
    call(rt, ctx, 0x08B9A574u, {old_begin, word(rt, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(rt, vector);
    if (old_buffer != 0u) call(rt, ctx, guest::free, {old_buffer});
    const u32 new_capacity_end = buffer + new_bytes;
    put(rt, vector + 8u, new_capacity_end);
    put(rt, vector + 4u, new_end);
    put(rt, vector, buffer);
    give(ctx, new_capacity_end);
}

// Erases the shared pointers [a1, a2) from the vector a0: the tail is assigned down keeping the reference counts,
// 0x08BA8FB0 destroys the leftover ones and the end pointer moves back. Returns a1.
void func_08BA9710(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const Saved saved(rt, ctx, frame, {{30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {17u, 0x24u}, {31u, 0x44u},
                                       {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}});
    u32 destination = first;
    const s32 count = signed_of(word(rt, vector + 4u) - last) >> 3;
    put(rt, frame.at(0x10u), last);
    if (count > 0) {
        u32 source = last;
        for (s32 index = 0; index != count; ++index, source += 8u, destination += 8u) {
            put(rt, destination, word(rt, source));
            const u32 previous = word(rt, destination + 4u);
            const u32 block = word(rt, source + 4u);
            if (block == previous) continue;
            retain_block(rt, ctx, block);
            release_block(rt, ctx, word(rt, destination + 4u));
            put(rt, destination + 4u, block);
        }
    }
    call(rt, ctx, 0x08BA8FB0u, {destination, word(rt, vector + 4u), frame.at(0u)});
    const u32 removed = (word(rt, frame.at(0x10u)) - first) & ~7u;
    put(rt, vector + 4u, word(rt, vector + 4u) - removed);
    give(ctx, first);
}

// Allocates a 0x14-byte object (0x08B62344), sets its vtable to 0x08CC3D88, copies the words at +0x10, +4, +8 and +0xC
// of source into it and returns it.
void func_08BB9A54(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, object, 0x08CC3D88u);
    const u32 field_10 = word(rt, source + 0x10u);
    const u32 field_4 = word(rt, source + 4u);
    const u32 field_8 = word(rt, source + 8u);
    const u32 field_c = word(rt, source + 0xCu);
    put(rt, object + 0x10u, field_10);
    put(rt, object + 4u, field_4);
    put(rt, object + 8u, field_8);
    put(rt, object + 0xCu, field_c);
    give(ctx, object);
}

// Allocates a 0x18-byte holder (vtable 0x08CC4970) copying the five words at source (a2), swaps it into *slot (a1),
// and destroys the old holder through vtable slot 4 (tail call); returns the new holder when there was none.
void func_08BC3D94(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, object, 0x08CC4970u);
    const u32 first_word = word(rt, source);
    const u32 second_word = word(rt, source + 4u);
    const u32 fifth_word = word(rt, source + 0x10u);
    const u32 third_word = word(rt, source + 8u);
    const u32 fourth_word = word(rt, source + 0xCu);
    put(rt, object + 8u, second_word);
    put(rt, object + 4u, first_word);
    put(rt, object + 0xCu, third_word);
    put(rt, object + 0x10u, fourth_word);
    put(rt, object + 0x14u, fifth_word);
    const u32 old = word(rt, slot);
    put(rt, slot, object);
    if (old == 0u) {
        give(ctx, object);
        return;
    }
    const u32 vtable = word(rt, old);
    give(ctx, vtable);
    const u32 destroy = word(rt, vtable + 4u);
    tail_call(ctx, destroy, {old, third_word, fourth_word, fifth_word});
}

// Looks up the entry named by the string at *key (a2) in the list at owner+0x98 (owner = *pair, a1; a0 = out; a3 = value;
// t0 = extra) under the lock owner+0x6C. Missing or value 0: *out = {0, 0}. Otherwise 0x08B2CB18 makes a handle, a
// 0x18-byte counted block (vtable 0x08CC52B8: handle, owner, pair block) wraps it, the entry's handle and block are
// replaced and *out = {handle, block}. 0x08BBCFA0(pair) closes every path; returns out.
void func_08BC728C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 pair = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), pair);
    if (word(rt, pair) == 0u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        give(ctx, out);
        return;
    }
    call(rt, ctx, 0x08B34888u, {word(rt, pair) + 0x6Cu});
    const u32 owner = word(rt, pair);
    const u32 head = owner + 0x98u;
    u32 node = head;
    const u32 first = word(rt, head);
    if (first != head) {
        const u32 name = word(rt, key);
        node = first;
        for (;;) {
            const u32 node_length = word(rt, word(rt, node + 8u) - 0xCu);
            put(rt, frame.at(0u), node_length);
            const u32 key_length = word(rt, name - 0xCu);
            put(rt, frame.at(4u), key_length);
            const u32 shorter_slot = key_length < node_length ? 4u : 0u;
            const u32 node_name = word(rt, node + 8u);
            const u32 compared = call(rt, ctx, 0x08B36170u, {node_name, name, word(rt, frame.at(shorter_slot))});
            if (compared == 0u && node_length == key_length) break;
            node = word(rt, node);
            if (node == head) break;
        }
    }
    if (node == head) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
    } else if (value == 0u) {
        call(rt, ctx, 0x08BBFE68u, {owner + 0x98u, node});
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
    } else {
        const u32 lock = owner + 0x6Cu;
        call(rt, ctx, 0x08B34888u, {lock});
        const u32 handle = call(rt, ctx, 0x08B2CB18u, {owner + 8u, value, extra});
        call(rt, ctx, 0x08B34B24u, {lock});
        const u32 target = word(rt, pair);
        const u32 counted = word(rt, pair + 4u);
        retain_block(rt, ctx, counted);
        put(rt, frame.at(8u), handle);
        retain_block(rt, ctx, counted);
        retain_block(rt, ctx, counted);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x18u});
        put(rt, block + 4u, 1u);
        put(rt, block, 0x08CC52B8u);
        put(rt, block + 8u, 1u);
        put(rt, block + 0xCu, handle);
        put(rt, block + 0x10u, target);
        put(rt, block + 0x14u, counted);
        retain_block(rt, ctx, counted);
        put(rt, frame.at(0xCu), block);
        release_block(rt, ctx, counted);
        const u32 made = word(rt, frame.at(0xCu));
        if (made == 0u) {
            const u32 target_lock = target + 0x6Cu;
            const u32 target_list = target + 8u;
            call(rt, ctx, 0x08B34888u, {target_lock});
            call(rt, ctx, 0x08B2CE7Cu, {target_list, handle});
            const u32 answer = call(rt, ctx, 0x08B2D1A8u, {target_list});
            if (answer == word(rt, target + 0x68u)) call(rt, ctx, 0x08B34CA0u, {target_lock});
            call(rt, ctx, 0x08B34B24u, {target_lock});
            call(rt, ctx, 0x08BBEA18u, {target + 0x98u, target_list});
        }
        release_block(rt, ctx, counted);
        call(rt, ctx, 0x08B8E380u, {frame.at(0xCu), handle, handle});
        release_block(rt, ctx, counted);
        put(rt, node + 0xCu, word(rt, frame.at(8u)));
        const u32 made_block = word(rt, frame.at(0xCu));
        const u32 slot = node + 0x10u;
        if (made_block != 0u) count_up(rt, ctx, made_block + 8u);
        const u32 old = word(rt, slot);
        if (old != 0u && count_down(rt, ctx, old + 8u)) call_virtual(rt, ctx, old, 0xCu, {old, 1u});
        put(rt, slot, made_block);
        const u32 result_handle = word(rt, frame.at(8u));
        const u32 result_block = word(rt, frame.at(0xCu));
        put(rt, out, result_handle);
        put(rt, out + 4u, result_block);
        if (result_block != 0u) {
            count_up(rt, ctx, result_block + 4u);
            release_block(rt, ctx, word(rt, frame.at(0xCu)));
        }
    }
    call(rt, ctx, 0x08BBCFA0u, {word(rt, frame.at(0x10u))});
    give(ctx, out);
}

} // namespace st_08B9ED30
} // namespace gt::game

GT_DECOMP(0x08B9ED30u, gt::game::st_08B9ED30::func_08B9ED30, gt::ReturnKind::Word);
GT_DECOMP(0x08BA5470u, gt::game::st_08B9ED30::func_08BA5470, gt::ReturnKind::Word);
GT_DECOMP(0x08BA9710u, gt::game::st_08B9ED30::func_08BA9710, gt::ReturnKind::Word);
GT_DECOMP(0x08BB9A54u, gt::game::st_08B9ED30::func_08BB9A54, gt::ReturnKind::Word);
GT_DECOMP(0x08BC3D94u, gt::game::st_08B9ED30::func_08BC3D94, gt::ReturnKind::Word);
GT_DECOMP(0x08BC728Cu, gt::game::st_08B9ED30::func_08BC728C, gt::ReturnKind::Word);
