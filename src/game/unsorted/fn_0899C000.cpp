// Functions from 0899C000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0899C210u, mScriptEvent_the_class, Word, (Game &game)) {
    return g_script_event_class;
}

GT_FUNCTION(0x0899C21Cu, mScriptEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_script_event_class = result;
    return result;
}

GT_FUNCTION(0x0899C240u, mScriptEvent_forget_class, Word, (Game &game)) {
    g_script_event_class = 0u;
    return ((data_script_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x0899C24Cu, mScriptEvent_holder_class, Word, (Game &game)) {
    return mScriptEvent_the_class(game);
}

GT_FUNCTION(0x0899C254u, mScriptEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_script_event_class_record, text_08CA47C4, 0x2Cu, 0x0899C21Cu, 0x0899C650u, 0x0899C240u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x0899C2B0u, assign_held_reference_3, Void, (Game &game, u32 owner, Ptr<Object_0899C2B0_1> object)) {
    const u32 member = owner + 0x28u;
    if (member == object) return;
    gt_core_holder_reset(game, member, object->held_reference);
}

GT_FUNCTION(0x0899C33Cu, mScriptEvent_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_0899C33C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mScriptEvent_holder_class(game);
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

GT_FUNCTION(0x0899C454u, func_0899C454, Word, (Game &game, u32 target, u32 source)) {
    return func_089BA130(game, target, source);
}

GT_FUNCTION(0x0899C45Cu, func_0899C45C, Word, (Game &game, u32 target, u32 source)) {
    return func_089BA130(game, target, source);
}

GT_FUNCTION(0x0899C464u, func_0899C464, Word, (Game &game, u32 target, u32 source)) {
    return func_089BA120(game, target, source);
}

GT_FUNCTION(0x0899C46Cu, func_0899C46C, Word, (Game &game, u32 target, u32 source)) {
    return func_089BA120(game, target, source);
}

GT_FUNCTION(0x0899C474u, mScriptEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089BA130(game, out, &g_empty_holder);  // a holder that holds nothing
    mScriptEvent_take_or_empty(game, out, source);
}

GT_FUNCTION(0x0899C4B4u, mScriptEvent_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_089BA130(game, out, &g_empty_holder);  // a holder that holds nothing
    mScriptEvent_take_or_empty(game, out, source);
}

// Deleting destructors: mScriptEvent_destroy_and_free (members +0x28 / +0x24, +0x20 released, func_089BA380, 44 bytes),
// hIterator_destroy_and_free (the +0x14 object deleted, SlotObject_destroy, 24 bytes), mOptionMenu_destroy_and_free (two vtables,
// members +0x134 / +0x130 / +0x12C, mSBox_destroy_2, 384 bytes); script values Class_08CD29A8_destroy_and_free /
// Class_08CD2A48_destroy_and_free (28 bytes).
GT_FUNCTION(0x0899C4F4u, mScriptEvent_destroy_and_free, Void, (Game &game, Ptr<mScriptEvent> self)) {
    self->method_table = methods_of_mScriptEvent;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, self + 0x28u);
        (void)gt_core_holder_destroy(game, address_of(self->holder));
        if (const Ptr<Object_08B88858_result> object = self->f20; object != 0u) (void)gt_core_object_release_weak(game, object);
        func_089BA380(game, pointer_cast<mNodeEvent>(self));
    }
    free_memory(game, self);
}

// add_new_script_event: wrap_new4 (44 bytes, mScriptEvent_construct, func_089BA130).
GT_FUNCTION(0x0899C764u, add_new_script_event, Void, (Game &game, u32 self, Ptr<Object_08809BB0_1> a, u32 b, u32 c, u32 d)) {
    GT_FRAME(0x30u);
    const Ptr<mScriptEvent> object = allocate_memory(game, 44u, 4u);
    (void)mScriptEvent_construct(game, object, a, b, c, d);
    put(game, frame.at(0u), object);
    func_089BA130(game, self, frame.at(0u));
}

// add_new_script_event_2(this, a, b, c, d): func_089BA130(this, &object) for a new 44-byte mScriptEvent_construct_2(a, b, c, d).
GT_FUNCTION(0x0899C97Cu, add_new_script_event_2, Void, (Game &game, u32 self, u32 a, u32 b, Ptr<u32> c, u32 d)) {
    GT_FRAME(0x30u);
    const Ptr<mScriptEvent> object = allocate_memory(game, 44u, 4u);
    (void)mScriptEvent_construct_2(game, object, a, b, c, d);
    put(game, frame.at(0u), object);
    func_089BA130(game, self, frame.at(0u));
}

GT_FUNCTION(0x0899CAF0u, mScriptEvent_destroy, Word, (Game &game, Ptr<mScriptEvent> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mScriptEvent;
        gt_core_holder_destroy(game, self + 0x28u);
        gt_core_holder_destroy(game, address_of(self->holder));
        const Ptr<Object_08B88858_result> member = self->f20;
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return func_089BA380(game, pointer_cast<mNodeEvent>(self));
}

GT_FUNCTION(0x0899D000u, mScaleBar_the_class, Word, (Game &game)) {
    return g_scale_bar_class;
}

GT_FUNCTION(0x0899D00Cu, mScaleBar_holder_class, Word, (Game &game)) {
    return mScaleBar_the_class(game);
}

GT_FUNCTION(0x0899D014u, mScaleBar_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_scale_bar_class = result;
    return result;
}

GT_FUNCTION(0x0899D038u, mScaleBar_forget_class, Word, (Game &game)) {
    g_scale_bar_class = 0u;
    return ((data_scale_bar_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x0899D044u, func_0899D044, Word, (Game &game, Ptr<mScaleBar> self)) {
    return (self->flags >> 1) & 1u;
}

GT_FUNCTION(0x0899D050u, func_0899D050, Word, (Game &game, Ptr<mScaleBar> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->flags & ~(1u << 1)) | (bit << 1);
    self->flags = value;
    return value;
}

GT_FUNCTION(0x0899D064u, func_0899D064, Float, (Game &game, Ptr<Object_0899D064> self)) {
    return self->f120;
}

// 0x0899D06C: f1 = max(self->[0x124], f12); requested_value = min(self->[0x128], f1) stored at +0x120; the flag word +0x13C gets bits 0x60.
GT_FUNCTION(0x0899D06Cu, set_clamped_value, Void, (Game &game, Ptr<Object_0899D06C> self, float requested_value)) {
    float high = self->high;
    if (!(requested_value < high)) high = requested_value;
    float value = self->f128;
    if (!(value < high)) value = high;
    self->position = value;
    const u32 flags = self->flags | 0x60u;
    self->flags = flags;
}

GT_FUNCTION(0x0899D0A8u, func_0899D0A8, Float, (Game &game, Ptr<Object_0899D0A8> self)) {
    return self->f124;
}

GT_FUNCTION(0x0899D0B0u, func_0899D0B0, Void, (Game &game, Ptr<Object_0899D0B0> holder, float minimum)) {
    const u32 answer = holder->f13C;
    holder->f12C = bits_of(minimum);
    const u32 answer_2 = answer | 0x40u;
    holder->f13C = answer_2;
    holder->f124 = bits_of(minimum);
}

GT_FUNCTION(0x0899D0C8u, func_0899D0C8, Float, (Game &game, Ptr<Object_0899D0C8> self)) {
    return self->f148;
}

GT_FUNCTION(0x0899D0D0u, set_clamped_position, Void, (Game &game, Ptr<Object_0899D06C> self, float position)) {
    float floored_position = self->high;
    if (!(position < floored_position)) floored_position = position;
    float clamped_position = self->f128;
    if (!(clamped_position < floored_position)) clamped_position = floored_position;
    self->position_bits = bits_of(clamped_position);
}

GT_FUNCTION(0x0899D100u, func_0899D100, Float, (Game &game, Ptr<mScaleBar> self)) {
    return self->f14C;
}

// 0x0899D108: the same clamp as 0x0899D06C, the result stored at self + 0x14C; the flag word +0x13C gets bit 0x40.
GT_FUNCTION(0x0899D108u, clamp_scalebar_value_set_flag, Void, (Game &game, Ptr<Object_0899D06C> self, float requested_value)) {
    float high = self->high;
    if (!(requested_value < high)) high = requested_value;
    float value = self->f128;
    if (!(value < high)) value = high;
    self->f14C = value;
    const u32 flags = self->flags | 0x40u;
    self->flags = flags;
}

GT_FUNCTION(0x0899D144u, func_0899D144, Float, (Game &game, Ptr<Object_0899D0A8> self)) {
    return self->f128;
}

GT_FUNCTION(0x0899D14Cu, func_0899D14C, Void, (Game &game, Ptr<Object_0899D0B0> holder, float minimum)) {
    const u32 answer = holder->f13C;
    holder->f130 = bits_of(minimum);
    const u32 answer_2 = answer | 0x40u;
    holder->f13C = answer_2;
    holder->f128 = bits_of(minimum);
}

GT_FUNCTION(0x0899D164u, func_0899D164, Float, (Game &game, Ptr<Object_0899D164> self)) {
    return self->f134;
}

GT_FUNCTION(0x0899D16Cu, func_0899D16C, Void, (Game &game, Ptr<Object_0899D16C> self, float number)) {
    self->number = std::bit_cast<u32>(number);
}

// mScaleBar_bind_named_members(this): after mNode_set_low_flags_to_one, four named slots (+0x160..+0x16C) bound (lookup_named_value_by_key) to the
// symbols of 0x08CA4864, 0x08CA4870, 0x08CA4880 and 0x08CA4890.
GT_FUNCTION(0x0899D2B4u, mScaleBar_bind_named_members, Void, (Game &game, Ptr<mScaleBar> self)) {
    GT_FRAME(0x20u);
    (void)mNode_set_low_flags_to_one(game, pointer_cast<mNode>(self));
    const u32 names[4] = {text_08CA4864, text_08CA4870, text_08CA4880, text_08CA4890};
    for (u32 i = 0; i < 4u; ++i) {
        const u32 symbol = frame.at(12u - 4u * i);
        (void)Symbol_from_text(game, symbol, names[i]);
        (void)lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), self + 352u + 4u * i, symbol);
        Symbol_release(game, symbol);
    }
}

GT_FUNCTION(0x0899D3CCu, mScaleBar_get_horizontal, Word, (Game &game, Ptr<mScaleBar> self)) {
    return self->flags & 1u;
}

// 0x0899D3D8: a1 is classified by the answer of 0x0899D3CC (self passed on). Non-zero answer: 1 for a1 = 0xFEE6, 0xFF51 or
// 0xFF96 (above 0xFEE6, signed) and for 0xFEE4 (not above); zero answer: 1 for a1 = 0xFF52, 0xFF97 (above 0xFF52, signed)
// and for 0xFEE4 or 0xFEE5 (not above 0xFF52); else 0.
GT_FUNCTION(0x0899D3D8u, is_left_or_up_key, Word, (Game &game, Ptr<mScaleBar> self, u32 a)) {
    GT_FRAME(0x10u);
    const u32 answer_2 = mScaleBar_get_horizontal(game, self);
    u32 result = 0u;
    if (answer_2 != 0u) {
        if (a == 0xFEE6u) {
            result = 1u;
        } else if (static_cast<s32>(a) > static_cast<s32>(0xFEE6u)) {
            result = (a == 0xFF51u || a == 0xFF96u) ? 1u : 0u;
        } else {
            result = a == 0xFEE4u ? 1u : 0u;
        }
    } else {
        if (a == 0xFF52u) {
            result = 1u;
        } else if (static_cast<s32>(a) > static_cast<s32>(0xFF52u)) {
            result = a == 0xFF97u ? 1u : 0u;
        } else {
            result = (a + 0xFFFF011Cu) < 2u ? 1u : 0u;
        }
    }
    return result;
}

GT_FUNCTION(0x0899D5C0u, mScaleBar_set_horizontal, Word, (Game &game, Ptr<mScaleBar> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->flags & ~(1u << 0)) | (bit << 0);
    self->flags = value;
    return value;
}

GT_FUNCTION(0x0899D5D4u, mScaleBar_call_member, Word, (Game &game, Ptr<mScaleBar> self, Ptr<Object_0899D5D4_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_0899D5D4_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_0899D5D4_slot> slot = object->method_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x0899D610u, mScaleBar_copy_from, Void, (Game &game, Ptr<mScaleBar> self, Ptr<Object_08968668> source)) {
    // Assignment: the base part, then two flag bits and five floats.
    GT_FRAME(0x10);
    mBox_copy_from(game, self, pointer_cast<Object_0896E9F4_1>(source));
    if (source == 0) return;
    const Ptr<Object_08BF5ADC> source_flags = source->focus_list.next;
    u32 flags = self->flags;
    flags = (flags & ~1u) | (source_flags & 1u);
    self->flags = flags;
    const u32 second_bit = (source->focus_list.next >> 1) & 1u;
    flags = (flags & ~2u) | (second_bit << 1);
    self->flags = flags;
    const u32 value_138 = word(game, source + 0x138);
    const u32 value_120 = source->mode;
    const u32 value_124 = source->focus_flags;
    const u32 value_128 = source->string_handle;
    const u32 value_134 = word(game, source + 0x134);
    bits(self->step_scale) = value_138;
    bits(self->position) = value_120;
    bits(self->f124) = value_124;
    bits(self->f128) = value_128;
    bits(self->base_step) = value_134;
}

// Resets the state words, stops the current item and restarts through 0x089AB114 with the a1 object.
GT_FUNCTION(0x0899D8C4u, mScaleBar_reset_state_and_selection, Void, (Game &game, Ptr<mScaleBar> self, Ptr<Object_08809BB0_1> next)) {
    {
        GT_FRAME(0x10u);
        const u32 flags = self->flags;
        self->last_bar = 0u;
        self->flags = flags & ~0x8u;
        self->track_bar = 0u;
        self->main_bar = 0u;
        mComposite_reset_tree_and_values(game, pointer_cast<Object_08A02244>(self), next);
    }
    set_selected_object(game, next, 0u);
}

GT_FUNCTION(0x0899DA14u, func_0899DA14, Word, (Game &game, u32 target, u32 source)) {
    return func_089A275C(game, target, source);
}

GT_FUNCTION(0x0899DA1Cu, func_0899DA1C, Word, (Game &game, u32 target, u32 source)) {
    return func_089A275C(game, target, source);
}

GT_FUNCTION(0x0899DA24u, func_0899DA24, Word, (Game &game, u32 target, u32 source)) {
    return func_089A274C(game, target, source);
}

GT_FUNCTION(0x0899DA2Cu, func_0899DA2C, Word, (Game &game, u32 target, u32 source)) {
    return func_089A274C(game, target, source);
}

// Creates the panel's widgets by name (frame, up to three optional parts) and refreshes its layout.
GT_FUNCTION(0x0899DA34u, mScaleBar_reload_and_bind_bar_widgets, Void, (Game &game, Ptr<mScaleBar> self, u32 a1)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, owner, 0x10u);
    GT_LOCAL(Object_08A69B3C, main_name, 8u);
    GT_LOCAL(Object_08A69B3C, root_name, 0xCu);
    mComposite_set_owner_and_reload_object(game, pointer_cast<Object_08A02110>(self), a1);
    self->track_bar = self;
    func_08969160(game, &owner);
    Symbol_from_text(game, &root_name, text_08CA4950);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), address_of(owner), address_of(root_name));
    Symbol_release(game, &root_name.symbol);
    const Ptr<mScaleBar> main = owner;
    if (main != 0u) {
        self->main_bar = main;
        GT_LOCAL(Object_08A69B3C, extra_name, 4u);
        main->style_flags &= ~0x4000u;
        const Ptr<mScaleBar> parent = self->main_bar;
        self->track_bar = parent;
        Symbol_from_text(game, &main_name, text_08CA4958);
        lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(parent), address_of(owner), address_of(main_name));
        Symbol_release(game, &main_name.symbol);
        const Ptr<mScaleBar> inner = owner;
        if (inner != 0u) {
            self->track_bar = inner;
            Symbol_from_text(game, &extra_name, text_08CA4960);
            lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(inner), address_of(owner), address_of(extra_name));
            Symbol_release(game, &extra_name.symbol);
            const Ptr<mScaleBar> leaf = owner;
            if (leaf != 0u) self->track_bar = leaf;
        }
    }
    const Ptr<mScaleBar> holder = self->track_bar;
    Symbol_from_text(game, &local_0, text_08CA4964);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(holder), address_of(owner), address_of(local_0));
    Symbol_release(game, &local_0.symbol);
    const Ptr<mScaleBar> last = owner;
    if (last != 0u) self->last_bar = last;
    const u32 flags = self->flags;
    const float position = self->position;
    self->flags = flags & ~0x8u;
    set_clamped_position(game, pointer_cast<Object_0899D06C>(self), position);
    clamp_scalebar_value_set_flag(game, pointer_cast<Object_0899D06C>(self), self->position);
    gt_core_holder_destroy(game, &owner);
}

