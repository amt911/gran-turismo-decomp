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

GT_FUNCTION(0x088886F0u, release_object_and_block_2, Void, (Game &game, Ptr<Object_088886F0> pair_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088886F0_owner> owner = pair_value->owner;
    if (owner != 0u) call_pointer(game, owner->method_table->f8, {owner});

    const Ptr<Object_088886F0_control> control = pair_value->control;
    if (control == 0u) return;
    if (decrement_count(game, control + 4u) != 1u) return;

    call_pointer(game, control->method_table->f8, {control});
    if (decrement_count(game, control + 8u) != 1u) return;

    const Ptr<Object_088886F0_vtable> vtable = control->method_table;
    call_address(game, vtable->fC, {control});
}

} // namespace gt::game
