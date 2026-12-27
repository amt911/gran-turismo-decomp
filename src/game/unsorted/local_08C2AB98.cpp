// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Frees every node of the circular list whose sentinel is `self` (the node after the last one is the sentinel
// again). v0 / v1 are the last release's.
void clear_circular_list(Game &game, u32 sentinel) {
    u32 kept_s0 = 0u;
    Frame frame(game, 0x10u);
    u32 node = word(game, sentinel);
    if (node == sentinel) return;
    for (;;) {
        kept_s0 = word(game, node);
        const u32 next = kept_s0;
        func_08A5BC54(game, node);
        node = next;
        if (sentinel == next) break;
    }
}

} // namespace

// 0x08C2AB98: the same loop.
GT_FUNCTION(0x08C2AB98u, func_08C2AB98, Void, (Game &game, Ptr<Object_08C2AB98> sentinel)) {
    clear_circular_list(game, sentinel);
}

} // namespace gt::game