GT_FUNCTION(0x0899DCB4u, mScaleBar_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_0899DCB4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mScaleBar_holder_class(game);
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

GT_FUNCTION(0x0899DD60u, mScaleBar_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089A274C(game, out, &g_empty_holder);  // a holder that holds nothing
    mScaleBar_take_or_empty(game, out, source);
}

// 0x0899DF28: its own selection helper and assign tail.
GT_FUNCTION(0x0899DF28u, mScaleBar_holder_from_2, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        func_089A274C(game, self, &g_empty_holder);
    }
    return mScaleBar_take_or_empty(game, self, handle);
}

GT_FUNCTION(0x0899DF68u, mScaleBar_take_if_class, Word, (Game &game, u32 self, Ptr<Object_0899DF68_1> slot)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const u32 obj = slot->f0;
    if (obj != 0u) {
        const u32 r = mScaleBar_holder_class(game);
        if ((result = gt_game_isInstanceOf(game, obj, r)) != 0u) {
            gt_core_holder_reset(game, self, slot->f0);
            return 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x0899DFD4u, mScaleBar_new_object, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mScaleBar> object = allocate_memory(game, 0x170u, 4u);
    mScaleBar_construct(game, object);
    put(game, block, object);
    return func_089A274C(game, out, block);
}

GT_FUNCTION(0x0899E024u, mScaleBar_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mScaleBar> object = allocate_memory(game, 0x170u, 0x4u);
    mScaleBar_construct(game, object);
    put(game, frame.at(0u), object);
    func_089A274C(game, out, frame.at(0u));
}

GT_FUNCTION(0x0899E198u, func_0899E198, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_scale_bar_map_root;
    StringTree_erase_subtree(game, &g_scale_bar_property_map, argument_value);
}

GT_FUNCTION(0x0899E1E8u, func_0899E1E8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_scale_bar_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x0899E22Cu, func_0899E22C, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_scale_bar_property_map(game);
    }
    func_0899E074(game, object);
}

// Vtable stores at 0 and +0x38, four calls on the members at +0x160..+0x16C, tail call with this.
GT_FUNCTION(0x0899E24Cu, mScaleBar_destroy_2, Word, (Game &game, Ptr<mScaleBar> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mScaleBar;
        self->secondary_method_table = methods_08CCB850;
        gt_core_holder_destroy(game, self + 0x16Cu);
        gt_core_holder_destroy(game, self + 0x168u);
        gt_core_holder_destroy(game, self + 0x164u);
        gt_core_holder_destroy(game, address_of(self->holder));
    }
    return mSBox_destroy_2(game, pointer_cast<mSBox>(self));
}

// 0x0899E2A8 (a0 = an object): installs the vtables 0x08CCB5F8 and 0x08CCB850 (at +0x38), closes the members at +0x16C,
// +0x168, +0x164 and +0x160 and ends in a tail call 0x089A29E4(object).
GT_FUNCTION(0x0899E2A8u, mScaleBar_destroy, Word, (Game &game, Ptr<mScaleBar> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mScaleBar;
        self->secondary_method_table = methods_08CCB850;
        gt_core_holder_destroy(game, self + 0x16Cu);
        gt_core_holder_destroy(game, self + 0x168u);
        gt_core_holder_destroy(game, self + 0x164u);
        gt_core_holder_destroy(game, address_of(self->holder));
    }
    return mSBox_destroy_2(game, pointer_cast<mSBox>(self));
}

// mScaleBar_destroy_and_free(this): deleting destructor — vtables 0x08CCB5F8 / 0x08CCB850, values +0x16C..+0x160, base
// mSBox_destroy_2, 368 bytes.
GT_FUNCTION(0x0899E304u, mScaleBar_destroy_and_free, Void, (Game &game, Ptr<mScaleBar> self)) {
    self->method_table = methods_of_mScaleBar;
    self->secondary_method_table = methods_08CCB850;
    {
        GT_FRAME(0x10u);
        for (const u32 at : {364u, 360u, 356u, 352u}) (void)gt_core_holder_destroy(game, self + at);
        mSBox_destroy_2(game, pointer_cast<mSBox>(self));
    }
    free_memory(game, self);
}

// Registers the script members of `object`: sets its name through method 0x108, takes a weak reference to the shared
// handle at +0x38 (releasing the previous one), then registers the functions and values under their names.
GT_FUNCTION(0x0899E370u, mScaleBar_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], local_8, 8u);
    const u32 text = frame.at(4u);
    const u32 set_name = object->method_table->registration_method;
    String_from_text(game, text, text_08CA496C, frame.at(1u));
    call_address(game, set_name, {object, text});
    const u32 data = word(game, text);
    if (data - 0xCu != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, data - 0xCu);
    }
    const Ptr<Object_08808D54> handle = mSBox_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x0899E668u);
    register_attribute(game, object, text_08CA48B8, 0x0899E6A8u, 0x0899E6A8u);
    register_attribute(game, object, text_08CA48DC, 0x0899E7A8u, 0x0899E7A8u);
    register_attribute(game, object, text_08CA4978, 0x0899E8A8u, 0x0899E8A8u);
    register_attribute(game, object, text_08CA4988, 0x0899E9A8u, 0x0899E9A8u);
    register_attribute(game, object, text_08CA4990, 0x0899EB14u, 0x0899EB14u);
    register_attribute(game, object, text_08CA48E4, 0x0899EC14u, 0x0899EC14u);
    register_attribute(game, object, text_08CA48E8, 0x0899ED14u, 0x0899ED14u);
    register_attribute(game, object, text_08CA49A0, 0x0899EE14u, 0x0899EE14u);
    register_attribute(game, object, text_08CA49AC, 0x0899EF08u, 0x0899EF08u);
    register_attribute(game, object, text_08CA49B8, 0x0899EFFCu, 0x0899EFFCu);
    register_attribute(game, object, text_08CA48EC, 0x0899F2D4u, 0x0899F2D4u);
    register_attribute(game, object, text_08CA48F4, 0x0899F3D4u, 0x0899F3D4u);
    register_attribute(game, object, text_08CA4950, 0x0899F4C8u, 0x0899F4C8u);
    register_attribute_with_one_handler(game, object, text_08CA49C0, 0x0899F5CCu, 0u);
    put(game, frame.at(0x10u), method_08C8C4DC[0u]);
    put(game, frame.at(0x14u), g_08C8C4E0);
    local_8[0] = method_08C8C4D4[0u];
    local_8[1] = g_08C8C4D8;
    register_scale_bar_member(game, object, text_08CA48AC, frame.at(0x10u), address_of(local_8[0]));
    register_native_method(game, object, text_08CA49C8, 0x0899DE64u);
    register_native_method(game, object, text_08CA49D4, 0x0899DDA0u);
    return register_native_method(game, object, text_08CA49E0, 0x0899FCE8u);
}

