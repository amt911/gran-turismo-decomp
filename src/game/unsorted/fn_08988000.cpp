// Functions from 08988000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08988ED8u, mTextFace_the_class, Word, (Game &game)) {
    return g_text_face_class;
}

GT_FUNCTION(0x08988EE4u, mTextFace_holder_class, Word, (Game &game)) {
    return mTextFace_the_class(game);
}

GT_FUNCTION(0x08988EECu, mTextFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_text_face_class = result;
    return result;
}

GT_FUNCTION(0x08988F10u, mTextFace_forget_class, Word, (Game &game)) {
    g_text_face_class = 0u;
    return ((data_text_face_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08988F1Cu, func_08988F1C, Word, (Game &game, Ptr<Object_08969B48> self)) {
    return u8_at(game, self + 490u);
}

GT_FUNCTION(0x08988F24u, func_08988F24, Void, (Game &game, Ptr<Object_08969B48> self, u32 value)) {
    put8(game, self + 490u, value);
}

GT_FUNCTION(0x08988F2Cu, mTextFace_get_text_color, Word, (Game &, u32 self)) {
    return self + 256u;
}

GT_FUNCTION(0x08988F34u, mTextFace_get_shadow_distance, Float, (Game &game, Ptr<mTextFace> self)) {
    return self->shadow_distance;
}

GT_FUNCTION(0x08988F3Cu, mTextFace_set_shadow_distance, Void, (Game &game, Ptr<Object_08988F3C> self, float value)) {
    self->shadow_distance = std::bit_cast<u32>(value);
}

// mTextFace_draw_text(this, x): x's virtual +0x110 (x, +0x1E4), apply_object_draw_settings(this + 0xF0, x),
// lay_out_text_with_entry_value(x, this + 0x1F4), fetch_renderer_floats(this + 0xF0), then x's virtual +0x114.
GT_FUNCTION(0x08988F44u, mTextFace_draw_text, Word, (Game &game, Ptr<Object_08969B48> self, Ptr<Object_08809BB0_1> x)) {
    {
        GT_FRAME(0x10u);
        (void)call_slot(game, x, 0x110u, {x, self->f1E4});
        (void)apply_object_draw_settings(game, self + 0xF0u, x);
        (void)lay_out_text_with_entry_value(game, x, address_of(self->text));
        fetch_renderer_floats(game, self + 0xF0u);
    }
    low_word_before(game, x->method_table);
    const Ptr<Object_08988F44_answer> answer = x->method_table;
    low_word_before(game, answer);
    return call_address(game, answer->draw_callback, {x}).v0;
}

GT_FUNCTION(0x08988FBCu, mTextFace_call_member, Word, (Game &game, Ptr<Object_08969B48> self, Ptr<Object_08988FBC_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08988FBC_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_08988FBC_slot> slot = object->method_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// mToolTipFace_dispatch_value_to_members with other constants:
GT_FUNCTION(0x08988FF8u, mTextFace_dispatch_value_to_members, Word, (Game &game, Ptr<Object_08969B48> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    u32 accepted = 1u;
    if (dispatch_value_for_key(game, address_of(self->f38), first, second) == 0u &&
        dispatch_value_for_key(game, self + 0xF0u, first, second) == 0u) {
        accepted = 0u;
    }
    return accepted;
}

GT_FUNCTION(0x08989264u, mTextFace_copy_from, Void, (Game &game, Ptr<Object_08969B48> self, Ptr<Object_0896E9F4_1> source)) {
    // Assignment: the base part, a sub-object, the owned object's contents and two fields.
    GT_FRAME(0x10);
    mWidget_copy_from(game, pointer_cast<Object_08808D54>(self), source);
    if (source == 0) return;
    assign_style(game, self + 0xF0, address_of(source->style));
    const Ptr<Object_089CBF70> owned = self->name_string;
    if (owned == 0) gt_core_null_object_check(game);
    const Ptr<Object_08989264_table> table = owned->method_table;
    const u32 other = source->text;
    call_pointer(game, table->copy_method, {owned, other});
    const u32 flag = u8_at(game, source + 0x1E9);
    const u32 value = source->f1E4;
    put8(game, self + 0x1E9, flag);
    self->f1E4 = value;
}

GT_FUNCTION(0x089892ECu, set_mode_byte, Void, (Game &game, Ptr<Object_089892EC> self, u32 mode)) {
    const u32 old = self->f1E9;
    const u32 new_mode = mode & 0xFFu;
    if (old == new_mode) return;
    self->f1B4 = 1u;
    self->f1E9 = new_mode;
}

GT_FUNCTION(0x0898930Cu, func_0898930C, Void, (Game &game, Ptr<Object_089892EC> self)) {
    set_mode_byte(game, self, 1u);
}

GT_FUNCTION(0x08989314u, mTextFace_update_text_timers, Void, (Game &game, Ptr<Object_08969B48> self)) {
    // Advances the object's timers when it is active, otherwise only raises its pending flag.
    {
        GT_FRAME(0x10u);
        if (func_08988F1C(game, self) == 0u) {
            if ((self->f38.fAC & 4u) != 0u) put8(game, self + 0x1B4u, 1u);
            return;
        }
        func_08988F24(game, self, 0u);
        if (u8_at(game, self + 0x128u) == 0u && u8_at(game, self + 0x126u) != 0u) put(game, self + 0x1ECu, 0u);
        const u32 reset = u8_at(game, self + 0x1E9u);
        if (reset != 0u) {
            put(game, self + 0x1ECu, 0u);
            self->timer = 0.0f;
        }
    }
    const float elapsed = float_at(game, self + 0x1ECu);
    const float duration = self->timer;
    set_second_float_pair(game, pointer_cast<Object_08965BE0>(self), elapsed, duration);
}

GT_FUNCTION(0x089893DCu, get_text_page, Word, (Game &game, Ptr<Object_089893DC> self)) {
    const u32 member = self->text_page;
    {
        GT_FRAME(0x10u);
        if (member == 0u) gt_core_null_object_check(game);
    }
    return func_089CBF68(game, member);
}

GT_FUNCTION(0x08989414u, get_text_key, Word, (Game &game, Ptr<Object_08989414> self)) {
    const Ptr<Object_089CBF70> member = self->f1E0;
    {
        GT_FRAME(0x10u);
        if (member == 0u) gt_core_null_object_check(game);
    }
    return func_089CBF70(game, member);
}

GT_FUNCTION(0x0898944Cu, get_name_string, Void, (Game &game, u32 self, Ptr<Object_08969B48> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089CBF70> name = object->name_string;
    if (name == 0u) gt_core_null_object_check(game);
    make_string_locked(game, self, name);
}

// 0x089894E4 (holder = object, a1): the object at +0x1E0 is null-checked (assert 0x08CA39B4), then a tail call of
// 0x089CC7A8(object, a1).
GT_FUNCTION(0x089894E4u, reserve_text_capacity, Void, (Game &game, Ptr<Object_089894E4> holder, u32 argument_value)) {
    const Ptr<Object_089CC7A8> object = holder->text_object;
    {
        GT_FRAME(0x10u);
        if (object == 0u) gt_core_null_object_check(game);
    }
    reserve_capacity_locked(game, object, argument_value);
}

GT_FUNCTION(0x08989594u, func_08989594, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0898959Cu, func_0898959C, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x089895A4u, func_089895A4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x089895ACu, func_089895AC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x089895B4u, mTextFace_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089895B4_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mTextFace_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08989620u, mTextFace_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08989620_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mTextFace_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x089896CCu, mTextFace_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_7(game, out, &g_empty_holder);  // a holder that holds nothing
    mTextFace_take_or_empty(game, out, source);
}

// 0x089897D0: a temporary on the stack (0x089896CC fills it), its word must be non-null (0x08CA39F0 names it), the
// region at +0xF0 of it is reset (0x089833D0(object, 0, 0)) and the temporary is destroyed.
GT_FUNCTION(0x089897D0u, MTextFace_TransientReset, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mTextFace_holder_from(game, address_of(sp), source);
    const Ptr<Object_089897D0_object> object = sp;
    if (object == 0u) gt_core_null_object_check(game);
    store_queried_64_bit_value(game, address_of(object->fF0));
    return gt_core_holder_destroy(game, &sp);
}

GT_FUNCTION(0x089898DCu, mTextFace_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_7(game, self, &g_empty_holder);
    }
    return mTextFace_take_or_empty(game, self, argument_value);
}

// State-gated: mTextFace_destroy_tree_and_set_default_text (after mNode_destroy_tree_if_mode_one, state 1), mTextFace_reset_and_restore_text (after mWidget_destroy_tree_and_reset_value, state 2).
GT_FUNCTION(0x0898A188u, mTextFace_destroy_tree_and_set_default_text, Word, (Game &game, Ptr<Object_08969B48> self)) {
    {
        GT_FRAME(0x10u);
        (void)mNode_destroy_tree_if_mode_one(game, self);
    }
    const u32 value = u8_at(game, self + 0x1E8u);
    if (value == 1u) return set_text_from_chars(game, self, table_text_face_default_text);
    return 1u;
}

GT_FUNCTION(0x0898A1D4u, mTextFace_reset_and_restore_text, Word, (Game &game, Ptr<Object_08969B48> self)) {
    {
        GT_FRAME(0x10u);
        (void)mWidget_destroy_tree_and_reset_value(game, self);
    }
    const u32 value = u8_at(game, self + 0x1E8u);
    if (value == 2u) return set_text_from_chars(game, self, table_text_face_default_text);
    return 2u;
}

GT_FUNCTION(0x0898AA7Cu, func_0898AA7C, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76B1C;
    StringTree_erase_subtree(game, &g_empty_container_second, argument_value);
}

GT_FUNCTION(0x0898AACCu, clear_name_tree, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = func_08BF0630(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x0898AB10u, register_map_names, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_08BF0630(game);
    }
    register_map_names_on_self(game, object);
}

} // namespace gt::game
