// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The tree lookup the six members below repeat (they differ only in their own insert helper): walk from the root at
// this+8 comparing the key object held by *a1 against every node's key (the size header at key-0xC, the bytes through
// 0x08B36170, whose t3 the caller leaves untouched — it compares it with itself before writing it, so its value cannot
// change the answer), then a second comparison the other way round; a non-negative answer answers the node with v1 = 0, a
// negative one inserts through `link(this, 0, anchor, a1)` and answers v1 = 1. The anchor is the last node visited (or
// this+4 when the tree is empty), and it only asks 0x08B5F174 for a node when it is not the end word at this+0xC.
u64 tree_lookup(Game &game, u32 self, u32 holder, u32 link) {
    GT_FRAME(0x40u);
    u32 node = word(game, self + 8u);
    u32 anchor = self + 4u;
    bool negative = false;
    bool insert = false;
    if (node != 0u) {
        for (;;) {
            const u32 key = word(game, holder);
            const u32 key_size = word(game, key - 0xCu);
            const u32 node_key = word(game, node + 0x10u);
            const u32 node_size = word(game, node_key - 0xCu);
            const u32 compare = gt_libc_memcmp(game, key, node_key, node_size < key_size ? node_size : key_size);
            u32 delta = key_size - node_size;
            if (compare != 0u) delta = compare;
            negative = (delta >> 31u) != 0u;
            const u32 next = negative ? word(game, node + 8u) : word(game, node + 0xCu);
            anchor = node;
            if (next == 0u) break;
            node = next;
        }
        if (negative) {
            if (anchor == word(game, self + 0xCu)) {
                insert = true;
            } else {
                node = get_previous_tree_node(game, anchor);
            }
        }
    } else if (anchor == word(game, self + 0xCu)) {
        insert = true;
    } else {
        node = get_previous_tree_node(game, anchor);
    }
    u32 flag = 0u;
    if (!insert) {
        const u32 node_key = word(game, node + 0x10u);
        const u32 key = word(game, holder);
        const u32 node_size = word(game, node_key - 0xCu);
        const u32 key_size = word(game, key - 0xCu);
        const u32 compare = gt_libc_memcmp(game, node_key, key, key_size < node_size ? key_size : node_size);
        u32 delta = node_size - key_size;
        if (compare != 0u) delta = compare;
        if (signed_of(delta) < 0) {
            insert = true;
        }
    }
    if (insert) {
        node = call_address(game, link, {self, 0u, anchor, holder}).v0;
        flag = 1u;
    }
    // v1 comes back from the byte the original stores at sp+0xC and reloads as a word (`sb` then `lw`).
    put8(game, frame.at(0xCu), flag);
    return pair(node, word(game, frame.at(0xCu)));
}

} // namespace

GT_FUNCTION(0x08B948FCu, insert_unique_node, DoubleWord, (Game &game, Ptr<Object_08B948FC> self, Ptr<Object_08B948FC_1> holder)) {
    return tree_lookup(game, self, holder, 0x08B947FCu);
}

} // namespace gt::game
