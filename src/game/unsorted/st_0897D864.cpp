// Structured rewrites of functions from 0897D864 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF0.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x0897D814 with a0 = 1, a1 = 0xFFFF; no arguments of its own.
GT_FUNCTION(0x0897D864u, mTransform_enlist_at_start, Word, (Game &game)) {
    return mTransform_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x0897E0AC with a0 = *(0x08CF40BC); v0 = 0x08CF0000 before the jump.
GT_FUNCTION(0x0897E21Cu, mTransform_fill_class, Word, (Game &game)) {
    const Ptr<Object_0897E21C_table> table = pointer_cast<Object_0897E21C_table>(&g_transform_tooltip_table);
    const Ptr<Object_08808D54> value = table->f40BC;
    return mTransform_register_members(game, value);
}

// (a0 = object): returns 1 when float_at(a0 + 0x20C) * 0.9f < float_at(a0 + 0x208), else 0.
GT_FUNCTION(0x0897E39Cu, is_above_ninety_percent, Word, (Game &game, Ptr<Object_0897E39C> self)) {
    const float scaled = self->f20C * 0.9f;
    const float limit = self->limit;
    return scaled < limit ? 1u : 0u;
}

// Calls 0x089BD4DC and, when the result is non-null, tail-calls 0x089A2BF8(result, 0); returns otherwise.
GT_FUNCTION(0x0897E3D0u, notify_live_target_with_null, Void, (Game &game, Ptr<mToolTipFace> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
    }
    if (result != 0u) func_089A2BF8(game, result, 0u);
}

// Tail call to 0x0897E594 with a0 = 1, a1 = 0xFFFF; no arguments of its own.
GT_FUNCTION(0x0897E68Cu, mToolTipFace_enlist_at_start, Word, (Game &game)) {
    return mToolTipFace_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x0897E594 with a0 = 0, a1 = 0xFFFF; no arguments of its own.
GT_FUNCTION(0x0897E698u, mToolTipFace_enlist_at_end, Word, (Game &game)) {
    return mToolTipFace_enlist_class(game, 0u, 0xFFFFu);
}

// Tail call to 0x0897EBCC with a0 = *(0x08CF40E8); v0 = 0x08CF0000 before the jump.
GT_FUNCTION(0x0897F128u, mToolTipFace_fill_class, Word, (Game &game)) {
    const Ptr<Object_0897F128_table> table = &g_transform_tooltip_table;
    const Ptr<Object_08808D54> value = table->fill_class;
    return mToolTipFace_register_members(game, value);
}

// (a0 = object): calls 0x08BEEFA0(); if the word at result + 0x14 is zero, tail-calls 0x0896BA38(object).
GT_FUNCTION(0x0897FC48u, mToolTipFace_property_map, Word, (Game &game, Ptr<mToolTipFace> self)) {
    u32 result = 0u;
    u32 field_14;
    {
        GT_FRAME(0x10u);
        field_14 = word(game, (result = get_empty_tooltip_face_property_map(game)) + 0x14u);
    }
    if (field_14 == 0u) return mWidget_property_map(game, pointer_cast<mNode>(self));
    return result;
}

// (a0 = object): returns f0 = (float_at(a0 + 0xA0) + 21.0f) * float_at(a0 + 0xC0).
GT_FUNCTION(0x089833ACu, get_line_height, Float, (Game &game, Ptr<Object_089833AC> self)) {
    const float base = self->base;
    const float scale = self->scale;
    return psp_mul(base + 21.0f, scale);
}

// Tail call to 0x089834A4 with a0 = 1, a1 = 0xFFFF; no arguments of its own.
GT_FUNCTION(0x08983A0Cu, func_08983A0C, Word, (Game &game)) {
    return register_static_members(game, 1u, 0xFFFFu);
}

// (a0 = object): calls 0x08BEF7E8(); if the word at result + 0x14 is zero, tail-calls 0x0897D66C(object).
GT_FUNCTION(0x089842D4u, func_089842D4, Word, (Game &game, Ptr<Object_0897D5D0> self)) {
    u32 result = 0u;
    u32 field_14;
    {
        GT_FRAME(0x10u);
        field_14 = word(game, (result = get_empty_string_tree_list(game)) + 0x14u);
    }
    if (field_14 == 0u) return func_0897D66C(game);
    return result;
}

} // namespace gt::game
