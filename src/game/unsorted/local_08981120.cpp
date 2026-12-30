// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- the "flag or factor" family (0x08981120, 0x0898BF40, 0x0898EF54) ------------------------------------------
// a0 = the output object, a2 > 0 selects "set": the object at word(a3) answers its virtual +0x3C, and the object found
// at sp gets 1.0f in its float `field` when that answer is zero (0.0f otherwise); a2 <= 0 selects "get": the found
// object's `field` becomes the flag (field <= 0.0f) assigned to a0. (finder, message, second message, field).
u32 flag_or_factor(Game &game, u32 output, u32 object_holder, s32 mode, u32 source, u32 finder, u32 message, u32 second_message, u32 field, bool reload_a1 = false) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode <= 0) {
        call_address(game, finder, {address_of(local_4), object_holder});
        const u32 found = local_4;
        if (found == 0u) gt_core_null_object_check(game);
        const float value = float_at(game, found + field);
        GT_LOCAL(u32, temporary, 8u);
        adhoc_new_integer_object(game, address_of(temporary), value <= 0.0f ? 1u : 0u);
        // `lw object_holder, 8(sp)` sits in the delay slot of the `beq output, temporary` below, so it runs on both paths.
        if (output != address_of(temporary)) gt_core_holder_reset(game, output, temporary);
        gt_core_holder_destroy(game, &temporary);
        return gt_core_holder_destroy(game, &local_4);
    }
    call_address(game, finder, {address_of(local_0), object_holder});
    const u32 found = local_0;
    if (found == 0u) gt_core_null_object_check(game);
    const u32 target = word(game, source);
    if (target == 0u) gt_core_null_object_check(game);
    const u32 answer = call_pointer(game, word(game, word(game, target) + 0x3Cu), {target}).v0;
    put_float(game, found + field, answer == 0u ? 1.0f : 0.0f);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08981120u, mToolTipFace_clut, Word, (Game &game, u32 output, u32 object_holder, s32 mode, Ptr<Object_08981120_3> source)) {
    return flag_or_factor(game, output, object_holder, mode, source, 0x0897E844u, text_08CA3400, text_08CA3390, 0x160u, /*reload_a1=*/true);
}

} // namespace gt::game
