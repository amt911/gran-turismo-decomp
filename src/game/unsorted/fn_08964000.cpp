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
    if (initialise == 1u && priority == 0xFFFFu) return set_default_parameters(game, &g_08CF3668);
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
        (void)adhoc_new_float_object(game, frame.at(0u), g_08CDE764);
        {
            u32 source = frame.at(0u);
            if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
            (void)gt_core_holder_destroy(game, source);
        }
    } else if (mode == 1u) {
        const u32 object = object_holder->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        gt::bits(g_08CDE764) = std::bit_cast<u32>(call_slot(game, object, 84u, {object}).f0);
    }
}

GT_FUNCTION(0x089643BCu, access_global_float_2, Void, (Game &game, u32 self, u32 mode, Ptr<Object_089643BC_2> object_holder)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        (void)adhoc_new_float_object(game, frame.at(0u), g_08CDE760);
        {
            u32 source = frame.at(0u);
            if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
            (void)gt_core_holder_destroy(game, source);
        }
    } else if (mode == 1u) {
        const u32 object = object_holder->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        gt::bits(g_08CDE760) = std::bit_cast<u32>(call_slot(game, object, 84u, {object}).f0);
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
    return ((data_08CFBA4C) & 0xFFFF0000u);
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
GT_FUNCTION(0x08965544u, func_08965544, Word, (Game &game, Ptr<Object_08965544> self)) {
    const Ptr<Object_08965544_vtable> vtable = self->f0;
    const u32 method = vtable->f118;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08965558u, mWidgetEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_08CF3A38, text_08CA243C, 0x24u, 0x08965424u, 0x08965698u, 0x08965448u);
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
    func_089BA130(game, out, &g_08CF6ED8);  // a holder that holds nothing
    mWidgetEvent_take_or_empty(game, out, source);
}

// 0x089657FC: the 0x08CF6ED8 selection, then the assign tail.
GT_FUNCTION(0x089657FCu, mWidgetEvent_holder_from_2, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        func_089BA130(game, self, &g_08CF6ED8);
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
GT_FUNCTION(0x089658F0u, mWidgetEvent_get_unflagged_live_object, Word, (Game &game, Ptr<Object_089658F0> self)) {
    const Ptr<Object_089658F0_result> object = self->f20;
    if (object == 0u || object->f4 == 0u) return 0u;
    u32 record;
    {
        GT_FRAME(0x10u);
        record = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(object));
    }
    if (record == 0u || (Ptr<Object_089658F0_record>(record)->f138 & 512u) != 0u) return 0u;
    const Ptr<Object_089658F0_result> again = self->f20;
    if (again != 0u && again->f4 != 0u) return again;
    return 0u;
}

// mWidgetEvent_destroy_2(this): destructor — vtable, gt_core_object_release_weak(the object at +0x20) when set, then
// func_089BA380(this).
GT_FUNCTION(0x08965A3Cu, mWidgetEvent_destroy_2, Word, (Game &game, Ptr<Object_08965984> self)) {
    const u32 object = self->f20;
    self->f0 = methods_08CC6970;
    if (object != 0u) {
        GT_FRAME(0x10u);
        gt_core_object_release_weak(game, object);
    }
    return func_089BA380(game, pointer_cast<mNodeEvent>(self));
}

