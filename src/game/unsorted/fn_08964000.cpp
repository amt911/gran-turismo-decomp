// Functions from 08964000 on, in address order.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFB.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08964124u, set_default_parameters_on_request, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) return set_default_parameters(game, &g_tuning_parameters);
    return 0xFFFFu;
}

// func_089641DC(out, packed): the four bytes of `packed` as floats in [0, 1) (vuc2i into C000, vi2f 31), stored to out.
GT_FUNCTION(0x089641DCu, func_089641DC, Void, (Game &game, u32 destination, u32 packed_colour)) {
    vfpu::move_to(game.ctx, packed_colour, 0x01u);                  // mtv packed_colour, S010
    vfpu::unpack_ints(game.ctx, 0u, 0x00u, 0x01u, 1u);           // vuc2ifs.s C000, S010
    vfpu::int_to_float(game.ctx, 0x00u, 0x00u, 31u, 4u);         // vi2f.q C000, C000, 31
    vfpu::store_quad(game.rt, game.ctx, 0x00u, destination);
}

GT_FUNCTION(0x089641F4u, set_packed_colour, Word, (Game &game, u32 self, u32 packed_colour)) {
    GT_FRAME(0x10u);
    func_089641DC(game, self, packed_colour);
    return self;
}

GT_FUNCTION(0x0896421Cu, func_0896421C, Word, (Game &game, u32 self, u32 argument)) {
    return set_packed_colour(game, self, argument);
}

GT_FUNCTION(0x08964224u, func_08964224, Void, (Game &game, u32 self, u32 packed_colour)) {
    set_packed_colour(game, self, packed_colour);
}

GT_FUNCTION(0x0896428Cu, adhoc_init_1605C4_LoadKanjiFont, Void, (Game &)) {
}

GT_FUNCTION(0x08964294u, adhoc_init_1605C4_UnloadKanjiFont, Void, (Game &)) {
}

// access_global_float / access_global_float_2(this, mode, x): mode 0: adhoc_new_float_object(&local, the float at 0x08CDE764 / 0x08CDE760), the local assigned to
// this and released; mode 1: that float = the float virtual +0x54 of the object *x (gt_core_null_object_check(message) when null).
GT_FUNCTION(0x0896432Cu, access_global_float, Void, (Game &game, u32 self, u32 mode, Ptr<Object_0896432C_2> object_holder)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        (void)adhoc_new_float_object(game, frame.at(0u), g_default_width);
        {
            u32 source = frame.at(0u);
            if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
            (void)gt_core_holder_destroy(game, source);
        }
    } else if (mode == 1u) {
        const u32 object = object_holder->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        gt::bits(g_default_width) = std::bit_cast<u32>(call_slot(game, object, 84u, {object}).f0);
    }
}

GT_FUNCTION(0x089643BCu, access_global_float_2, Void, (Game &game, u32 self, u32 mode, Ptr<Object_089643BC_2> object_holder)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        (void)adhoc_new_float_object(game, frame.at(0u), g_default_height);
        {
            u32 source = frame.at(0u);
            if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
            (void)gt_core_holder_destroy(game, source);
        }
    } else if (mode == 1u) {
        const u32 object = object_holder->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        gt::bits(g_default_height) = std::bit_cast<u32>(call_slot(game, object, 84u, {object}).f0);
    }
}

