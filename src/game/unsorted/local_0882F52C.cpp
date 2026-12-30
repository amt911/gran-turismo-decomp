// Functions that share the helpers of this file.
#include "gt/globals/08C9A.hpp"
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08C9E.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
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

struct PairInsert {
    u32 create;
    u32 lookup;
    u32 convert;
    u32 make;
    u32 null_text;
};

} // namespace

// 0x0882F52C: the same with the conversion 0x0885E9B8.
GT_FUNCTION(0x0882F52Cu, MOrganizer_inCourse, Word, (Game &game, u32 destination, u32 source)) {
    const LookupInsert & plan = {0x088297A8u, 0x088294D0u, 0x0885E9B8u, 0x08A97A6Cu, text_08C9A2F8};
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

// 0x08843D64 (a0 = the destination): the temporary at sp, the value at sp + 4: 0x088435A8(sp, source), 0x08843404,
// 0x088D46B8 and 0x08A85B1C(sp + 4, value).
GT_FUNCTION(0x08843D64u, mRaceBuildParameter_clientCandidatesNum, Word, (Game &game, u32 destination, u32 source)) {
    const PairInsert & plan = {0x088435A8u, 0x08843404u, 0x088D46B8u, 0x08A85B1Cu, text_08C9C7CC};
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

// 0x08856CB0: the same call chain again; only the assert's text is this table's.
GT_FUNCTION(0x08856CB0u, MCarParameter_getWeight, Word, (Game &game, u32 destination, u32 source)) {
    const PairInsert & plan = {0x088547C4u, 0x08854678u, 0x088A5A90u, 0x08A85B1Cu, text_08C9E188};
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
