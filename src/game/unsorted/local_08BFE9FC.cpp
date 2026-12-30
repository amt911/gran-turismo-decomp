// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Looks up the key at `key` in the search tree `tree` and inserts it with `insert` when it is not there.
// Gives the node (low word) and, in the high word, a stack word whose low byte says whether it was inserted.
static u64 tree_find_or_insert(Game &game, u32 tree, u32 key, u32 (*insert)(Game &, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    u32 parent = tree + 4u;
    u32 found = 0u;
    bool compare = false;
    u32 node = word(game, tree + 8u);
    if (node != 0u) {
        const u32 value = word(game, key);
        bool less = false;
        for (;;) {
            less = value < word(game, node + 0x10u);
            const u32 child = word(game, node + (less ? 8u : 0xCu));
            if (child == 0u) break;
            node = child;
        }
        parent = node;
        compare = !less;
        found = node;
    }
    bool inserted = true;
    if (!compare && parent == word(game, tree + 0xCu)) {
        found = insert(game, tree, 0u, parent, key);
    } else {
        if (!compare) found = get_previous_tree_node(game, parent);
        if (word(game, found + 0x10u) < word(game, key)) {
            found = insert(game, tree, 0u, parent, key);
        } else {
            inserted = false;
        }
    }
    put8(game, frame.at(4u), inserted ? 1u : 0u);
    return pair(found, word(game, frame.at(4u)));
}

} // namespace

// Find-or-insert of `key` in `tree`, inserting with append_element_copy.
GT_FUNCTION(0x08BFE9FCu, find_or_insert_element_copy, DoubleWord, (Game &game, Ptr<Object_08BFE9FC> tree, u32 key)) {
    return tree_find_or_insert(game, tree, key, with_words<append_element_copy>);
}

// Find-or-insert of `key` in `tree`, inserting with insert_node_for_find_or_insert.
GT_FUNCTION(0x08BFEAD4u, find_or_insert_tree_key, DoubleWord, (Game &game, u32 tree, u32 key)) {
    return tree_find_or_insert(game, tree, key, with_words<insert_node_for_find_or_insert>);
}

// Find-or-insert of `key` in `tree`, inserting with append_element_with_member.
GT_FUNCTION(0x08C1D458u, find_or_insert_entry, DoubleWord, (Game &game, u32 tree, u32 key)) {
    return tree_find_or_insert(game, tree, key, with_words<append_element_with_member>);
}

// Find-or-insert of `key` in `tree`, inserting with append_element.
GT_FUNCTION(0x08C35350u, find_or_insert_appended_key, DoubleWord, (Game &game, u32 tree, u32 key)) {
    return tree_find_or_insert(game, tree, key, with_words<append_element>);
}

} // namespace gt::game