// With value zero: 0x08A97A6C(slot), then 0x08A5BAD8(self, word(slot)) unless self is the slot, then 0x08A5B9EC(slot); slot = sp + 0. Otherwise nothing.
GT_FUNCTION(0x0896457Cu, assign_false_if_zero, Void, (Game &game, u32 self, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    if (value == 0u) {
        adhoc_new_bool_object(game, address_of(slot), value);
        if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
        gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08965418u, mWidgetEvent_the_class, Word, (Game &game)) {
    return g_08CF3A4C;
}

GT_FUNCTION(0x08965424u, mWidgetEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_08CF3A4C = result;
    return result;
}

GT_FUNCTION(0x08965448u, mWidgetEvent_forget_class, Word, (Game &game)) {
    g_08CF3A4C = 0u;
    return ((data_widget_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08965454u, mWidgetEvent_holder_class, Word, (Game &game)) {
    return mWidgetEvent_the_class(game);
}

// mWidgetEvent_find_candidate_answer_and_notify(this) -> r = find_first_candidate_answer(this, +0x1C), after the virtual +0x120 when r is 2.
GT_FUNCTION(0x089654E8u, mWidgetEvent_find_candidate_answer_and_notify, Word, (Game &game, Ptr<mWidgetEvent> self)) {
    GT_FRAME(0x10u);
    const u32 r = find_first_candidate_answer(game, self, self->f1C);
    if (r == 2u) (void)call_slot(game, self, 0x120u, {self});
    return r;
}

GT_FUNCTION(0x0896553Cu, func_0896553C, Word, (Game &)) {
    return 0u;
}

// func_088FBAEC with other constants:
GT_FUNCTION(0x08965544u, func_08965544, Word, (Game &game, Ptr<mWidgetEvent> self)) {
    const Ptr<Object_08965544_vtable> vtable = self->vtable;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08965558u, mWidgetEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_widget_event_class_record, text_08CA243C, 0x24u, 0x08965424u, 0x08965698u, 0x08965448u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089656A4u, mWidgetEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089656A4_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mWidgetEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08965710u, mWidgetEvent_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08965710_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mWidgetEvent_holder_class(game);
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

GT_FUNCTION(0x089657BCu, mWidgetEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089BA130(game, out, &g_empty_holder);  // a holder that holds nothing
    mWidgetEvent_take_or_empty(game, out, source);
}

// 0x089657FC: the 0x08CF6ED8 selection, then the assign tail.
GT_FUNCTION(0x089657FCu, mWidgetEvent_holder_from_2, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        func_089BA130(game, self, &g_empty_holder);
    }
    return mWidgetEvent_take_or_empty(game, self, handle);
}

GT_FUNCTION(0x0896583Cu, func_0896583C, Word, (Game &game, u32 target, u32 source)) {
    return func_089BA120(game, target, source);
}

GT_FUNCTION(0x08965844u, func_08965844, Word, (Game &game, u32 target, u32 source)) {
    return func_089BA120(game, target, source);
}

GT_FUNCTION(0x0896584Cu, func_0896584C, Word, (Game &game, u32 target, u32 source)) {
    return func_089BA130(game, target, source);
}

GT_FUNCTION(0x08965854u, func_08965854, Word, (Game &game, u32 target, u32 source)) {
    return func_089BA130(game, target, source);
}

// get_event_value with other constants:
GT_FUNCTION(0x0896585Cu, mWidgetEvent_widget, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    GT_LOCAL(u32, argument_value, 4u);
    GT_LOCAL(u32, slot, 8u);
    mWidgetEvent_holder_from(game, address_of(temporary), source);
    const u32 object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    argument_value = call_virtual(game, object, 0x118u, {object}).v0;
    Holder_copy_2(game, address_of(slot), address_of(argument_value));
    if (destination != address_of(slot)) gt_core_holder_reset(game, destination, slot);
    gt_core_holder_destroy(game, &slot);
    return gt_core_holder_destroy(game, &temporary);
}

// mWidgetEvent_get_unflagged_live_object(this) -> the live object at +0x20 (its +0x4 set) whose resolve_cached_live_target record lacks bit 9
// of +0x138; else 0.
GT_FUNCTION(0x089658F0u, mWidgetEvent_get_unflagged_live_object, Word, (Game &game, Ptr<mWidgetEvent> self)) {
    const Ptr<Object_089658F0_result> object = self->live_object;
    if (object == 0u || object->f4 == 0u) return 0u;
    u32 record;
    {
        GT_FRAME(0x10u);
        record = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(object));
    }
    if (record == 0u || (Ptr<Object_089658F0_record>(record)->f138 & 512u) != 0u) return 0u;
    const Ptr<Object_089658F0_result> again = self->live_object;
    if (again != 0u && again->f4 != 0u) return again;
    return 0u;
}

// mWidgetEvent_destroy_2(this): destructor — vtable, gt_core_object_release_weak(the object at +0x20) when set, then
// func_089BA380(this).
GT_FUNCTION(0x08965A3Cu, mWidgetEvent_destroy_2, Word, (Game &game, Ptr<Object_08965984> self)) {
    const u32 object = self->member;
    self->method_table = methods_of_mWidgetEvent;
    if (object != 0u) {
        GT_FRAME(0x10u);
        gt_core_object_release_weak(game, object);
    }
    return func_089BA380(game, pointer_cast<mNodeEvent>(self));
}

GT_FUNCTION(0x08965AC4u, mWidgetEvent_destroy_and_free, Void, (Game &game, Ptr<Object_08965984> self)) {
    {
        GT_FRAME(0x10u);
        const u32 member = self->member;
        self->method_table = methods_of_mWidgetEvent;
        if (member != 0u) gt_core_object_release_weak(game, member);
        func_089BA380(game, pointer_cast<mNodeEvent>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08965B18u, mWidget_the_class, Word, (Game &game)) {
    return g_08CF3A78;
}

GT_FUNCTION(0x08965B24u, get_named_value, Void, (Game &game, Ptr<Object_08965B24> self, u32, Ptr<Object_08808D54> argument_value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, text, 0u);
    Symbol_from_text(game, &text, text_08CA24B0);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(argument_value), self + 0x24u, address_of(text));
    Symbol_release(game, &text.symbol);
}

GT_FUNCTION(0x08965B94u, mWidget_holder_class, Word, (Game &game)) {
    return mWidget_the_class(game);
}

GT_FUNCTION(0x08965B9Cu, mWidget_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_08CF3A78 = result;
    return result;
}

GT_FUNCTION(0x08965BC0u, mWidget_forget_class, Word, (Game &game)) {
    g_08CF3A78 = 0u;
    return ((data_widget_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08965BCCu, func_08965BCC, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return self->prev_sibling;
}

GT_FUNCTION(0x08965BD4u, func_08965BD4, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return (self->state_flags >> 21) & 3u;
}

GT_FUNCTION(0x08965BE0u, func_08965BE0, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    return self->f4C;
}

GT_FUNCTION(0x08965BE8u, set_x, Void, (Game &game, Ptr<Object_08965BE8> object, float value)) {
    const float old_value = object->x;
    if (!(old_value == value)) {
        const u32 flags = object->flags | 4u;
        object->x = value;
        object->flags = flags;
    }
}

GT_FUNCTION(0x08965C14u, set_y, Void, (Game &game, Ptr<Object_08808D54> object, float value)) {
    const float old_value = float_of(object->rect.f4);
    if (!(old_value == value)) {
        const Ptr<Object_0896B0E4_result> flags = object->layout_flags | 4u;
        object->rect.f4 = std::bit_cast<u32>(value);
        object->layout_flags = flags;
    }
}

GT_FUNCTION(0x08965CE0u, func_08965CE0, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return self->parent;
}

// mWidget_get_pack_children(this) -> 1 when the virtual +0x194 holds and bit 1 of the flags at +0xE4 is set.
GT_FUNCTION(0x08965CE8u, mWidget_get_pack_children, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    u32 holds;
    {
        GT_FRAME(0x10u);
        holds = call_pointer(game, self->method_table->f194, {self}).v0;
    }
    return (holds != 0u && (self->pack_flags & 2u) != 0u) ? 1u : 0u;
}

// When `target` is 1 or more away from the float at `current`, that float moves by the difference times `rate` and the result is 0;
// otherwise it is set to `target` and the result is 1.
GT_FUNCTION(0x08965D34u, step_toward_target, Word, (Game &game, Ptr<float> current, float target, float rate)) {
    const float start = *current;
    const float difference = target - start;
    const float step = hot::psp_mul(difference, rate);
    if (difference <= -1.0f || 1.0f <= difference) {
        *current = start + step;
        return 0u;
    }
    *current = target;
    return 1u;
}

// func_08908EF0 with other constants:
GT_FUNCTION(0x08965D88u, func_08965D88, Void, (Game &game, Ptr<Object_08965D88> self, Ptr<Object_08808D54> a1)) {
    set_reference_and_cached_word(game, a1, address_of(self->f84));
}

GT_FUNCTION(0x08965D98u, func_08965D98, Word, (Game &game, Ptr<Object_08965D98> self)) {
    return self->f50;
}

// Calls a C++ member function pointer {this adjustment and virtual bit, target or slot} with one argument.
GT_FUNCTION(0x08965DA0u, mWidget_call_member, Word, (Game &game, u32 self, Ptr<Object_08965DA0_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08965DA0_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_08965DA0_slot> slot = object->slot_base + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Edits the 4-bit fields at bits 4-7 and 8-11 of the word at +0xE0 of a0 under the mask a1, by mode a2: 0 clears the mask's bits
// in both fields, 1 sets them in the low field and clears them in the high, 2 clears in the low and sets in the high, 3 sets in
// both. Other modes change nothing; v0 is 1 below 0 and 3 above 3, as the asm leaves it.
GT_FUNCTION(0x08965DF8u, edit_two_flag_fields, Void, (Game &game, Ptr<mWidget> object, u32 mask, s32 mode)) {
    if (mode < 0 || mode > 3) {
        return;
    }
    const auto field = [](u32 value, unsigned pos) { return (value >> pos) & 0xFu; };
    const auto with_field = [](u32 value, u32 bits, unsigned pos) { return (value & ~(0xFu << pos)) | ((bits & 0xFu) << pos); };
    const bool set_low = mode == 1 || mode == 3;
    const bool set_high = mode == 2 || mode == 3;
    u32 flags = object->fE0;
    const u32 low = field(flags, 4u);
    const u32 high = field(flags, 8u);
    flags = with_field(flags, set_low ? (low | mask) : (low & ~mask), 4u);
    flags = with_field(flags, set_high ? (high | mask) : (high & ~mask), 8u);
    object->fE0 = flags;
}

// 0x08965ED4 (a0 = object, a1 = selector): the nine-entry table at 0x08C8B5E0 writes three floats at +0xD4, +0xD8 and
// +0xDC of the object (selector 3 uses the out-of-range default). Only one selector's path stores the fields in a
// different order; the values are 45.0, 22.5, 0.5, 1.0, -45.0 and -22.5, and a selector of 9 or more takes the default
// (-22.5, 1.0, 1.0). v0 keeps the table entry address (+4*selector, 0 out of range).
GT_FUNCTION(0x08965ED4u, set_three_floats_by_selector, Word, (Game &game, Ptr<mWidget> object, u32 selector)) {
    if (selector >= 9u) {
        object->cursor_angle = -22.5f;
        object->cursor_align_y = 1.0f;
        object->cursor_align_x = 1.0f;
        return 0u;
    }
    switch (selector) {
    case 0u:
        object->cursor_angle = 45.0f;
        object->cursor_align_y = 0.5f;
        object->cursor_align_x = 0.0f;
        break;
    case 1u:
        object->cursor_angle = 22.5f;
        object->cursor_align_y = 1.0f;
        object->cursor_align_x = 0.0f;
        break;
    case 2u:
        object->cursor_align_x = 0.5f;
        object->cursor_align_y = 1.0f;
        object->cursor_angle = 0.0f;
        break;
    case 4u:
        object->cursor_angle = -45.0f;
        object->cursor_align_x = 1.0f;
        object->cursor_align_y = 0.5f;
        break;
    case 5u:
        object->cursor_angle = -45.0f;
        object->cursor_align_x = 1.0f;
        object->cursor_align_y = 0.0f;
        break;
    case 6u:
        object->cursor_angle = 45.0f;
        object->cursor_align_x = 0.5f;
        object->cursor_align_y = 0.0f;
        break;
    case 7u:
        object->cursor_angle = 45.0f;
        object->cursor_align_x = 0.0f;
        object->cursor_align_y = 0.0f;
        break;
    case 8u:
        object->cursor_angle = -22.5f;
        object->cursor_align_y = 0.5f;
        object->cursor_align_x = 0.5f;
        break;
    default:  // 3 and the table's own out-of-range entry
        object->cursor_angle = -22.5f;
        object->cursor_align_y = 1.0f;
        object->cursor_align_x = 1.0f;
        break;
    }
    return methods_08C8B5E0 + 4u * selector;
}

// func_08966040(this, mode): bits 21-22 of the flags at +0xE0 (the field func_08965BD4 reads).
GT_FUNCTION(0x08966040u, func_08966040, Void, (Game &game, Ptr<Object_08966040> self, u32 mode)) {
    const u32 flags = (self->flags & ~0x00600000u) | ((mode & 3u) << 21);
    self->flags = flags;
}

GT_FUNCTION(0x08966050u, set_flag_bit_three, Word, (Game &game, Ptr<Object_08808D54> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    const u32 state = self->state_flags;
    const u32 value = (flag == 0u ? 0u : 8u) | (state & 7u);
    self->state_flags = (state & ~0xFu) | (value & 0xFu);
    return value;
}

GT_FUNCTION(0x08966074u, set_flag_bit_two, Word, (Game &game, Ptr<Object_08808D54> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    const u32 state = self->state_flags;
    const u32 value = (flag == 0u ? 0u : 4u) | (state & 0xBu);
    self->state_flags = (state & ~0xFu) | (value & 0xFu);
    return value;
}

GT_FUNCTION(0x08966098u, func_08966098, Void, (Game &)) {
}

GT_FUNCTION(0x089660B0u, func_089660B0, Void, (Game &)) {
}

GT_FUNCTION(0x089660B8u, func_089660B8, Void, (Game &)) {
}

GT_FUNCTION(0x089660D0u, func_089660D0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x089660D8u, func_089660D8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x089660E0u, func_089660E0, Void, (Game &)) {
}

// mWidget_get_insensitive(this) -> bit 3 of the flags at +0xE0.
GT_FUNCTION(0x089660E8u, mWidget_get_insensitive, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return (self->state_flags >> 3) & 1u;
}

// is_owner_flagged_or_unset(this) -> 1 when the owner func_089BD5D4 gives has bit 6 of +0x138, else whether
// mWidget_get_insensitive(this) is 0.
GT_FUNCTION(0x089660F4u, is_owner_flagged_or_unset, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089660F4_owner> owner = func_089BD5D4(game, self);
    u32 result;
    if (owner != 0u && (owner->flags & 64u) != 0u) result = 1u;
    else if (owner != 0u) result = mWidget_get_insensitive(game, self) != 0u ? 0u : 1u;
    else result = (mWidget_get_insensitive(game, self) ^ 1u) & 0xFFu;
    return result;
}

// mScaleBar_get_horizontal with other constants:
GT_FUNCTION(0x0896615Cu, mWidget_get_active, Word, (Game &game, Ptr<mWidget> self)) {
    return self->fE0 & 1u;
}

// mWidget_get_packable(this) -> bit 0 of the flags at +0xE4; func_08965BD4(this) -> bits 21-22 of +0xE0.
GT_FUNCTION(0x08966168u, mWidget_get_packable, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    return self->pack_flags & 1u;
}

GT_FUNCTION(0x089661B8u, mWidget_set_pack_alignment_y, Word, (Game &game, Ptr<Object_08808D54> self, float x)) {
    u32 result = 0u;
    u32 answer = 0u;
    {
        GT_FRAME(0x20u);
        answer = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self)); result = answer;
    }
    if (answer == 0u) return result;
    const Ptr<Object_0896B0E4_result> inner = self->pack_options;
    put(game, inner + 0x24u, std::bit_cast<u32>(x));
    const Ptr<Object_0896B0E4_result> answer_2 = self->layout_flags | 4u;
    result = answer_2;
    self->layout_flags = answer_2;
    return result;
}

// Guarded float setters on the object at +0x80: mWidget_set_pack_alignment_x (+0x20), mWidget_set_pack_alignment_y (+0x24).
GT_FUNCTION(0x08966204u, mWidget_set_pack_alignment_x, Word, (Game &game, Ptr<Object_08808D54> self, float x)) {
    u32 result = 0u;
    u32 answer = 0u;
    {
        GT_FRAME(0x20u);
        answer = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self)); result = answer;
    }
    if (answer == 0u) return result;
    const Ptr<Object_0896B0E4_result> inner = self->pack_options;
    put(game, inner + 0x20u, std::bit_cast<u32>(x));
    const Ptr<Object_0896B0E4_result> answer_2 = self->layout_flags | 4u;
    result = answer_2;
    self->layout_flags = answer_2;
    return result;
}

// mWidget_set_pack_fill_y(this, on): when allowed, bits 7 and 9 of the +0x80 object's flags (+0x30) set, or bit 9
// cleared; marks +0xE4.
GT_FUNCTION(0x089662F8u, mWidget_set_pack_fill_y, Word, (Game &game, Ptr<Object_08808D54> self, u32 on_word)) {
    u32 result = 0u;
    u32 answer = 0u;
    const u32 on = on_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        answer = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self)); result = answer;
    }
    if (answer == 0u) return result;
    const Ptr<Object_0896B0E4_result> object = self->pack_options;
    if (on != 0u) {
        object->flags |= 128u;
        const Ptr<Object_0896B0E4_result> again = self->pack_options;
        again->flags |= 512u;
    } else {
        object->flags &= ~0x200u;
    }
    const Ptr<Object_0896B0E4_result> answer_2 = self->layout_flags | 4u;
    result = answer_2;
    self->layout_flags = answer_2;
    return result;
}

GT_FUNCTION(0x08966370u, mWidget_get_pack_fill_y, Word, (Game &game, Ptr<Object_08808D54> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08808D54> self = value;
        u32 result = 1u;
        if (mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self)) == 0u) result = 0u;
        else if ((self->pack_options->flags & 0x280u) != 0x280u) result = 0u;
        return result;
    }
}

GT_FUNCTION(0x08966434u, mWidget_get_pack_fill_x, Word, (Game &game, Ptr<Object_08808D54> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08808D54> self = value;
        u32 result = 1u;
        if (mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self)) == 0u) result = 0u;
        else if ((self->pack_options->flags & 0x140u) != 0x140u) result = 0u;
        return result;
    }
}

