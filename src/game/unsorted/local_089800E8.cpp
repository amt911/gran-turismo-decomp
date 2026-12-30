// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Moves a counted reference to or from the slot at `offset` of the object that mToolTipFace_holder_from gets from `source`.
// Mode 0 copies the slot into `target`, mode 1 copies `holder` into the slot (both return the destroy result); other modes return 1.
u32 move_slot_reference(Game &game, u32 target, u32 source, u32 mode, u32 holder, u32 offset) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, temporary, 4u);
        mToolTipFace_holder_from(game, address_of(temporary), source);
        const u32 object = temporary;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 slot = object + offset;
        if (slot != target) gt_core_holder_reset(game, target, word(game, slot));
        return gt_core_holder_destroy(game, &temporary);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, temporary, 0u);
    mToolTipFace_holder_from(game, address_of(temporary), source);
    const u32 object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 slot = object + offset;
    if (holder != slot) gt_core_holder_reset(game, slot, word(game, holder));
    return gt_core_holder_destroy(game, &temporary);
}

} // namespace

// Reads (mode 0) or writes (mode 1) the counted reference at +0x1F4 of the object obtained from `source`.
GT_FUNCTION(0x089800E8u, mToolTipFace_on_phase10_end, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return move_slot_reference(game, target, source, mode, holder, 0x1F4u);
}

// Reads (mode 0) or writes (mode 1) the counted reference at +0x1F8 of the object obtained from `source`.
GT_FUNCTION(0x089801B4u, mToolTipFace_on_phase12_end, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return move_slot_reference(game, target, source, mode, holder, 0x1F8u);
}

} // namespace gt::game
