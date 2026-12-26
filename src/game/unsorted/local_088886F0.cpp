// Functions that share the helpers of this file.
#include "gt/functions/0888.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 decrement_count(Game &game, u32 address) {
    const u32 before = word(game, address);
    put(game, address, before - 1u);
    return before;
}

} // namespace

GT_FUNCTION(0x088886F0u, func_088886F0, Void, (Game &game, u32 pair_value)) {
    const Frame original_frame(game, 0x10u);
    const u32 owner = word(game, pair_value);
    if (owner != 0u) call_pointer(game, word(game, word(game, owner) + 8u), {owner});

    const u32 control = word(game, pair_value + 4u);
    if (control == 0u) return;
    if (decrement_count(game, control + 4u) != 1u) return;

    call_pointer(game, word(game, word(game, control) + 8u), {control});
    if (decrement_count(game, control + 8u) != 1u) return;

    const u32 vtable = word(game, control);
    call_address(game, word(game, vtable + 0xCu), {control});
}

} // namespace gt::game
