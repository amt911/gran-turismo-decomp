// Structured rewrites of functions from 08A0761C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets bit 4 of the word at self+0x1A0 to whether the floats at self+0x16C and self+0x18C are both 1.0f.
// Returns the updated word.
GT_FUNCTION(0x08A0761Cu, update_both_values_one_flag, Word, (Game &game, Ptr<Object_08A0761C> self)) {
    const bool both = self->umbra_color.fC == 1.0f && self->penumbra_color.fC == 1.0f;
    const u32 flags = with_bit_field(self->flags, both ? 1u : 0u, 4u, 1u);
    self->flags = flags;
    return flags;
}

// self: if the object returned by 0x08C12FF8 has a non-zero field at +0x14, return;
// otherwise tail-call 0x0896BA38(self).
GT_FUNCTION(0x08A08EF8u, mColorFace_property_map, Word, (Game &game, Ptr<Object_089E1F4C> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A08EF8_object> object = func_08C12FF8(game);
        if (object->property_map != 0u) return object;
    }
    return mWidget_property_map(game, pointer_cast<mNode>(self));
}

// Tail-calls 0x08A08F7C with the object stored at global 0x08CF5E44.
GT_FUNCTION(0x08A09268u, mColorFace_fill_class, Word, (Game &game)) {
    return mColorFace_register_members(game, g_m_color_face_class);
}

// self: stores 1.0f at self+0, +4, +8, +0xC and -1 at self+0x10, then jumps to 0x08A0B09C.
GT_FUNCTION(0x08A0B0CCu, construct_from_key, Void, (Game &game, Ptr<Object_08A0B050> self, u32 key)) {
    self->red = 1.0f;
    self->green = 1.0f;
    self->blue = 1.0f;
    self->alpha = 1.0f;
    self->color_index = 0xFFFFFFFFu;
    select_entry_by_key(game, self, key);
}

// self: stores 1.0f at self+0, +4, +8, +0xC and -1 at self+0x10, then jumps to 0x08A0B09C.
GT_FUNCTION(0x08A0B0F0u, construct_from_key_2, Void, (Game &game, Ptr<Object_08A0B050> self, u32 key)) {
    self->red = 1.0f;
    self->green = 1.0f;
    self->blue = 1.0f;
    self->alpha = 1.0f;
    self->color_index = 0xFFFFFFFFu;
    select_entry_by_key(game, self, key);
}

// Tail-calls 0x08A0BADC(1, 0xFFFF).
GT_FUNCTION(0x08A0BB2Cu, mCancelEvent_enlist_at_start, Word, (Game &game)) {
    return mCancelEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A0BF5C with the object stored at global 0x08CF5FD8.
GT_FUNCTION(0x08A0C054u, mCancelEvent_fill_class, Word, (Game &game)) {
    return mCancelEvent_register_members(game, g_m_cancel_event_class);
}

// Tail-calls 0x08A0C124(1, 0xFFFF).
GT_FUNCTION(0x08A0C174u, mButtonReleaseEvent_enlist_at_start, Word, (Game &game)) {
    return mButtonReleaseEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A0C338 with the object stored at global 0x08CF5FF4.
GT_FUNCTION(0x08A0C418u, mButtonReleaseEvent_fill_class, Word, (Game &game)) {
    return mButtonReleaseEvent_register_members(game, g_m_button_release_event_class);
}

// Tail-calls 0x08A0C580(1, 0xFFFF).
GT_FUNCTION(0x08A0C5D0u, mButtonPressEvent_enlist_at_start, Word, (Game &game)) {
    return mButtonPressEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A0C794 with the object stored at global 0x08CF6010.
GT_FUNCTION(0x08A0C874u, mButtonPressEvent_fill_class, Word, (Game &game)) {
    return mButtonPressEvent_register_members(game, g_m_button_press_event_class);
}

} // namespace gt::game
