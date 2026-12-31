// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// (leftmost node at tree + 0xC, root at tree + 8); a node's key pointer is at +0x10, children at +8 (left) / +0xC
// (right); a counted string's length is the word at data - 0xC. The descent compares key against node (0x08B36170 on
// the shorter length, else the length difference); a negative order goes left. On a miss the predecessor (the last node
// when it did not go left, otherwise get_previous_tree_node(leftmost/candidate)) is compared once more; order >= 0 means the key
// exists (v1 = 0, v0 = that node), a negative one inserts (v1 = 1, v0 = the new node). v1 is the word at sp + 0xC whose
// low byte is the flag, exactly as the original stores a byte and reloads the word.
u64 rb_find_insert(Game &game, u32 tree, u32 key, u32 insert) {
    GT_FRAME(0x40u);
    u32 node = word(game, tree + 8u);
    u32 predecessor = tree + 4u;
    bool went_right = false;
    if (node != 0u) {
        for (;;) {
            const u32 text = word(game, key);
            const u32 key_length = word(game, text - 0xCu);
            const u32 node_text = word(game, node + 0x10u);
            const u32 node_length = word(game, node_text - 0xCu);
            u32 order = key_length - node_length;
            const u32 shorter = node_length < key_length ? node_length : key_length;
            const u32 compared = gt_libc_memcmp(game, text, node_text, shorter);
            if (compared != 0u) order = compared;
            const bool left = (order >> 31u) != 0u;
            const u32 next = left ? word(game, node + 8u) : word(game, node + 0xCu);
            if (next == 0u) {
                predecessor = node;
                went_right = !left;
                break;
            }
            node = next;
        }
    }
    bool insert_now = false;
    if (!went_right) {
        if (predecessor == word(game, tree + 0xCu)) {
            insert_now = true;
        } else {
            node = get_previous_tree_node(game, predecessor);
        }
    }
    if (!insert_now) {
        const u32 node_text = word(game, node + 0x10u);
        const u32 text = word(game, key);
        const u32 node_length = word(game, node_text - 0xCu);
        const u32 key_length = word(game, text - 0xCu);
        const u32 shorter = key_length < node_length ? key_length : node_length;
        u32 order = node_length - key_length;
        const u32 compared = gt_libc_memcmp(game, node_text, text, shorter);
        if (compared != 0u) order = compared;
        insert_now = signed_of(order) < 0;
    }
    if (insert_now) node = call_address(game, insert, {tree, 0u, predecessor, key}).v0;
    put8(game, frame.at(0xCu), insert_now ? 1u : 0u);
    return pair(node, word(game, frame.at(0xCu)));
}

} // namespace

GT_FUNCTION(0x08BF6F58u, find_or_insert_rb_key, DoubleWord, (Game &game, Ptr<Object_08BF6F58> tree, u32 key)) {
    return rb_find_insert(game, tree, key, 0x08BF6E48u);
}

GT_FUNCTION(0x08C334A0u, insert_unique_key_with_rb_lookup, DoubleWord, (Game &game, Ptr<Object_08BF6F58> tree, u32 key)) {
    return rb_find_insert(game, tree, key, 0x08C333A0u);
}

} // namespace gt::game