// mWidget_set_pack_allocate_y(this, on): when mWidget_get_packing allows, bit 1 of the transform block's +0x30 follows on (marking
// +0xE4 bit 2 when it changes).
GT_FUNCTION(0x08966818u, mWidget_set_pack_allocate_y, Void, (Game &game, Ptr<Object_08808D54> self, u32 on_word)) {
    const u32 on = on_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        const u32 answer = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self));
        if (answer == 0u) return;
    }
    const Ptr<Object_0896B0E4_result> block = self->pack_options;
    const u32 flags = block->flags;
    if (on == ((flags >> 1) & 1u)) return;
    block->flags = (flags & ~2u) | ((on & 1u) << 1);
    self->layout_flags = self->layout_flags | 4u;
}

// mWidget_set_pack_allocate_x(this, flag): when mWidget_get_packing(this) allows, bit 0 of the word +0x30 of the object +0x80 takes the
// byte flag (compared whole with the old bit) and, if it changed, bit 2 of +0xE4 is set.
GT_FUNCTION(0x08966878u, mWidget_set_pack_allocate_x, Void, (Game &game, Ptr<mImageFace> self, u32 enabled)) {
    const u32 flag = enabled & 255u;
    GT_FRAME(0x10u);
    if (mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self)) == 0u) return;
    const Ptr<Object_08966878_object> object = self->widget_object;
    const u32 old = object->x;
    if (flag == (old & 1u)) return;
    object->x = (old & ~1u) | (flag & 1u);
    self->pack_flags |= 4u;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// set_third_float_pair(this, f12, f13): when mWidget_get_packing(this) answers non-zero, the object this[0x80] gets the float f12 at +0x10 and f13 at +0x14, each clamped: a value that is not >= 0 (a negative or a NaN) is stored as 0.0.
