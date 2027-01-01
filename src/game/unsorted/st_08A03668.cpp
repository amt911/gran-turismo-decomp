// Structured rewrites of functions from 08A03668 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call 0x08A03618 with arguments 1 (a0) and 0xFFFF (a1).
GT_FUNCTION(0x08A03668u, mComponent_enlist_at_start, Word, (Game &game)) {
    return mComponent_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call 0x08A0398C with the global pointer at 0x08CF5D70 as its argument; v0 is preset to the pointer's base 0x08CF0000.
GT_FUNCTION(0x08A03A6Cu, mComponent_fill_class, Word, (Game &game)) {
    return mComponent_register_members(game, g_m_component_class);
}

// Tail call 0x08A03B08 with arguments 1 (a0) and 0xFFFF (a1).
GT_FUNCTION(0x08A03B58u, mColorObject_enlist_at_start, Word, (Game &game)) {
    return mColorObject_enlist_class(game, 1u, 0xFFFFu);
}

// Constructor of `self` (a0) taking fields from `other` (a1): calls 0x08A76ACC(self), sets the vtable word at self[0],
// builds the sub-object at self + 0x20 with 0x0896418C and copies other[0x10] into self[0x30]; returns that word.
GT_FUNCTION(0x08A03BB8u, mColorObject_construct_2, Void, (Game &game, Ptr<mColorObject> self, Ptr<Object_08A03BB8_1> other)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mColorObject;
    const Ptr<Object_08A0ADE8> sub = address_of(self->r);
    copy_vec4_over_default_2(game, sub, other);
    const u32 value = other->color;
    sub->f10 = value;
}

// Same as 08A03BB8: constructs `self` (a0) from `other` (a1), setting the vtable, the sub-object at self + 0x20 and
// self[0x30] = other[0x10]; returns that word.
GT_FUNCTION(0x08A03CFCu, mColorObject_construct_4, Word, (Game &game, Ptr<mColorObject> self, Ptr<Object_08A03CFC_1> other)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mColorObject;
    const Ptr<Object_08A0ADE8> sub = address_of(self->r);
    copy_vec4_over_default_2(game, sub, other);
    const u32 value = other->f10;
    sub->f10 = value;
    return value;
}

// Tail call 0x08A04860 with the global pointer at 0x08CF5D8C; v0 is preset to 0x08CF0000.
GT_FUNCTION(0x08A04BC4u, mColorObject_fill_class, Word, (Game &game)) {
    return mColorObject_register_members(game, g_m_color_object_class);
}

// Tail call 0x08A04CB4 with arguments 1 (a0) and 0xFFFF (a1).
GT_FUNCTION(0x08A04E78u, mColorInterpolator_enlist_at_start, Word, (Game &game)) {
    return mColorInterpolator_enlist_class(game, 1u, 0xFFFFu);
}

// For `self` (a0): calls 0x08C10DE0 and if its result's word at +0x14 is zero tail-calls 0x089D7D14(self); otherwise returns
// leaving v0 as 0x08C10DE0 returned it.
GT_FUNCTION(0x08A05BF4u, func_08A05BF4, Word, (Game &game, Ptr<Object_089D76A8> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A05BF4_answer> answer = get_string_tree_static_map(game);
        if (answer->f14 != 0u) return answer;
    }
    return func_089D7D14(game, address_of(self->element[0u].f0));
}

// Tail call 0x08A06244 with the global pointer at 0x08CF5DC8; v0 is preset to 0x08CF0000.
GT_FUNCTION(0x08A0640Cu, mColorInterpolator_fill_class, Word, (Game &game)) {
    return mColorInterpolator_register_members(game, g_m_color_interpolator_class);
}

// Tail call 0x08A06FC0 with arguments 1 (a0) and 0xFFFF (a1).
GT_FUNCTION(0x08A073D4u, mColorFace_enlist_at_start, Word, (Game &game)) {
    return mColorFace_enlist_class(game, 1u, 0xFFFFu);
}

// Sets bit 3 of the word at self + 0x1A0 to whether the float at self + 0x13C equals 1.0 (false for NaN); returns the new word.
GT_FUNCTION(0x08A075E4u, update_value_is_one_flag, Word, (Game &game, Ptr<Object_08A075E4> self)) {
    const bool is_one = self->emission_color.fC == 1.0f;
    const u32 flags = with_bit_field(self->flags, is_one ? 1u : 0u, 3u, 1u);
    self->flags = flags;
    return flags;
}

} // namespace gt::game
