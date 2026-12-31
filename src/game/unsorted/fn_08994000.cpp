// Functions from 08994000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089941E0u, func_089941E0, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76B6C;
    StringTree_erase_subtree(game, &g_empty_scrollbar_property_map, argument_value);
}

GT_FUNCTION(0x08994230u, func_08994230, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_empty_scrollbar_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x08994274u, func_08994274, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_empty_scrollbar_property_map(game);
    }
    func_089940BC(game, object);
}

GT_FUNCTION(0x08994488u, mScrollable_the_class, Word, (Game &game)) {
    return g_scrollable_class;
}

GT_FUNCTION(0x08994494u, mScrollable_holder_class, Word, (Game &game)) {
    return mScrollable_the_class(game);
}

GT_FUNCTION(0x0899449Cu, mScrollable_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_scrollable_class = result;
    return result;
}

GT_FUNCTION(0x089944C0u, mScrollable_forget_class, Word, (Game &game)) {
    g_scrollable_class = 0u;
    return ((data_scrollable_class_id) & 0xFFFF0000u);
}

// set_v_adjustment(this, x): under kGlobalLock4470, +0x11C = the value func_08A0EB5C wraps x in.
GT_FUNCTION(0x08994574u, set_v_adjustment, Void, (Game &game, Ptr<Object_08808D54> self, u32 value)) {
    constexpr u32 kGlobalLock4470 = data_adjustment_lock;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)gt_libc_page_heap_heap_lock(game, kGlobalLock4470);
    local_0 = value;
    (void)func_08A0EB5C(game, &local_4, address_of(local_0));
    if (self + 284u != address_of(local_4)) (void)gt_core_holder_reset(game, self + 284u, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_libc_page_heap_heap_unlock(game, kGlobalLock4470);
}

GT_FUNCTION(0x08994718u, mScrollable_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_08994718_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = mScrollable_holder_class(game);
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

GT_FUNCTION(0x089947C4u, get_h_adjustment_word, Word, (Game &game, Ptr<Object_089947C4> self)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, data_adjustment_lock);
        value = self->h_adjustment;
        gt_libc_page_heap_heap_unlock(game, data_adjustment_lock);
    }
    return value;
}

GT_FUNCTION(0x08994810u, get_horizontal_scrollbar, Word, (Game &game, Ptr<Object_089699D8> self)) {
    constexpr u32 kGlobalLock4470 = data_adjustment_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kGlobalLock4470);
    const Ptr<Object_08A0E918> value = self->f118;
    (void)gt_libc_page_heap_heap_unlock(game, kGlobalLock4470);
    return value;
}

GT_FUNCTION(0x0899485Cu, get_v_adjustment_word, Word, (Game &game, Ptr<Object_0899485C> self)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, data_adjustment_lock);
        value = self->v_adjustment;
        gt_libc_page_heap_heap_unlock(game, data_adjustment_lock);
    }
    return value;
}

// Words read under the mutex at kGlobalLock4470: get_vertical_scrollbar (+0x11C), get_horizontal_scrollbar (+0x118).
GT_FUNCTION(0x089948A8u, get_vertical_scrollbar, Word, (Game &game, Ptr<Object_089699D8> self)) {
    constexpr u32 kGlobalLock4470 = data_adjustment_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kGlobalLock4470);
    const u32 value = self->f11C;
    (void)gt_libc_page_heap_heap_unlock(game, kGlobalLock4470);
    return value;
}

GT_FUNCTION(0x089948F4u, func_089948F4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013D0(game, target, source);
}

GT_FUNCTION(0x089948FCu, func_089948FC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013D0(game, target, source);
}

GT_FUNCTION(0x08994904u, func_08994904, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013C0(game, target, source);
}

GT_FUNCTION(0x0899490Cu, func_0899490C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013C0(game, target, source);
}

GT_FUNCTION(0x08994914u, mScrollable_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A013D0(game, out, &g_empty_holder);  // a holder that holds nothing
    mScrollable_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08994954u, mScrollable_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_08A013D0(game, out, &g_empty_holder);  // a holder that holds nothing
    mScrollable_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08994A8Cu, mScrollable_new_object, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mScrollable> object = allocate_memory(game, 0x120u, 4u);
    mScrollable_construct(game, object);
    put(game, block, object);
    return func_08A013D0(game, out, block);
}

GT_FUNCTION(0x08994ADCu, mScrollable_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mScrollable> object = allocate_memory(game, 0x120u, 0x4u);
    mScrollable_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A013D0(game, out, frame.at(0u));
}

GT_FUNCTION(0x08994B2Cu, mScrollable_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mScrollable_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// mScrollable_reset_tree_and_holders(this): mComposite_reset_tree_and_values, then +0x118 and +0x11C = func_08A0EB5C's null value.
GT_FUNCTION(0x08994B6Cu, mScrollable_reset_tree_and_holders, Void, (Game &game, u32 self, u32 extra)) {
    constexpr u32 kNullValue = &g_empty_holder;
    GT_FRAME(0x30u);
    (void)mComposite_reset_tree_and_values(game, self, extra);
    for (const auto [member, slot] : {std::pair{280u, 4u}, std::pair{284u, 0u}}) {
        (void)func_08A0EB5C(game, frame.at(slot), kNullValue);
        if (self + member != frame.at(slot)) (void)gt_core_holder_reset(game, self + member, word(game, frame.at(slot)));
        gt_core_holder_destroy(game, frame.at(slot));
    }
}

// set_h_adjustment(self, value): under the lock at 0x08CF4470, func_08A0EB5C(temp, &value) builds a value object that goes to
// self + 0x118.
GT_FUNCTION(0x08994C00u, set_h_adjustment, Void, (Game &game, Ptr<Object_08808D54> owner, u32 value)) {
    constexpr u32 lock = data_adjustment_lock;
    const u32 target = owner + 0x118u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    gt_libc_page_heap_heap_lock(game, lock);
    local_0 = value;
    func_08A0EB5C(game, &temporary, address_of(local_0));
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// mScrollable_h_adjustment(holder *out, a, n, holder): the object mScrollable_holder_from_2 gives; with n == 0 out holds its value
// (get_horizontal_scrollbar through Holder_copy_2), with n == 1 it takes the holder's (mAdjustment_holder_from_2, set_h_adjustment).
GT_FUNCTION(0x08994C80u, mScrollable_h_adjustment, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    if (n == 0u) {
        (void)mScrollable_holder_from_2(game, address_of(local_8), source);
        const Ptr<Object_089699D8> object = local_8;
        if (object == 0u) (void)gt_core_null_object_check(game);
        local_C = get_horizontal_scrollbar(game, object);
        (void)Holder_copy_2(game, address_of(local_10), address_of(local_C));
        if (out != address_of(local_10)) (void)gt_core_holder_reset(game, out, local_10);
        (void)gt_core_holder_destroy(game, &local_10);
        gt_core_holder_destroy(game, &local_8);
        return;
    }
    if (n != 1u) return;
    (void)mScrollable_holder_from_2(game, address_of(local_4), source);
    const Ptr<Object_08808D54> object = local_4;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)mAdjustment_holder_from_2(game, &local_0, holder);
    (void)set_h_adjustment(game, object, local_0);
    (void)gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &local_4);
}