// v0 = this[0x80] as the last load leaves it (0 when mWidget_get_packing answered 0), f0 = 0.0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): mWidget_get_packing always answers non-zero (the early exit with v0 = 0 is not taken) and both floats are always >= 0 (the clamp to 0.0 for a negative or NaN value is not taken).
GT_FUNCTION(0x08966BF0u, set_third_float_pair, Void, (Game &game, Ptr<Object_08808D54> self, float first, float second)) {
    GT_FRAME(0x20u);
    if (mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self)) == 0u) return;
    const Ptr<Object_08966BF0_answer> answer = pointer_cast<Object_08966BF0_answer>(self->pack_options);
    answer->f10 = 0.0f <= first ? first : 0.0f;
    const Ptr<Object_08966BF0_answer> answer_2 = pointer_cast<Object_08966BF0_answer>(self->pack_options);
    answer_2->f14 = 0.0f <= second ? second : 0.0f;
}

// get_third_float_pair(this, out0, out1) (32 instructions): when mWidget_get_packing(this, out0, out1) answers non-zero, each non-null out gets a float of the object at this[0x80]: out0 the one at
// +0x10, out1 the one at +0x14; when it answers 0 each non-null out gets 0. v0 = this[0x80] if an out was written on the non-zero path (it is reloaded for each), else the answer.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the zero answer (the `beqz` lands on `bnel s0, zero`, whose delay slot stores 0
// to *s0 when it is taken; the same for s1), a null out0 and a null out1 on the non-zero path (the `beqz` lands on the next test / the epilogue).
GT_FUNCTION(0x08966C70u, get_third_float_pair, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08966C70_1> out0, Ptr<Object_08966C70_2> out1)) {
    GT_FRAME(0x10u);
    const u32 answer = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self));
    if (answer == 0u) {
        if (out0 != 0u) out0->f0 = 0u;
        if (out1 != 0u) out1->f0 = 0u;
        return;
    }
    if (out0 != 0u) {
        const Ptr<Object_0896B0E4_result> object = self->pack_options;
        out0->f0 = object->third_pair_first;
    }
    if (out1 != 0u) {
        const Ptr<Object_0896B0E4_result> object = self->pack_options;
        out1->f0 = object->third_pair_second;
    }
}

