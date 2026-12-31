// Functions that share the helpers of this file.
#include "gt/types/0896.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Destructor body: drops the member at self+0x40, the list at self+8, then the shared block at self+4 (the last destroy
// is a tail call).
GT_FUNCTION(0x08962980u, func_08962980, Word, (Game &game, Ptr<Object_08962980> self)) {
    GT_FRAME(0x10u);
    func_08B28BE0(game);
    const u32 left = destroy_block_nodes_and_mutex(game, address_of(self->f8));
    const Ptr<Object_08962980_block> block = self->block;
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    const Ptr<Object_08962980_table> table = block->table;
    const u32 destroy = table->destroy;
    low_word_before(game, table);
    frame.close();
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

// When the word at object+0x34 is set, calls solve_constraint_impulses on the object `count` times (count = word at object+0x40),
// then ends in apply_impulses_and_store_values(object, other, scale).
GT_FUNCTION(0x08B05D24u, solve_and_apply_constraints, Void, (Game &game, Ptr<Object_089AFA10_2> object, Ptr<Object_08AFD994_1> other, float scale)) {
    GT_FRAME(0x20u);
    if (object->item_count == 0u) return;
    if (signed_of(object->f40) > 0) {
        s32 done = 0;
        do {
            solve_constraint_impulses(game, object);
            done += 1;
        } while (done < signed_of(object->f40));
    }
    frame.close();
    apply_impulses_and_store_values(game, object, other, scale);
}

// Finds the node of the tree whose signed key (word at node+0x10) equals the word at key_address; returns the end node
// (tree+4) when there is none.
GT_FUNCTION(0x08C1ECC0u, find_current_thread_map_node, Word, (Game &game, Ptr<Object_08C1ECC0> tree, Ptr<s32> key_address)) {
    const Ptr<Object_08B5F174> end = address_of(tree->end);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(tree->end.parent.root);
    if (node == 0u) return end;
    const s32 key = *key_address;
    Ptr<Object_08B5F174> candidate = end;
    while (node != 0u) {
        if (signed_of(node->entry.f0) < key) {
            node = node->rightmost.f0;
        } else {
            candidate = node;
            node = node->leftmost.leftmost;
        }
    }
    if (candidate == end) return end;
    return *key_address < signed_of(candidate->entry.f0) ? end : candidate;
}

} // namespace gt::game
