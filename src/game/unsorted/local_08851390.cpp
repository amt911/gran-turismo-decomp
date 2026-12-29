// Functions that share the helpers of this file.
#include "gt/globals/08C9D.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct PairInsert {
    u32 create;
    u32 lookup;
    u32 convert;
    u32 make;
    u32 null_text;
};

} // namespace

// 0x08851390: the same with 0x088547C4 / 0x08854678 / 0x088A5A90.
GT_FUNCTION(0x08851390u, adhoc_init_04B808_getWeight, Word, (Game &game, u32 destination, u32 source)) {
    const PairInsert & plan = {0x088547C4u, 0x08854678u, 0x088A5A90u, 0x08A85B1Cu, text_08C9D3BC};
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    GT_LOCAL(u32, slot, 4u);
    call_address(game, plan.create, {address_of(temporary), source});
    const u32 object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 found = call_address(game, plan.lookup, {object}).v0;
    const u32 value = call_address(game, plan.convert, {found}).v0;
    call_address(game, plan.make, {address_of(slot), value});
    if (destination != address_of(slot)) gt_core_holder_reset(game, destination, slot);
    gt_core_holder_destroy(game, &slot);
    return gt_core_holder_destroy(game, &temporary);
}

} // namespace gt::game