// set_second_float_pair(this, x, y): when mWidget_get_packing allows, the transform block's +0x8 / +0xC = x / y (floored at
// 0), marking +0xE4 bit 2 dirty for each that changed.
GT_FUNCTION(0x08966CF0u, set_second_float_pair, Void, (Game &game, Ptr<Object_08965BE0> self, float x, float y)) {
    {
        GT_FRAME(0x20u);
        if (mWidget_get_packing(game, self) == 0u) return;
    }
    if (x < 0.0f) x = 0.0f;
    if (y < 0.0f) y = 0.0f;
    Ptr<Object_08966CF0_block> block = self->packing;
    if (!(x == block->f8)) {
        block->f8 = x;
        self->pack_flags |= 4u;
        block = self->packing;
    }
    if (!(y == block->y)) {
        block->y = y;
        self->pack_flags |= 4u;
    }
}

// get_second_float_pair(this, float *a, float *b) -> the floats +0x8 / +0xC of +0x80 when mWidget_get_packing allows,
// else 0.
GT_FUNCTION(0x08966DA4u, get_second_float_pair, Void, (Game &game, Ptr<Object_08966DA4> self, Ptr<Object_08966DA4_1> a, Ptr<Object_08966DA4_2> b)) {
    u32 allowed;
    {
        GT_FRAME(0x10u);
        allowed = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self));
    }
    if (allowed != 0u) {
        if (a != 0u) a->f0 = self->f80->f8;
        if (b != 0u) b->f0 = self->f80->fC;
    } else {
        if (a != 0u) a->f0 = 0u;
        if (b != 0u) b->f0 = 0u;
    }
}

