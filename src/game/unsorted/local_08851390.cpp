// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08851390u, adhoc_init_04B808_getWeight, Word, (Game &game, u32 destination, u32 a1)) {
    const PairInsert & plan = {0x088547C4u, 0x08854678u, 0x088A5A90u, 0x08A85B1Cu, 0x08C9D3BCu};
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 slot = frame.at(4u);
    call_address(game, plan.create, {temporary, a1});
    const u32 object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 found = call_address(game, plan.lookup, {object}).v0;
    const u32 value = call_address(game, plan.convert, {found}).v0;
    call_address(game, plan.make, {slot, value});
    if (destination != slot) gt_core_holder_reset(game, destination, word(game, slot));
    gt_core_holder_destroy(game, slot);
    return gt_core_holder_destroy(game, temporary);
}

} // namespace gt::game
