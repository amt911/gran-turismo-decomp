// Functions that share the helpers of this file.
#include "gt/types/0896.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Runs 0x0896ABF4, then scales the pair of floats at +0x130 / +0x134 of the object by (scale_x, scale_y), keeps a copy at
// +0x1AC / +0x1B0 and sets the byte +0x1B4. Returns 1.
GT_FUNCTION(0x08989060u, mTextFace_scale_bounds_and_face_size, Word, (Game &game, Ptr<Object_08969B48> object, float scale_x, float scale_y)) {
    const Ptr<Object_0897D5D0> member = object + 0xF0u;
    GT_FRAME(0x20u);
    mWidget_scale_bounds_and_padding(game, pointer_cast<Object_08808D54>(object), scale_x, scale_y);
    const float height = member->height;
    const float width = member->width;
    member->is_multiline = 1u;
    const float scaled_y = psp_mul(scale_y, height);
    const float scaled_x = psp_mul(scale_x, width);
    member->scale_y = scaled_y;
    member->scale_x = scaled_x;
    member->width = scaled_x;
    member->height = scaled_y;
    return 1u;
}

// Finds the entry 0x08ADBE98(self, name, 0) gives and applies 0x08ADCF48 to it with the value (low, high) and flags; -1 when absent.
GT_FUNCTION(0x08ADD0ACu, set_named_slot_value_2, Word, (Game &game, u32 self, u32 name, u32 value_low, u32 value_high, u32 flags, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADCF48> found = get_slot_descriptor(game, self, name, 0u);
    if (found == 0u) return 0xFFFFFFFFu;
    return clamp_or_wrap_value(game, found, 0u, value_low, value_high, flags);
}

// MUnit::GetCourseLengthString: (units, length, from) -> the length in the shown unit, rounded. `from` is 0 for km, 1 for
// miles; the shown unit is km when the word at units is 0. A length already in the shown unit is returned as it is.
GT_FUNCTION(0x08B491D0u, UnitSystem_get_course_length_for_display, Word, (Game &game, Ptr<u32> units, u32 length, u32 from)) {
    const bool shown_in_km = *units == 0u;
    const u32 shown_unit = shown_in_km ? 0u : 1u;
    if (from == shown_unit) return length;
    const float factor = float_of(shown_in_km ? 0x3FCDF3B6u : 0x3F1F136Au);
    const float converted = static_cast<float>(signed_of(length)) * factor;
    return truncated_word(converted + 0.5f);
}

// Constructor of the object: allocates and prepares a 0x14-byte item, hands both to 0x08BB9718 and marks the object
// ready at +8. Returns the object.
GT_FUNCTION(0x08BBA134u, Class_08CC3D58_construct_with_new_item, Word, (Game &game, Ptr<Object_08B9BD70> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBA134_item> item = static_cast<u32>(operator_new(game, 0x14u));
    init_default_color_values(game);
    item->f10 = 0u;
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    func_08BB9718(game, object, item, 0u);
    object->f8 = 1u;
    return object;
}

// A delay loop counting up to (to - from); it changes no memory.
GT_FUNCTION(0x08C01DDCu, do_nothing_2, Void, (Game &game, Ptr<u8>, Ptr<u8>)) {
}

// A delay loop counting up to (to - from); it changes no memory.
GT_FUNCTION(0x08C249F8u, destroy_byte_range, Void, (Game &game, u32, u32)) {
}

// A delay loop counting up to (to - from); it changes no memory.
GT_FUNCTION(0x08C24A18u, destroy_byte_range_2, Void, (Game &game, Ptr<u8>, Ptr<u8>)) {
}

} // namespace gt::game
