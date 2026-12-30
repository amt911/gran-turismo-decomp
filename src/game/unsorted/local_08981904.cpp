// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Row update, by mode. 0: looks up the row of `key` and gives `holder` a new holder built from the row's member at `offset`.
// 1: copies the text held by `source` (at +0x20, with the word at +0x10 of it) into that member. Other modes do nothing and return 1.
template <typename Lookup>
u32 row_update(Game &game, Lookup lookup, u32 offset, u32 holder, u32 key, u32 mode, u32 source) {
    GT_FRAME(0x30u);
    if (mode == 0u) {
        GT_LOCAL(u32, found, 4u);
        lookup(game, address_of(found), key);
        const u32 row = found;
        if (row == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, made, 8u);
        mColorObject_new_object_for_2(game, &made, row + offset);
        if (holder != address_of(made)) gt_core_holder_reset(game, holder, made);
        gt_core_holder_destroy(game, &made);
        return gt_core_holder_destroy(game, &found);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, given_text, 0xCu);
    mColorObject_holder_from(game, &given_text, source);
    GT_LOCAL(u32, found, 0u);
    lookup(game, address_of(found), key);
    const u32 row = found;
    u32 text = given_text;
    if (row == 0u) {
        gt_core_null_object_check(game);
        text = given_text;
    }
    if (text == 0u) gt_core_null_object_check(game);
    const u32 from = text + 0x20u;
    const u32 to = row + offset;
    if (from != to) {
        Vector4_assign(game, to, from);
        put(game, to + 0x10u, word(game, from + 0x10u));
    }
    gt_core_holder_destroy(game, &found);
    return gt_core_holder_destroy(game, &given_text);
}

} // namespace

// Row update of the member at +0x140 of the rows that mToolTipFace_holder_from looks up (see row_update).
GT_FUNCTION(0x08981904u, mToolTipFace_shadow_color, Word, (Game &game, u32 holder, u32 key, u32 mode, u32 source)) {
    return row_update(game, mToolTipFace_holder_from, 0x140u, holder, key, mode, source);
}

// Row update of the member at +0x170 of the rows that mToolTipFace_holder_from looks up (see row_update).
GT_FUNCTION(0x08981C1Cu, mToolTipFace_outline_color, Word, (Game &game, u32 holder, u32 key, u32 mode, u32 source)) {
    return row_update(game, mToolTipFace_holder_from, 0x170u, holder, key, mode, source);
}

// Row update of the member at +0x140 of the rows that mTextFace_holder_from looks up (see row_update).
GT_FUNCTION(0x0898C724u, mTextFace_shadow_color, Word, (Game &game, u32 holder, u32 key, u32 mode, u32 source)) {
    return row_update(game, mTextFace_holder_from, 0x140u, holder, key, mode, source);
}

// Row update of the member at +0x170 of the rows that mTextFace_holder_from looks up (see row_update).
GT_FUNCTION(0x0898CA3Cu, mTextFace_outline_color, Word, (Game &game, u32 holder, u32 key, u32 mode, u32 source)) {
    return row_update(game, mTextFace_holder_from, 0x170u, holder, key, mode, source);
}

// Row update of the member at +0x180 of the rows that mTextBoxFace_holder_from looks up (see row_update).
GT_FUNCTION(0x0898F738u, mTextBoxFace_shadow_color, Word, (Game &game, u32 holder, u32 key, u32 mode, u32 source)) {
    return row_update(game, mTextBoxFace_holder_from, 0x180u, holder, key, mode, source);
}

// Row update of the member at +0x1B0 of the rows that mTextBoxFace_holder_from looks up (see row_update).
GT_FUNCTION(0x0898FA50u, mTextBoxFace_outline_color, Word, (Game &game, u32 holder, u32 key, u32 mode, u32 source)) {
    return row_update(game, mTextBoxFace_holder_from, 0x1B0u, holder, key, mode, source);
}

} // namespace gt::game
