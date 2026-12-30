// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08B94000 / 0x08C1EE14 (signed keys) and 0x08C25D8C (unsigned keys): the unique insert of a red-black
// tree (std::map): header at a0 (+4 the end node, +8 the root, +0xC the leftmost), key *a1. The tree is walked to a leaf (children
// at +8 / +0xC, key at +0x10); unless the key goes left of a node that is not the leftmost, its predecessor (0x08B5F174) is compared
// with it; a new key goes to `insert`, an equal one gives back its node. The flag byte (1 when inserted) is stored in the frame at
// sp + 4 and read back as a word into v1; v0 is the node.
u64 insert_unique_pair(Game &game, u32 tree, u32 key_pointer, u32 insert, bool signed_keys) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    auto less = [signed_keys](u32 a, u32 b) { return signed_keys ? static_cast<s32>(a) < static_cast<s32>(b) : a < b; };
    GT_FRAME(0x30u);
    u32 node = word(game, tree + 8u);
    u32 parent = tree + 4u;
    u32 position = 0u;
    bool compare_first = false;
    if (node != 0u) {
        const u32 key = word(game, key_pointer);
        bool goes_left = false;
        for (;;) {
            goes_left = less(key, word(game, node + 0x10u));
            const u32 child = goes_left ? word(game, node + 8u) : word(game, node + 0xCu);
            if (child == 0u) {
                parent = node;
                break;
            }
            node = child;
        }
        position = node;
        compare_first = !goes_left;
    }
    u32 flag = 0u;
    bool inserting = true;
    if (!compare_first) {
        answer = word(game, tree + 0xCu);
        if (parent != answer) {
            position = get_previous_tree_node(game, parent);
            compare_first = true;
        }
    }
    if (compare_first) {
        const u32 predecessor_key = word(game, position + 0x10u);
        const u32 key = word(game, key_pointer);
        answer_2 = less(predecessor_key, key) ? 1u : 0u;
        inserting = answer_2 != 0u;
    }
    if (inserting) {
        position = call_address(game, insert, {tree, 0u, parent, key_pointer}).v0;
        flag = 1u;
    }
    put8(game, frame.at(4u), static_cast<u8>(flag));
    return pair(position, word(game, frame.at(4u)));
}

} // namespace

GT_FUNCTION(0x08B94000u, insert_unique_pair_2, DoubleWord, (Game &game, Ptr<Object_08B94000> tree, u32 key_pointer)) {
    return insert_unique_pair(game, tree, key_pointer, 0x08B93F38u, true);
}

// 0x08BF98E4: the unique tree insert (insert 0x08BF981C, unsigned keys); see insert_unique.
GT_FUNCTION(0x08BF98E4u, insert_unique_unsigned_tree_key, DoubleWord, (Game &game, Ptr<Object_08B94000> tree, u32 key_pointer)) {
    return insert_unique_pair(game, tree, key_pointer, 0x08BF981Cu, false);
}

// 0x08C01474: the unique tree insert (insert 0x08C013AC, unsigned keys); see insert_unique.
GT_FUNCTION(0x08C01474u, insert_unique_2, DoubleWord, (Game &game, Ptr<Object_08B94000> tree, u32 key_pointer)) {
    return insert_unique_pair(game, tree, key_pointer, 0x08C013ACu, false);
}

GT_FUNCTION(0x08C1EE14u, insert_unique_key, DoubleWord, (Game &game, Ptr<Object_08B94000> tree, u32 key_pointer)) {
    return insert_unique_pair(game, tree, key_pointer, 0x08C1ED4Cu, true);
}

GT_FUNCTION(0x08C25D8Cu, insert_unique_3, DoubleWord, (Game &game, Ptr<Object_08B94000> tree, u32 key_pointer)) {
    return insert_unique_pair(game, tree, key_pointer, 0x08C25B2Cu, false);
}

} // namespace gt::game