// mScrollable_destroy_and_free(this): vtables +0x0 = 0x08CC8EC0, +0x38 = 0x08CC9118, the holders +0x11C and +0x118 released
// (gt_core_holder_destroy), mComposite_destroy_2(this), then free_memory(this, 288, 4) (tail call).
GT_FUNCTION(0x08994E10u, mScrollable_destroy_and_free, Void, (Game &game, Ptr<mScrollable> self)) {
    self->method_table = methods_of_mScrollable;
    self->second_method_table = methods_08CC9118;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, self + 284u);
        (void)gt_core_holder_destroy(game, address_of(self->holder));
        (void)mComposite_destroy_2(game, pointer_cast<mComposite>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08994F90u, mScrollRange_the_class, Word, (Game &game)) {
    return g_scroll_range_class;
}

GT_FUNCTION(0x08994F9Cu, mScrollRange_holder_class, Word, (Game &game)) {
    return mScrollRange_the_class(game);
}

GT_FUNCTION(0x08994FA4u, mScrollRange_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_scroll_range_class = result;
    return result;
}

GT_FUNCTION(0x08994FC8u, mScrollRange_forget_class, Word, (Game &game)) {
    g_scroll_range_class = 0u;
    return ((data_scroll_range_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08994FD4u, mScrollRange_construct, Void, (Game &game, Ptr<mScrollRange> self)) {
    {
        GT_FRAME(0x10u);
        (void)mScrollable_construct_2(game, pointer_cast<mScrollable>(self));
    }
    self->method_table = methods_of_mScrollRange;
    self->method_table_2 = methods_08CC9D40;
    self->maximum = 0.0f;
    self->f120 = 0u;
    self->minimum = 0.0f;
}

// set_adjustment_fade_window(this, x, y, z, w): set_fade_window(r, x, y, z, w) for r = get_vertical_scrollbar (with +0x120) or
// get_horizontal_scrollbar (without), when r is set.
GT_FUNCTION(0x08995064u, set_adjustment_fade_window, Void, (Game &game, Ptr<Object_0898D9C0> self, float x, float y, float z, float w)) {
    Ptr<Object_08A0E918> answer = 0u;
    {
        GT_FRAME(0x20u);
        answer = call_address(game, self->f120 != 0u ? 0x089948A8u : 0x08994810u, {self}).v0;
    }
    if (answer != 0u) set_fade_window(game, answer, x, y, z, w);
}

GT_FUNCTION(0x089950FCu, mScrollRange_call_member, Word, (Game &game, Ptr<mScrollRange> self, Ptr<Object_089950FC_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089950FC_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_089950FC_slot> slot = object->method_table + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// mScrollRange_copy_from(this, other): mComposite_copy_from(this, other), then other's +0x120 / +0x124 / +0x128.
GT_FUNCTION(0x08995138u, mScrollRange_copy_from, Void, (Game &game, Ptr<mScrollRange> self, Ptr<Object_0896E9F4_1> other)) {
    {
        GT_FRAME(0x10u);
        mComposite_copy_from(game, pointer_cast<Object_08A013D8>(self), other);
    }
    if (other == 0u) return;
    // the three loads come before the stores
    const float maximum = other->style.f38;
    const u32 answer = other->style.style;
    const float minimum = other->style.f34;
    self->maximum = maximum;
    self->f120 = answer;
    self->minimum = minimum;
}

// get_oriented_adjustment with other constants:
GT_FUNCTION(0x089952BCu, get_oriented_adjustment_word, Word, (Game &game, Ptr<Object_089952BC> self)) {
    low_word_before(game, self->oriented_adjustment);
    const u32 answer = self->oriented_adjustment;
    low_word_before(game, answer);
    return call_address(game, answer != 0u ? 0x0899485Cu : 0x089947C4u, {self}).v0;
}

GT_FUNCTION(0x089952D8u, get_oriented_adjustment, Word, (Game &game, Ptr<Object_08808D54> self)) {
    low_word_before(game, self->layout_mode);
    const u32 answer = self->layout_mode;
    low_word_before(game, answer);
    return call_address(game, answer != 0u ? 0x089948A8u : 0x08994810u, {self}).v0;
}

GT_FUNCTION(0x089952F4u, set_oriented_adjustment, Void, (Game &game, Ptr<Object_08808D54> self, u32 a1)) {
    const u32 answer = self->layout_mode;
    call_address(game, answer != 0u ? 0x08994574u : 0x08994C00u, {self, a1});
}

GT_FUNCTION(0x08995310u, mScrollRange_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08995310_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mScrollRange_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x0899537Cu, func_0899537C, Word, (Game &game, u32 target, u32 source)) {
    return func_089948F4(game, target, source);
}

GT_FUNCTION(0x08995384u, func_08995384, Word, (Game &game, u32 target, u32 source)) {
    return func_089948F4(game, target, source);
}

GT_FUNCTION(0x0899538Cu, func_0899538C, Word, (Game &game, u32 target, u32 source)) {
    return func_08994904(game, target, source);
}

GT_FUNCTION(0x08995394u, func_08995394, Word, (Game &game, u32 target, u32 source)) {
    return func_08994904(game, target, source);
}

GT_FUNCTION(0x0899539Cu, func_0899539C, Word, (Game &game, u32 target)) {
    return func_089948F4(game, target, &g_empty_holder);
}

GT_FUNCTION(0x089953A8u, func_089953A8, Word, (Game &game, u32 target)) {
    return func_089948F4(game, target, &g_empty_holder);
}

GT_FUNCTION(0x089953B4u, mScrollRange_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089953B4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mScrollRange_holder_class(game);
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

GT_FUNCTION(0x08995460u, mScrollRange_holder_from, Void, (Game &game, u32 out, Ptr<Object_089953B4_1> source)) {
    func_089948F4(game, out, &g_empty_holder);  // a holder that holds nothing
    mScrollRange_take_or_empty(game, out, source);
}

GT_FUNCTION(0x0899574Cu, mScrollRange_destroy_and_free, Void, (Game &game, Ptr<mScrollRange> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mScrollRange;
        self->method_table_2 = methods_08CC9D40;
        mScrollable_destroy_2(game, pointer_cast<mScrollable>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089959C4u, func_089959C4, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76B94;
    StringTree_erase_subtree(game, &g_empty_scroll_range_property_map, argument_value);
}

GT_FUNCTION(0x08995A14u, clear_container_name_map, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_empty_scroll_range_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x08995A58u, func_08995A58, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_empty_scroll_range_property_map(game);
    }
    register_container_name_table(game, object);
}

GT_FUNCTION(0x08995C6Cu, mScrollClip_the_class, Word, (Game &game)) {
    return g_scroll_clip_class;
}

GT_FUNCTION(0x08995C78u, mScrollClip_holder_class, Word, (Game &game)) {
    return mScrollClip_the_class(game);
}

GT_FUNCTION(0x08995C80u, mScrollClip_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_scroll_clip_class = result;
    return result;
}

GT_FUNCTION(0x08995CA4u, mScrollClip_forget_class, Word, (Game &game)) {
    g_scroll_clip_class = 0u;
    return ((data_scroll_clip_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08995CB0u, func_08995CB0, Float, (Game &game, Ptr<Object_08995CB0> self)) {
    return self->curve_length;
}

GT_FUNCTION(0x08995CB8u, mScrollClip_manualTargetIncX, Word, (Game &game, Ptr<Object_08995CB8> self, float delta)) {
    // Moves the value at +0x134 by the float argument, stopping at the bound (+0x144 going down, 0 going up).
    u32 moved = 0;
    if (delta < 0.0f) {
        const float current = self->f134;
        const float bound = self->f144;
        if (bound < current) {
            const float next = delta + current;
            moved = 1;
            self->f134 = next;
            if (next < bound) self->f134 = bound;
        }
    } else {
        const float current = self->f134;
        if (current < 0.0f) {
            const float next = delta + current;
            moved = 1;
            self->f134 = next;
            if (0.0f < next) self->f134 = 0.0f;
        }
    }
    return moved;
}

// mScrollClip_manualTargetIncX with other constants:
GT_FUNCTION(0x08995D30u, mScrollClip_manualTargetIncY, Word, (Game &game, Ptr<Object_08995D30> self, float delta)) {
    // Moves the value at +0x134 by the float argument, stopping at the bound (+0x144 going down, 0 going up).
    u32 moved = 0;
    if (delta < 0.0f) {
        const float current = self->f138;
        const float bound = self->bound_y;
        if (bound < current) {
            const float next = delta + current;
            moved = 1;
            self->f138 = next;
            if (next < bound) self->f138 = bound;
        }
    } else {
        const float current = self->f138;
        if (current < 0.0f) {
            const float next = delta + current;
            moved = 1;
            self->f138 = next;
            if (0.0f < next) self->f138 = 0.0f;
        }
    }
    return moved;
}

GT_FUNCTION(0x08995DA8u, func_08995DA8, Word, (Game &, Ptr<Object_08995DA8> self)) {
    return self + 384u;
}

GT_FUNCTION(0x08995EA0u, mScrollClip_call_member, Word, (Game &game, Ptr<Object_089699D8> self, Ptr<Object_08995EA0_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08995EA0_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_08995EA0_slot> slot = object->method_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x08995EDCu, mScrollClip_load_scroll_pitch, Void, (Game &)) {
}

// mScrollClip_copy_from(this, source): mComposite_copy_from(this, source), then source's range (+0x120..+0x128) and flag
// bits 0 and 1 of +0x12C copied.
GT_FUNCTION(0x08995EE4u, mScrollClip_copy_from, Void, (Game &game, Ptr<Object_089699D8> self, Ptr<Object_0896E9F4_1> source)) {
    {
        GT_FRAME(0x10u);
        mComposite_copy_from(game, pointer_cast<Object_08A013D8>(self), source);
    }
    if (source == 0u) return;
    for (const u32 at : {288u, 292u, 296u}) put(game, self + at, word(game, source + at));
    u32 flags = (self->f12C & ~1u) | (word(game, source + 300u) & 1u);
    self->f12C = flags;
    flags = (flags & ~2u) | (((word(game, source + 300u) >> 1) & 1u) << 1);
    self->f12C = flags;
}

// ---- 0x08995F54 ----
// a0 / a1 are a two-word command (1, 0xFFFF sets up the seven callback registrations through 0x08BF0BD4, 0, 0xFFFF
// tears them down through 0x08B28DC4). Every other pair answers 0xFFFF. v0 = the last registration's answer.
GT_FUNCTION(0x08995F54u, mScrollClip_enlist_class, Word, (Game &game, u32 command, u32 parameter)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08BF0BD4_2, local_0, 0u);
    GT_LOCAL(Object_08BF0BD4_2, local_8, 8u);
    GT_LOCAL(Object_08BF0BD4_2, local_10, 0x10u);
    GT_LOCAL(Object_08BF0BD4_2, local_18, 0x18u);
    GT_LOCAL(Object_08BF0BD4_2, local_20, 0x20u);
    GT_LOCAL(Object_08BF0BD4_2, local_28, 0x28u);
    GT_LOCAL(Object_08BF0BD4_2, local_30, 0x30u);
    if (command == 1u) {
        if (parameter != 0xFFFFu) {
            return 0xFFFFu;
        }
        LightMutex_create(game, &g_scroll_clip_mutex);
        ClassRecord_enlist(game, &g_scroll_clip_class_record, text_08CA42E8, 0x190u, 0x08995C80u, 0x08999208u, 0x08995CA4u);
        func_08B2095C(game, &g_scroll_clip_mode_names, data_scroll_mode_names, 4u);
        func_0897D534(game, &g_scroll_clip_registry_entry, text_08CA42E8, 0x0899794Cu, 0x08997908u);
        u32 value;
        local_30.f0 = method_08C8C220[0u];
        local_30.f4 = g_08C8C224;
        value = init_scroll_clip_member_node(game, &g_scroll_clip_member_node_7, text_08CA42F4, &local_30);
        local_28.f0 = method_08C8C218[0u];
        local_28.f4 = g_08C8C21C;
        value = init_scroll_clip_member_node(game, &g_scroll_clip_member_node_6, text_08CA4300, &local_28);
        local_20.f0 = method_08C8C210[0u];
        local_20.f4 = g_08C8C214;
        value = init_scroll_clip_member_node(game, &g_scroll_clip_member_node_5, text_08CA4314, &local_20);
        local_18.f0 = method_08C8C208[0u];
        local_18.f4 = g_08C8C20C;
        value = init_scroll_clip_member_node(game, &g_scroll_clip_member_node_4, text_08CA4328, &local_18);
        local_10.f0 = method_08C8C200[0u];
        local_10.f4 = g_08C8C204;
        value = init_scroll_clip_member_node(game, &g_scroll_clip_member_node_3, text_08CA433C, &local_10);
        local_8.f0 = method_08C8C1F8[0u];
        local_8.f4 = g_08C8C1FC;
        value = init_scroll_clip_member_node(game, &g_scroll_clip_member_node_2, text_08CA434C, &local_8);
        local_0.f0 = method_08C8C1F0[0u];
        local_0.f4 = g_08C8C1F4;
        value = init_scroll_clip_member_node(game, &g_scroll_clip_member_node_1, text_08CA435C, &local_0);
        return value;
    }
    if (command == 0u && parameter == 0xFFFFu) { frame.close(); return LightMutex_delete_mutex(game, &g_scroll_clip_mutex); }
    return 0xFFFFu;
}

// func_089961CC with other constants:
GT_FUNCTION(0x089961B4u, func_089961B4, Word, (Game &game, Ptr<Object_089961B4> self)) {
    self->f20 = 0u;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x089961CCu, func_089961CC, Void, (Game &game, Ptr<Object_089961CC> self)) {
    self->f20 = 0u;
}

GT_FUNCTION(0x089961E4u, set_point_at_index, Void, (Game &game, Ptr<Object_08995CB0> element, u32 index, Ptr<Object_089961E4_2> source)) {
    const float first = source->f0;
    const Ptr<Object_089961E4_next_a0> entry = element + (index << 3);
    entry->f0 = bits_of(first);
    const float second = source->f4;
    entry->f4 = bits_of(second);
}

GT_FUNCTION(0x08996200u, set_mode_bits, Void, (Game &game, Ptr<Object_08996200> self, u32 mode)) {
    constexpr u32 kLock = &g_scroll_clip_mutex;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, kLock);
        const u32 flags = (self->mode_bits & ~0x18u) | ((mode & 3u) << 3);
        self->mode_bits = flags;
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
}

// 0x08996250 (a0 = the object, a1 = a source): reads the source's +0x120 word through the pair at sp+4 (the two words at
// sp are the temporary the pair is built with), hands the result to the body and returns the object.
GT_FUNCTION(0x08996250u, mScrollClip_get_scroll_mode_name, Word, (Game &game, u32 object, Ptr<Object_08996250_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, pair_value, 4u);
    set_entries_and_count_2(game, &pair_value, data_scroll_mode_names);
    const u32 value = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&pair_value), source->scroll_mode_key);
    String_from_text(game, object, value, frame.at(0u));
    return object;
}

// mScrollClip_set_scroll_mode_name(this, p): this->+0x120 = get_value_or_default(&f, *p, 0) after set_entries_and_count_2(&f, 0x08C8C1C4).
GT_FUNCTION(0x089962B8u, mScrollClip_set_scroll_mode_name, Word, (Game &game, Ptr<mScrollClip> self, Ptr<Object_089962B8_1> p)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, local_0, 0u);
    set_entries_and_count_2(game, &local_0, data_scroll_mode_names);
    self->scroll_mode = (result = get_value_or_default(game, pointer_cast<Object_08B209C4>(&local_0), p->scroll_mode_name, 0u));
    return result;
}

// mScrollClip_set_follow_path_position(self, f12): under the lock at 0x08CF4598, self->+0x178 = f12.
GT_FUNCTION(0x08996354u, mScrollClip_set_follow_path_position, Word, (Game &game, Ptr<mScrollClip> self, float value)) {
    constexpr u32 lock = &g_scroll_clip_mutex;
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, lock);
    self->follow_path_position = value;
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

GT_FUNCTION(0x0899639Cu, get_mode_bits, Word, (Game &game, Ptr<Object_0899639C> self)) {
    constexpr u32 kLock = &g_scroll_clip_mutex;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, kLock);
    const u32 flags = self->mode_bits;
    gt_libc_page_heap_heap_unlock(game, kLock);
    return (flags >> 3) & 3u;
}

GT_FUNCTION(0x089964A4u, func_089964A4, Word, (Game &game, u32 target, u32 source)) {
    return func_08994904(game, target, source);
}

GT_FUNCTION(0x089964ACu, func_089964AC, Word, (Game &game, u32 target, u32 source)) {
    return func_08994904(game, target, source);
}

GT_FUNCTION(0x089964B4u, func_089964B4, Word, (Game &game, u32 target, u32 source)) {
    return func_089948F4(game, target, source);
}

GT_FUNCTION(0x089964BCu, func_089964BC, Word, (Game &game, u32 target, u32 source)) {
    return func_089948F4(game, target, source);
}

GT_FUNCTION(0x089964C4u, mScrollClip_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089964C4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mScrollClip_holder_class(game);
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

GT_FUNCTION(0x08996570u, mScrollClip_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089948F4(game, out, &g_empty_holder);  // a holder that holds nothing
    mScrollClip_take_or_empty(game, out, source);
}

// 0x089965B0: the same selection helper, another assign tail.
GT_FUNCTION(0x089965B0u, mScrollClip_holder_from_2, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        func_089948F4(game, self, &g_empty_holder);
    }
    return mScrollClip_take_or_empty(game, self, handle);
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x089966DC (self, other, outX, outY): two floats derived from `other`'s transform, written through outX/outY.
//
// `other` is a scene object: 0x08965CE0(other) is its word at +0x4C (an anchor), and 0x0896A35C / 0x08969B98 fill four
// floats from a transform (position at the quad's +0/+4, size at +8/+0xC). When the anchor is not self's +0x130 word
// the quad is taken relative to that anchor (the 0x10/0x14 quad is subtracted from the 0x20/0x24 one). Then
// 0x0896A35C(self->+0x130) fills the 0/4/8/C quad and 0x0896A35C(self, 0, 0, sp+0x38, sp+0x3C) the 0x38/0x3C pair.
//
// With the quad's lower value (0x38/0x3C) below its upper one (0x8/0xC) the output is an interpolation (bit 0 of the
// flags at +0x12C for X, bit 1 for Y):
//   bit set:   scale = the quad's +0x20 value plus the delta (+0 / +4); a negative sum is 0, a sum that reaches the
//              distance (lower - sp+0x28 / sp+0x2C) is skipped (X: outX is left untouched and the Y half runs; Y: the
//              function returns with outY untouched), otherwise 1; then (limit < scale * distance - level) keeps
//              limit (lower - upper) and the result is stored only when negative (0 otherwise);
//   bit clear: (distance * 0.5 - level) clamped up to the limit and stored only when negative.
// With the lower value not below the upper one the quad's fourth word (sp+0x30 / sp+0x34) is stored unchanged.
// v0 ends as the flags word masked with the bit of the half that ran (0x12C & 1, & 2), as the asm leaves it; the
// `other == 0` early return leaves v0 alone.
GT_FUNCTION(0x089966DCu, compute_target_scroll_position, Void, (Game &game, Ptr<Object_089699D8> self, Ptr<Object_08808D54> other, Ptr<float> out_x, Ptr<float> out_y)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(float, local_20, 0x20u);
    GT_LOCAL(float, local_24, 0x24u);
    GT_LOCAL(float, local_28, 0x28u);
    GT_LOCAL(float[3], local_2C, 0x2Cu);
    GT_LOCAL(float, local_38, 0x38u);
    GT_LOCAL(float, local_3C, 0x3Cu);
    if (other == 0u) return;
    local_20 = 0.0f;
    local_2C[0] = 0.0f;
    local_24 = 0.0f;
    local_28 = 0.0f;
    const u32 anchor_of_other = func_08965CE0(game, other);
    if (anchor_of_other == self->scrollbar) {
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(other), &local_20, &local_24, &local_28, &local_2C[0]);
    } else {
        get_screen_box(game, pointer_cast<Object_08965BE0>(other), &local_20, &local_24, &local_28, &local_2C[0]);
        get_screen_box(game, pointer_cast<Object_08965BE0>(self->scrollbar), &local_10, &local_14, 0u, 0u);
        local_20 = local_20 - local_10;
        local_24 = local_24 - local_14;
    }
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self->scrollbar), &local_0, &local_4, &local_8, &local_C);
    bits(local_38) = 0u;
    bits(local_3C) = 0u;
    bits(local_2C[2]) = 0u;
    bits(local_2C[1]) = 0u;
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &local_38, &local_3C);
    const float low_x = local_38;
    const float high_x = local_8;
    const float level_x = local_20;
    bool store_x = true;
    float x_value = 0.0f;
    if (!(low_x < high_x)) {
        x_value = local_2C[1];  // the bc1f's delay slot; v0 keeps the last call's result
    } else {
        const u32 flags_x = self->f12C;
        if ((flags_x & 1u) != 0u) {
            const float distance = low_x - local_28;
            float scale = level_x + local_0;
            bool computed = true;
            if (scale < 0.0f) {
                scale = 0.0f;
            } else if (!(distance < scale)) {
                computed = false;  // the bc1fl leaves outX untouched
                store_x = false;
            } else {
                scale = 1.0f;
            }
            if (computed) {
                float result = scale * distance - level_x;
                const float limit = low_x - high_x;
                if (!(limit < result)) result = limit;  // the bc1fl's delay slot moves the limit in
                x_value = result < 0.0f ? result : 0.0f;
            }
        } else {
            const float distance = low_x - local_28;
            float result = distance * 0.5f - level_x;
            const float limit = low_x - high_x;
            if (!(limit < result)) result = limit;
            x_value = result < 0.0f ? result : 0.0f;
        }
    }
    if (store_x) *out_x = x_value;
    const float low_y = local_3C;
    const float high_y = local_C;
    if (!(low_y < high_y)) {
        *out_y = local_2C[2];  // the bc1f's delay slot
    } else {
        const u32 flags_y = self->f12C;
        const float level_y = local_24;
        const float distance = low_y - local_2C[0];
        if ((flags_y & 2u) != 0u) {
            float scale = level_y + local_4;
            if (scale < 0.0f) {
                scale = 0.0f;
            } else if (!(distance < scale)) {
                return;  // the bc1f ends the function with outY untouched
            } else {
                scale = 1.0f;
            }
            float result = scale * distance - level_y;
            const float limit = low_y - high_y;
            if (!(limit < result)) result = limit;
            *out_y = result < 0.0f ? result : 0.0f;
        } else {
            float result = distance * 0.5f - level_y;
            const float limit = low_y - high_y;
            if (!(limit < result)) result = limit;
            *out_y = result < 0.0f ? result : 0.0f;
        }
    }
}

