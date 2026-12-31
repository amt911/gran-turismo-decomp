// Functions from 0880C000 on, in address order.
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x0880C020 (a0 = self): under the lock at self, Holder_copy_2 builds a value object from 0x08CF6ED8 which is assigned
// to the string at self+0x208 and destroyed; self->+0x200 is cleared, func_0886924C(self+0x30, {0, 0}) and
// clear_and_release_children(self+0x30) run, and the unlock ends the function.
GT_FUNCTION(0x0880C020u, reset_locked_member_state, Word, (Game &game, Ptr<Object_0880C020> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_0886924C_1, local_4, 4u);
    gt_libc_page_heap_heap_lock(game, self);
    Holder_copy_2(game, address_of(local_0), &g_empty_holder);
    if (self + 0x208u != address_of(local_0)) gt_core_holder_reset(game, self + 0x208u, local_0);
    gt_core_holder_destroy(game, &local_0);
    self->f200 = 0u;
    local_4.handler = 0u;
    local_4.self = 0u;
    func_0886924C(game, address_of(self->member), &local_4);
    clear_and_release_children(game, address_of(self->member));
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
}

// 0x0880C0AC (a0 = this, a1 = pointer to a word): 0x08B344E0(this); the frame pair {vtable 0x0880C838, this} (or {0, 0} when
// the word is zero) goes to 0x0886924C(this + 0x30, pair); the word is copied to this+0x208 with 0x08A5BAD8 (unless a1 is
// that very address); 0x08B3457C(this).
GT_FUNCTION(0x0880C0ACu, set_signal_handler, Void, (Game &game, Ptr<Object_0880C0AC> self, Ptr<Object_0880C0AC_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0886924C_1, local_0, 0u);
    GT_LOCAL(Object_0886924C_1, local_8, 8u);
    gt_libc_page_heap_heap_lock(game, self);
    if (source->f0 != 0u) {
        local_8.handler = 0x0880C838u;
        local_8.self = self;
        func_0886924C(game, address_of(self->member), &local_8);
    } else {
        local_0.handler = 0u;
        local_0.self = 0u;
        func_0886924C(game, address_of(self->member), &local_0);
    }
    const u32 target = self + 0x208u;
    if (source != target) gt_core_holder_reset(game, target, source->f0);
    gt_libc_page_heap_heap_unlock(game, self);
}

// Registers the script class MSceneFace on `self`: declares its name, keeps a weak reference to the handle of mWidget_the_class
// at +0x38 (releasing the previous one) and binds the native methods.
GT_FUNCTION(0x0880C3A8u, mSceneFace_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 name = frame.at(4u);
    const u32 declare = self->method_table->registration_method;
    String_from_text(game, name, text_08C9848C, frame.at(1u));
    call_address(game, declare, {self, name});
    const u32 data = word(game, name);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {  // not the shared empty string
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = mWidget_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08B88FB8u);
    register_native_method(game, self, text_08C984B0, 0x0880CF40u);
    register_native_method(game, self, text_08C984C0, 0x0880CE2Cu);
    register_native_method(game, self, text_08C984CC, 0x0880CD18u);
    register_native_method(game, self, text_08C984DC, 0x0880D278u);
    register_native_method(game, self, text_08C984EC, 0x0880C134u);
    register_native_method(game, self, text_08C98500, 0x0880C1DCu);
    register_native_method(game, self, text_08C9851C, 0x0880CB68u);
    register_native_method(game, self, text_08C98530, 0x0880C9B8u);
    register_native_method(game, self, text_08C9854C, 0x0880C840u);
    return register_native_method(game, self, text_08C98560, 0x0880C2D4u);
}

// Builds a message from the object's name and one of three optional texts and posts it to the object's target.
GT_FUNCTION(0x0880C584u, post_script_event_message, Word, (Game &game, Ptr<Object_0880C584> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x60);
    const u32 sp = frame.at(0);
    Holder_make_empty(game, sp + 0x24);
    gt_libc_page_heap_heap_lock(game, self);
    if (sp + 0x24 != self + 0x208) gt_core_holder_reset(game, sp + 0x24, self->core_holder);
    const Ptr<Object_08809BB0_1> target = self->target;
    gt_libc_page_heap_heap_unlock(game, self);
    if (word(game, sp + 0x24) == 0 || target == 0) {
        return gt_core_holder_destroy(game, sp + 0x24);
    }
    const auto assign = [&](u32 field, Ptr<u32> holder) {
        const Ptr<Object_0881B068> text = *holder;
        if (field != holder) gt_core_holder_reset(game, field, text);
        gt_core_holder_destroy(game, holder);
    };
    const auto release = [&](Ptr<Object_0880C584_holder_release> holder, u32 flag) {
        const u32 text = holder->f0;
        if (text - 0xC != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, text - 4, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, text - 0xC);
    };
    ArrayObject_make(game, sp + 0x28, 2);
    const Ptr<Object_0880C584_panel> panel = word(game, sp + 0x28);
    if (first != 0) {
        const u32 field = panel->f14;
        adhoc_new_integer_object(game, sp + 0x20, first);
        assign(field, sp + 0x20);
    } else if (second != 0) {
        const u32 field = panel->f14;
        String_from_text(game, sp + 0x18, second, sp + 3);
        StringObject_make(game, sp + 0x1C, sp + 0x18);
        assign(field, sp + 0x1C);
        release(sp + 0x18, sp + 1);
    } else {
        const u32 field = word(game, word(game, sp + 0x28) + 0x14);
        adhoc_new_integer_object(game, sp + 0x14, 0);
        assign(field, sp + 0x14);
    }
    const Ptr<Object_0880C584_view> view = word(game, sp + 0x28);
    if (third != 0) {
        const u32 field = view->f14 + 4;
        String_from_text(game, sp + 0xC, third, sp + 2);
        StringObject_make(game, sp + 0x10, sp + 0xC);
        assign(field, sp + 0x10);
        release(sp + 0xC, sp);
    } else {
        const u32 field = view->f14 + 4;
        func_08A6C348(game, sp + 8, &g_empty_holder);
        assign(field, sp + 8);
    }
    add_new_script_event_2(game, sp + 4, target, self->f204, sp + 0x24, sp + 0x28);
    func_089A9324(game, target, sp + 4);
    gt_core_holder_destroy(game, sp + 4);
    gt_core_holder_destroy(game, sp + 0x28);
    return gt_core_holder_destroy(game, sp + 0x24);
}

