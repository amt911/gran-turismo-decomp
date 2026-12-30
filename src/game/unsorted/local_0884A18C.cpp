// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Same as convert_and_assign, for MRaceParameter_immediate_finish only. The read path's `lw source, 0(sp)` sits in the delay slot of the
// `beq s1, sp` before the optional 0x08A5BAD8 call, so it runs on both paths: source = word(sp) reaches the 0x08A5B9EC
// release that follows (this helper used to leave source stale there).
u32 convert_and_assign_loading_a1(Game &game, u32 output, u32 source, s32 mode, u32 holder, u32 set, u32 get, bool flag) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode > 0) {
        GT_LOCAL(u32, temporary, 8u);
        mRaceParameter_holder_from(game, &temporary, source);
        const u32 object = temporary;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 converted = func_08846E50(game, object);
        gt_core_holder_destroy(game, &temporary);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 vtable = word(game, subject);
        const u32 result = call_pointer(game, word(game, vtable + 0x3Cu), {subject}).v0;
        const u32 answer = flag ? (result != 0u ? 1u : 0u) : result;
        return call_address(game, set, {converted, answer}).v0;
    }
    GT_LOCAL(u32, temporary, 4u);
    mRaceParameter_holder_from(game, &temporary, source);
    const u32 object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08846E50(game, object);
    gt_core_holder_destroy(game, &temporary);
    const u32 text = call_address(game, get, {converted}).v0;
    adhoc_new_integer_object(game, address_of(local_0), text);
    const u32 built = local_0;
      // lw source in the beq's delay slot: runs whether or not the assign call follows
    if (output != address_of(local_0)) gt_core_holder_reset(game, output, built);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x0884A18Cu, MRaceParameter_immediate_finish, Word, (Game &game, u32 output, u32 source, s32 mode, Ptr<Object_0884A18C_3> holder)) {
    return convert_and_assign_loading_a1(game, output, source, mode, holder, 0x088D4C44u, 0x088D4C34u, true);
}

} // namespace gt::game
