// Structured rewrites of functions from 08B9ED30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Clones the 0x20-byte object at `source` into a new block from 0x08B62344(0x20) with vtable 0x08CC05F8; fields +4..+0x1C
// are copied and the new block is returned in v0.
GT_FUNCTION(0x08B9ED30u, func_08B9ED30, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 copy = static_cast<u32>(func_08B62344(game, 0x20u));
    put(game, copy, 0x08CC05F8u);
    // All fields are read before the first is written: the new block may overlap the source.
    const u32 last_field = word(game, source + 0x1Cu);
    u32 fields[6];
    for (u32 i = 0u; i < 6u; ++i) fields[i] = word(game, source + 4u + i * 4u);
    put(game, copy + 0x1Cu, last_field);
    for (u32 i = 0u; i < 6u; ++i) put(game, copy + 4u + i * 4u, fields[i]);
    return copy;
}

// Erases the shared pointers [a1, a2) from the vector a0: the tail is assigned down keeping the reference counts,
// 0x08BA8FB0 destroys the leftover ones and the end pointer moves back. Returns a1.
GT_FUNCTION(0x08BA9710u, func_08BA9710, Void, (Game &game, u32 vector, u32 first, u32 last)) {
    Frame frame(game, 0x50u);
    const Saved saved(game.rt, game.ctx, frame, {{30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {17u, 0x24u}, {31u, 0x44u},
                                       {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}});
    u32 destination = first;
    const s32 count = signed_of(word(game, vector + 4u) - last) >> 3;
    put(game, frame.at(0x10u), last);
    if (count > 0) {
        u32 source = last;
        for (s32 index = 0; index != count; ++index, source += 8u, destination += 8u) {
            put(game, destination, word(game, source));
            const u32 previous = word(game, destination + 4u);
            const u32 block = word(game, source + 4u);
            if (block == previous) continue;
            retain_block(game, block);
            release_block(game, word(game, destination + 4u));
            put(game, destination + 4u, block);
        }
    }
    func_08BA8FB0(game, destination, word(game, vector + 4u), frame.at(0u));
    const u32 removed = (word(game, frame.at(0x10u)) - first) & ~7u;
    put(game, vector + 4u, word(game, vector + 4u) - removed);
}

// Allocates a 0x14-byte object (0x08B62344), sets its vtable to 0x08CC3D88, copies the words at +0x10, +4, +8 and +0xC
// of source into it and returns it.
GT_FUNCTION(0x08BB9A54u, func_08BB9A54, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
    put(game, object, 0x08CC3D88u);
    const u32 field_10 = word(game, source + 0x10u);
    const u32 field_4 = word(game, source + 4u);
    const u32 field_8 = word(game, source + 8u);
    const u32 field_c = word(game, source + 0xCu);
    put(game, object + 0x10u, field_10);
    put(game, object + 4u, field_4);
    put(game, object + 8u, field_8);
    put(game, object + 0xCu, field_c);
    return object;
}

// Allocates a 0x18-byte holder (vtable 0x08CC4970) copying the five words at source (a2), swaps it into *slot (a1),
// and destroys the old holder through vtable slot 4 (tail call); returns the new holder when there was none.
GT_FUNCTION(0x08BC3D94u, func_08BC3D94, Word, (Game &game, u32, u32 slot, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x18u));
    put(game, object, 0x08CC4970u);
    const u32 first_word = word(game, source);
    const u32 second_word = word(game, source + 4u);
    const u32 fifth_word = word(game, source + 0x10u);
    const u32 third_word = word(game, source + 8u);
    const u32 fourth_word = word(game, source + 0xCu);
    put(game, object + 8u, second_word);
    put(game, object + 4u, first_word);
    put(game, object + 0xCu, third_word);
    put(game, object + 0x10u, fourth_word);
    put(game, object + 0x14u, fifth_word);
    const u32 old = word(game, slot);
    put(game, slot, object);
    if (old == 0u) {
        return object;
    }
    const u32 vtable = word(game, old);
    const u32 destroy = word(game, vtable + 4u);
    frame.close();
    low_word_before(game, vtable);
    return call_address(game, destroy, {old, third_word, fourth_word, fifth_word}).v0;
}