GT_FUNCTION(0x0880C838u, func_0880C838, Word, (Game &game, Ptr<Object_0880C584> self, u32 first, u32 second, u32 third)) {
    return post_script_event_message(game, self, first, second, third);
}

// Formats a value built from two objects' fields into the output string (0 when the count is not positive).
GT_FUNCTION(0x0880C840u, MSceneFace_isEntityRenderable, Void, (Game &game, u32 out, u32 source, s32 count, Ptr<Object_0880C840_3> pair_value)) {
    GT_FRAME(0x40u);
    u32 value = 0u;
    if (count > 0) {
        GT_LOCAL(u32, owner_ref, 8u);
        mSceneFace_holder_from_2(game, address_of(owner_ref), source);
        Ptr<Object_0880C840_object> object = pair_value->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 first_ref = frame.at(0xCu);
        call_pointer(game, object->method_table->fC, {first_ref, object});
        object = pair_value->f4;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 second_ref = frame.at(0x10u);
        call_pointer(game, object->method_table->fC, {second_ref, object});
        const Ptr<Object_0880C840_owner> owner = owner_ref;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 found = find_object_value_locked(game, owner->member, first_ref, second_ref);
        const u32 second = word(game, frame.at(0x10u));
        if (second - 0xCu != &g_empty_string_sentinel) {
            const u32 refs = exchange_and_add(game, second - 0x4u, 0xFFFFFFFFu);
            if (static_cast<s32>(refs) <= 0) String_free_block(game, second - 0xCu);
        }
        const u32 first = word(game, frame.at(0xCu));
        if (first - 0xCu != &g_empty_string_sentinel) {
            const u32 refs = exchange_and_add(game, first - 0x4u, 0xFFFFFFFFu);
            if (static_cast<s32>(refs) <= 0) String_free_block(game, first - 0xCu);
        }
        gt_core_holder_destroy(game, &owner_ref);
        value = found;
    }
    GT_LOCAL(u32, text_ref, 4u);
    adhoc_new_bool_object(game, address_of(text_ref), value);
    const u32 text = text_ref;
    if (out != address_of(text_ref)) gt_core_holder_reset(game, out, text);
    gt_core_holder_destroy(game, &text_ref);
}

// 0x0880D564 (a0 = this, a1 = an argument): 0x0896D6A4(this, a1) and 0x0880C020(this->0xE8, a1); when the member at +0xE8 is
// still set, the object at +0xEC is released through its vtable slot 0 and both members are cleared; then the function-local
// static at 0x08D75100 is created once (guard byte 0x08D750F8, 0x08B6441C / 0x08B64494 around the construction, vtable
// 0x08CBCD90) and its address is stored at +0xEC. Unless the construction ran, v0 and v1 are the relocated `lui` leftover
// 0x08D70000.
GT_FUNCTION(0x0880D564u, mSceneFace_reset_widget_and_member_holder, Word, (Game &game, Ptr<mSceneFace> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    mWidget_reset_value_and_destroy_tree(game, pointer_cast<Object_08969B48>(self), argument_value);
    const Ptr<Object_0880D564_member> member = address_of(self->fE8);
    u32 result = reset_locked_member_state(game, member->locked_member);
    const Ptr<Object_0880C020> current = member->locked_member;
    if (current == 0u) return result;
    const Ptr<u32> held = member->held_value;
    if (held != 0u) {
        call_virtual(game, held, 0u, {held, current});
        member->held_value = 0u;
        member->locked_member = 0u;
        member->locked_member = 0u;
    } else {
        member->locked_member = 0u;
    }
    constexpr Ptr<u8> guard = pointer_cast<u8>(&g_scene_face_is_ready);
    constexpr Ptr<u32> instance = &g_scene_face_methods;
    constexpr u32 upper = 0x08D70000u; // `lui` of the guard / instance address
    const u32 created = static_cast<u32>(static_cast<s32>(static_cast<s8>(*guard)));
    if (created == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(guard))) != 0u) {
        *instance = methods_08CBCD90;
        result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(guard)));
    } else {
        result = upper;
    }
    member->held_value = instance;
    return result;
}

GT_FUNCTION(0x0880D62Cu, mPaintingBooth_the_class, Word, (Game &game)) {
    return g_painting_booth_class;
}

GT_FUNCTION(0x0880D638u, mPaintingBooth_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_painting_booth_class = result;
    return result;
}