GT_FUNCTION(0x08965AC4u, mWidgetEvent_destroy_and_free, Void, (Game &game, Ptr<Object_08965984> self)) {
    {
        GT_FRAME(0x10u);
        const u32 member = self->f20;
        self->f0 = methods_08CC6970;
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
    func_08A7BFD0(game, pointer_cast<Object_08A7BFD0>(argument_value), self + 0x24u, address_of(text));
    Symbol_release(game, &text.f0);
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
    return ((data_08CFBA78) & 0xFFFF0000u);
}

GT_FUNCTION(0x08965BCCu, func_08965BCC, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return self->f50;
}

GT_FUNCTION(0x08965BD4u, func_08965BD4, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return (self->fE0 >> 21) & 3u;
}

GT_FUNCTION(0x08965BE0u, func_08965BE0, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    return self->f4C;
}

GT_FUNCTION(0x08965BE8u, set_x, Void, (Game &game, Ptr<Object_08965BE8> object, float value)) {
    const float old_value = object->f70;
    if (!(old_value == value)) {
        const u32 flags = object->fE4 | 4u;
        object->f70 = value;
        object->fE4 = flags;
    }
}

GT_FUNCTION(0x08965C14u, set_y, Void, (Game &game, Ptr<Object_08808D54> object, float value)) {
    const float old_value = float_of(object->f70.f4);
    if (!(old_value == value)) {
        const Ptr<Object_0896B0E4_result> flags = object->fE4 | 4u;
        object->f70.f4 = std::bit_cast<u32>(value);
        object->fE4 = flags;
    }
}

GT_FUNCTION(0x08965CE0u, func_08965CE0, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return self->f4C;
}

// Class_08C8B5E0_is_check_passed_and_flagged(this) -> 1 when the virtual +0x194 holds and bit 1 of the flags at +0xE4 is set.
GT_FUNCTION(0x08965CE8u, Class_08C8B5E0_is_check_passed_and_flagged, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    u32 holds;
    {
        GT_FRAME(0x10u);
        holds = call_pointer(game, self->f0->f194, {self}).v0;
    }
    return (holds != 0u && (self->fE4 & 2u) != 0u) ? 1u : 0u;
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
        const u32 offset = pointer->f4;
        const Ptr<Object_08965DA0_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Edits the 4-bit fields at bits 4-7 and 8-11 of the word at +0xE0 of a0 under the mask a1, by mode a2: 0 clears the mask's bits
// in both fields, 1 sets them in the low field and clears them in the high, 2 clears in the low and sets in the high, 3 sets in
// both. Other modes change nothing; v0 is 1 below 0 and 3 above 3, as the asm leaves it.
GT_FUNCTION(0x08965DF8u, edit_two_flag_fields, Void, (Game &game, Ptr<Object_08965DF8> object, u32 mask, s32 mode)) {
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
GT_FUNCTION(0x08965ED4u, set_three_floats_by_selector, Word, (Game &game, Ptr<Object_08965ED4> object, u32 selector)) {
    if (selector >= 9u) {
        object->fDC = -22.5f;
        object->fD8 = 1.0f;
        object->fD4 = 1.0f;
        return 0u;
    }
    switch (selector) {
    case 0u:
        object->fDC = 45.0f;
        object->fD8 = 0.5f;
        object->fD4 = 0.0f;
        break;
    case 1u:
        object->fDC = 22.5f;
        object->fD8 = 1.0f;
        object->fD4 = 0.0f;
        break;
    case 2u:
        object->fD4 = 0.5f;
        object->fD8 = 1.0f;
        object->fDC = 0.0f;
        break;
    case 4u:
        object->fDC = -45.0f;
        object->fD4 = 1.0f;
        object->fD8 = 0.5f;
        break;
    case 5u:
        object->fDC = -45.0f;
        object->fD4 = 1.0f;
        object->fD8 = 0.0f;
        break;
    case 6u:
        object->fDC = 45.0f;
        object->fD4 = 0.5f;
        object->fD8 = 0.0f;
        break;
    case 7u:
        object->fDC = 45.0f;
        object->fD4 = 0.0f;
        object->fD8 = 0.0f;
        break;
    case 8u:
        object->fDC = -22.5f;
        object->fD8 = 0.5f;
        object->fD4 = 0.5f;
        break;
    default:  // 3 and the table's own out-of-range entry
        object->fDC = -22.5f;
        object->fD8 = 1.0f;
        object->fD4 = 1.0f;
        break;
    }
    return methods_08C8B5E0 + 4u * selector;
}

// func_08966040(this, mode): bits 21-22 of the flags at +0xE0 (the field func_08965BD4 reads).
GT_FUNCTION(0x08966040u, func_08966040, Void, (Game &game, Ptr<Object_08966040> self, u32 mode)) {
    const u32 flags = (self->fE0 & ~0x00600000u) | ((mode & 3u) << 21);
    self->fE0 = flags;
}

GT_FUNCTION(0x08966050u, set_flag_bit_three, Word, (Game &game, Ptr<Object_08808D54> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    const u32 state = self->fE0;
    const u32 value = (flag == 0u ? 0u : 8u) | (state & 7u);
    self->fE0 = (state & ~0xFu) | (value & 0xFu);
    return value;
}

GT_FUNCTION(0x08966074u, set_flag_bit_two, Word, (Game &game, Ptr<Object_08808D54> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    const u32 state = self->fE0;
    const u32 value = (flag == 0u ? 0u : 4u) | (state & 0xBu);
    self->fE0 = (state & ~0xFu) | (value & 0xFu);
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

// func_089660E8(this) -> bit 3 of the flags at +0xE0.
GT_FUNCTION(0x089660E8u, func_089660E8, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return (self->fE0 >> 3) & 1u;
}

// is_owner_flagged_or_unset(this) -> 1 when the owner func_089BD5D4 gives has bit 6 of +0x138, else whether
// func_089660E8(this) is 0.
GT_FUNCTION(0x089660F4u, is_owner_flagged_or_unset, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089660F4_owner> owner = func_089BD5D4(game, self);
    u32 result;
    if (owner != 0u && (owner->f138 & 64u) != 0u) result = 1u;
    else if (owner != 0u) result = func_089660E8(game, self) != 0u ? 0u : 1u;
    else result = (func_089660E8(game, self) ^ 1u) & 0xFFu;
    return result;
}

// func_0899D3CC with other constants:
GT_FUNCTION(0x0896615Cu, func_0896615C, Word, (Game &game, Ptr<Object_0896615C> self)) {
    return self->fE0 & 1u;
}

// func_08966168(this) -> bit 0 of the flags at +0xE4; func_08965BD4(this) -> bits 21-22 of +0xE0.
GT_FUNCTION(0x08966168u, func_08966168, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    return self->fE4 & 1u;
}

GT_FUNCTION(0x089661B8u, Class_08C8B5E0_set_scale_y, Word, (Game &game, Ptr<Object_08808D54> self, float x)) {
    u32 result = 0u;
    u32 answer = 0u;
    {
        GT_FRAME(0x20u);
        answer = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self)); result = answer;
    }
    if (answer == 0u) return result;
    const Ptr<Object_0896B0E4_result> inner = self->f80;
    put(game, inner + 0x24u, std::bit_cast<u32>(x));
    const Ptr<Object_0896B0E4_result> answer_2 = self->fE4 | 4u;
    result = answer_2;
    self->fE4 = answer_2;
    return result;
}

// Guarded float setters on the object at +0x80: Class_08C8B5E0_set_scale_x (+0x20), Class_08C8B5E0_set_scale_y (+0x24).
GT_FUNCTION(0x08966204u, Class_08C8B5E0_set_scale_x, Word, (Game &game, Ptr<Object_08808D54> self, float x)) {
    u32 result = 0u;
    u32 answer = 0u;
    {
        GT_FRAME(0x20u);
        answer = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self)); result = answer;
    }
    if (answer == 0u) return result;
    const Ptr<Object_0896B0E4_result> inner = self->f80;
    put(game, inner + 0x20u, std::bit_cast<u32>(x));
    const Ptr<Object_0896B0E4_result> answer_2 = self->fE4 | 4u;
    result = answer_2;
    self->fE4 = answer_2;
    return result;
}

// Class_08C8B5E0_set_flag_bits_seven_nine(this, on): when allowed, bits 7 and 9 of the +0x80 object's flags (+0x30) set, or bit 9
// cleared; marks +0xE4.
GT_FUNCTION(0x089662F8u, Class_08C8B5E0_set_flag_bits_seven_nine, Word, (Game &game, Ptr<Object_08808D54> self, u32 on_word)) {
    u32 result = 0u;
    u32 answer = 0u;
    const u32 on = on_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        answer = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self)); result = answer;
    }
    if (answer == 0u) return result;
    const Ptr<Object_0896B0E4_result> object = self->f80;
    if (on != 0u) {
        object->f30 |= 128u;
        const Ptr<Object_0896B0E4_result> again = self->f80;
        again->f30 |= 512u;
    } else {
        object->f30 &= ~0x200u;
    }
    const Ptr<Object_0896B0E4_result> answer_2 = self->fE4 | 4u;
    result = answer_2;
    self->fE4 = answer_2;
    return result;
}

