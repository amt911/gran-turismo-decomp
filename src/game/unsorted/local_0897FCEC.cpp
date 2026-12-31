// Functions that share the helpers of this file.
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference of a string's data (the count is at -4, the block starts at -12); the shared empty string is never counted.
void release_string_data(Game &game, u32 data) {
    const u32 block = data - 12u;
    if (block == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, block);
    }
}

// Has the visitor (table slot +8) fill a string through a property descriptor built on the stack, then hands the string to `apply`.
template <typename Apply>
void read_string_then(Game &game, u32 self, u32 visitor, Apply apply) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text, 4u);
    const u32 descriptor = frame.at(8u);
    const u32 table = word(game, visitor);
    put(game, descriptor + 0x8u, 0xFFFFFFFFu);
    put(game, descriptor + 0x4u, &g_empty_string_table);
    text = &g_empty_string_table;
    put(game, descriptor, methods_08CCD9D8);
    put(game, descriptor + 0xCu, address_of(text));
    high_word_before(game, &g_empty_string_table);
    call_pointer(game, word(game, table + 0x8u), {visitor, descriptor, table});
    const u32 name = word(game, descriptor + 0x4u);
    put(game, descriptor, methods_08CCD990);
    release_string_data(game, name);
    apply(game, self, address_of(text));
    release_string_data(game, text);
}

} // namespace

// Reads a string from the visitor and hands it to func_0897E6A4 of the object.
GT_FUNCTION(0x0897FCECu, read_string_property, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<func_0897E6A4>);
}

// Reads a string from the visitor and hands it to mScrollClip_set_scroll_mode_name of the object.
GT_FUNCTION(0x089994E0u, mScrollClip_load_scroll_mode_name, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<mScrollClip_set_scroll_mode_name>);
}

// Reads a string from the visitor and hands it to set_magnify_type_from_name of the object.
GT_FUNCTION(0x089D3DFCu, mListBox_load_magnify_type_name, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, set_magnify_type_from_name);
}

// Reads a string from the visitor and hands it to set_easing_type_from_name of the object.
GT_FUNCTION(0x089D80D8u, MInterpolatorSection_load_ease_type_name, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<set_easing_type_from_name>);
}

// Reads a string from the visitor and hands it to set_value_from_name_2 of the object.
GT_FUNCTION(0x089D81CCu, MInterpolatorSection_load_increase_mode_name, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<set_value_from_name_2>);
}

// Reads a string from the visitor and hands it to mImageFace_set_tex_wrap_name_y of the object.
GT_FUNCTION(0x089E36F0u, mImageFace_load_tex_wrap_name_y, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, mImageFace_set_tex_wrap_name_y);
}

// Reads a string from the visitor and hands it to mImageFace_set_tex_wrap_name_x of the object.
GT_FUNCTION(0x089E37E4u, mImageFace_load_tex_wrap_name_x, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, mImageFace_set_tex_wrap_name_x);
}

// Reads a string from the visitor and hands it to mImageFace_set_tex_wrap_name_y of the object.
GT_FUNCTION(0x089E38D8u, mImageFace_load_wrap_type_name_y, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, mImageFace_set_tex_wrap_name_y);
}

// Reads a string from the visitor and hands it to mImageFace_set_tex_wrap_name_x of the object.
GT_FUNCTION(0x089E39CCu, mImageFace_load_wrap_type_name_x, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, mImageFace_set_tex_wrap_name_x);
}

// Reads a string from the visitor and hands it to mImageFace_set_tex_func_name of the object.
GT_FUNCTION(0x089E46C0u, mImageFace_load_tex_func_name, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<mImageFace_set_tex_func_name>);
}

// Reads a string from the visitor and hands it to func_089FCA70 of the object.
GT_FUNCTION(0x089FD498u, read_and_apply_string, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<func_089FCA70>);
}

// Reads a string from the visitor and hands it to set_blend_func_from_name of the object.
GT_FUNCTION(0x08A0AB1Cu, mColorFace_load_blend_func_name, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, set_blend_func_from_name);
}

// Reads a string from the visitor and hands it to mActor_set_focus_leave_action_name of the object.
GT_FUNCTION(0x08A10CA8u, Class_08C8E0D0_read_and_set_high_field, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<mActor_set_focus_leave_action_name>);
}

// Reads a string from the visitor and hands it to mActor_set_focus_enter_action_name of the object.
GT_FUNCTION(0x08A10D9Cu, mActor_load_focus_enter_action_name, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<mActor_set_focus_enter_action_name>);
}

} // namespace gt::game
