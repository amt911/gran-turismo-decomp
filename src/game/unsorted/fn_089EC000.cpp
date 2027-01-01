// Functions from 089EC000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Increments the counter at +0x20.
GT_FUNCTION(0x089EC778u, func_089EC778, Word, (Game &game, Ptr<Object_089EC778> object)) {
    const u32 count = object->f20 + 1u;
    object->f20 = count;
    return count;
}

// Decrements the counter at +0x20.
GT_FUNCTION(0x089EC788u, func_089EC788, Word, (Game &game, Ptr<Object_089EC788> object)) {
    const u32 count = object->count - 1u;
    object->count = count;
    return count;
}

GT_FUNCTION(0x089EC798u, call_held_object_callback_before_release, Void, (Game &game, Ptr<Object_089EC798> self)) {
    const Ptr<Object_089EC798_object> object = self->holder;
    if (object == 0u) return;
    const Ptr<Object_089EC798_answer> answer = object->answer;
    const u32 callback = answer->callback;
    call_address(game, callback, {object});
}

// Class_08CCFA30_construct(this, holder): constructor of a text reader — vtable 0x08CCFA30, the source's two names
// (its virtual +0x108 into +0x4 / +0x8), line 1, the source value +0x10 (func_08A71E28), the rest cleared.
GT_FUNCTION(0x089ECAE0u, Class_08CCFA30_construct, Void, (Game &game, Ptr<Object_089EC798> self, Ptr<Object_08985EE8_1> holder)) {
    self->method_table = methods_08CCFA30;
    GT_FRAME(0x10u);
    for (const u32 at : {4u, 8u}) {
        const Ptr<Object_089ECAE0_source> source = holder->f0;
        if (source == 0u) (void)gt_core_null_object_check(game);
        (void)call_address(game, source->method_table->f108, {self + at, source});
    }
    self->fC = 1u;
    (void)func_08A71E28(game, address_of(self->holder), holder);
    put(game, self + 28u, 0u);
    self->f18 = 0u;
    self->f14 = 0u;
    put8(game, self + 44u, 0u);
    put(game, self + 32u, 0u);
    put8(game, self + 36u, 0u);
    put(game, self + 40u, 0u);
}