GT_FUNCTION(0x0899E668u, mScaleBar_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mScaleBar_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// count > 0: reads two floats from the object built from arg (virtual slot 0x84, then 0x54) into the holder (func_0899D0B0 / 14C).
// Otherwise: appends the two floats of a new object to the holder's vector at +0x14 and copies the filled holder to *result.
GT_FUNCTION(0x0899EFFCu, mScaleBar_range, Word, (Game &game, u32 result, u32 source, u32 count, Ptr<Object_0881E0AC_3> arg)) {
    GT_FRAME(0x40u);
    if (static_cast<s32>(count) > 0) {
        GT_LOCAL(u32, holder_slot, 0x14u);
        GT_LOCAL(u32, object_slot, 0x10u);
        mScaleBar_holder_from(game, address_of(holder_slot), source);
        hArray_holder_from(game, &object_slot, arg);
        Ptr<Object_0899D0B0> holder = 0u;
        Ptr<Object_0899EFFC_object> object = 0u;
        const auto load = [&]() {
            holder = holder_slot;
            object = object_slot;
            if (holder == 0u) {
                gt_core_null_object_check(game);
                object = object_slot;
            }
            if (object == 0u) gt_core_null_object_check(game);
        };
        const auto read_float = [&](Ptr<Object_0899EFFC_temporary_read_float> temporary, u32 selector) {
            const Ptr<Object_0899EFFC_table> table = object->f0;
            const u32 method = table->method;
            low_word_before(game, table);
            high_word_before(game, method);
            call_address(game, method, {temporary, object, selector});
            const u32 value = temporary->f0;
            if (value == 0u) gt_core_null_object_check(game);
            return call_virtual(game, value, 0x54u, {value}).f0;
        };
        load();
        GT_LOCAL(Object_0899EFFC_temporary_read_float, low, 0xCu);
        float amount = read_float(&low, 0u);
        func_0899D0B0(game, holder, amount);
        gt_core_holder_destroy(game, &low.f0);
        load();
        GT_LOCAL(Object_0899EFFC_temporary_read_float, high, 8u);
        amount = read_float(&high, 1u);
        func_0899D14C(game, holder, amount);
        gt_core_holder_destroy(game, &high.f0);
        gt_core_holder_destroy(game, &object_slot);
        return gt_core_holder_destroy(game, &holder_slot);
    }
    GT_LOCAL(u32, object_slot, 0x10u);
    GT_LOCAL(u32, holder_slot, 0x14u);
    mScaleBar_holder_from(game, address_of(object_slot), source);
    hArray_new_object(game, &holder_slot);
    Ptr<Object_0899EFFC_holder> holder = 0u;
    Ptr<Object_0899D0A8> object = 0u;
    const auto load = [&]() {
        holder = holder_slot;
        object = object_slot;
        if (holder == 0u) {
            gt_core_null_object_check(game);
            object = object_slot;
        }
        if (object == 0u) gt_core_null_object_check(game);
    };
    const auto append = [&](Ptr<u32> temporary) {
        const Ptr<Object_08B8A03C> vector = address_of(holder->f14);
        const Ptr<Object_08B859C4_1> end = vector->end;
        if (end == vector->capacity) {
            insert_into_holder_vector(game, vector, end, temporary);
            return;
        }
        if (end != 0u) Holder_copy_3(game, end, temporary);
        vector->end = vector->end + 4u;
    };
    load();
    GT_LOCAL(u32, temporary, 4u);
    adhoc_new_float_object(game, address_of(temporary), func_0899D0A8(game, object));
    append(&temporary);
    gt_core_holder_destroy(game, &temporary);
    load();
    GT_LOCAL(u32, temporary2, 0u);
    adhoc_new_float_object(game, address_of(temporary2), func_0899D144(game, object));
    append(&temporary2);
    gt_core_holder_destroy(game, &temporary2);
    if (result != address_of(holder_slot)) gt_core_holder_reset(game, result, holder_slot);
    gt_core_holder_destroy(game, &holder_slot);
    return gt_core_holder_destroy(game, &object_slot);
}

// mScaleBar_destroy_tree_and_reset_holders(this): mNode_destroy_tree_if_mode_one(this), then the smart pointers +0x160..+0x16C reset.
GT_FUNCTION(0x0899F658u, mScaleBar_destroy_tree_and_reset_holders, Void, (Game &game, Ptr<mScaleBar> self)) {
    constexpr u32 kNullValue = &g_empty_holder;
    {
        GT_FRAME(0x40u);
        (void)mNode_destroy_tree_if_mode_one(game, pointer_cast<Object_08969B48>(self));
    }
    {
        std::initializer_list<u32> offsets = {352u, 356u, 360u, 364u};
        GT_FRAME(0x40u);
        u32 slot = static_cast<u32>(offsets.size() - 1u) * 4u;
        for (const u32 offset : offsets) {
            const u32 temporary = frame.at(slot);
            (void)Holder_copy_2(game, temporary, kNullValue);
            if (self + offset != temporary) (void)gt_core_holder_reset(game, self + offset, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
            slot -= 4u;
        }
    }
}

// mScaleBar_update_thumb_position(this, x): mComposite_update_flag_and_invoke_locked_virtual(this, x) and the pending steps (flags +0x13C bits 5 / 6:
// run_first_component_handler / run_second_component_handler); then, with a track (+0x158) and a thumb (+0x15C), the scroll position
// eases (blend_value_toward_target of +0x140 towards +0x120 at 0.3) and the thumb is placed at its share of the free
// length along the axis mScaleBar_get_horizontal picks (sizes get_rectangle_by_mode, position set_bounds_2).
GT_FUNCTION(0x0899F8F4u, mScaleBar_update_thumb_position, Void, (Game &game, Ptr<mScaleBar> self, Ptr<Object_08809BB0_1> x)) {
    GT_FRAME(0x30u);
    (void)mComposite_update_flag_and_invoke_locked_virtual(game, pointer_cast<Object_089660A0>(self), x);
    if ((self->flags & 32u) != 0u) {
        self->flags &= ~32u;
        (void)run_first_component_handler(game, self, x);
    }
    if ((self->flags & 64u) != 0u) {
        self->flags &= ~64u;
        (void)run_second_component_handler(game, self, x);
    }
    const Ptr<mScaleBar> track = self->track_bar;
    if (track == 0u || self->last_bar == 0u) return;
    const auto length = [&](bool horizontal, Ptr<mScaleBar> widget) {
        (void)get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(widget), 0u, 0u, horizontal ? frame.at(0u) : 0u, horizontal ? 0u : frame.at(0u));
        return float_at(game, frame.at(0u));
    };
    const bool track_horizontal = mScaleBar_get_horizontal(game, self) != 0u;
    const float track_length = length(track_horizontal, track);
    const bool thumb_horizontal = mScaleBar_get_horizontal(game, self) != 0u;
    const float thumb_length = length(thumb_horizontal, self->last_bar);
    (void)blend_value_toward_target(game, address_of(self->motion), self->position, std::bit_cast<float>(0x3E99999Au));
    const float low = self->low_value;
    const float range = self->high_value - low;
    if (!(0.0f < range)) return;
    const float offset = hot::psp_mul((self->motion.z_position - low) / range, track_length - thumb_length);
    const bool horizontal = mScaleBar_get_horizontal(game, self) != 0u;
    put_float(game, frame.at(0u), offset);
    (void)set_bounds_2(game, pointer_cast<Object_08808D54>(self->last_bar), horizontal ? frame.at(0u) : 0u, horizontal ? 0u : frame.at(0u), 0u, 0u);
}

GT_FUNCTION(0x0899FCC8u, forward_unless_flag_set, Void, (Game &game, Ptr<mScaleBar> owner, Ptr<Object_08809BB0_1> a1)) {
    const u32 answer = owner->flags & 8u;
    if (answer != 0u) return;
    begin_scalebar_edit(game, owner, a1);
}

} // namespace gt::game