GT_FUNCTION(0x0880D65Cu, mPaintingBooth_forget_class, Word, (Game &game)) {
    g_painting_booth_class = 0u;
    return ((data_painting_booth_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x0880D668u, mPaintingBooth_holder_class, Word, (Game &game)) {
    return mPaintingBooth_the_class(game);
}

GT_FUNCTION(0x0880D670u, mPaintingBooth_construct_2, Word, (Game &game, Ptr<mPaintingBooth> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<mPaintingBooth> self = value;
        mWidget_construct_2(game, pointer_cast<mWidget>(self));
        self->second_method_table = methods_08CB9788;
        self->method_table = methods_of_mPaintingBooth;
        return methods_08CB9788;
    }
}

GT_FUNCTION(0x0880D6ACu, mPaintingBooth_construct, Void, (Game &game, Ptr<mPaintingBooth> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<mPaintingBooth> self = value;
        mWidget_construct_2(game, pointer_cast<mWidget>(self));
        self->second_method_table = methods_08CB9788;
        self->method_table = methods_of_mPaintingBooth;
    }
}

GT_FUNCTION(0x0880D6E8u, mPaintingBooth_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_painting_booth_class_record, text_08C985D0, 0xF0u, 0x0880D638u, 0x0880DB3Cu, 0x0880D65Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x0880D744u, mPaintingBooth_take_if_class, Word, (Game &game, u32 out, Ptr<Object_0880D744_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mPaintingBooth_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x0880D85Cu, func_0880D85C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x0880D864u, func_0880D864, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x0880D86Cu, func_0880D86C, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0880D874u, func_0880D874, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0880D87Cu, mPaintingBooth_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_7(game, out, &g_empty_holder);  // a holder that holds nothing
    mPaintingBooth_take_or_empty(game, out, source);
}

GT_FUNCTION(0x0880D8BCu, mPaintingBooth_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_7(game, self, &g_empty_holder);
    }
    return mPaintingBooth_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x0880D8FCu, mPaintingBooth_new_object, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<mPaintingBooth> block = allocate_memory(game, 0xF0u, 4u);
    mPaintingBooth_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy_7(game, self, frame.at(0u));
}

GT_FUNCTION(0x0880D94Cu, mPaintingBooth_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mPaintingBooth> object = allocate_memory(game, 0xF0u, 0x4u);
    mPaintingBooth_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy_7(game, out, frame.at(0u));
}

GT_FUNCTION(0x0880D99Cu, mPaintingBooth_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mPaintingBooth_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x0880D9DCu, mPaintingBooth_destroy_2, Word, (Game &game, Ptr<mPaintingBooth> self)) {
    self->second_method_table = methods_08CB9788;
    self->method_table = methods_of_mPaintingBooth;
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

GT_FUNCTION(0x0880D9F8u, mPaintingBooth_destroy, Word, (Game &game, Ptr<mPaintingBooth> self)) {
    self->second_method_table = methods_08CB9788;
    self->method_table = methods_of_mPaintingBooth;
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

// mRenderControlFace_destroy_and_free with other constants:
GT_FUNCTION(0x0880DA14u, mPaintingBooth_destroy_and_free, Void, (Game &game, Ptr<mPaintingBooth> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mPaintingBooth;
        self->second_method_table = methods_08CB9788;
        mWidget_destroy_2(game, pointer_cast<mWidget>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x0880DB48u, mRaceDisplayFace_the_class, Word, (Game &game)) {
    return g_race_display_face_class;
}

GT_FUNCTION(0x0880DB54u, mRaceDisplayFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_race_display_face_class = result;
    return result;
}

GT_FUNCTION(0x0880DB78u, mRaceDisplayFace_forget_class, Word, (Game &game)) {
    g_race_display_face_class = 0u;
    return ((data_race_display_face_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x0880DB84u, mRaceDisplayFace_holder_class, Word, (Game &game)) {
    return mRaceDisplayFace_the_class(game);
}

GT_FUNCTION(0x0880DB8Cu, set_source_object_2, Void, (Game &game, Ptr<Object_0880DB8C> member, u32 object)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_0880DB8C> self = member;
        const u32 source = object;
        u32 value = 0u;
        self->source_object = source;
        if (source != 0u) value = func_0885EE58(game, source);
        self->f4 = value;
        self->f8 = 0u;
    }
}

// 0x0880DDC0 (initialize = 1, value = 0xFFFF): for that pair of arguments the graphics-library initialiser 0x08A92114 runs with
// 0x08CE29D4, 0x08C986A4, 0xF0, 0x0880DB54, 0x0880FBF4 and 0x0880DB78 and the four words at 0x08CE29F0 are cleared; v0
// ends as 1, 0xFFFF or 0x08CE29F0, whichever test the original left it at.
GT_FUNCTION(0x0880DDC0u, mRaceDisplayFace_enlist_class, Word, (Game &game, u32 initialize, u32 value)) {
    GT_FRAME(0x10u);
    Ptr<Object_0880DDC0_result> result = 1u;
    if (initialize == 1u) {
        const u32 second = value;
        result = 0xFFFFu;
        if (second == 0xFFFFu) {
            ClassRecord_enlist(game, &g_race_display_face_class_record, text_08C986A4, 0xF0u, 0x0880DB54u, 0x0880FBF4u, 0x0880DB78u);
            const Ptr<Object_0880DDC0_result> block = pointer_cast<Object_0880DDC0_result>(&g_blank_display_record);
            block->fC = 0u;
            block->f0 = 0u;
            block->f4 = 0u;
            block->f8 = 0u;
            result = block;
        }
    }
    return result;
}

GT_FUNCTION(0x0880DE40u, func_0880DE40, Void, (Game &game, Ptr<Object_0880DE40> self)) {
    self->f8 = 0u;
}

// 0x0880DE48: takes a 0x3C-byte record (copied out of a caller-provided block through 0x08B10170) and, unless the first
// word is set, converts two ints to float, asks 0x08B67C24 for a sin/cos pair at the angle at +0x74, and writes the 3x3
// basis at this+0x248 (the +0x18 / +0x1C entries are the 0.5-scaled integer centres minus the rotated ones).
GT_FUNCTION(0x0880DE48u, set_map_transform_matrix, Void, (Game &game, Ptr<Object_0880DE48> self, u32 attribute)) {
    GT_FRAME(0x130u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    build_file_record_with_empty_ranges(game, frame.at(0xC0), attribute, frame.at(0x50), 0x38u, 1u);
    for (u32 i = 0; i < 0x3Cu; ++i) {
        put8(game, frame.at(0x10) + i, u8_at(game, frame.at(0xC0) + i));
    }
    if (word(game, frame.at(0x10)) != 0u) return;
    const u32 node = self->nodes[29u];
    get_rectangle_by_mode(game, node, 0u, 0u, frame.at(8), 0u);
    get_rectangle_by_mode(game, self->nodes[29u], 0u, 0u, 0u, frame.at(8));
    const float total_x = static_cast<float>(word(game, frame.at(0x60)));
    const float total_y = static_cast<float>(word(game, frame.at(0x64)));
    const float pivot_x = float_at(game, frame.at(0x68));
    const float pivot_y = float_at(game, frame.at(0x6Cu));
    const float scale = float_at(game, frame.at(0x70));
    // the angle is in degrees
    compute_sine_and_cosine(game, &local_0, &local_4, hot::psp_mul(float_at(game, frame.at(0x74)), float_of(0x3C8EFA35u)));
    const float sine = local_0;
    const float cosine = local_4;
    const float half = 0.5f;
    const float scaled_cosine = hot::psp_mul(scale, cosine);
    const float scaled_sine = hot::psp_mul(scale, sine);
    // the pivot, scaled and rotated, is taken from the centre
    const float rotated_y = hot::psp_mul(pivot_x, scaled_sine) + hot::psp_mul(pivot_y, scaled_cosine);
    const float offset_x = hot::psp_mul(total_x, half) - (hot::psp_mul(pivot_x, scaled_cosine) - hot::psp_mul(pivot_y, scaled_sine));
    const float offset_y = hot::psp_mul(total_y, half) - rotated_y;
    const Ptr<Object_0880DE48_matrix> matrix = address_of(self->matrix);
    matrix->row0_cosine = scaled_cosine;
    matrix->row0_sine = scaled_sine;
    matrix->f8 = 0u;
    matrix->row1_negative_sine = -scaled_sine;
    matrix->row1_cosine = scaled_cosine;
    matrix->f14 = 0u;
    matrix->offset_x = offset_x;
    matrix->offset_y = offset_y;
    matrix->f20 = 0u;
}

// 0x0880E0F8 (a0 = an object, window / slot = two values, a3 = an index, f12 / f13 / f14 = floats): the object's table (word +0) holds 16-byte rows;
// the row (a3 - (trunc(float +8 of the table) - 1)) is passed to 0x089DB078(window, slot, slot, a3', row floats); then 0x089DAEA0(window, slot, f12 =
// the first float, f13 = the second, f14 = row[2] * the table's first float * the third float, f15 = the third float * (row[3] * the table's
// second float)) runs and f0 = f14 + the first float.
GT_FUNCTION(0x0880E0F8u, set_scaled_glyph_quad, Float, (Game &game, Ptr<Object_0880E0F8> self, Ptr<mImageShape> window, u32 slot, u32 index, float first, float second, float third)) {
    GT_FRAME(0x30u);
    u32 row = self->row_table;
    const u32 whole = truncated_word(float_at(game, row + 8u));
    index = (index - (whole - 1u)) << 4;
    row += index;
    set_texcoord_rect(game, window, slot, float_at(game, row), float_at(game, row + 4u), float_at(game, row + 8u), float_at(game, row + 0xCu));
    const Ptr<Object_0880E0F8_row> table = self->row_table;
    float scaled = hot::psp_mul(float_at(game, row + 8u), table->glyphs[0u].x);
    float other = hot::psp_mul(float_at(game, row + 0xCu), table->glyphs[0u].y);
    scaled = hot::psp_mul(scaled, third);
    other = hot::psp_mul(third, other);
    set_vertex_rect(game, window, slot, first, second, scaled, other);
    return scaled + first;
}

// place_list_markers(self, q): positions the markers of a list on the window w = self[0x9C]. wanted = func_08893684(self[4], 0) (kept at sp[0x10]); n = the signed halfword q[4]; when get_vertex_count(w) is not 2 * n the window is prepared: w[0xE8] = 6, resize_vertices(w, 2 * n), resize_texture_coords(w, 2 * n). For k = 0..n-1 (entries j = the signed halfword q[0x558 + 2 * (n - 1 - k)]): (x, y) = the floats q[0x2288 + 8 * j], q[0x228C + 8 * j] go through transform_point2_copy(sp + 4, self + 0x248, sp + 4);
// highlight = 1.0f when the byte q[j] is 1, else 0.0f; when j equals wanted: bit 14 of self[0xA0][0xE0] is set when highlight was above 0.0f (cleared otherwise), highlight becomes 0.0f and set_bounds_2(self[0xA0], sp, 0, 0, 0) runs with sp[0] = x' - 5.0f and then set_bounds_2(self[0xA0], 0, sp, 0, 0) with sp[0] = y' - 5.0f (x', y' = the transformed pair); then set_texcoord_rect(w, 2 * k; f12 = f13 = 0.0f, f14 = f15 = highlight) and set_vertex_rect(w, 2 * k; f12 = x' - 3.0f, f13 = y' - 3.0f, f14 = f15 = 6.0f (0x40C00000)). At the end w[0xE0] |= 0x4000 (v0 = that value).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (signed_of(count - 1u) >= 0) {`; `const float mark = (sext8(byte_u(rt, q + j)) ^ 1u) == 0u ? 1.0f : 0.0f;`; `put(rt, overlay + 0xE0u, (word(rt, overlay + 0xE0u) & ~0x4000u) | (lit ? 0x4000u : 0u));`
GT_FUNCTION(0x0880E1E0u, place_list_markers, Void, (Game &game, Ptr<Object_0880E1E0> self, Ptr<Object_0880E1E0_1> q)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(u32, local_10, 0x10u);
    const Ptr<mImageShape> window = self->window;  // the delay slot of the first jal
    const u32 wanted = func_08893684(game, self->f4, 0u);
    local_10 = wanted;
    const u32 count = static_cast<u32>(static_cast<s32>(static_cast<s16>(q->count)));
    const u32 doubled = count << 1u;
    if (get_vertex_count(game, window) != doubled) {
        window->digit_count = 6u;
        resize_vertices(game, window, doubled);
        resize_texture_coords(game, window, doubled);
    }
    if (signed_of(count - 1u) >= 0) {
        u32 entry = q + ((count - 1u) << 1u) + 0x558u;
        const u32 pair = frame.at(4u);
        for (u32 k = 0u; k != count;) {
            const u32 j = static_cast<u32>(static_cast<s32>(static_cast<s16>(*Ptr<u16>{entry})));
            const float mark = (static_cast<u32>(static_cast<s32>(static_cast<s8>(q->flags[j]))) ^ 1u) == 0u ? 1.0f : 0.0f;
            float highlight = mark;
            put(game, pair, q->f2288[j].f0);
            const u32 slot = k << 1u;
            entry -= 2u;
            put(game, frame.at(8u), q->f2288[j].f4);  // the delay slot of the jal
            transform_point2_copy(game, pair, address_of(self->point), pair);
            ++k;
            if (word(game, frame.at(0x10u)) == j) {
                const bool lit = 0.0f < highlight;
                highlight = 0.0f;
                const Ptr<Object_0880E1E0_overlay> overlay = self->overlay;
                overlay->flags = (overlay->flags & ~0x4000u) | (lit ? 0x4000u : 0u);
                local_0 = float_at(game, pair) - 5.0f;
                set_bounds_2(game, pointer_cast<Object_08808D54>(self->overlay), &local_0, 0u, 0u, 0u);
                local_0 = float_at(game, frame.at(8u)) - 5.0f;
                set_bounds_2(game, pointer_cast<Object_08808D54>(self->overlay), 0u, &local_0, 0u, 0u);
            }
            set_texcoord_rect(game, window, slot, 0.0f, 0.0f, highlight, highlight);
            set_vertex_rect(game, window, slot, float_at(game, frame.at(4u)) - 3.0f, float_at(game, frame.at(8u)) - 3.0f, 6.0f, 6.0f);
        }
    }
    const u32 flags = window->flags | 0x4000u;
    window->flags = flags;
}

// update_gauge_shape(self; f12 = x): positions the five cells of a gauge on the window w = self[0x3C] (nothing when null). get_rectangle_by_mode(w, 0, 0, sp, sp + 4) fills the pair (sp[0], sp[4]); the cell table sp[8..0x2F] (five pairs) starts as (0.5f, 1.0f), (0.0f, 1.0f), (0.0f, 0.0f), (1.0f, 0.0f), (1.0f, 1.0f). When get_vertex_count(w) is not 5 the window is prepared: w[0xE8] = 5, resize_vertices(w, 5), resize_texture_coords(w, 5), then for cells 0 and 1 set_texcoord(w, k; the cell pair) and set_vertex(w, k; cell * (sp[0], sp[4])).
// x is clamped to 0.0f .. 2.0f (the ones that are not below 2.0f give 180.0f, else x * 90.0f); r = that * 0.017453292f (0x3C8EFA35). x < 0.5f: n = 3 and cell 2 = (sp[0x10], 1.0f - 1.41421356f * compute_cosine(r)); x < 1.5f: n = 4 and cell 3 = (sp[0x1C], 0.5f * (1.0f - 1.41421356f * compute_sine(r))); x < 2.0f: n = 5 and cell 4 = (sp[0x20], 1.0f - 1.41421356f * compute_cosine(r)); the other x leave n = 5 (the constant is set in the delay slot of the third test). Then for k = 2..4 the cell (k < n ? k : 0) goes through set_texcoord(w, k; the cell pair) and set_vertex(w, k; cell * (sp[0], sp[4])); v0 = (5 <u n) = 0.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (window == 0u) return;`; `if (x < 0.0f) {`; `else if (x < 2.0f) {`; `else {`; `if (x < 0.5f) {`; `else if (x < 1.5f) {`; `if (x < 2.0f) {`.
GT_FUNCTION(0x0880E400u, update_gauge_shape, Void, (Game &game, Ptr<Object_0880E400> self, float x)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const Ptr<mImageShape> window = self->window;
    if (window == 0u) return;
    const u32 cells = frame.at(8u);
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(window), 0u, 0u, &local_0, &local_4);
    put_float(game, frame.at(8u), 0.5f);
    put_float(game, frame.at(0x2Cu), 1.0f);
    put_float(game, frame.at(0xCu), 1.0f);
    put(game, frame.at(0x10u), 0u);
    put_float(game, frame.at(0x14u), 1.0f);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    put_float(game, frame.at(0x20u), 1.0f);
    put(game, frame.at(0x24u), 0u);
    put_float(game, frame.at(0x28u), 1.0f);
    if (get_vertex_count(game, window) != 5u) {
        window->digit_count = 5u;
        resize_vertices(game, window, 5u);
        resize_texture_coords(game, window, 5u);
        for (u32 k = 0u; k != 2u; ++k) {
            const u32 cell = frame.at(8u + 8u * k);
            set_texcoord(game, window, k, float_at(game, cell), float_at(game, cell + 4u));
            const float a = hot::psp_mul(float_at(game, cell), local_0);
            const float b = hot::psp_mul(float_at(game, cell + 4u), local_4);
            set_vertex(game, window, k, a, b);
        }
    }
    float radians;
    if (x < 0.0f) {
        x = 0.0f;
        radians = hot::psp_mul(x, 90.0f);
    } else if (x < 2.0f) {
        radians = hot::psp_mul(x, 90.0f);
    } else {
        x = 2.0f;
        radians = std::bit_cast<float>(0x43340000u);
    }
    radians = hot::psp_mul(radians, std::bit_cast<float>(0x3C8EFA35u));
    u32 n;
    if (x < 0.5f) {
        n = 3u;
        const float s = compute_cosine(game, radians);
        put_float(game, frame.at(0x1Cu), 1.0f - hot::psp_mul(s, std::bit_cast<float>(0x3FB504F3u)));
        put(game, frame.at(0x18u), word(game, frame.at(0x10u)));
    } else if (x < 1.5f) {
        n = 4u;
        const float s = compute_sine(game, radians);
        const float t = hot::psp_mul(1.0f - hot::psp_mul(s, std::bit_cast<float>(0x3FB504F3u)), 0.5f);
        put(game, frame.at(0x24u), word(game, frame.at(0x1Cu)));
        put_float(game, frame.at(0x20u), t);
    } else {
        n = 5u;
        if (x < 2.0f) {
            const float s = compute_cosine(game, radians);
            put_float(game, frame.at(0x2Cu), 1.0f - hot::psp_mul(s, std::bit_cast<float>(0x3FB504F3u)));
            put(game, frame.at(0x28u), word(game, frame.at(0x20u)));
        }
    }
    for (u32 k = 2u; k != 5u; ++k) {
        const u32 cell = cells + 8u * (k < n ? k : 0u);
        set_texcoord(game, window, k, float_at(game, cell), float_at(game, cell + 4u));
        const float a = hot::psp_mul(float_at(game, cell), local_0);
        const float b = hot::psp_mul(float_at(game, cell + 4u), local_4);
        set_vertex(game, window, k, a, b);
    }
}

GT_FUNCTION(0x0880EFB4u, mRaceDisplayFace_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_0880EFB4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = mRaceDisplayFace_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0880F060u, func_0880F060, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x0880F068u, func_0880F068, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x0880F070u, func_0880F070, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0880F078u, func_0880F078, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0880F080u, mRaceDisplayFace_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_7(game, out, &g_empty_holder);  // a holder that holds nothing
    mRaceDisplayFace_take_or_empty(game, out, source);
}

GT_FUNCTION(0x0880F0C0u, mRaceDisplayFace_holder_from_2, Void, (Game &game, Ptr<Object_0880F0C0> out, u32 source)) {
    Holder_copy_7(game, out, &g_empty_holder);  // a holder that holds nothing
    mRaceDisplayFace_take_or_empty(game, out, source);
}

// mRaceDisplayFace_setup(_, _, n, x): with n > 0: a holder made by mRaceDisplayFace_holder_from_2 (gt_core_null_object_check(message) when null); its +0xE8 member and a second holder
// mOrganizer_holder_from(&h2, x) whose object's func_088294D0 goes to set_source_object_2(member, .); both holders released.
GT_FUNCTION(0x0880F100u, mRaceDisplayFace_setup, Void, (Game &game, u32, u32 source, u32 n, u32 x)) {
    if (static_cast<s32>(n) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_0880F0C0, first, 4u);
    (void)mRaceDisplayFace_holder_from_2(game, &first, source);
    const Ptr<Object_0880F100_holder_object> holder_object = first.f0;
    if (holder_object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0880DB8C> member = holder_object->member;
    (void)mOrganizer_holder_from(game, &local_0, x);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 value = func_088294D0(game, object);
    (void)set_source_object_2(game, member, value);
    (void)gt_core_holder_destroy(game, &local_0);
    (void)gt_core_holder_destroy(game, &first.f0);
}

// mRaceDisplayFace_setCountdownOffset(_, _, n, x): with n > 0: a holder made by mRaceDisplayFace_holder_from_2 (gt_core_null_object_check(message) when null) and the object of *x (likewise);
// func_08893638(the member +0x4 of the holder's +0xE8 when set, the virtual +0x3C of the object) ; released.
GT_FUNCTION(0x0880F2C8u, mRaceDisplayFace_setCountdownOffset, Void, (Game &game, u32, u32 source, u32 n, Ptr<Object_0880F2C8_3> x)) {
    if (static_cast<s32>(n) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0880F0C0, local_0, 0u);
    (void)mRaceDisplayFace_holder_from_2(game, &local_0, source);
    const Ptr<Object_0880F2C8_holder_object> holder_object = local_0.f0;
    if (holder_object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0880F2C8_object> object = x->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0880F2C8_member> member = holder_object->member;
    const u32 result = call_pointer(game, object->f0->f3C, {object}).v0;
    const Ptr<Object_08893638> target = member->target;
    if (target != 0u) (void)func_08893638(game, target, result);
    (void)gt_core_holder_destroy(game, &local_0.f0);
}

// enter_race_display_mode_one(self, other): sets bit 0x4000 of self->+0x15C->+0xE0; the objects +0x18C, +0x190 and the three at +0x180
// get their virtual slot 0x1A8 (o, 1) and mActor_restart(o); set_color_2(self->+0xD0 / +0xD4, self->+0x23C); bit 0x4000
// of +0xE0 is cleared on the 10 objects at +0xDC; self->+0x26C = other->+0x8C; then a tail jump to
// play_sound_by_key(0x08C9876C, 0x7FFFFFFF; f12 = 0, f13 = 1.0, f14 = self->+0x2D4).
GT_FUNCTION(0x0880F6B0u, enter_race_display_mode_one, Void, (Game &game, Ptr<Object_0880DBCC> self, Ptr<Object_0880F6B0_1> other, u32)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0880F6B0_flags> flags = self->flags;
    flags->flags |= 0x4000u;
    const auto refresh = [&](Ptr<Object_0880DBCC_first_slot> slot) {
        const Ptr<Object_089D83F4> object = slot->f0;
        call_virtual(game, object, 0x1A8u, {object, 1u});
        mActor_restart(game, slot->f0);
    };
    refresh(address_of(self->slots[3u]));
    refresh(address_of(self->slots[4u]));
    const Ptr<mImageShape> second = self->second_shape;
    set_color_2(game, self->first_shape, self->color);
    set_color_2(game, second, self->color);
    for (u32 index = 0u; index < 10u; ++index) {
        const Ptr<Object_0880F6B0_object> object = self->fDC[index];
        object->fE0 &= ~0x4000u;
    }
    for (u32 index = 0u; index < 3u; ++index) refresh(address_of(self->slots[index]));
    const float scale = self->scale;
    self->previous_throttle = other->digit_count;
    const float next_f0 = 0.0f;
    const float next_f1 = 1.0f;
    frame.close();
    play_sound_by_key(game, text_08C9876C, 0x7FFFFFFFu, next_f0, next_f1, scale);
}

// enter_race_display_high_mode(self, source): resets the objects at self->+0x18C/+0x190 and self->+0x180.. via slot 0x1A8 and mActor_restart,
// calls set_color_2 on self->+0xD0/+0xD4 with self->+0x23C+0xC0, copies source->+0x8C to self->+0x26C, and runs
// show_indexed_widget_pair(9..0) and hide_indexed_widget_group(0..n-1). Then it calls play_sound_by_key twice with scale self->+0x2D4 by source->+0xAC.
GT_FUNCTION(0x0880F7E0u, enter_race_display_high_mode, Void, (Game &game, Ptr<Object_0880DBCC> self, Ptr<Object_0880F6B0_1> source)) {
    GT_FRAME(0x20u);
    for (const u32 offset : {0x18Cu, 0x190u}) {
        const u32 object = word(game, self + offset);
        call_virtual(game, object, 0x1A8u, {object, 0u});
        mActor_restart(game, word(game, self + offset));
    }
    const Ptr<mImageShape> first = self->first_shape;
    const Ptr<mImageShape> second = self->second_shape;
    set_color_2(game, first, self->color + 0xC0u);
    set_color_2(game, second, self->color + 0xC0u);
    for (u32 index = 0u; index != 3u; ++index) {
        const u32 object = self->slots[index].f0;
        call_virtual(game, object, 0x1A8u, {object, 1u});
        mActor_restart(game, self->slots[index].f0);
    }
    self->previous_throttle = source->digit_count;
    const u32 count = truncated_word(psp_mul(source->fB0, 10.0f));
    for (s32 index = 9; index != -1; --index) show_indexed_widget_pair(game, self, static_cast<u32>(index));
    if (signed_of(count) > 0) {
        for (u32 index = 0u; index != count; ++index) hide_indexed_widget_group(game, self, index);
    }
    const u32 mode = source->mode;
    const float scale = self->scale;
    play_sound_by_key(game, mode == 0u ? text_08C98778.address : text_08C98788.address, 0x7FFFFFFFu, 0.0f, 1.0f, scale);
    u32 text;
    switch (source->mode) {
    case 1u: text = pointer_cast<Object_0881B068>(text_08C987AC); break;
    case 2u: text = pointer_cast<Object_0881B068>(text_08C987A4); break;
    case 3u: text = pointer_cast<Object_0881B068>(text_08C9879C); break;
    case 4u: text = pointer_cast<Object_0881B068>(text_08C98790); break;
    default: text = pointer_cast<Object_0881B068>(text_08C987B4); break;
    }
    frame.close();
    return play_sound_by_key(game, text, 0x7FFFFFFFu, 0.0f, 1.0f, self->scale);
}

// Sets up a screen: asks for its name, releases the old child, takes the new one and registers its script methods.
GT_FUNCTION(0x0880FA20u, mRaceDisplayFace_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0880FA20_table> table = self->method_table;
    const u32 name = frame.at(0x4u);
    const u32 name_method = table->registration_method;
    String_from_text(game, name, text_08C986F4, frame.at(0x1u));
    call_address(game, name_method, {self, name});
    const u32 data = word(game, frame.at(0x4u));
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 references = exchange_and_add(game, data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> child = mWidget_the_class(game);
    if (child != 0u) gt_core_object_retain_weak(game, child);
    const Ptr<Object_08808D54> old_child = word(game, self + 0x38u);
    if (old_child != 0u) gt_core_object_release_weak(game, old_child);
    put(game, self + 0x38u, child);
    register_method_by_symbol(game, self, &g_method_symbol, 0x0880FE54u);
    register_native_method(game, self, text_08C987BC, 0x0880F100u);
    register_native_method(game, self, text_08C987C4, 0x088152F8u);
    register_native_method(game, self, text_08C987CC, 0x0880F1A8u);
    register_native_method(game, self, text_08C987D0, 0x0880FC00u);
    register_native_method(game, self, text_08C987DC, 0x08811D30u);
    register_native_method(game, self, text_08C987E8, 0x0880F1F4u);
    register_native_method(game, self, text_08C987FC, 0x0880F27Cu);
    register_native_method(game, self, text_08C98804, 0x0880F2C8u);
    register_native_method(game, self, text_08C98818, 0x0880F364u);
    return register_attribute(game, self, text_08C98828, 0x0880F470u, 0x0880F470u);
}

// Script call: converts the first argument to a string and passes it to the widget at +0xE8.
GT_FUNCTION(0x0880FC00u, mRaceDisplayFace_setMapInfo, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_0880FC00_3> arguments)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_0880F0C0, local_8, 8u);
    if (static_cast<s32>(count) <= 0) return;
    mRaceDisplayFace_holder_from_2(game, &local_8, source);
    const Ptr<Object_0880FC00_owner> owner = local_8.f0;
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0880FC00_object> object = arguments->f0;
    const Ptr<Object_0880DE48> widget = owner->widget;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0880FC00_table> table = object->table;
    call_pointer(game, table->callback, {address_of(local_4), object});
    set_map_transform_matrix(game, widget, local_4);
    const u32 text = local_4;
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 references = exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, header);
    }
    gt_core_holder_destroy(game, &local_8.f0);
}

GT_FUNCTION(0x0880FE04u, mRaceDisplayFace_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceDisplayFace> object = allocate_memory(game, 0xF0u, 0x4u);
    mRaceDisplayFace_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy_7(game, out, frame.at(0u));
}

GT_FUNCTION(0x0880FE54u, mRaceDisplayFace_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mRaceDisplayFace_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0880FE94u, mRaceDisplayFace_new_object_2, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceDisplayFace> block = allocate_memory(game, 0xF0u, 4u);
    mRaceDisplayFace_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy_7(game, self, frame.at(0u));
}

// mRaceDisplayFace_construct_2(this = a0): 0x0896BDF8(this), vtables 0x08CB97A8 at +0 and 0x08CB99E0 at +0x38, a 0x2E0-byte block
// (0x08B62344) cleared and set up (its +0x230 and +0x23C pairs zeroed, +0x26C = -1, +0x290 = 0x5B8D7F,
// +0x2CA = 4, +0x2D4 = 1.0f, +0x2C8 = 0, then 0x08A76AA0(block + 0x2D8)) and stored at +0xE8; the static at
// 0x08D75110 (vtable 0x08CBCFE8) behind the guard 0x08D75108 goes at +0xEC.
GT_FUNCTION(0x0880FEE4u, mRaceDisplayFace_construct_2, Word, (Game &game, Ptr<mRaceDisplayFace> self)) {
    constexpr u32 kGuard = &g_race_display_face_is_ready;
    constexpr u32 kStatic = &g_race_display_face_methods;
    GT_FRAME(0x10u);
    mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = methods_of_mRaceDisplayFace;
    self->second_method_table = methods_08CB99E0;
    const Ptr<Object_0880FCD8_state> block = static_cast<u32>(operator_new(game, 0x2E0u));
    block->f0 = 0u;
    block->f4 = 0u;
    block->f8 = 0u;
    block->f9 = 0u;
    block->f10 = 0u;
    block->f234 = 0u;
    block->f238 = 0u;
    block->f230 = 0u;
    block->f244 = 0u;
    block->f240 = 0u;
    block->f26C = 0xFFFFFFFFu;
    block->f290 = 0x5B8D7Fu;
    block->f2CA = 4u;
    block->f2D4 = 1.0f;
    block->f23C = 0u;
    block->f270 = 0u;
    block->f274 = 0u;
    block->f278 = 0u;
    block->f294 = 0u;
    block->f2C8 = 0u;
    Holder_make_empty(game, block + 0x2D8u);
    self->state = block;
    u32 result = ((kStatic + 0x8000u) & 0xFFFF0000u);
    if (s8_at(game, kGuard) == 0) {
        const u32 granted = static_cast<u32>(cxa_guard_acquire(game, kGuard)); result = granted;
        if (granted != 0u) {
            put(game, kStatic, methods_08CBCFE8);
            result = static_cast<u32>(cxa_guard_release(game, kGuard));
        }
    }
    self->holder = kStatic;
    return result;
}

} // namespace gt::game