// 0x204 (0x089ECBAC, a0 = object, a1 = a source object): stores the vtable 0x08CCFA30 at +0, runs the source's virtual
// +0x108 twice - on the word at word(a1) with this+4, then with this+8 (an assert 0x08A5BB7C(0x08CA7CD0) when it is
// null) - sets +0xC to 1, 0x08A71E28(this + 0x10, a1), and clears +0x14..+0x1C, the byte at +0x24, +0x20, +0x28 and the
// byte at +0x2C. v0 = this + 0x14.
GT_FUNCTION(0x089ECBACu, Class_08CCFA30_construct_2, Word, (Game &game, Ptr<Object_089EC798> self, Ptr<Object_089ECBAC_1> source)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CCFA30;
    const Ptr<Object_089ECBAC_first> first = source->f0;
    if (first == 0u) gt_core_null_object_check(game);
    call_pointer(game, first->method_table->f108, {self + 4u, first});
    const Ptr<Object_089ECBAC_first> second = source->f0;
    if (second == 0u) gt_core_null_object_check(game);
    call_pointer(game, second->method_table->f108, {self + 8u, second});
    self->fC = 1u;
    func_08A71E28(game, address_of(self->holder), source);
    const Ptr<Object_089ECBAC_result> block = self + 0x14u;  // the asm keeps this+0x14 in v0 and clears +8 / +4 of it
    block->f8 = 0u;
    block->f4 = 0u;
    self->f14 = 0u;
    put8(game, self + 0x2Cu, 0u);
    put(game, self + 0x20u, 0u);
    put8(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    return block;
}

// 0x089ECD64 (a0 = this): destructor of a container-like object: stores the vtable 0x08CCFA30, runs 0x089EC798(this), releases the vector at +0x14
// (0x08C0A850 over [+0x14 .. +0x1C), then 0x08A5BC54 with the byte size when it is non-null), the member at +0x10, and two reference-counted
// strings at +8 and +4 (header at pointer - 0xC; count word at -4 via 0x08B60804, freed through 0x08B8542C when it is not above zero).
GT_FUNCTION(0x089ECD64u, Class_08CCFA30_destroy, Void, (Game &game, Ptr<Object_089EC798> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089ECBAC_result> members = self + 0x14u;
    self->method_table = methods_08CCFA30;
    call_held_object_callback_before_release(game, self);
    func_08C0A850(game, self->f14, members->f4);
    const u32 begin = self->f14;
    if (begin != 0u) free_memory(game, begin);
    gt_core_holder_destroy(game, address_of(self->holder));
    const u32 empty = &g_empty_string_sentinel;
    u32 header = self->string_data - 0xCu;
    if (header != empty) {
        const u32 count = exchange_and_add(game, address_of(Ptr<Object_089ECD64_header>(header)->f8), 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, header);
    }
    const u32 answer = self->text;
    header = answer - 0xCu;
    if (header != empty) {
        const u32 count = exchange_and_add(game, address_of(Ptr<Object_089ECD64_header_v2>(header)->f8), 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, header);
    }
}

GT_FUNCTION(0x089ECF44u, copy_string_2, Void, (Game &game, u32 self, u32, Ptr<u32> source)) {
    {
        GT_FRAME(0x10u);
        (void)String_copy(game, self, source);
    }
}

// 0x089ECF70 (a0 = object, source = its argument): a1 = source for the callee; v0 = the caller's a0 (kept in s0).
GT_FUNCTION(0x089ECF70u, copy_string_and_return_self, Word, (Game &game, u32 self, u32, Ptr<u32> source)) {
    GT_FRAME(0x10u);
    String_copy(game, self, source);
    return self;
}

GT_FUNCTION(0x089ECF9Cu, mHScrollbar_the_class, Word, (Game &game)) {
    return g_m_h_scrollbar_class;
}

GT_FUNCTION(0x089ECFA8u, mHScrollbar_holder_class, Word, (Game &game)) {
    return mHScrollbar_the_class(game);
}

GT_FUNCTION(0x089ECFB0u, mHScrollbar_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_h_scrollbar_class = result;
    return result;
}

GT_FUNCTION(0x089ECFD4u, mHScrollbar_forget_class, Word, (Game &game)) {
    g_m_h_scrollbar_class = 0u;
    return ((data_hscrollbar_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089ED020u, mHScrollbar_construct, Void, (Game &game, Ptr<mHScrollbar> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<mHScrollbar> self = value;
        mScrollbar_construct(game, pointer_cast<mScrollbar>(self), 0u);
        self->secondary_method_table = methods_08CC8EA0;
        self->method_table = methods_of_mHScrollbar;
    }
}

GT_FUNCTION(0x089ED060u, mHScrollbar_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_scrollbar_class_record, text_08CA7CF8, 0x150u, 0x089ECFB0u, 0x089ED4B4u, 0x089ECFD4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089ED0BCu, mHScrollbar_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089ED0BC_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mHScrollbar_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089ED1D4u, func_089ED1D4, Word, (Game &game, u32 target, u32 source)) {
    return func_08993BF4(game, target, source);
}

GT_FUNCTION(0x089ED1DCu, func_089ED1DC, Word, (Game &game, u32 target, u32 source)) {
    return func_08993BF4(game, target, source);
}

GT_FUNCTION(0x089ED1E4u, func_089ED1E4, Word, (Game &game, u32 target, u32 source)) {
    return func_08993C04(game, target, source);
}

GT_FUNCTION(0x089ED1ECu, func_089ED1EC, Word, (Game &game, u32 target, u32 source)) {
    return func_08993C04(game, target, source);
}

GT_FUNCTION(0x089ED1F4u, mHScrollbar_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08993BF4(game, out, &g_empty_holder);  // a holder that holds nothing
    mHScrollbar_take_or_empty(game, out, source);
}

// 0x089ED234: call 0x08993BF4(a0, 0x08CF6ED8); tail 0x089ED128(a0, a1).
GT_FUNCTION(0x089ED234u, mHScrollbar_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        func_08993BF4(game, self, &g_empty_holder);
    }
    return mHScrollbar_take_or_empty(game, self, other);
}

GT_FUNCTION(0x089ED2C4u, mHScrollbar_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mHScrollbar> object = allocate_memory(game, 0x150u, 0x4u);
    mHScrollbar_construct(game, object);
    put(game, frame.at(0u), object);
    func_08993BF4(game, out, frame.at(0u));
}

GT_FUNCTION(0x089ED314u, mHScrollbar_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mHScrollbar_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x089ED354u, mHScrollbar_destroy_2, Word, (Game &game, Ptr<mHScrollbar> self)) {
    self->secondary_method_table = methods_08CC8EA0;
    self->method_table = methods_of_mHScrollbar;
    return mScrollbar_destroy_2(game, pointer_cast<mScrollbar>(self));
}

GT_FUNCTION(0x089ED370u, mHScrollbar_destroy, Word, (Game &game, Ptr<mHScrollbar> self)) {
    self->secondary_method_table = methods_08CC8EA0;
    self->method_table = methods_of_mHScrollbar;
    return mScrollbar_destroy_2(game, pointer_cast<mScrollbar>(self));
}

GT_FUNCTION(0x089ED38Cu, mHScrollbar_destroy_and_free, Void, (Game &game, Ptr<mHScrollbar> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mHScrollbar;
        self->secondary_method_table = methods_08CC8EA0;
        mScrollbar_destroy_2(game, pointer_cast<mScrollbar>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089ED4C0u, mHBox_the_class, Word, (Game &game)) {
    return g_m_h_box_class;
}

GT_FUNCTION(0x089ED4CCu, mHBox_holder_class, Word, (Game &game)) {
    return mHBox_the_class(game);
}

GT_FUNCTION(0x089ED4D4u, mHBox_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_h_box_class = result;
    return result;
}

GT_FUNCTION(0x089ED4F8u, mHBox_forget_class, Word, (Game &game)) {
    g_m_h_box_class = 0u;
    return ((data_hbox_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089ED544u, mHBox_construct, Void, (Game &game, Ptr<mHBox> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<mHBox> self = value;
        mDBox_construct(game, pointer_cast<mDBox>(self), 0u);
        self->secondary_method_table = methods_08CC89B0;
        self->method_table = methods_of_mHBox;
    }
}

GT_FUNCTION(0x089ED584u, mHBox_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_box_class_record, text_08CA7D68, 0x140u, 0x089ED4D4u, 0x089ED9D8u, 0x089ED4F8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089ED5E0u, mHBox_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089ED5E0_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mHBox_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089ED6F8u, func_089ED6F8, Word, (Game &game, u32 target, u32 source)) {
    return func_089FE8D8(game, target, source);
}

GT_FUNCTION(0x089ED700u, func_089ED700, Word, (Game &game, u32 target, u32 source)) {
    return func_089FE8D8(game, target, source);
}

GT_FUNCTION(0x089ED708u, func_089ED708, Word, (Game &game, u32 target, u32 source)) {
    return func_089FE8E8(game, target, source);
}

GT_FUNCTION(0x089ED710u, func_089ED710, Word, (Game &game, u32 target, u32 source)) {
    return func_089FE8E8(game, target, source);
}

GT_FUNCTION(0x089ED718u, mHBox_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089FE8D8(game, out, &g_empty_holder);  // a holder that holds nothing
    mHBox_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089ED758u, mHBox_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_089FE8D8(game, self, &g_empty_holder);
    }
    return mHBox_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x089ED7E8u, mHBox_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mHBox> object = allocate_memory(game, 0x140u, 0x4u);
    mHBox_construct(game, object);
    put(game, frame.at(0u), object);
    func_089FE8D8(game, out, frame.at(0u));
}

GT_FUNCTION(0x089ED838u, mHBox_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mHBox_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x089ED878u, mHBox_destroy_2, Word, (Game &game, Ptr<mHBox> self)) {
    self->secondary_method_table = methods_08CC89B0;
    self->method_table = methods_of_mHBox;
    return mDBox_destroy_2(game, pointer_cast<mDBox>(self));
}

GT_FUNCTION(0x089ED894u, mHBox_destroy, Word, (Game &game, Ptr<mHBox> self)) {
    self->secondary_method_table = methods_08CC89B0;
    self->method_table = methods_of_mHBox;
    return mDBox_destroy_2(game, pointer_cast<mDBox>(self));
}

GT_FUNCTION(0x089ED8B0u, mHBox_destroy_and_free, Void, (Game &game, Ptr<mHBox> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mHBox;
        self->secondary_method_table = methods_08CC89B0;
        mDBox_destroy_2(game, pointer_cast<mDBox>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089ED9E4u, mGraphFace_the_class, Word, (Game &game)) {
    return g_m_graph_face_class;
}

GT_FUNCTION(0x089ED9F0u, mGraphFace_holder_class, Word, (Game &game)) {
    return mGraphFace_the_class(game);
}

GT_FUNCTION(0x089ED9F8u, mGraphFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_graph_face_class = result;
    return result;
}

GT_FUNCTION(0x089EDA1Cu, mGraphFace_forget_class, Word, (Game &game)) {
    g_m_graph_face_class = 0u;
    return ((data_graph_face_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089EDA28u, func_089EDA28, Void, (Game &game, Ptr<Object_089EDA28> self, u32 value)) {
    self->f264 = value;
}

GT_FUNCTION(0x089EDABCu, func_089EDABC, Word, (Game &, u32 self)) {
    return self + 568u;
}

GT_FUNCTION(0x089EDAC4u, func_089EDAC4, Word, (Game &, u32 self)) {
    return self + 572u;
}

// Advances a ping-pong animation value between 0 and 1, pausing or looping at the ends.
GT_FUNCTION(0x089EDACCu, mGraphFace_advance_animation_position, Void, (Game &game, Ptr<mGraphFace> self)) {
    const float speed = float_at(game, self + 0x25Cu);
    if (speed == 0.0f) return;
    const float position = speed + float_at(game, self + 0x258u);
    const float limit = static_cast<float>(static_cast<s32>(self->to_point.f0));
    const auto byte = [&game, self](u32 offset) { return static_cast<u32>(u8_at(game, self + offset)); };
    if (limit < position) {
        put_float(game, self + 0x258u, position);
        const u32 reverses = byte(0x261u);
        if (reverses != 0u) {
            put_float(game, self + 0x258u, limit);
            put_float(game, self + 0x25Cu, -speed);
            return;
        }
        const u32 loops = byte(0x260u);
        if (loops == 0u) {
            put_float(game, self + 0x25Cu, 0.0f);
            put_float(game, self + 0x258u, limit);
            return;
        }
        const u32 waited = self->wait_count + 1u;
        const u32 over = static_cast<s32>(self->wait_limit) < static_cast<s32>(waited) ? 1u : 0u;
        self->wait_count = waited;
        if (over == 0u) {
            put_float(game, self + 0x258u, position - speed);
        } else {
            put_float(game, self + 0x258u, 1.0f);
            self->wait_count = 0u;
        }
        return;
    }
    put_float(game, self + 0x258u, position);
    if (!(position < 1.0f)) return;
    const u32 reverses = byte(0x261u);
    if (reverses != 0u) {
        put_float(game, self + 0x258u, 1.0f);
        put_float(game, self + 0x25Cu, -speed);
        return;
    }
    const u32 loops = byte(0x260u);
    if (loops == 0u) {
        put_float(game, self + 0x25Cu, 0.0f);
        put_float(game, self + 0x258u, 1.0f);
        return;
    }
    const u32 waited = self->wait_count + 1u;
    const u32 over = static_cast<s32>(self->wait_limit) < static_cast<s32>(waited) ? 1u : 0u;
    self->wait_count = waited;
    if (over == 0u) {
        put_float(game, self + 0x258u, position - speed);
    } else {
        put_float(game, self + 0x258u, limit);
        self->wait_count = 0u;
    }
}

// func_089A8E94 with other constants:
GT_FUNCTION(0x089EDBD4u, func_089EDBD4, Float, (Game &game, Ptr<Object_089EDBD4> self)) {
    return hot::psp_mul(self->f25C, 60.0f);
}

// Stores f12 / 60 at +0x25C.
GT_FUNCTION(0x089EDBE8u, func_089EDBE8, Void, (Game &game, Ptr<Object_089EDBE8> self, float frame_count)) {
    const float frames = 60.0f;
    const float seconds = frame_count / frames;
    self->f25C = seconds;
}

GT_FUNCTION(0x089EDBFCu, mGraphFace_call_member, Word, (Game &game, Ptr<mGraphFace> self, Ptr<Object_089EDBFC_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089EDBFC_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089EDBFC_slot> slot = object->slot_base + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Module event handler: (1, 0xFFFF) builds the static objects and registers eight name/handler pairs; (0, 0xFFFF) tears down.
GT_FUNCTION(0x089EDC38u, mGraphFace_enlist_class, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1) {
        if (priority != 0xFFFF) return;
        GT_FRAME(0x50);
        const u32 sp = frame.at(0);
        ClassRecord_enlist(game, &g_graph_face_class_record, text_08CA7E14, 0xE70u, 0x089ED9F8u, 0x089EF564u, 0x089EDA1Cu);
        RecursiveLock_reset(game, &g_m_graph_face_point_lock);
        set_entries_and_count_2(game, &g_m_graph_face_type_map, data_graph_face_type_entries);
        set_entries_and_count_2(game, &g_m_graph_face_action_type_map, data_graph_face_action_entries);
        func_0897D534(game, &g_graph_face_class_info, text_08CA7E14, 0x089EFE94u, 0x089EF234u);
        const auto add = [&](Ptr<Object_089EDC38_pair_value_add> pair_value, Ptr<Object_08C0AAC4_2> slot, Ptr<Object_08C0AAA0> object, u32 text) {
            const u32 high = pair_value->f4;
            const u32 low = pair_value->f0;
            slot->low = low;
            slot->high = high;
            init_m(game, object, text, slot);
        };
        add(pointer_cast<Object_089EDC38_pair_value_add>(method_08C8D838), sp + 0x38, &g_08CF585C, text_08CA7E20);
        add(pointer_cast<Object_089EDC38_pair_value_add>(method_08C8D830), sp + 0x30, &g_08CF584C, text_08CA7E2C);
        add(pointer_cast<Object_089EDC38_pair_value_add>(method_08C8D828), sp + 0x28, &g_08CF583C, text_08CA7E38);
        add(pointer_cast<Object_089EDC38_pair_value_add>(method_08C8D820), sp + 0x20, &g_08CF582C, text_08CA7E44);
        add(pointer_cast<Object_089EDC38_pair_value_add>(method_08C8D818), sp + 0x18, &g_08CF581C, text_08CA7E50);
        add(pointer_cast<Object_089EDC38_pair_value_add>(method_08C8D810), sp + 0x10, &g_08CF580C, text_08CA7E5C);
        add(pointer_cast<Object_089EDC38_pair_value_add>(method_08C8D808), sp + 8, &g_08CF57FC, text_08CA7E68);
        add(pointer_cast<Object_089EDC38_pair_value_add>(method_08C8D800), sp, &g_08CF57EC, text_08CA7E78);
        return;
    }
    if (phase == 0 && priority == 0xFFFF) func_08B28BE0(game);
}

// 0x089EDF44: the position of a value along a table of widths: the target is the mean of the first (n - 1) widths (words from
// +0xA6C, n = word +0x264) times (float +0x258 - 1); the result is 1 for each whole width the target passes plus the fraction of
// the one it falls in.
GT_FUNCTION(0x089EDF44u, get_segment_position, Float, (Game &game, Ptr<Object_089E0570_1> object)) {
    const s32 count = static_cast<s32>(object->scale);
    const s32 widths = count - 1;
    float sum = 0.0f;
    for (s32 index = 0; index < widths; ++index) sum = sum + object->widths[index];
    const float mean = sum / static_cast<float>(count);
    const float target = hot::psp_mul(mean, object->scale_override - 1.0f);
    float result = 1.0f;
    float lower = 0.0f;
    for (s32 index = 0; index < widths; ++index) {
        const float width = object->widths[index];
        const float upper = width + lower;
        if (target < upper) {
            result = result + (target - lower) / width;
            break;
        }
        lower = upper;
        result = result + 1.0f;
    }
    return result;
}

GT_FUNCTION(0x089EE028u, mGraphFace_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089EE028_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mGraphFace_holder_class(game);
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

// mGraphFace_holder_from(this, a1): func_089E119C(this, 0x08CF6ED8), then mGraphFace_take_or_empty(this, a1).
GT_FUNCTION(0x089EE140u, mGraphFace_holder_from, Void, (Game &game, u32 self, u32 second)) {
    {
        GT_FRAME(0x10u);
        func_089E119C(game, self, &g_empty_holder);
    }
    mGraphFace_take_or_empty(game, self, second);
}

GT_FUNCTION(0x089EE180u, mGraphFace_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_089E119C(game, self, &g_empty_holder);
    }
    return mGraphFace_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x089EE1C0u, func_089EE1C0, Word, (Game &game, u32 target, u32 source)) {
    return func_089E118C(game, target, source);
}

GT_FUNCTION(0x089EE1C8u, func_089EE1C8, Word, (Game &game, u32 target, u32 source)) {
    return func_089E118C(game, target, source);
}

GT_FUNCTION(0x089EE1D0u, func_089EE1D0, Word, (Game &game, u32 target, u32 source)) {
    return func_089E119C(game, target, source);
}

GT_FUNCTION(0x089EE1D8u, func_089EE1D8, Word, (Game &game, u32 target, u32 source)) {
    return func_089E119C(game, target, source);
}

// Looks up an entry and, when it is the tagged kind, loads it into the object.
GT_FUNCTION(0x089EE1E0u, load_point_data, Word, (Game &game, u32, u32 a1, s32 index, u32 key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mGraphFace_holder_from(game, address_of(local_4), a1);
    u32 object;
    if (index > 0) {
        mBlob_holder_from_2(game, &local_0, key);
        Ptr<Object_089EE1E0_entry> entry = local_0;
        if (entry == 0u) gt_core_null_object_check(game);
        entry = entry->f8.f0[0u].fC;
        gt_core_holder_destroy(game, &local_0);
        if (entry != 0u) {
            if (entry->f0 != 0x544E504Du) {
                return gt_core_holder_destroy(game, &local_4);
            }
            const Ptr<mGraphFace> loader = local_4;
            if (loader == 0u) gt_core_null_object_check(game);
            set_point_data(game, loader, address_of(entry->f8));
        }
    }
    object = local_4;
    Ptr<Object_089EDEDC> checked = object;
    if (object == 0u) {
        gt_core_null_object_check(game);
        checked = local_4;
    }
    if (checked == 0u) gt_core_null_object_check(game);
    compute_segment_lengths(game, object, checked->point_count);
    return gt_core_holder_destroy(game, &local_4);
}

// mGraphFace_set_owner_and_load_images(self): mImageFace_set_owner_value_and_mark_dirty(self); then for each of the two strings self->+0x238 / +0x23C that is not empty,
// unless the object at +0x240 / +0x244 is set and its virtual slot 0x28 agrees, that object is rebuilt:
// get_or_create_value_object(temp, resolve_cached_live_target(self), &string, 0, 0, 1) makes a value object that goes there.
GT_FUNCTION(0x089EE2E4u, mGraphFace_set_owner_and_load_images, Word, (Game &game, Ptr<mGraphFace> self, u32 a1)) {
    GT_FRAME(0x20u);
    u32 result = mImageFace_set_owner_value_and_mark_dirty(game, pointer_cast<mImageFace>(self), a1);
    for (u32 part = 0u; part < 2u; ++part) {
        const Ptr<u32> text = address_of(self->text[part]);
        const Ptr<Object_089EE2E4_slot> slot = self + 0x240u + part * 4u;
        const u32 answer = word(game, *text - 0xCu);
        result = answer;
        if (answer == 0u) continue;
        const u32 object = slot->f0;
        if (object != 0u && (result = call_virtual(game, object, 0x28u, {object}).v0) != 0u) continue;
        const u32 temporary = frame.at(part == 0u ? 4u : 0u);
        const Ptr<Object_089A41A8> owner = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
        get_or_create_value_object(game, temporary, owner, pointer_cast<u32>(text), 0u, 0u, 1u);
        {
            if (slot != temporary) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), word(game, temporary));
            result = gt_core_holder_destroy(game, temporary);
        }
    }
    return result;
}

// mGraphFace_reset_value_and_destroy_tree(self): mImageFace_reset_value_and_destroy_tree(self); then func_089E4C14(temp, 0x08CF6ED8) twice, the first value object going to
// self + 0x240 and the second to self + 0x244.
GT_FUNCTION(0x089EE408u, mGraphFace_reset_value_and_destroy_tree, Word, (Game &game, Ptr<mGraphFace> self, u32 context)) {
    constexpr u32 kSource = &g_empty_holder;
    GT_FRAME(0x30u);
    mImageFace_reset_value_and_destroy_tree(game, pointer_cast<mImageFace>(self), context);
    func_089E4C14(game, frame.at(4u), kSource);
    {
        Ptr<u32> target = self + 0x240u;
        u32 temporary = frame.at(4u);
        if (target != temporary) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(target), word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
    func_089E4C14(game, frame.at(0u), kSource);
    {
        Ptr<u32> target = self + 0x244u;
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(target), word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// 0x089EE49C (a0 = object, a1 = object with a vtable at +0x0). Builds three stack objects through
// 0x089E4BB8, asks the a1 object for a context (0x08A06E94) and calls its +0x108 method, releases
// each stack object whose virtual +0x28 says it is done, then dispatches on the int at +0x22C into
// one of four value writers; the tail releases the three objects and leaves v0 as the last release's.
GT_FUNCTION(0x089EE49Cu, draw_series_by_style, Word, (Game &game, Ptr<Object_089E0570_1> self, Ptr<Object_08809BB0_1> object)) {
    GT_FRAME(0x80u);
    GT_LOCAL(Object_08A5BAD8, local_30, 0x30u);

    const u32 answer = self->fA68;
    u32 result = answer;
    if (answer != 0u) return result;

    const u32 temporary = frame.at(0x2Cu);
    GT_LOCAL(float, scratch, 8u);

    const u32 method = object->method_table->callback;  // the first call's delay slot
    const u32 context_arg = func_08A06E94(game, pointer_cast<Object_08A06E94>(self), 0u);
    low_word_before(game, context_arg); call_address(game, method, {object, context_arg});

    for (u32 slot = temporary; slot != frame.at(0x38u); slot += 4u) func_089E4BB8(game, slot);
    copy_member_under_lock_2(game, frame.at(0x04u), self);
    const u32 fetched = frame.at(0x04u);
    if (temporary != fetched) gt_core_holder_reset(game, temporary, word(game, fetched));
    gt_core_holder_destroy(game, fetched);

    if (address_of(local_30) != self + 0x240u)
        gt_core_holder_reset(game, &local_30, self->f240);
    if (frame.at(0x34u) != self + 0x244u)
        gt_core_holder_reset(game, frame.at(0x34u), self->f244);

    // Drop the three stack objects whose virtual +0x28 answers 0, releasing each one.
    u32 index = 0u;
    Ptr<u32> slot = temporary;
    do {
        const u32 element = *slot;
        index += 1u;
        if (element != 0u) {
            const u32 alive = call_virtual(game, element, 0x28u, {element}).v0;
            if (alive == 0u) {
                func_089E4C14(game, frame.at(0x00u), &g_empty_holder);
                {
                    u32 temporary = frame.at(0x00u);
                    if (slot != temporary) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), word(game, temporary));
                    gt_core_holder_destroy(game, temporary);
                }
            }
        }
        ++slot;
    } while (index != 3u);

    float scale = static_cast<float>(static_cast<s32>(self->scale));
    if (self->use_scale_override != 0u) scale = self->scale_override;
    if (self->scale_mode == 1u) scale = get_segment_position(game, self);
    call_virtual(game, object, 0x110u, {object, (self->f1A0 >> 6) & 3u});

    const u32 point = frame.at(0x24u);
    switch (self->style) {
    case 0: {
            const float level = self->level;
            const u32 count = truncated_word(scale);  // trunc.w.s, mfc1
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &scratch, 0u);
            const float first = scratch;
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, 0u, &scratch);
            const float second = scratch;
            put_float(game, point, first);
            put_float(game, frame.at(0x28u), second);
            draw_line_strips(game, object, address_of(self->line_strips), count, point, temporary, level);
            break;
        }
    case 1: {
            const float level = self->level;
            const u32 count = truncated_word(scale);  // trunc.w.s, mfc1
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &scratch, 0u);
            const float first = scratch;
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, 0u, &scratch);
            const float second = scratch;
            put_float(game, frame.at(0x1Cu), first);
            put_float(game, frame.at(0x20u), second);
            draw_line_segments(game, object, address_of(self->line_strips), count, frame.at(0x1Cu), temporary, level);
            break;
        }
    case 2: {
            const float level = self->level;
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &scratch, 0u);
            const float first = scratch;
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, 0u, &scratch);
            const float second = scratch;
            put_float(game, frame.at(0x14u), first);
            put_float(game, frame.at(0x18u), second);
            draw_thick_polyline(game, object, address_of(self->line_strips), frame.at(0x14u), temporary, scale, level, self->f248, self->f24C, self->f250, self->f254);
            break;
        }
    case 3: {
            // No float argument here: this path sets only a2 (the truncated value), not f12.
            const u32 count = truncated_word(scale);  // trunc.w.s, mfc1
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &scratch, 0u);
            const float first = scratch;
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, 0u, &scratch);
            const float second = scratch;
            put_float(game, frame.at(0x0Cu), first);
            put_float(game, frame.at(0x10u), second);
            draw_scaled_points(game, object, address_of(self->line_strips), count, frame.at(0x0Cu));
            break;
        }
    default: break;
    }

    call_virtual(game, object, 0x114u, {object});
    for (u32 release = frame.at(0x34u);; release -= 4u) {
        result = gt_core_holder_destroy(game, release);
        if (release == temporary) break;
    }
    return result;
}

GT_FUNCTION(0x089EE86Cu, func_089EE86C, Word, (Game &game, Ptr<mGraphFace> self, Ptr<Object_08809BB0_1> object)) {
    return draw_series_by_style(game, pointer_cast<Object_089E0570_1>(self), object);
}

// mSound_menu_se_volume with other constants:
GT_FUNCTION(0x089EE874u, mGraphFace_line_width, Void, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_089EE874_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (static_cast<s32>(count) > 0) {
        (void)mGraphFace_holder_from(game, address_of(local_8), source);
        const Ptr<Object_089EE874_target> target = local_8;
        if (target == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_089EE874_held> held = holder->held_object;
        if (held == 0u) (void)gt_core_null_object_check(game);
        target->f234 = call_pointer(game, held->method_table->f54, {held}).f0;
        gt_core_holder_destroy(game, &local_8);
        return;
    }
    (void)mGraphFace_holder_from(game, address_of(local_0), source);
    const Ptr<Object_089EE874_target_v2> target = local_0;
    if (target == 0u) (void)gt_core_null_object_check(game);
    (void)adhoc_new_float_object(game, address_of(local_4), target->f234);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

// mGraphFace_index(target, source_value, count, holder): a value object made by mGraphFace_holder_from holds a record r (its word; gt_core_null_object_check
// (0x08CA7EB4) when 0). With count > 0, r->+0x258 = holder->+0's virtual slot 0x54 (a float; gt_core_null_object_check(0x08CA7E0C)
// first when that object is 0); otherwise adhoc_new_integer_object(temp, trunc(r->+0x258)) builds a value object that goes to target.
GT_FUNCTION(0x089EE95Cu, mGraphFace_index, Word, (Game &game, u32 target, u32 source_value, u32 count, Ptr<Object_089EE95C_3> holder)) {
    GT_FRAME(0x20u);
    if (signed_of(count) > 0) {
        GT_LOCAL(u32, source, 0u);
        mGraphFace_holder_from(game, address_of(source), source_value);
        const Ptr<Object_089EE95C_record> record = source;
        if (record == 0u) gt_core_null_object_check(game);
        const u32 object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const float answer = call_virtual(game, object, 0x54u, {object}).f0;
        record->f258 = answer;
        return gt_core_holder_destroy(game, &source);
    }
    GT_LOCAL(u32, source, 4u);
    GT_LOCAL(u32, temporary, 8u);
    mGraphFace_holder_from(game, address_of(source), source_value);
    const Ptr<Object_089EE95C_record_v2> record = source;
    if (record == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, address_of(temporary), truncated_word(record->f258));
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
    return gt_core_holder_destroy(game, &source);
}

GT_FUNCTION(0x089EF1E4u, func_089EF1E4, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_graph_face_map_root;
    StringTree_erase_subtree(game, &g_graph_face_property_map, argument_value);
}

GT_FUNCTION(0x089EF234u, func_089EF234, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_graph_face_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

// Registers the script class of `self`: names it (virtual slot 0x108), takes a weak reference to the object of mImageFace_the_class
// into +0x38 in place of the old one, then binds every method name to its native functions. Gives what the last binding gives.
GT_FUNCTION(0x089EF278u, mGraphFace_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    const u32 set_name = self->method_table->registration_method;
    String_from_text(game, text, text_08CA7EB4, frame.at(1u));
    call_address(game, set_name, {self, text});
    const u32 data = word(game, text);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = mImageFace_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08C0B370u);
    register_attribute(game, self, text_08CA7F3C, 0x089EF70Cu, 0x089EF70Cu);
    register_attribute(game, self, text_08CA7E2C, 0x089EE874u, 0x089EE874u);
    register_attribute(game, self, text_08CA7DC8, 0x089EED04u, 0x089EED04u);
    register_fixed_function_member(game, self, text_08CA7F44, 0u, 0x089EE1E0u);
    register_native_method(game, self, text_08CA7F4C, 0x089EEA4Cu);
    register_attribute(game, self, text_08CA7E68, 0x089EFF1Cu, 0x089EFF1Cu);
    register_attribute(game, self, text_08CA7E78, 0x089F00BCu, 0x089F00BCu);
    register_attribute(game, self, text_08CA7F5C, 0x089EF570u, 0x089EF570u);
    register_attribute(game, self, text_08CA7E38, 0x08C0B1D0u, 0x08C0ADECu);
    register_attribute(game, self, text_08CA7E44, 0x08C0B19Cu, 0x08C0ADB8u);
    register_attribute(game, self, text_08CA7E50, 0x08C0B168u, 0x08C0AD84u);
    register_attribute(game, self, text_08CA7E5C, 0x08C0B134u, 0x08C0AD50u);
    register_attribute(game, self, text_08CA7F68, 0x08C0B02Cu, 0x08C0AC18u);
    register_attribute(game, self, text_08CA7F70, 0x08C0AFF8u, 0x08C0ABE4u);
    register_attribute(game, self, text_08CA7F7C, 0x08C0AFC4u, 0x08C0ABB0u);
    register_attribute(game, self, text_08CA7F8C, 0x08C0B100u, 0x08C0AD1Cu);
    register_attribute(game, self, text_08CA7F98, 0x089EE95Cu, 0x089EE95Cu);
    return register_attribute(game, self, text_08CA7FA0, 0x08C0B2A4u, 0x08C0AEF0u);
}

GT_FUNCTION(0x089EFBF0u, mGraphFace_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mGraphFace> object = allocate_memory(game, 0xE70u, 0x4u);
    mGraphFace_construct(game, object);
    put(game, frame.at(0u), object);
    func_089E119C(game, out, frame.at(0u));
}

// 0x089EFC90 (a0 = self): 0x089E20D0(self), vtable 0x08CBF080 at +0, 0x08CBF2BC at +0x38, the float / word fields down
// to +0x262, a 0x100-iteration spin, then +0x264, +0xA68, +0xE68 and +0xE6C cleared. The spin's last `bnel` is not
// taken, so its delay does not run and v0 ends at 0.
GT_FUNCTION(0x089EFC90u, mGraphFace_construct_2, Word, (Game &game, Ptr<mGraphFace> self)) {
    GT_FRAME(0x10u);
    mImageFace_construct_2(game, pointer_cast<mImageFace>(self));
    self->method_table = methods_of_mGraphFace;
    self->secondary_method_table = methods_08CBF2BC;
    self->f234 = 2.0f;
    self->graph_type = 1u;
    self->string = &g_empty_string_table;
    self->text[0u] = &g_empty_string_table;
    self->f230 = 0u;
    func_089E4C14(game, self + 0x240u, &g_empty_holder);
    func_089E4C14(game, self + 0x244u, &g_empty_holder);
    put_float(game, self + 0x254u, 1.0f);
    put_float(game, self + 0x258u, -1.0f);
    put(game, self + 0x248u, 0u);
    put_float(game, self + 0x24Cu, 1.0f);
    put(game, self + 0x250u, 0u);
    put(game, self + 0x25Cu, 0u);
    put8(game, self + 0x260u, 0u);
    put8(game, self + 0x261u, 0u);
    put8(game, self + 0x262u, 0u);
    u32 spin = 0x100u;
    do {
        spin -= 1u;
    } while (spin != 0u);
    self->to_point.f0 = 0u;
    self->fA68 = 0u;
    self->wait_count = 0u;
    self->wait_limit = 0u;
    return spin;
}

GT_FUNCTION(0x089EFE94u, func_089EFE94, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_graph_face_property_map(game);
    }
    func_089EFD70(game, object);
}

} // namespace gt::game
