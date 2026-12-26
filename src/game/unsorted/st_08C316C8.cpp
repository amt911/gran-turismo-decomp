// Structured rewrites of functions from 08C316C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Map lookup by string: `map` has its head node at +4 and the root at +8, nodes hold the key text at +0x10. Walks the
// tree comparing *key_ref with each node key and returns the lower bound of the key, or the head if the key orders before it.
GT_FUNCTION(0x08C316C8u, func_08C316C8, Word, (Game &game, u32 map, u32 key_ref)) {
    const u32 head = map + 4u;
    Frame frame(game, 0x30u);
    u32 found = head;
    u32 node = word(game, map + 8u);
    if (node != 0u) {
        const u32 key = word(game, key_ref);
        do {
            const u32 text = word(game, node + 0x10u);
            const u32 node_length = word(game, text - 0xCu);
            const u32 key_length = word(game, key - 0xCu);
            put(game, frame.at(4u), node_length);
            put(game, frame.at(0u), key_length);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            const u32 compared = gt_libc_memcmp(game, text, key, shorter);
            const s32 order = signed_of(compared != 0u ? compared : node_length - key_length);
            if (order < 0) {
                node = word(game, node + 0xCu);
            } else {
                found = node;
                node = word(game, node + 8u);
            }
        } while (node != 0u);
    }
    if (found == head) {
        return head;
    }
    const u32 key = word(game, key_ref);
    const u32 key_length = word(game, key - 0xCu);
    put(game, frame.at(0u), key_length);
    const u32 text = word(game, found + 0x10u);
    const u32 node_length = word(game, text - 0xCu);
    put(game, frame.at(4u), node_length);
    const u32 shorter = node_length < key_length ? node_length : key_length;
    const u32 compared = gt_libc_memcmp(game, key, text, shorter);
    const s32 order = signed_of(compared != 0u ? compared : key_length - node_length);
    return order < 0 ? head : found;
}

// Insertion parent in the tree at `tree` (head at +4, root at +8) for `key` (text at +0, number at +4). Nodes order by the
// number at +0x14, then by the text at +0x10; returns the last node from which the walk went to +8, or the head.
GT_FUNCTION(0x08C3483Cu, func_08C3483C, Word, (Game &game, u32 tree, u32 key)) {
    Frame frame(game, 0x30u);
    u32 parent = tree + 4u;
    u32 node = word(game, tree + 8u);
    if (node != 0u) {
        const u32 number = word(game, key + 4u);
        do {
            const u32 node_number = word(game, node + 0x14u);
            bool before = number < node_number;
            if (!before && !(node_number < number)) {
                const u32 key_text = word(game, key);
                const u32 key_length = word(game, key_text - 0xCu);
                const u32 node_text = word(game, node + 0x10u);
                const u32 node_length = word(game, node_text - 0xCu);
                put(game, frame.at(0u), key_length);
                put(game, frame.at(4u), node_length);
                const u32 shorter = node_length < key_length ? node_length : key_length;
                const u32 compared = gt_libc_memcmp(game, key_text, node_text, shorter);
                before = signed_of(compared != 0u ? compared : key_length - node_length) < 0;
            }
            if (before) {
                parent = node;
                node = word(game, node + 8u);
            } else {
                node = word(game, node + 0xCu);
            }
        } while (node != 0u);
    }
    return parent;
}

} // namespace gt::game
