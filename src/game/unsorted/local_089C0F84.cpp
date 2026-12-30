// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference to the text whose characters start at `data` (count at -4, cell at -0xC), freeing the cell
// after the last one. The shared empty text is left alone.
void release_text(Game &game, u32 data) {
    const u32 cell = data - 0xCu;
    if (cell == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, cell);
}

// Runs `base` on the tree, then inserts into it, keyed by name, every node of the list that `first` gives.
// A node has its name at +0 and the next node at +0xC.
void walk_names(Game &game, u32 tree, void (*base)(Game &, u32), u32 (*first)(Game &, u32)) {
    GT_FRAME(0x50u);
    base(game, tree);
    u32 node = first(game, 0u);
    while (node != 0u) {
        String_from_text(game, frame.at(4u), word(game, node), frame.at(2u));
        String_copy(game, frame.at(0x10u), frame.at(4u));
        put(game, frame.at(0x14u), node);
        const u64 inserted = find_or_insert_string_key_3(game, tree, frame.at(0x10u));
        const u32 low = static_cast<u32>(inserted);
        const u32 high = static_cast<u32>(inserted >> 32);
        const u32 key_text = word(game, frame.at(0x10u));
        put(game, frame.at(0x24u), high);
        put(game, frame.at(8u), low);
        put8(game, frame.at(0xCu), high);
        put(game, frame.at(0x20u), low);
        release_text(game, key_text);
        release_text(game, word(game, frame.at(4u)));
        node = word(game, node + 0xCu);
    }
}

} // namespace

// Fills the tree `tree` with the named nodes of the list from push_named_global_list_node.
GT_FUNCTION(0x089C0F84u, register_global_list_names, Void, (Game &game, u32 tree)) {
    walk_names(game, tree, with_words<register_global_list_node_names>, with_words<push_named_global_list_node>);
}

// Fills the tree `tree` with the named nodes of the list from push_node_on_list.
GT_FUNCTION(0x08A0598Cu, collect_named_nodes, Void, (Game &game, u32 tree)) {
    walk_names(game, tree, with_words<register_named_node_names>, with_words<push_node_on_list>);
}

} // namespace gt::game