GT_FUNCTION(0x08966370u, Class_08C8B5E0_has_flag_bits_seven_nine, Word, (Game &game, Ptr<Object_08808D54> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08808D54> self = value;
        u32 result = 1u;
        if (Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self)) == 0u) result = 0u;
        else if ((self->f80->f30 & 0x280u) != 0x280u) result = 0u;
        return result;
    }
}

GT_FUNCTION(0x08966434u, Class_08C8B5E0_has_flag_bits_six_eight, Word, (Game &game, Ptr<Object_08808D54> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08808D54> self = value;
        u32 result = 1u;
        if (Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self)) == 0u) result = 0u;
        else if ((self->f80->f30 & 0x140u) != 0x140u) result = 0u;
        return result;
    }
}

// Class_08C8B5E0_set_flag_bit_one(this, on): when Class_08C8B5E0_passes_either_check allows, bit 1 of the transform block's +0x30 follows on (marking
// +0xE4 bit 2 when it changes).
GT_FUNCTION(0x08966818u, Class_08C8B5E0_set_flag_bit_one, Void, (Game &game, Ptr<Object_08808D54> self, u32 on_word)) {
    const u32 on = on_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        const u32 answer = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self));
        if (answer == 0u) return;
    }
    const Ptr<Object_0896B0E4_result> block = self->f80;
    const u32 flags = block->f30;
    if (on == ((flags >> 1) & 1u)) return;
    block->f30 = (flags & ~2u) | ((on & 1u) << 1);
    self->fE4 = self->fE4 | 4u;
}

