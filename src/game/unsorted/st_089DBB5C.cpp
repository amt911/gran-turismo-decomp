// Structured rewrites of functions from 089DBB5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DBB5C {

using namespace gt::game::structured;

namespace {

// Consumes a one-shot flag: if the word at `address` is 1 it is cleared to 0; returns the old value (v0 = 1 after the sc).
static u32 take_flag_782(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    if (old == 1u) put(rt, address, 0u);
    give(ctx, 1u);
    return old;
}

} // namespace

} // namespace st_089DBB5C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089DBB5C;

// Tail jump to 0x089DB7D0 with the word at 0x08CF5330.
GT_FUNCTION(0x089DBB5Cu, mImageShape_fill_class, Word, (Game &game)) {
    return mImageShape_register_members(game, g_m_image_shape_class);
}

// Tail jump to 0x089DFAD4 with arguments 1 and 0xFFFF.
GT_FUNCTION(0x089E0074u, mImageFace_enlist_at_start, Word, (Game &game)) {
    return mImageFace_enlist_class(game, 1u, 0xFFFFu);
}

// Tail jump to 0x089DFAD4 with arguments 0 and 0xFFFF.
GT_FUNCTION(0x089E0080u, mImageFace_enlist_at_end, Word, (Game &game)) {
    return mImageFace_enlist_class(game, 0u, 0xFFFFu);
}

// Constructor of the object `self`: runs the base constructor 0x08A08C20, installs the vtables at +0 and +0x38, sets
// the flag word +0x1B0, the shared pointers +0x1A4..+0x1AC, the block +0x1C0, the string members +0x20C..+0x220 and the
// default fields; returns 1.
GT_FUNCTION(0x089E2210u, mImageFace_construct, Void, (Game &game, Ptr<mImageFace> self)) {
    GT_FRAME(0x10u);
    mColorFace_construct_2(game, pointer_cast<Object_089E1F4C>(self));
    self->method_table = pointer_cast<Object_08966878_0>(methods_of_mImageFace);
    u32 flags = self->flags;
    flags = with_bit_field(flags, 0u, 3u, 3u);
    flags |= 0x46u;
    flags = with_bit_field(flags, 0u, 7u, 3u);
    self->secondary_method_table = methods_08CBC71C;
    const u32 shared = &g_empty_string_table;
    self->shadow_path = shared;
    self->flags = flags;
    self->image_path = shared;
    self->emission_path = shared;
    self->tex_env_color = 0u;
    self->f1D0 = 0xFFFFFFFFu;
    self->f1CC = 1.0f;
    self->f1C4 = 0u;
    self->f1C8 = 0u;
    self->tex_blur_x = 0u;
    self->tex_blur_y = 0u;
    self->row_count = 1u;
    self->column_count = 1u;
    self->current_column = 0u;
    self->current_row = 0u;
    for (u32 member = 0x20Cu; member <= 0x220u; member += 4u) func_089E4C14(game, self + member, &g_empty_holder);
    self->texture_bottom_2 = 1.0f;
    self->f224 = 1u;
    self->f228 = 0u;
    self->texture_rect[0u].f0 = 0.0f;
    self->texture_rect[0u].f4 = 0.0f;
    self->texture_right_1 = 1.0f;
    self->texture_top_1 = 0.0f;
    self->f1F8 = 1.0f;
    self->texture_bottom_1 = 1.0f;
    self->texture_left_2 = 0.0f;
}

// Tail jump to 0x089E2860 with the word at 0x08CF5474.
GT_FUNCTION(0x089E2DA4u, mImageFace_fill_class, Word, (Game &game)) {
    return mImageFace_register_members(game, g_m_image_face_class);
}

// Tail jump to 0x089E519C with arguments 1 and 0xFFFF.
GT_FUNCTION(0x089E5554u, mIconBox_enlist_at_start, Word, (Game &game)) {
    return mIconBox_enlist_class(game, 1u, 0xFFFFu);
}

// Tail jump to 0x089E519C with arguments 0 and 0xFFFF.
GT_FUNCTION(0x089E5560u, mIconBox_enlist_at_end, Word, (Game &game)) {
    return mIconBox_enlist_class(game, 0u, 0xFFFFu);
}

// Returns the word at index a1 of the pointer array chosen by the count at self + 0x180 (entries of 12 bytes at +0x168).
GT_FUNCTION(0x089E5814u, get_current_array_element, Word, (Game &game, Ptr<Object_089699D8> self, u32 index)) {
    const u32 slot = self->current_array_element;
    const Ptr<u32> array = word(game, self + slot * 12u + 0x168u);
    return array[index];
}

// Returns the word at index a1 of the pointer array chosen by the count at self + 0x180 (entries of 12 bytes at +0x168).
GT_FUNCTION(0x089E5A1Cu, get_current_array_element_2, Word, (Game &game, Ptr<Object_089699D8> self, u32 index)) {
    const u32 slot = self->current_array_element;
    const Ptr<u32> array = word(game, self + slot * 12u + 0x168u);
    return array[index];
}

} // namespace gt::game
