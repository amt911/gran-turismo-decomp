// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Frees every node of the circular list whose sentinel is `self` (the node after the last one is the sentinel
// again). v0 / v1 are the last release's.
void clear_circular_list(Game &game, u32 sentinel) {
    u32 saved_next = 0u;
    GT_FRAME(0x10u);
    u32 node = word(game, sentinel);
    if (node == sentinel) return;
    for (;;) {
        saved_next = word(game, node);
        const u32 next = saved_next;
        free_memory(game, node);
        node = next;
        if (sentinel == next) break;
    }
}

} // namespace

// 0x08C00980 (a0 = a circular list's sentinel): releases every node (0x08A5BC54(node, 0xC, 4)) until the sentinel.
GT_FUNCTION(0x08C00980u, clear_manager_circular_list, Void, (Game &game, Ptr<Object_08C00980> sentinel)) {
    clear_circular_list(game, sentinel);
}

// 0x08C2AB4C: the same loop.
GT_FUNCTION(0x08C2AB4Cu, clear_circular_list_3, Void, (Game &game, u32 sentinel)) {
    clear_circular_list(game, sentinel);
}

} // namespace gt::game