// Class_08C8B5E0_set_flag_bit_zero(this, flag): when Class_08C8B5E0_passes_either_check(this) allows, bit 0 of the word +0x30 of the object +0x80 takes the
// byte flag (compared whole with the old bit) and, if it changed, bit 2 of +0xE4 is set.
GT_FUNCTION(0x08966878u, Class_08C8B5E0_set_flag_bit_zero, Void, (Game &game, Ptr<mImageFace> self, u32 enabled)) {
    const u32 flag = enabled & 255u;
    GT_FRAME(0x10u);
    if (Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self)) == 0u) return;
    const Ptr<Object_08966878_object> object = self->f80;
    const u32 old = object->f30;
    if (flag == (old & 1u)) return;
    object->f30 = (old & ~1u) | (flag & 1u);
    self->fE4 |= 4u;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// set_third_float_pair(this, f12, f13): when Class_08C8B5E0_passes_either_check(this) answers non-zero, the object this[0x80] gets the float f12 at +0x10 and f13 at +0x14, each clamped: a value that is not >= 0 (a negative or a NaN) is stored as 0.0.
// v0 = this[0x80] as the last load leaves it (0 when Class_08C8B5E0_passes_either_check answered 0), f0 = 0.0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): Class_08C8B5E0_passes_either_check always answers non-zero (the early exit with v0 = 0 is not taken) and both floats are always >= 0 (the clamp to 0.0 for a negative or NaN value is not taken).
GT_FUNCTION(0x08966BF0u, set_third_float_pair, Void, (Game &game, Ptr<Object_08808D54> self, float first, float second)) {
    GT_FRAME(0x20u);
    if (Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self)) == 0u) return;
    const Ptr<Object_08966BF0_answer> answer = pointer_cast<Object_08966BF0_answer>(self->f80);
    answer->f10 = 0.0f <= first ? first : 0.0f;
    const Ptr<Object_08966BF0_answer> answer_2 = pointer_cast<Object_08966BF0_answer>(self->f80);
    answer_2->f14 = 0.0f <= second ? second : 0.0f;
}

