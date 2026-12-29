// Functions that share the helpers of this file.
#include "gt/globals/08C9A.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct LookupInsert {
    u32 create;
    u32 lookup;
    u32 convert;
    u32 insert;
    u32 null_text;  // the assert's text when the lookup found nothing
};

} // namespace

// 0x0882F370 (a0 = the destination): 0x088297A8(sp + 4, source), 0x088294D0(object), destroyed, 0x0885FCA4(object) and
// 0x08A97A6C(sp, value) assigning into *a0.
GT_FUNCTION(0x0882F370u, MOrganizer_synchronizedManagement, Word, (Game &game, u32 destination, u32 source)) {
    const LookupInsert & plan = {0x088297A8u, 0x088294D0u, 0x0885FCA4u, 0x08A97A6Cu, text_08C9A2F8};
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    call_address(game, plan.create, {address_of(temporary), source});
    const u32 object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 found = call_address(game, plan.lookup, {object}).v0;
    gt_core_holder_destroy(game, &temporary);
    const u32 value = call_address(game, plan.convert, {found}).v0;
    call_address(game, plan.insert, {address_of(local_0), value});
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