GT_FUNCTION(0x08996F50u, assign_held_reference, Void, (Game &game, u32 owner, Ptr<Object_08996F50_1> object)) {
    const u32 member = owner + 0x180u;
    if (member == object) return;
    gt_core_holder_reset(game, member, object->held_reference);
}

GT_FUNCTION(0x08997034u, build_follow_path, Void, (Game &game, u32 self, Ptr<Object_08997034_1> holder, u32 descending_word)) {
    const u32 descending = descending_word & 0xFFu;
    GT_FRAME(0xB0u);
    GT_LOCAL(Object_08BF1768_3, local_18, 0x18u);
    GT_LOCAL(Object_089E8408_current, local_34, 0x34u);
    put(game, frame.at(0x74u), self);  // self lives here: the original reads it back after the calls

    // The release path (no container, or a container that answers 0 items): the stage vector at self + 0x150 + 12 * bit moves out of
    // the object into the frame (sp + 0x28 .. 0x30), is destroyed through 0x08BF0F4C (third argument: sp itself, the allocator slot
    // at the bottom of the frame) and freed through 0x08A5BC54; the float at self + 4 * bit + 0x170 is cleared.
    const auto release_stages = [&]() {
        const Ptr<Object_08997034_object> object = word(game, frame.at(0x74u));
        const u32 bit = ((object->f12C ^ 4u) >> 2) & 1u;
        put(game, frame.at(0x2Cu), 0u);
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x30u), 0u);
        put(game, frame.at(0x28u), object->f158[bit].f0);
        object->f158[bit].f0 = 0u;
        put(game, frame.at(0x2Cu), object->f158[bit].f4);
        object->f158[bit].f4 = 0u;
        put(game, frame.at(0x30u), object->f158[bit].f8);
        object->f158[bit].f8 = 0u;
        func_08BF0F4C(game, word(game, frame.at(0x28u)), word(game, frame.at(0x2Cu)));
        const u32 moved = word(game, frame.at(0x28u));
        if (moved != 0u) (void)free_memory(game, moved);
        put_float(game, word(game, frame.at(0x74u)) + 4u * bit + 0x170u, 0.0f);
        set_mode_bits(game, word(game, frame.at(0x74u)), 0u);
    };
    if (holder->container == 0u) {
        release_stages();
        return;
    }
    const Ptr<Object_08997034_container> container = holder->container;
    const u32 probe = call_pointer(game, container->method_table->f7C, {container}).v0;
    if (probe == 0u) {
        release_stages();
        return;
    }
    const Ptr<Object_08997034_container> items = holder->container;
    if (items == 0u) (void)gt_core_null_object_check(game);
    const u32 total = call_pointer(game, items->method_table->f7C, {items}).v0;
    // The pair vector on the frame (begin sp + 0x34, end sp + 0x38, capacity sp + 0x3C) starts empty.
    local_34.f0[0] = 0u;
    local_34.f0[1] = 0u;
    local_34.capacity[0] = 0u;
    const u32 last_index = total - 1u;
    u32 multiple = last_index;
    while (multiple % 3u != 0u) ++multiple;
    const u32 span = multiple + 1u;

    // Resize the pair vector on the frame (begin sp + 0x34, end sp + 0x38, capacity sp + 0x3C).
    const u32 end = local_34.f0[1];
    const Ptr<Object_08BF1070> begin = local_34.f0[0];
    const u32 have = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    if (span < have) {
        erase_float_pairs(game, &local_34, begin + 8u * span, end);  // descending_word = the end pointer, still live in the original
    } else {
        fill_insert_float_pairs(game, &local_34, end, span - have, &local_18);
    }

    // One item's pair into pair `slot`: virtual 0x84 fills the smart pointer at out, virtual 0x54 of the item answers a float.
    // (The original reuses s0 for those stack slots -- lw s0, 0x14(sp) / 0x8(sp) / 0x4(sp) -- after saving the caller's s0, which
    // tools.sp_loads flags; the slots are the smart-pointer out values, not a saved register.)
    const auto store_pair = [&](u32 index, u32 slot, u32 outer_out, u32 inner_out, u32 other_out) {
        Ptr<Object_08997034_container> item = holder->container;
        if (item == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, item->method_table->f84, {frame.at(outer_out), item, index});
        // The original takes the vector's begin before the calls that answer the float, not at the store.
        const Ptr<float> low_at = local_34.f0[0] + 8u * slot;
        const Ptr<Object_08997034_first> first = word(game, frame.at(outer_out));
        if (first == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, first->method_table->f84, {frame.at(inner_out), first, 0u});
        const Ptr<Object_08997034_part> part = word(game, frame.at(inner_out));
        if (part == 0u) (void)gt_core_null_object_check(game);
        const float low = call_pointer(game, part->method_table->f54, {part}).f0;
        *low_at = low;
        gt_core_holder_destroy(game, frame.at(inner_out));
        const Ptr<float> high_at = local_34.f0[0] + 8u * slot + 4u;
        const Ptr<Object_08997034_again> again = word(game, frame.at(outer_out));
        if (again == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, again->method_table->f84, {frame.at(other_out), again, 1u});
        const Ptr<Object_08997034_part2> part2 = word(game, frame.at(other_out));
        if (part2 == 0u) (void)gt_core_null_object_check(game);
        const float high = call_pointer(game, part2->method_table->f54, {part2}).f0;
        *high_at = high;
        gt_core_holder_destroy(game, frame.at(other_out));
        gt_core_holder_destroy(game, frame.at(outer_out));
    };

    if (descending != 0u) {
        for (u32 i = 0u, index = total - 1u; i != total; ++i, --index) store_pair(index, i, 0x14u, 0x8u, 0x4u);
        // Fill the tail with pair 0 (pushed through 0x08BF15D4 when the vector has no room).
        const Ptr<Object_08997034_base> base = local_34.f0[0];
        const float low = base->f0;
        const float high = base->f4;
        put_float(game, frame.at(0x20u), low);
        put_float(game, frame.at(0x24u), high);
        if (total < span) {
            const u32 count = span - total;
            for (u32 i = 0u; i != count; ++i) {
                const Ptr<Object_08997034_tail> tail = local_34.f0[1];
                const u32 capacity = local_34.capacity[0];
                if (tail == capacity) {
                    insert_float_pair(game, pointer_cast<Object_08BF15D4>(&local_34), pointer_cast<Object_08BF15D4_1>(tail), frame.at(0x20u));
                } else {
                    if (tail != 0u) {
                        tail->f0 = low;
                        tail->high = high;
                    }
                    local_34.f0[1] = local_34.f0[1] + 8u;
                }
            }
        }
    } else {
        for (u32 i = 0u; i != total; ++i) store_pair(i, i, 0x14u, 0x10u, 0xCu);
        // Fill the tail with pair total - 1, copied forward in place.
        if (total < span) {
            const Ptr<Object_08997034_source> source = local_34.f0[0] + 8u * (total - 1u);
            const float low = source->f0;
            const float high = source->f4;
            const u32 count = span - total;
            u32 offset = 8u * total;
            for (u32 i = 0u; i != count; ++i) {
                const u32 base = local_34.f0[0];
                put_float(game, base + offset, low);
                put_float(game, base + offset + 4u, high);
                offset += 8u;
            }
        }
    }

    // The stage array at self + 0x150 + 12 * bit: its vector at + 8 grows to span / 3 elements of 0x24 bytes.
    const Ptr<Object_08997034_object_v2> object = word(game, frame.at(0x74u));
    const u32 bit = ((object->f12C ^ 4u) >> 2) & 1u;
    const Ptr<Object_08997034_base_v3> base = address_of(object->f150[bit]);
    const u32 groups = (span - 1u) / 3u;
    put(game, frame.at(0x70u), base + 8u);
    func_089961CC(game, frame.at(0x40u));
    const Ptr<Object_08BF0CD0> vector = word(game, frame.at(0x70u));  // read back after the call, as the original does
    const u32 begin2 = base->f8;
    const u32 end2 = vector->end;
    const u32 room = (end2 - begin2) / 36u;
    if (groups < room) {
        erase_elements(game, vector, begin2 + 36u * groups, end2);  // descending_word = end2 (lw descending_word,4(v1) at 0x089974B8)
    } else {
        fill_insert_records_2(game, vector, end2, groups - room, frame.at(0x40u));
    }
    const Ptr<float> reach_at = word(game, frame.at(0x74u)) + 4u * bit + 0x170u;
    *reach_at = 0.0f;
    for (u32 group = 0u; group != groups; ++group) {
        const Ptr<Object_08995CB0> element = word(game, word(game, frame.at(0x70u))) + 0x24u * group;
        for (u32 k = 0u; k != 4u; ++k) {
            set_point_at_index(game, element, k, local_34.f0[0] + 0x18u * group + 8u * k);
        }
        compute_curve_length(game, element);
        const float added = func_08995CB0(game, element);
        *reach_at += added;
    }
    func_08BF0BF0(game, local_34.f0[0], local_34.f0[1]);
    if (local_34.f0[0] != 0u) (void)gt_libc_free(game, local_34.f0[0]);
    set_mode_bits(game, word(game, frame.at(0x74u)), 0u);
}