// get_third_float_pair(this, out0, out1) (32 instructions): when Class_08C8B5E0_passes_either_check(this, out0, out1) answers non-zero, each non-null out gets a float of the object at this[0x80]: out0 the one at
// +0x10, out1 the one at +0x14; when it answers 0 each non-null out gets 0. v0 = this[0x80] if an out was written on the non-zero path (it is reloaded for each), else the answer.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the zero answer (the `beqz` lands on `bnel s0, zero`, whose delay slot stores 0
// to *s0 when it is taken; the same for s1), a null out0 and a null out1 on the non-zero path (the `beqz` lands on the next test / the epilogue).
GT_FUNCTION(0x08966C70u, get_third_float_pair, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08966C70_1> out0, Ptr<Object_08966C70_2> out1)) {
    GT_FRAME(0x10u);
    const u32 answer = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self));
    if (answer == 0u) {
        if (out0 != 0u) out0->f0 = 0u;
        if (out1 != 0u) out1->f0 = 0u;
        return;
    }
    if (out0 != 0u) {
        const Ptr<Object_0896B0E4_result> object = self->f80;
        out0->f0 = object->f10;
    }
    if (out1 != 0u) {
        const Ptr<Object_0896B0E4_result> object = self->f80;
        out1->f0 = object->f14;
    }
}

// set_second_float_pair(this, x, y): when Class_08C8B5E0_passes_either_check allows, the transform block's +0x8 / +0xC = x / y (floored at
// 0), marking +0xE4 bit 2 dirty for each that changed.
GT_FUNCTION(0x08966CF0u, set_second_float_pair, Void, (Game &game, Ptr<Object_08965BE0> self, float x, float y)) {
    {
        GT_FRAME(0x20u);
        if (Class_08C8B5E0_passes_either_check(game, self) == 0u) return;
    }
    if (x < 0.0f) x = 0.0f;
    if (y < 0.0f) y = 0.0f;
    Ptr<Object_08966CF0_block> block = self->f80;
    if (!(x == block->f8)) {
        block->f8 = x;
        self->fE4 |= 4u;
        block = self->f80;
    }
    if (!(y == block->fC)) {
        block->fC = y;
        self->fE4 |= 4u;
    }
}

// get_second_float_pair(this, float *a, float *b) -> the floats +0x8 / +0xC of +0x80 when Class_08C8B5E0_passes_either_check allows,
// else 0.
GT_FUNCTION(0x08966DA4u, get_second_float_pair, Void, (Game &game, Ptr<Object_08966DA4> self, Ptr<Object_08966DA4_1> a, Ptr<Object_08966DA4_2> b)) {
    u32 allowed;
    {
        GT_FRAME(0x10u);
        allowed = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self));
    }
    if (allowed != 0u) {
        if (a != 0u) a->f0 = self->f80->f8;
        if (b != 0u) b->f0 = self->f80->fC;
    } else {
        if (a != 0u) a->f0 = 0u;
        if (b != 0u) b->f0 = 0u;
    }
}

GT_FUNCTION(0x08966ED0u, Class_08C8B5E0_get_first_padding, Word, (Game &game, Ptr<Object_08965BE0> object)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08965BE0> self = object;
        s32 value = 0;
        if (Class_08C8B5E0_passes_either_check(game, self) != 0u) value = static_cast<s16>(self->f80->f28);
        return static_cast<u32>(value);
    }
}

GT_FUNCTION(0x08966F08u, Class_08C8B5E0_get_second_padding, Word, (Game &game, Ptr<Object_08965BE0> object)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08965BE0> self = object;
        s32 value = 0;
        if (Class_08C8B5E0_passes_either_check(game, self) != 0u) value = static_cast<s16>(self->f80->f2A);
        return static_cast<u32>(value);
    }
}

GT_FUNCTION(0x08966F40u, Class_08C8B5E0_get_third_padding, Word, (Game &game, Ptr<Object_08965BE0> object)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08965BE0> self = object;
        s32 value = 0;
        if (Class_08C8B5E0_passes_either_check(game, self) != 0u) value = static_cast<s16>(self->f80->f2C);
        return static_cast<u32>(value);
    }
}

