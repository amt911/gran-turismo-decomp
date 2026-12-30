// Functions that share the helpers of this file.
#include "gt/globals/08CA2.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// (a0 = this) A local pair is filled by `prepare`, 0x08A5BB7C reports a null one (its string), `lookup` fills two
// floats from it, 0x08A98C1C waits for two entries, and two scaled values (0x08A87EEC) are released in turn before
// the pair's three parts. v0 = the last release's result.
u32 wait_pair_value(Game &game, u32 arg0, u32 a1, u32 prepare, u32 name, u32 lookup, bool release_first) {
    u32 kept_s3 = 0u;
    u32 kept_s2 = 0u;
    u32 kept_s0 = 0u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_8, 8u);
    kept_s3 = arg0;
    kept_s2 = frame.at(0x14u);
    call_address(game, prepare, {address_of(local_8), a1});
    const u32 object = local_8;
    kept_s0 = object;
    if (object == 0u) gt_core_null_object_check(game);
    call_address(game, lookup, {object, frame.at(0xCu), frame.at(0x10u)});
    if (release_first) gt_core_holder_destroy(game, &local_8);
    ArrayObject_make(game, frame.at(0x14u), 2u);
    for (unsigned i = 0u; i != 2u; ++i) {
        const u32 slot = (i == 0u) ? frame.at(4u) : frame.at(0u);
        const u32 holder = word(game, frame.at(0x14u));
        const float scale = float_at(game, (i == 0u) ? frame.at(0xCu) : frame.at(0x10u));
        kept_s0 = word(game, holder + 0x14u) + ((i == 0u) ? 0u : 4u);
        adhoc_new_float_object(game, slot, scale);
        if (kept_s0 != slot) gt_core_holder_reset(game, kept_s0, word(game, slot));
        gt_core_holder_destroy(game, slot);
    }
    if (kept_s3 != kept_s2) gt_core_holder_reset(game, kept_s3, word(game, frame.at(0x14u)));
    gt_core_holder_destroy(game, frame.at(0x14u));
    return gt_core_holder_destroy(game, &local_8);
}

// (a0 = this) A local pair (0x088547C4 / 0x08854678, released) goes through `lookup`, which fills two floats at
// sp+0xC and sp+0x10; two entries are waited for (0x08A98C1C), the first scaled value goes through 0x08A87EEC, the
// second quantity through 0x08A85B1C, and the pair's three parts are released.
u32 scaled_pair_value(Game &game, u32 arg0, u32 source, u32 lookup) {
    u32 kept_s4 = 0u;
    u32 kept_s0 = 0u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    kept_s4 = arg0;
    mCarParameter_holder_from(game, &local_8, source);
    const u32 local = local_8;
    kept_s0 = local;
    if (local == 0u) gt_core_null_object_check(game);
    const u32 object = func_08854678(game, local);
    call_address(game, lookup, {object, address_of(local_C), address_of(local_10)});
    gt_core_holder_destroy(game, &local_8);
    ArrayObject_make(game, &local_14, 2u);
    kept_s0 = word(game, local_14 + 0x14u);
    adhoc_new_float_object(game, address_of(local_4), local_C);
    if (kept_s0 != address_of(local_4)) gt_core_holder_reset(game, kept_s0, local_4);
    gt_core_holder_destroy(game, &local_4);
    kept_s0 = word(game, local_14 + 0x14u) + 4u;
    adhoc_new_integer_object(game, address_of(local_0), local_10);
    if (kept_s0 != address_of(local_0)) gt_core_holder_reset(game, kept_s0, local_0);
    gt_core_holder_destroy(game, &local_0);
    if (kept_s4 != address_of(local_14)) gt_core_holder_reset(game, kept_s4, local_14);
    return gt_core_holder_destroy(game, &local_14);
}

} // namespace

GT_FUNCTION(0x088566E8u, MCarParameter_getPower, Word, (Game &game, u32 arg0, u32 source)) {
    return scaled_pair_value(game, arg0, source, 0x088A5A48u);
}

GT_FUNCTION(0x088569CCu, MCarParameter_getTorque, Word, (Game &game, u32 arg0, u32 source)) {
    return scaled_pair_value(game, arg0, source, 0x088A5A6Cu);
}

GT_FUNCTION(0x0896E8F0u, MWidget_getAllocateSize, Word, (Game &game, u32 arg0, u32 source)) {
    return wait_pair_value(game, arg0, source, 0x08969244u, text_08CA2880, 0x0896B7ACu, false);
}

} // namespace gt::game
