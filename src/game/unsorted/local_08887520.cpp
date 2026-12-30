// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_holder(Game &game, u32 holder) {
    const u32 target = word(game, holder);
    if (target != 0u) call_pointer(game, word(game, word(game, target) + 8u), {target});
    const u32 node = word(game, holder + 4u);
    if (node == 0u) return;
    const u32 strong = word(game, node + 4u);
    put(game, node + 4u, strong - 1u);
    if (strong != 1u) return;
    call_pointer(game, word(game, word(game, node) + 8u), {node});
    const u32 weak = word(game, node + 8u);
    put(game, node + 8u, weak - 1u);
    if (weak != 1u) return;
    call_address(game, word(game, word(game, node) + 0xCu), {node});
}

} // namespace

GT_FUNCTION(0x08887520u, release_held_reference, Void, (Game &game, Ptr<Object_08887520> holder)) {
    GT_FRAME(0x10u);
    release_holder(game, holder);
}

} // namespace gt::game