GT_FUNCTION(0x08966F78u, Class_08C8B5E0_get_fourth_padding, Word, (Game &game, Ptr<Object_08965BE0> object)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08965BE0> self = object;
        s32 value = 0;
        if (Class_08C8B5E0_passes_either_check(game, self) != 0u) value = static_cast<s16>(self->f80->f2E);
        return static_cast<u32>(value);
    }
}

GT_FUNCTION(0x08966FB0u, Class_08C8B5E0_get_flag_bit_zero, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 has;
    {
        GT_FRAME(0x10u);
        has = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self));
    }
    u32 result = 1u;
    if (has != 0u) result = (self->f80->f30 >> 0u) & 1u;
    return result;
}

GT_FUNCTION(0x08966FECu, Class_08C8B5E0_get_flag_bit_one, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 has;
    {
        GT_FRAME(0x10u);
        has = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self));
    }
    u32 result = 1u;
    if (has != 0u) result = (self->f80->f30 >> 1u) & 1u;
    return result;
}

GT_FUNCTION(0x08967028u, Class_08C8B5E0_get_flag_bit_two, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 has;
    {
        GT_FRAME(0x10u);
        has = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self));
    }
    u32 result = 1u;
    if (has != 0u) result = (self->f80->f30 >> 2u) & 1u;
    return result;
}

GT_FUNCTION(0x08967064u, Class_08C8B5E0_get_flag_bit_three, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 has;
    {
        GT_FRAME(0x10u);
        has = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self));
    }
    u32 result = 1u;
    if (has != 0u) result = (self->f80->f30 >> 3u) & 1u;
    return result;
}

GT_FUNCTION(0x089670A0u, Class_08C8B5E0_get_flag_bits_four_five, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 has;
    {
        GT_FRAME(0x10u);
        has = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self));
    }
    u32 result = 0u;
    if (has != 0u) result = (self->f80->f30 >> 4u) & 3u;
    return result;
}

GT_FUNCTION(0x089670DCu, Class_08C8B5E0_has_flag_bit_six, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x10u);
    return Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self)) != 0u && (self->f80->f30 & 64u) != 0u ? 1u : 0u;
}

// Class_08C8B5E0_has_flag_bit_seven / Class_08C8B5E0_has_flag_bit_six(this) -> whether Class_08C8B5E0_passes_either_check allows and the transform block's +0x30 has bit 7
// / bit 6.
GT_FUNCTION(0x08967124u, Class_08C8B5E0_has_flag_bit_seven, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x10u);
    return Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self)) != 0u && (self->f80->f30 & 128u) != 0u ? 1u : 0u;
}

