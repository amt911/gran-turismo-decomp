// Functions that share the helpers of this file.
#include "gt/types/0888.hpp"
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

GT_FUNCTION(0x088886F0u, func_088886F0, Void, (Game &game, Ptr<Object_088886F0> pair_value)) {
    const Frame original_frame(game, 0x10u);
    const Ptr<Object_088886F0_owner> owner = pair_value->f0;
    if (owner != 0u) call_pointer(game, owner->f0->f8, {owner});

    const Ptr<Object_088886F0_control> control = pair_value->f4;
    if (control == 0u) return;
    if (decrement_count(game, control + 4u) != 1u) return;

    call_pointer(game, control->f0->f8, {control});
    if (decrement_count(game, control + 8u) != 1u) return;

    const Ptr<Object_088886F0_vtable> vtable = control->f0;
    call_address(game, vtable->fC, {control});
}

} // namespace gt::game
