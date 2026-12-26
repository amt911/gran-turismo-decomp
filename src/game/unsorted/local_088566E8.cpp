// Functions that share the helpers of this file.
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
    Frame frame(game, 0x40u);
    kept_s3 = arg0;
    kept_s2 = frame.at(0x14u);
    call_address(game, prepare, {frame.at(8u), a1});
    const u32 object = word(game, frame.at(8u));
    kept_s0 = object;
    if (object == 0u) gt_core_null_object_check(game);
    call_address(game, lookup, {object, frame.at(0xCu), frame.at(0x10u)});
    if (release_first) gt_core_holder_destroy(game, frame.at(8u));
    func_08A98C1C(game, frame.at(0x14u), 2u);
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
    return gt_core_holder_destroy(game, frame.at(8u));
}

// (a0 = this) A local pair (0x088547C4 / 0x08854678, released) goes through `lookup`, which fills two floats at
// sp+0xC and sp+0x10; two entries are waited for (0x08A98C1C), the first scaled value goes through 0x08A87EEC, the
// second quantity through 0x08A85B1C, and the pair's three parts are released.
u32 scaled_pair_value(Game &game, u32 arg0, u32 a1, u32 lookup) {
    u32 kept_s4 = 0u;
    u32 kept_s0 = 0u;
    Frame frame(game, 0x40u);
    kept_s4 = arg0;
    func_088547C4(game, frame.at(8u), a1);
    const u32 local = word(game, frame.at(8u));
    kept_s0 = local;
    if (local == 0u) gt_core_null_object_check(game);
    const u32 object = func_08854678(game, local);
    call_address(game, lookup, {object, frame.at(0xCu), frame.at(0x10u)});
    gt_core_holder_destroy(game, frame.at(8u));
    func_08A98C1C(game, frame.at(0x14u), 2u);
    kept_s0 = word(game, word(game, frame.at(0x14u)) + 0x14u);
    adhoc_new_float_object(game, frame.at(4u), float_at(game, frame.at(0xCu)));
    if (kept_s0 != frame.at(4u)) gt_core_holder_reset(game, kept_s0, word(game, frame.at(4u)));
    gt_core_holder_destroy(game, frame.at(4u));
    kept_s0 = word(game, word(game, frame.at(0x14u)) + 0x14u) + 4u;
    adhoc_new_integer_object(game, frame.at(0u), word(game, frame.at(0x10u)));
    if (kept_s0 != frame.at(0u)) gt_core_holder_reset(game, kept_s0, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
    if (kept_s4 != frame.at(0x14u)) gt_core_holder_reset(game, kept_s4, word(game, frame.at(0x14u)));
    return gt_core_holder_destroy(game, frame.at(0x14u));
}

} // namespace

GT_FUNCTION(0x088566E8u, MCarParameter_getPower, Word, (Game &game, u32 arg0, u32 a1)) {
    return scaled_pair_value(game, arg0, a1, 0x088A5A48u);
}

GT_FUNCTION(0x088569CCu, MCarParameter_getTorque, Word, (Game &game, u32 arg0, u32 a1)) {
    return scaled_pair_value(game, arg0, a1, 0x088A5A6Cu);
}

GT_FUNCTION(0x0896E8F0u, MWidget_getAllocateSize, Word, (Game &game, u32 arg0, u32 a1)) {
    return wait_pair_value(game, arg0, a1, 0x08969244u, 0x08CA2880u, 0x0896B7ACu, false);
}

} // namespace gt::game