// Forwards a message of kind 1 or 2 to the handler of its target.
GT_FUNCTION(0x089976ACu, MScrollClip_setFollowPath, Word, (Game &game, u32, u32 second, u32 kind, Ptr<Object_08997034_1> message)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], sp, 0u);
    if (kind == 1u) {
        mScrollClip_holder_from(game, address_of(sp[1]), second);
        const u32 handler = sp[1];
        if (handler == 0u) gt_core_null_object_check(game);
        build_follow_path(game, handler, message, 0u);
        return gt_core_holder_destroy(game, &sp[1]);
    }
    if (kind != 2u) return 2u;
    mScrollClip_holder_from(game, address_of(sp[0]), second);
    const u32 handler = sp[0];
    if (handler == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089976AC_object> object = message->follow_path_object;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089976AC_table> table = object->method_table;
    const u32 value = call_pointer(game, table->method, {object}).v0;
    build_follow_path(game, handler, message, value);
    return gt_core_holder_destroy(game, &sp[0]);
}

GT_FUNCTION(0x089978B8u, func_089978B8, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76BBC;
    StringTree_erase_subtree(game, &g_empty_scroll_clip_property_map, argument_value);
}

GT_FUNCTION(0x08997908u, func_08997908, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_empty_scroll_clip_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x0899794Cu, register_empty_container_names, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_empty_scroll_clip_property_map(game);
    }
    register_listed_names(game, object);
}