GT_FUNCTION(0x08966ED0u, mWidget_get_pack_pad_left, Word, (Game &game, Ptr<Object_08965BE0> object)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08965BE0> self = object;
        s32 value = 0;
        if (mWidget_get_packing(game, self) != 0u) value = static_cast<s16>(self->packing->f28);
        return static_cast<u32>(value);
    }
}

GT_FUNCTION(0x08966F08u, mWidget_get_pack_pad_right, Word, (Game &game, Ptr<Object_08965BE0> object)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08965BE0> self = object;
        s32 value = 0;
        if (mWidget_get_packing(game, self) != 0u) value = static_cast<s16>(self->packing->f2A);
        return static_cast<u32>(value);
    }
}

GT_FUNCTION(0x08966F40u, mWidget_get_pack_pad_top, Word, (Game &game, Ptr<Object_08965BE0> object)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08965BE0> self = object;
        s32 value = 0;
        if (mWidget_get_packing(game, self) != 0u) value = static_cast<s16>(self->packing->f2C);
        return static_cast<u32>(value);
    }
}

GT_FUNCTION(0x08966F78u, mWidget_get_pack_pad_bottom, Word, (Game &game, Ptr<Object_08965BE0> object)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08965BE0> self = object;
        s32 value = 0;
        if (mWidget_get_packing(game, self) != 0u) value = static_cast<s16>(self->packing->f2E);
        return static_cast<u32>(value);
    }
}

GT_FUNCTION(0x08966FB0u, mWidget_get_pack_allocate_x, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 has;
    {
        GT_FRAME(0x10u);
        has = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self));
    }
    u32 result = 1u;
    if (has != 0u) result = (self->pack_options->flags >> 0u) & 1u;
    return result;
}

GT_FUNCTION(0x08966FECu, mWidget_get_pack_allocate_y, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 has;
    {
        GT_FRAME(0x10u);
        has = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self));
    }
    u32 result = 1u;
    if (has != 0u) result = (self->pack_options->flags >> 1u) & 1u;
    return result;
}

GT_FUNCTION(0x08967028u, mWidget_get_pack_allocate_w, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 has;
    {
        GT_FRAME(0x10u);
        has = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self));
    }
    u32 result = 1u;
    if (has != 0u) result = (self->pack_options->flags >> 2u) & 1u;
    return result;
}

GT_FUNCTION(0x08967064u, mWidget_get_pack_allocate_h, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 has;
    {
        GT_FRAME(0x10u);
        has = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self));
    }
    u32 result = 1u;
    if (has != 0u) result = (self->pack_options->flags >> 3u) & 1u;
    return result;
}

GT_FUNCTION(0x089670A0u, mWidget_get_pack_side, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 has;
    {
        GT_FRAME(0x10u);
        has = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self));
    }
    u32 result = 0u;
    if (has != 0u) result = (self->pack_options->flags >> 4u) & 3u;
    return result;
}