// Looks up the entry named by the string at *key (a2) in the list at owner+0x98 (owner = *pair, a1; a0 = out; a3 = value;
// t0 = extra) under the lock owner+0x6C. Missing or value 0: *out = {0, 0}. Otherwise 0x08B2CB18 makes a handle, a
// 0x18-byte counted block (vtable 0x08CC52B8: handle, owner, pair block) wraps it, the entry's handle and block are
// replaced and *out = {handle, block}. 0x08BBCFA0(pair) closes every path; returns out.
GT_FUNCTION(0x08BC728Cu, func_08BC728C, Void, (Game &game, u32 out, u32 pair, u32 key, u32 value, u32 extra)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), pair);
    if (word(game, pair) == 0u) {
        put(game, out, 0u);
        put(game, out + 4u, 0u);
        return;
    }
    func_08B34888(game, word(game, pair) + 0x6Cu);
    const u32 owner = word(game, pair);
    const u32 head = owner + 0x98u;
    u32 node = head;
    const u32 first = word(game, head);
    if (first != head) {
        const u32 name = word(game, key);
        node = first;
        for (;;) {
            const u32 node_length = word(game, word(game, node + 8u) - 0xCu);
            put(game, frame.at(0u), node_length);
            const u32 key_length = word(game, name - 0xCu);
            put(game, frame.at(4u), key_length);
            const u32 shorter_slot = key_length < node_length ? 4u : 0u;
            const u32 node_name = word(game, node + 8u);
            const u32 compared = gt_libc_memcmp(game, node_name, name, word(game, frame.at(shorter_slot)));
            if (compared == 0u && node_length == key_length) break;
            node = word(game, node);
            if (node == head) break;
        }
    }
    if (node == head) {
        put(game, out, 0u);
        put(game, out + 4u, 0u);
    } else if (value == 0u) {
        func_08BBFE68(game, owner + 0x98u, node);
        put(game, out, 0u);
        put(game, out + 4u, 0u);
    } else {
        const u32 lock = owner + 0x6Cu;
        func_08B34888(game, lock);
        const u32 handle = func_08B2CB18(game, owner + 8u, value, extra);
        func_08B34B24(game, lock);
        const u32 target = word(game, pair);
        const u32 counted = word(game, pair + 4u);
        retain_block(game, counted);
        put(game, frame.at(8u), handle);
        retain_block(game, counted);
        retain_block(game, counted);
        const u32 block = static_cast<u32>(func_08B62344(game, 0x18u));
        put(game, block + 4u, 1u);
        put(game, block, 0x08CC52B8u);
        put(game, block + 8u, 1u);
        put(game, block + 0xCu, handle);
        put(game, block + 0x10u, target);
        put(game, block + 0x14u, counted);
        retain_block(game, counted);
        put(game, frame.at(0xCu), block);
        release_block(game, counted);
        const u32 made = word(game, frame.at(0xCu));
        if (made == 0u) {
            const u32 target_lock = target + 0x6Cu;
            const u32 target_list = target + 8u;
            func_08B34888(game, target_lock);
            func_08B2CE7C(game, target_list, handle);
            const u32 answer = func_08B2D1A8(game, target_list);
            if (answer == word(game, target + 0x68u)) func_08B34CA0(game, target_lock);
            func_08B34B24(game, target_lock);
            func_08BBEA18(game, target + 0x98u);
        }
        release_block(game, counted);
        func_08B8E380(game, frame.at(0xCu), handle, handle);
        release_block(game, counted);
        put(game, node + 0xCu, word(game, frame.at(8u)));
        const u32 made_block = word(game, frame.at(0xCu));
        const u32 slot = node + 0x10u;
        if (made_block != 0u) count_up(game, made_block + 8u);
        const u32 old = word(game, slot);
        if (old != 0u && count_down(game, old + 8u)) call_virtual(game, old, 0xCu, {old, 1u});
        put(game, slot, made_block);
        const u32 result_handle = word(game, frame.at(8u));
        const u32 result_block = word(game, frame.at(0xCu));
        put(game, out, result_handle);
        put(game, out + 4u, result_block);
        if (result_block != 0u) {
            count_up(game, result_block + 4u);
            release_block(game, word(game, frame.at(0xCu)));
        }
    }
    func_08BBCFA0(game, word(game, frame.at(0x10u)));
}

} // namespace gt::game
