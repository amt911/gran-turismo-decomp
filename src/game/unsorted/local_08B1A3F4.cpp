// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Tears down `object`: takes every node from the list at +0x2C, releases the shared block at node +0x14 and frees the node,
// then destroys the members at +0x54, +0x44 and +0x34 and ends in func_08B28BE0.
void destroy_node_owner(Game &game, u32 object) {
    GT_FRAME(0x20u);
    deactivate_and_release(game, object);
    for (;;) {
        const u32 node = pop_node_lock_free(game, object + 0x2Cu);
        if (node == 0u) break;
        func_08B1A174(game, node);
        release_block(game, word(game, node + 0x14u));
        func_08B34DA0(game);
        operator_delete(game, node);
    }
    func_08B34DA0(game);
    func_08B34DA0(game);
    func_08B34DA0(game);
    frame.close();
    func_08B28BE0(game);
}

} // namespace

// Destructor of `object`: empties its node list and destroys its members.
GT_FUNCTION(0x08B1A3F4u, func_08B1A3F4, Void, (Game &game, Ptr<Object_08B19F60> object)) {
    destroy_node_owner(game, object);
}

// Same as func_08B1A3F4.
GT_FUNCTION(0x08B1A644u, func_08B1A644, Void, (Game &game, Ptr<Object_08B19F60> object)) {
    destroy_node_owner(game, object);
}

} // namespace gt::game
