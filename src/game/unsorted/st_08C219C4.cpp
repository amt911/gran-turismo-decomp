// Structured rewrites of functions from 08C219C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls two members of the class of a0 through computed-offset descriptors: the offset at a0+0x18 (low bit = virtual
// slot at a0+0x14) selects the first member on *a2, the offset at a0+0x20 (slot at a0+0x1C) selects the second on the
// first result, into frame temporaries; copies the temporary at frame+4 into a1 when different, then destroys both.
GT_FUNCTION(0x08C29CA4u, func_08C29CA4, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 self = a0, destination = a1, holder = a2;
    Frame frame(game, 0x20u);
    const u32 adjust = word(game, self + 0x18u);
    const u32 base = word(game, holder);
    const u32 pointer = word(game, self + 0x14u);
    const u32 target = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 function = (adjust & 1u) != 0u ? word(game, word(game, target) + pointer) : pointer;
    const u32 result = call_pointer(game, function, {target, pointer, base, adjust}).v0;
    const u32 adjust2 = word(game, self + 0x20u);
    const u32 target2 = result + static_cast<u32>(signed_of(adjust2) >> 1);
    const u32 pointer2 = word(game, self + 0x1Cu);
    const u32 function2 = (adjust2 & 1u) != 0u ? word(game, word(game, target2) + pointer2) : pointer2;
    call_pointer(game, function2, {frame.at(0u), target2});
    func_08BF7C60(game, frame.at(0x4u), frame.at(0u));
    if (destination != frame.at(0x4u)) gt_core_holder_reset(game, destination, word(game, frame.at(0x4u)));
    gt_core_holder_destroy(game, frame.at(0x4u));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Vector append of the value at a2: if position (a1) is the end and there is room, 0x08A76ABC copies the element in place;
// otherwise 0x08B8A03C grows. Returns the address of the element at index (position - begin) / 4.
GT_FUNCTION(0x08C2F2E4u, func_08C2F2E4, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 self = a0, position = a1, value = a2;
    Frame frame(game, 0x10u);
    u32 end = word(game, self + 4u);
    const u32 capacity = word(game, self + 8u);
    if (end != capacity && end == position) {
        if (end != 0u) {
            func_08A76ABC(game, end, value);
            end = word(game, self + 4u);
        }
        put(game, self + 4u, end + 4u);
    } else {
        func_08B8A03C(game, self, position, value);
    }
}

// Finds the node for the key held by holder (a1) in the tree (a0), inserting one with 0x08C339E8 when the key is new;
// returns the node in v0 and in v1 the frame word whose low byte says whether it was inserted.
GT_FUNCTION(0x08C33AE8u, func_08C33AE8, DoubleWord, (Game &game, u32 tree, u32 holder)) {
    Frame frame(game, 0x40u);
    u32 node = word(game, tree + 8u);
    u32 parent = tree + 4u;
    bool below = true;
    if (node != 0u) {
        const u32 key = word(game, holder);
        while (true) {
            const u32 key_size = word(game, key - 0xCu);
            put(game, frame.at(4u), key_size);
            const u32 node_key = word(game, node + 0x10u);
            const u32 node_size = word(game, node_key - 0xCu);
            put(game, frame.at(0u), node_size);
            const u32 shorter = node_size < key_size ? node_size : key_size;
            const u32 answer = gt_libc_memcmp(game, key, node_key, shorter);
            const s32 order = signed_of(answer != 0u ? answer : key_size - node_size);
            below = order < 0;
            const u32 next = below ? word(game, node + 8u) : word(game, node + 0xCu);
            if (next == 0u) break;
            node = next;
        }
        parent = node;
    }
    u32 result = node;
    u32 inserted = 0u;
    if (below && parent == word(game, tree + 0xCu)) {
        result = func_08C339E8(game, tree, 0u, parent, holder);
        inserted = 1u;
    } else {
        if (below) result = func_08B5F174(game, parent);
        const u32 key = word(game, holder);
        const u32 node_key = word(game, result + 0x10u);
        const u32 node_size = word(game, node_key - 0xCu);
        put(game, frame.at(0u), node_size);
        const u32 key_size = word(game, key - 0xCu);
        put(game, frame.at(4u), key_size);
        const u32 shorter = key_size < node_size ? key_size : node_size;
        const u32 answer = gt_libc_memcmp(game, node_key, key, shorter);
        const s32 order = signed_of(answer != 0u ? answer : node_size - key_size);
        if (order < 0) {
            result = func_08C339E8(game, tree, 0u, parent, holder);
            inserted = 1u;
        }
    }
    put8(game, frame.at(0xCu), inserted);
    return pair(result, word(game, frame.at(0xCu)));
}

} // namespace gt::game