// 0x08997A4C (a0 = an object): stores the vtable 0x08CCBE20 and 0x08CCC078 (+0x38), closes the scopes at +0x184 and +0x180, frees the
// two vectors at +0x164 and +0x158 (0x08BF0F4C(begin, end, frame), then 0x08A5BC54(begin, byte size, 4) when begin is set) unless the
// list head at +0x158 is the +0x170 sentinel, releases the object at +0x154 (0x08A5B930) and ends in 0x08994D78(object).
GT_FUNCTION(0x08997A4Cu, mScrollClip_destroy, Word, (Game &game, Ptr<Object_089699D8> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_089699D8_0>(methods_of_mScrollClip);
    self->secondary_method_table = methods_08CCC078;
    gt_core_holder_destroy(game, self + 0x184u);
    gt_core_holder_destroy(game, address_of(self->current_array_element));
    const Ptr<Object_0899796C_record> list = self + 0x158u;
    if (list != 0u && list != self + 0x170u) {
        u32 vector = self + 0x164u;
        for (u32 left = 2u; left != 0u; --left) {
            func_08BF0F4C(game, Ptr<Object_0899796C_record>(vector)->f0, Ptr<Object_0899796C_record>(vector)->f4);
            const u32 begin = Ptr<Object_0899796C_record>(vector)->f0;
            if (begin != 0u) free_memory(game, begin);
            vector -= 0xCu;
        }
    }
    const Ptr<Object_08808D54> member = self->source.f4;
    if (member != 0u) gt_core_object_release_weak(game, member);
    return mScrollable_destroy_2(game, pointer_cast<mScrollable>(self));
}

// mScrollClip_destroy_and_free(this): deleting destructor — vtables 0x08CCBE20 / 0x08CCC078, values +0x184 / +0x180, the two
// vectors +0x164 / +0x158 (func_08BF0F4C, storage freed), the reference +0x154, mScrollable_destroy_2, 400 bytes.
GT_FUNCTION(0x08997B2Cu, mScrollClip_destroy_and_free, Void, (Game &game, Ptr<Object_089699D8> self)) {
    self->method_table = pointer_cast<Object_089699D8_0>(methods_of_mScrollClip);
    self->secondary_method_table = methods_08CCC078;
    GT_FRAME(0x20u);
    (void)gt_core_holder_destroy(game, self + 388u);
    (void)gt_core_holder_destroy(game, address_of(self->current_array_element));
    for (u32 vector = self + 356u; vector != self + 332u; vector -= 12u) {
        (void)func_08BF0F4C(game, Ptr<Object_0899796C_record>(vector)->f0, Ptr<Object_0899796C_record>(vector)->f4);
        if (const u32 data = Ptr<Object_0899796C_record>(vector)->f0; data != 0u)
            (void)free_memory(game, data);
    }
    if (const Ptr<Object_08808D54> reference = self->source.f4; reference != 0u) (void)gt_core_object_release_weak(game, reference);
    (void)mScrollable_destroy_2(game, pointer_cast<mScrollable>(self));
    free_memory(game, self);
}

// mScrollClip_update_scroll_position(self, cursor): one step of a scroll view (content self+0x130, mode +0x120, rate +0x124, target
// +0x134 / +0x138) after mComposite_update_flag_and_invoke_locked_virtual. Mode 1, or a focused item (resolve_cached_live_target with bit 0x80 of its +0x138 and
// mRenderContext_get_cursor_visible): the cursor's position (get_locked_float_pair) is kept inside the middle of the view (get_screen_box: 3/8 margin,
// 1/4 band) by scrolling the content (get_rectangle_by_mode / set_bounds_2 per axis, clamped to its size), then handed back
// (mRenderContext_setMousePosition). Modes 0 and 2 ease the content toward the target by the rate (snapping inside +-0.01); mode 0 ends,
// once still and mWidget_get_focus agrees, by releasing self+0x154 (gt_core_object_release_weak). Mode 3, under the lock 0x08CF4598,
// steps the flag state self+0x12C (bits 3-4: 0 start (flips bit 2, restarts the animation self+0x184, mInterpolator_set_total_time /
// mActor_restart), 1 running (progress +0x178 by +0x128 over the path length +0x170), 2 done (add_new_script_event_2 through
// push_event)), then places the content at the point (evaluate_cubic_bezier) of the path list self+0x150 + 12 * bit 2
// (36-byte segments, lengths func_08995CB0) reached by mScrollClip_get_follow_path_position's fraction, centred in the view.
GT_FUNCTION(0x08997D38u, mScrollClip_update_scroll_position, Void, (Game &game, Ptr<Object_089699D8> self, Ptr<Object_089773D0_2> cursor)) {
    GT_FRAME(0x70u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    mComposite_update_flag_and_invoke_locked_virtual(game, pointer_cast<Object_089660A0>(self), cursor);
    if (cursor == 0u) return;
    const Ptr<Object_08997D38_answer> answer = self->scrollbar;
    if (answer == 0u) return;
    const u32 mode = self->mode;
    const Ptr<Object_08997D38_focus> focus = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
    bool follow = false;
    if (focus != 0u && mRenderContext_get_cursor_visible(game, pointer_cast<Object_08809BB0_1>(cursor)) != 0u && (focus->flags & 0x80u) != 0u) follow = true;
    if (mode == 1u) follow = true;
    const auto content = [&] { return u32(self->scrollbar); };
    const auto set_position = [&](Ptr<float> x, Ptr<float> y) { set_bounds_2(game, content(), x, y, 0u, 0u); };
    const auto ease = [&](float target, float current, float rate) {
        const float step = hot::psp_mul(rate, target - current);
        if (step < std::bit_cast<float>(0xBC23D70Au) || std::bit_cast<float>(0x3C23D70Au) < step) return current + step;
        return target;
    };
    if (follow) {
        const Ptr<Object_08968668> item = mRenderContext_getRootWindow(game, pointer_cast<Object_08809BB0_1>(cursor));
        if (item != resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self))) return;
        get_locked_float_pair(game, pointer_cast<Object_08809BB0_1>(cursor), sp(4u), sp(8u));
        get_screen_box(game, pointer_cast<Object_08965BE0>(self), sp(0xCu), sp(0x10u), sp(0x14u), sp(0x2Cu));
        const float view_w = float_at(game, sp(0x14u));
        const float view_h = float_at(game, sp(0x2Cu));
        const float left = hot::psp_mul(view_w, 0.375f) + float_at(game, sp(0xCu));
        const float top = hot::psp_mul(view_h, 0.375f) + float_at(game, sp(0x10u));
        const float band_w = hot::psp_mul(view_w, 0.25f);
        const float band_h = hot::psp_mul(view_h, 0.25f);
        get_rectangle_by_mode(game, content(), sp(0x28u), sp(0x24u), sp(0x20u), sp(0x1Cu));
        const float tx = float_at(game, sp(4u));
        float dx = 0.0f;
        if (tx < left) dx = tx - left;
        if (left + band_w < tx) dx = tx - (left + band_w);
        const float ty = float_at(game, sp(8u));
        float dy = 0.0f;
        if (ty < top) dy = ty - top;
        if (top + band_h < ty) dy = ty - (top + band_h);
        const auto scroll = [&](u32 position, u32 target, float delta, float view, u32 size) {
            const float now = float_at(game, sp(position));
            if (now < 0.0f && view - float_at(game, sp(size)) < now) put_float(game, sp(target), float_at(game, sp(target)) - delta);
            float moved = now - delta;
            put_float(game, sp(position), moved);
            if (0.0f < moved) {
                moved = 0.0f;
                put_float(game, sp(position), 0.0f);
            }
            const float lowest = view - float_at(game, sp(size));
            if (moved < lowest) {
                moved = lowest;
                put_float(game, sp(position), lowest);
            }
            put_float(game, sp(0x18u), moved);
        };
        scroll(0x28u, 4u, dx, view_w, 0x20u);
        set_position(sp(0x18u), 0u);
        scroll(0x24u, 8u, dy, view_h, 0x1Cu);
        set_position(0u, sp(0x18u));
        mRenderContext_setMousePosition(game, cursor, float_at(game, sp(4u)), float_at(game, sp(8u)));
        return;
    }
    if (mode == 0u) {
        if (compute_focused_scroll_position(game, self, address_of(self->scale), address_of(self->horizontal_scroll)) == 0u) return;
        get_rectangle_by_mode(game, content(), sp(0x18u), sp(0x1Cu), 0u, 0u);
        const float x = ease(self->scale, float_at(game, sp(0x18u)), self->ease_factor);
        const float y = ease(self->horizontal_scroll, float_at(game, sp(0x1Cu)), self->ease_factor);
        if (!(x == float_at(game, sp(0x18u))) || !(y == float_at(game, sp(0x1Cu)))) {
            put_float(game, sp(0x24u), x);
            put_float(game, sp(0x20u), y);
            set_position(sp(0x24u), sp(0x20u));
            return;
        }
        if (mWidget_get_focus(game, pointer_cast<mWidget>(self)) != 0u) return;
        const Ptr<Object_08808D54> owned = self->source.f4;
        if (owned != 0u) gt_core_object_release_weak(game, owned);
        self->source.f4 = 0u;
        return;
    }
    if (mode == 2u) {
        get_rectangle_by_mode(game, content(), sp(0x24u), sp(0x20u), 0u, 0u);
        const float x = ease(self->scale, float_at(game, sp(0x24u)), self->ease_factor);
        put_float(game, sp(0x24u), x);
        const float y = ease(self->horizontal_scroll, float_at(game, sp(0x20u)), self->ease_factor);
        put_float(game, sp(0x18u), float_at(game, sp(0x24u)));
        put_float(game, sp(0x1Cu), y);
        put_float(game, sp(0x20u), y);
        set_position(sp(0x18u), sp(0x1Cu));
        return;
    }
    if (mode != 3u) return;
    get_screen_box(game, pointer_cast<Object_08965BE0>(self), sp(0x18u), sp(0x1Cu), sp(0x20u), sp(0x24u));
    constexpr u32 kLock = &g_scroll_clip_mutex;
    gt_libc_page_heap_heap_lock(game, kLock);
    u32 flags = self->f12C;
    const u32 state = flags & 0x18u;
    if (state == 0u) {
        flags = (flags & ~4u) | (((1u - ((flags >> 2) & 1u)) & 1u) << 2);
        flags = (flags & ~0x18u) | (1u << 3);
        self->follow_path_position = 0.0f;
        self->f12C = flags;
        Ptr<Object_089D83F4> animation = self->animation;
        if (animation != 0u) {
            const float speed = self->speed;
            if (0.0f < speed) {
                const float length = float_at(game, self + 0x170u + (flags & 4u));
                mInterpolator_set_total_time(game, animation, hot::psp_mul(length / speed, self->f188));
                animation = self->animation;
            }
            if (animation == 0u) gt_core_null_object_check(game);
            mActor_restart(game, animation);
        }
    } else if (state == 8u) {
        const Ptr<Object_089D83F4> animation = self->animation;
        if (animation != 0u) {
            if ((animation->flags & 0x40000u) == 0u) {
                flags = (flags & ~0x18u) | (2u << 3);
                self->follow_path_position = 1.0f;
                self->f12C = flags;
            }
        } else {
            const float length = float_at(game, self + 0x170u + (flags & 4u));
            float progress;
            if (0.0f < length) {
                progress = self->follow_path_position + self->speed / length;
                self->follow_path_position = progress;
            } else {
                progress = 1.0f;
                self->follow_path_position = 1.0f;
            }
            if (1.0f <= progress) {
                flags = (flags & ~0x18u) | (2u << 3);
                self->follow_path_position = 1.0f;
                self->f12C = flags;
            }
        }
        if ((flags & 0x18u) == 0x10u && self->current_array_element != 0u) {
            hArray_new_object(game, sp(0u));
            add_new_script_event_2(game, sp(0x30u), cursor, self, address_of(self->current_array_element), sp(0u));
            gt_core_holder_destroy(game, sp(0u));
            push_event(game, cursor->f14, sp(0x30u));
            gt_core_holder_destroy(game, sp(0x30u));
        }
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
    const auto path = [&] { return self + 0x150u + ((self->f12C >> 2) & 1u) * 12u; };
    const Ptr<Object_08997D38_answer_2> answer_2 = path();
    if (answer_2->f8 == answer_2->fC) return;
    const float fraction = mScrollClip_get_follow_path_position(game, self);
    const Ptr<Object_08997D38_list> list = path();
    const Ptr<Object_08995CB0> begin = list->begin;
    const u32 count = ((list->end - begin) >> 2) * 0x38E38E39u;
    const float total = hot::psp_mul(fraction, float_at(game, self + 0x170u + ((self->f12C >> 2) & 1u) * 4u));
    float walked = 0.0f;
    Ptr<Object_08995CB0> segment = begin;
    for (u32 index = 0u; index + 1u < count + 0u && count - 1u != 0u;) {
        segment = begin + index * 0x24u;
        const float reach = walked + func_08995CB0(game, segment);
        ++index;
        if (total < reach) break;
        walked = reach;
        if (index == count - 1u) {
            segment = begin + index * 0x24u;
            break;
        }
    }
    const float inside = (total - walked) / func_08995CB0(game, segment);
    evaluate_cubic_bezier(game, sp(0x30u), segment, inside);
    const float x = -(float_at(game, sp(0x30u)) + hot::psp_mul(float_at(game, sp(0x20u)), -0.5f));
    const float y = -(float_at(game, sp(0x34u)) + hot::psp_mul(float_at(game, sp(0x24u)), -0.5f));
    self->scale = x;
    self->horizontal_scroll = y;
    put_float(game, sp(0x2Cu), x);
    put_float(game, sp(0x28u), y);
    set_position(sp(0x2Cu), sp(0x28u));
}

} // namespace gt::game