GT_FUNCTION(0x089670DCu, mWidget_get_pack_expand_x, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x10u);
    return mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self)) != 0u && (self->pack_options->flags & 64u) != 0u ? 1u : 0u;
}

// mWidget_get_pack_expand_y / mWidget_get_pack_expand_x(this) -> whether mWidget_get_packing allows and the transform block's +0x30 has bit 7
// / bit 6.
GT_FUNCTION(0x08967124u, mWidget_get_pack_expand_y, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x10u);
    return mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self)) != 0u && (self->pack_options->flags & 128u) != 0u ? 1u : 0u;
}

// Returns 0.5f. When the call at 08966174 returns non-zero, returns the float at +0x20 of the object pointed to by +0x80 of self.
GT_FUNCTION(0x089671FCu, mWidget_get_pack_alignment_x, Float, (Game &game, Ptr<Object_08965BE0> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08966CF0_block> answer = mWidget_get_packing(game, self);
    Ptr<Object_08966CF0_block> result = answer;
    float value = 0.5f;
    if (result != 0u) {
        result = self->packing;
        value = result->pack_alignment_x;
    }
    return value;
}

// Returns 0.5f. When the call at 08966174 returns non-zero, returns the float at +0x24 of the object pointed to by +0x80 of self.
GT_FUNCTION(0x08967234u, mWidget_get_pack_alignment_y, Float, (Game &game, Ptr<Object_08965BE0> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08966CF0_block> answer = mWidget_get_packing(game, self);
    Ptr<Object_08966CF0_block> result = answer;
    float value = 0.5f;
    if (result != 0u) {
        result = self->packing;
        value = result->pack_alignment_y;
    }
    return value;
}

// Two optional outputs: get_start_flags (bytes from mWidget_get_pack_expand_x / mWidget_get_pack_expand_y), get_two_optional_values (floats
// from mWidget_get_pack_alignment_x / mWidget_get_pack_alignment_y), get_end_flags (bytes from mWidget_get_pack_fill_x / mWidget_get_pack_fill_y).
GT_FUNCTION(0x0896726Cu, get_start_flags, Void, (Game &game, Ptr<Object_08808D54> self, u32 out1, u32 out2)) {
    GT_FRAME(0x10u);
    for (const auto [out, getter] : {std::pair{out1, 0x089670DCu}, std::pair{out2, 0x08967124u}}) {
        if (out == 0u) continue;
        const GuestResult result = call_address(game, getter, {self});
        if (false) put(game, out, std::bit_cast<u32>(result.f0));
        else put8(game, out, static_cast<u8>(result.v0));
    }
}

GT_FUNCTION(0x089672C8u, get_end_flags, Void, (Game &game, Ptr<Object_08808D54> self, u32 out1, u32 out2)) {
    GT_FRAME(0x10u);
    for (const auto [out, getter] : {std::pair{out1, 0x08966434u}, std::pair{out2, 0x08966370u}}) {
        if (out == 0u) continue;
        const GuestResult result = call_address(game, getter, {self});
        if (false) put(game, out, std::bit_cast<u32>(result.f0));
        else put8(game, out, static_cast<u8>(result.v0));
    }
}

// Two byte results of 0896716C and 089671B4 (the first called with a0, the second with a0 again), each stored
// through its out pointer when that pointer is not null.
GT_FUNCTION(0x08967324u, get_flag_bits_ten_eleven, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<u8> first_out, Ptr<u8> second_out)) {
    GT_FRAME(0x10u);
    if (first_out != 0u) {
        *first_out = static_cast<u8>(mWidget_get_pack_shrink_x(game, self));
    }
    if (second_out != 0u) {
        *second_out = static_cast<u8>(mWidget_get_pack_shrink_y(game, self));
    }
}

GT_FUNCTION(0x08967380u, get_two_optional_values, Void, (Game &game, Ptr<Object_08808D54> self, u32 out1, u32 out2)) {
    GT_FRAME(0x10u);
    for (const auto [out, getter] : {std::pair{out1, 0x089671FCu}, std::pair{out2, 0x08967234u}}) {
        if (out == 0u) continue;
        const GuestResult result = call_address(game, getter, {self});
        if (true) put(game, out, std::bit_cast<u32>(result.f0));
        else put8(game, out, static_cast<u8>(result.v0));
    }
}

// func_089673DC(this) -> bit 2 of the flags at +0xE4, which it clears.
GT_FUNCTION(0x089673DCu, func_089673DC, Word, (Game &game, Ptr<Object_08808D54> self)) {
    const Ptr<Object_0896B0E4_result> flags = self->layout_flags;
    self->layout_flags = flags & ~0x4u;
    return (flags >> 2) & 1u;
}

// func_089673F4(this) -> bit 4 of the flags at +0xE4, which it clears.
GT_FUNCTION(0x089673F4u, func_089673F4, Word, (Game &game, Ptr<Object_089673F4> self)) {
    const u32 flags = self->flags;
    self->flags = flags & ~0x10u;
    return (flags >> 4) & 1u;
}

// True when mask selects any of bits 4..7 at +0xE0.
GT_FUNCTION(0x0896740Cu, func_0896740C, Word, (Game &game, Ptr<Object_0896740C> self, u32 mask)) {
    const u32 field = (self->fE0 >> 4u) & 0xFu;
    return (field & mask) != 0u ? 1u : 0u;
}

// Sets or clears bits of the 4-bit field at bit 4 of +0xE0.
GT_FUNCTION(0x08967420u, change_second_nibble_bits, Word, (Game &game, Ptr<Object_08967420> self, u32 bits, u32 enable)) {
    const bool set = (enable & 0xFFu) != 0u;
    const u32 flags = self->flags;
    u32 field = (flags >> 4) & 0xFu;
    field = set ? (field | bits) : (field & ~bits);
    const u32 result = (flags & ~(0xFu << 4)) | ((field & 0xFu) << 4);
    self->flags = result;
    return result;
}

// True when mask selects any of bits 8..11 at +0xE0.
GT_FUNCTION(0x0896745Cu, func_0896745C, Word, (Game &game, Ptr<Object_0896745C> self, u32 mask)) {
    const u32 field = (self->fE0 >> 8u) & 0xFu;
    return (field & mask) != 0u ? 1u : 0u;
}

// Sets or clears bits of the 4-bit field at bit 8 of +0xE0.
GT_FUNCTION(0x08967470u, change_third_nibble_bits, Word, (Game &game, Ptr<Object_08967470> self, u32 bits, u32 enable)) {
    const bool set = (enable & 0xFFu) != 0u;
    const u32 flags = self->fE0;
    u32 field = (flags >> 8) & 0xFu;
    field = set ? (field | bits) : (field & ~bits);
    const u32 result = (flags & ~(0xFu << 8)) | ((field & 0xFu) << 8);
    self->fE0 = result;
    return result;
}

GT_FUNCTION(0x089674ACu, func_089674AC, Float, (Game &)) {
    return 1.0f;
}

// Virtual call through slot +0x1AC.
GT_FUNCTION(0x089674BCu, func_089674BC, Word, (Game &game, Ptr<Object_089674BC> self)) {
    const Ptr<Object_089674BC_vtable> vtable = self->method_table;
    const u32 method = vtable->method;
    low_word_before(game, vtable);
    return call_address(game, method, {self}).v0;
}

GT_FUNCTION(0x089674D0u, func_089674D0, Void, (Game &)) {
}

GT_FUNCTION(0x089674E8u, func_089674E8, Void, (Game &)) {
}

GT_FUNCTION(0x089674F0u, mWidget_get_center, Word, (Game &, u32 self)) {
    return self + 164u;
}

GT_FUNCTION(0x089674F8u, mWidget_get_skew, Word, (Game &, u32 self)) {
    return self + 172u;
}

GT_FUNCTION(0x08967500u, mWidget_get_scale, Word, (Game &, u32 self)) {
    return self + 180u;
}

GT_FUNCTION(0x08967508u, mWidget_get_rotate, Float, (Game &game, Ptr<Object_08967508> self)) {
    return self->rotate;
}

GT_FUNCTION(0x08967510u, mWidget_set_rotate, Word, (Game &game, Ptr<mWidget> self, float value)) {
    const u32 flags = self->fE0 | 0x100000u;
    self->rotate = std::bit_cast<u32>(value);
    self->fE0 = flags;
    return flags;
}

GT_FUNCTION(0x08967528u, mWidget_get_translate, Word, (Game &, u32 self)) {
    return self + 188u;
}

GT_FUNCTION(0x08967530u, mWidget_get_opacity, Float, (Game &game, Ptr<Object_08808D54> self)) {
    return self->opacity;
}

// mWidget_set_opacity(this, x): stores x clamped to [0, 1] (NaN kept) at +0xC8.
GT_FUNCTION(0x08967538u, mWidget_set_opacity, Void, (Game &game, Ptr<Object_08808D54> self, float x)) {
    if (x < 0.0f) x = 0.0f;
    else if (1.0f < x) x = 1.0f;
    self->opacity = x;
}

// func_088CE190 with other constants:
GT_FUNCTION(0x08967574u, mWidget_get_time_out, Float, (Game &game, Ptr<Object_08967574> self)) {
    const Ptr<Object_08967574_object> object = self->fD0;
    float value = 0.0f;
    if (object != 0u) value = object->time_out;
    return value;
}

// Stores the float argument in the child at +0xD0, if there is one.
GT_FUNCTION(0x0896758Cu, mWidget_set_time_out, Word, (Game &game, Ptr<Object_0896758C> self, float value)) {
    const Ptr<Object_0896758C_result> child = self->fD0;
    if (child != 0u) child->time_out = value;
    return child;
}

// mWidget_clear_node_and_member(this): mNode_clear_and_detach_object(this), then func_089B8BA0(this + 0x84).
GT_FUNCTION(0x089675A0u, mWidget_clear_node_and_member, Word, (Game &game, Ptr<Object_089675A0> self)) {
    {
        GT_FRAME(0x10u);
        (void)mNode_clear_and_detach_object(game, self);
    }
    return func_089B8BA0(game, self + 0x84u);
}

} // namespace gt::game
