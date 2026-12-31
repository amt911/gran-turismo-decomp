// Structured rewrites of functions from 08985DD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call 0x089EC820 with the caller's second argument moved to a2 and a1 = 0x08CA38E0 (a0 is kept).
GT_FUNCTION(0x08985DD4u, func_08985DD4, Word, (Game &game, Ptr<Object_08985DD4> first, u32 second, u32, u32, u32, u32, u32, u32)) {
    return print_indented(game, first, text_08CA38E0, second);
}

// Tail call 0x089890C8 with (1, 0xFFFF).
GT_FUNCTION(0x08989258u, mTextFace_enlist_at_start, Word, (Game &game)) {
    return mTextFace_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call 0x08989B34 with the word at 0x08CF42F4; v0 holds 0x08CF0000 at entry.
GT_FUNCTION(0x0898A0C0u, mTextFace_fill_class, Word, (Game &game)) {
    return mTextFace_register_members(game, g_text_face_class);
}

// Tail call 0x0898DABC with (1, 0xFFFF).
GT_FUNCTION(0x0898DB4Cu, mTextBoxFace_enlist_at_start, Word, (Game &game)) {
    return mTextBoxFace_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call 0x08990190 with the word at 0x08CF4370; v0 holds 0x08CF0000 at entry.
GT_FUNCTION(0x089905C0u, mTextBoxFace_fill_class, Word, (Game &game)) {
    return mTextBoxFace_register_members(game, g_text_box_face_class);
}

// (self): constructor; calls 0x08994FD4(self), installs the vtables and fills the fields, including an array of 0x80
// pointers to 0x08D74FD0 + 0xC at +0x228, then sets bit 0x40000 in the flags at +0xE0 (v1 = flags, v0 = 1).
GT_FUNCTION(0x08990FFCu, mTextBoxFace_construct, Void, (Game &game, Ptr<mTextBoxFace> self)) {
    GT_FRAME(0x10u);
    mScrollRange_construct(game, pointer_cast<mScrollRange>(self));
    self->method_table = methods_of_mTextBoxFace;
    self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCCA9C);
    func_08A399C0(game, address_of(self->stream_holder), &g_empty_holder);
    const Ptr<Object_0897D5D0> sub = self + 0x130u;
    Class_08CCE158_construct_2(game, sub);
    self->begin_index.ring_index = 0u;
    self->end_index.ring_index = 0u;
    for (u32 index = 0u; index != 0x80u; ++index) put(game, self + 0x228u + index * 4u, &g_empty_string_table);
    self->total_count = 0u;
    self->content_count = 0u;
    self->y_position = 0.0f;
    self->mode = 1u;
    self->scroll_position = 0.0f;
    self->cursor_offset = 0u;
    self->advance_flag = 0u;
    sub->is_multiline = 1u;
    put8(game, sub + 0x38u, 0u);
    put(game, sub + 0x3Cu, 0u);
    put8(game, sub + 0x36u, 1u);
    self->f38.right_vector.end = 1u;
    const u32 flags = word(game, self + 0xE0u) | 0x40000u;
    put(game, self + 0xE0u, flags);
}

// Tail call 0x089916E8 with (1, 0xFFFF).
GT_FUNCTION(0x08991738u, mSyncTimer_enlist_at_start, Word, (Game &game)) {
    return mSyncTimer_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call 0x08991794 with the word at 0x08CF4390; v0 holds 0x08CF0000 at entry.
GT_FUNCTION(0x0899185Cu, mSyncTimer_fill_class, Word, (Game &game)) {
    return mSyncTimer_register_members(game, g_sync_timer_class);
}

} // namespace gt::game