// Returns 0.5f. When the call at 08966174 returns non-zero, returns the float at +0x20 of the object pointed to by +0x80 of self.
GT_FUNCTION(0x089671FCu, Class_08C8B5E0_get_scale_x, Float, (Game &game, Ptr<Object_08965BE0> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08966CF0_block> answer = Class_08C8B5E0_passes_either_check(game, self);
    Ptr<Object_08966CF0_block> result = answer;
    float value = 0.5f;
    if (result != 0u) {
        result = self->f80;
        value = result->f20;
    }
    return value;
}

// Returns 0.5f. When the call at 08966174 returns non-zero, returns the float at +0x24 of the object pointed to by +0x80 of self.
GT_FUNCTION(0x08967234u, Class_08C8B5E0_get_scale_y, Float, (Game &game, Ptr<Object_08965BE0> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08966CF0_block> answer = Class_08C8B5E0_passes_either_check(game, self);
    Ptr<Object_08966CF0_block> result = answer;
    float value = 0.5f;
    if (result != 0u) {
        result = self->f80;
        value = result->f24;
    }
    return value;
}

// Two optional outputs: get_start_flags (bytes from Class_08C8B5E0_has_flag_bit_six / Class_08C8B5E0_has_flag_bit_seven), get_two_optional_values (floats
// from Class_08C8B5E0_get_scale_x / Class_08C8B5E0_get_scale_y), get_end_flags (bytes from Class_08C8B5E0_has_flag_bits_six_eight / Class_08C8B5E0_has_flag_bits_seven_nine).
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
        *first_out = static_cast<u8>(Class_08C8B5E0_has_flag_bit_ten(game, self));
    }
    if (second_out != 0u) {
        *second_out = static_cast<u8>(Class_08C8B5E0_has_flag_bit_eleven(game, self));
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
    const Ptr<Object_0896B0E4_result> flags = self->fE4;
    self->fE4 = flags & ~0x4u;
    return (flags >> 2) & 1u;
}

// func_089673F4(this) -> bit 4 of the flags at +0xE4, which it clears.
GT_FUNCTION(0x089673F4u, func_089673F4, Word, (Game &game, Ptr<Object_089673F4> self)) {
    const u32 flags = self->fE4;
    self->fE4 = flags & ~0x10u;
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
    const u32 flags = self->fE0;
    u32 field = (flags >> 4) & 0xFu;
    field = set ? (field | bits) : (field & ~bits);
    const u32 result = (flags & ~(0xFu << 4)) | ((field & 0xFu) << 4);
    self->fE0 = result;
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
    const Ptr<Object_089674BC_vtable> vtable = self->f0;
    const u32 method = vtable->f1AC;
    low_word_before(game, vtable);
    return call_address(game, method, {self}).v0;
}

GT_FUNCTION(0x089674D0u, func_089674D0, Void, (Game &)) {
}

GT_FUNCTION(0x089674E8u, func_089674E8, Void, (Game &)) {
}

GT_FUNCTION(0x089674F0u, func_089674F0, Word, (Game &, u32 self)) {
    return self + 164u;
}

GT_FUNCTION(0x089674F8u, func_089674F8, Word, (Game &, u32 self)) {
    return self + 172u;
}

GT_FUNCTION(0x08967500u, func_08967500, Word, (Game &, u32 self)) {
    return self + 180u;
}

GT_FUNCTION(0x08967508u, func_08967508, Float, (Game &game, Ptr<Object_08967508> self)) {
    return self->fC4;
}

GT_FUNCTION(0x08967510u, func_08967510, Word, (Game &game, Ptr<Object_08967510> self, float value)) {
    const u32 flags = self->fE0 | 0x100000u;
    self->fC4 = std::bit_cast<u32>(value);
    self->fE0 = flags;
    return flags;
}

GT_FUNCTION(0x08967528u, func_08967528, Word, (Game &, u32 self)) {
    return self + 188u;
}

GT_FUNCTION(0x08967530u, func_08967530, Float, (Game &game, Ptr<Object_08808D54> self)) {
    return self->fC8;
}

// Class_08C8B5E0_set_opacity(this, x): stores x clamped to [0, 1] (NaN kept) at +0xC8.
GT_FUNCTION(0x08967538u, Class_08C8B5E0_set_opacity, Void, (Game &game, Ptr<Object_08808D54> self, float x)) {
    if (x < 0.0f) x = 0.0f;
    else if (1.0f < x) x = 1.0f;
    self->fC8 = x;
}

// func_088CE190 with other constants:
GT_FUNCTION(0x08967574u, func_08967574, Float, (Game &game, Ptr<Object_08967574> self)) {
    const Ptr<Object_08967574_object> object = self->fD0;
    float value = 0.0f;
    if (object != 0u) value = object->f20;
    return value;
}

// Stores the float argument in the child at +0xD0, if there is one.
GT_FUNCTION(0x0896758Cu, func_0896758C, Word, (Game &game, Ptr<Object_0896758C> self, float value)) {
    const Ptr<Object_0896758C_result> child = self->fD0;
    if (child != 0u) child->f20 = value;
    return child;
}

// func_089675A0(this): mNode_clear_and_detach_object(this), then func_089B8BA0(this + 0x84).
GT_FUNCTION(0x089675A0u, func_089675A0, Word, (Game &game, Ptr<Object_089675A0> self)) {
    {
        GT_FRAME(0x10u);
        (void)mNode_clear_and_detach_object(game, self);
    }
    return func_089B8BA0(game, self + 0x84u);
}

} // namespace gt::game
