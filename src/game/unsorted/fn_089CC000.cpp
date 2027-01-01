// Functions from 089CC000 on, in address order.
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089CC040u, copy_string_locked, Void, (Game &game, u32 self, Ptr<Object_089CBF70> source)) {
    GT_FRAME(0x10u);
    make_string_locked(game, self, source);
}

// Initialises the object at self: 0x08A5B828(self) first, then vtable 0x08CCF240 and the member 0x08D74FDC at +0x14, +0xC and +0x10.
GT_FUNCTION(0x089CC678u, Class_08CCF240_construct, Void, (Game &game, Ptr<Object_089CBF70> self)) {
    GT_FRAME(0x10u);
    {
        Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    }
    const u32 member = &g_empty_string_table;
    self->text = member;
    self->method_table = pointer_cast<Object_08989264_table>(methods_08CCF240);
    self->string = member;
    self->f10 = member;
}

GT_FUNCTION(0x089CC6C0u, create_string_holder, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    const Ptr<Object_089CBF70> object = allocate_memory(game, 0x18u, 0x4u);
    Class_08CCF240_construct(game, object);
    local_0.f0 = object;
    gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(out), &local_0);
}

// 0x089CC710 (size 0x18): Class_08CCF240_construct, then gt_core_holder_copy_2(this, &block).
GT_FUNCTION(0x089CC710u, create_string_holder_returning_result, Word, (Game &game, u32 container)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    const Ptr<Object_089CBF70> object = allocate_memory(game, 0x18u, 4u);
    Class_08CCF240_construct(game, object);
    local_0.f0 = object;
    return gt_core_holder_copy_2(game, container, &local_0);
}

GT_FUNCTION(0x089CC7A8u, reserve_capacity_locked, Void, (Game &game, Ptr<Object_089CC7A8> self, u32 argument_value)) {
    constexpr u32 kLock = &g_string_mutex;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, kLock);
        reserve_byte_string_capacity(game, address_of(self->f14), argument_value);
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
}

GT_FUNCTION(0x089CC898u, mListBox_the_class, Word, (Game &game)) {
    return g_m_list_box_class;
}

GT_FUNCTION(0x089CC8A4u, mListBox_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_list_box_class = result;
    return result;
}

GT_FUNCTION(0x089CC8C8u, mListBox_forget_class, Word, (Game &game)) {
    g_m_list_box_class = 0u;
    return ((data_list_box_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089CC8D4u, mListBox_holder_class, Word, (Game &game)) {
    return mListBox_the_class(game);
}

GT_FUNCTION(0x089CC8DCu, get_update_notify, Void, (Game &game, u32 self, Ptr<Object_089CC8DC_1> object)) {
    GT_FRAME(0x10u);
    Holder_copy_3(game, self, address_of(object->update_notify));
}

GT_FUNCTION(0x089CC908u, get_visible_notify, Void, (Game &game, u32 self, Ptr<Object_089CC908_1> object)) {
    GT_FRAME(0x10u);
    Holder_copy_3(game, self, address_of(object->visible_notify));
}

GT_FUNCTION(0x089CC934u, get_focus_notify, Void, (Game &game, u32 self, Ptr<Object_089CC934_1> object)) {
    GT_FRAME(0x10u);
    Holder_copy_3(game, self, address_of(object->focus_notify));
}

GT_FUNCTION(0x089CC960u, is_next_item_key, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 code)) {
    bool inside = false;
    if (self->style.style != 0u) {
        if (code == 0xFF54u) inside = true;
        else if (static_cast<s32>(0xFF54u) < static_cast<s32>(code)) inside = code == 0xFF99u;
        else inside = code - 0xFEE6u < 2u;
    } else {
        if (code == 0xFEE7u) inside = true;
        else if (static_cast<s32>(0xFEE7u) < static_cast<s32>(code)) inside = code == 0xFF53u || code == 0xFF98u;
        else inside = code == 0xFEE5u;
    }
    return inside ? 1u : 0u;
}

// mListBox_flag_event_from_own_object(this, _, other) -> 1; mWidget_notify_object_of_child(...) first, and +0x1C0 = 1 when the virtual +0x118 of other
// returns this.
GT_FUNCTION(0x089CCA00u, mListBox_flag_event_from_own_object, Word, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08809BB0_1> child, Ptr<Object_089CCA00_2> other)) {
    GT_FRAME(0x10u);
    (void)mWidget_notify_object_of_child(game, pointer_cast<Object_08808D54>(self), child, other);
    if (call_pointer(game, other->method_table->f118, {other}).v0 == self) self->style.fCC.end = 1u;
    return 1u;
}

GT_FUNCTION(0x089CCA54u, mListBox_get_focus_index, Word, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    return self->style.fA8;
}

GT_FUNCTION(0x089CCA5Cu, mListBox_call_member, Word, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_089CCA5C_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089CCA5C_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089CCA5C_slot> slot = object->slot_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089CCA98u, mListBox_postRedraw, Word, (Game &game, Ptr<Object_089CCA98> self)) {
    self->f1C4 = static_cast<u8>(1u);
    return 1u;
}

// Resets the object's indices and looks up its named members.
GT_FUNCTION(0x089CD060u, mListBox_reload_and_reset_list, Void, (Game &game, Ptr<Object_0896E9F4_1> self, u32 a1)) {
    GT_FRAME(0x30u);
    const Ptr<u32> extra = self + 0x184u;
    mComposite_set_owner_and_reload_object(game, pointer_cast<Object_08A02110>(self), a1);
    GT_LOCAL(Object_08A69B3C, first, 0xCu);
    self->style.fCC.begin = 0xFFFFFFFFu;
    self->style.fAC = 0xFFFFFFFFu;
    self->style.fB8 = 0xFFFFFFFFu;
    self->style.fC4 = 0xFFFFFFFFu;
    self->style.fA8 = 0u;
    self->style.fC0 = 0u;
    self->style.fC8 = 0u;
    Symbol_from_text(game, &first, text_08CA6918);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), self + 0x17Cu, address_of(first));
    Symbol_release(game, &first.symbol);
    GT_LOCAL(Object_08A69B3C, second, 8u);
    Symbol_from_text(game, &second, text_08CA6928);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), self + 0x180u, address_of(second));
    Symbol_release(game, &second.symbol);
    GT_LOCAL(Object_08A69B3C, third, 4u);
    Symbol_from_text(game, &third, text_08CA6938);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), extra, address_of(third));
    Symbol_release(game, &third.symbol);
    const Ptr<Object_089CD060_present> present = self->style.f94;
    if (present != 0u) {
        return;
    }
    GT_LOCAL(Object_08A69B3C, fourth, 0u);
    Symbol_from_text(game, &fourth, text_08CA6948);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), extra, address_of(fourth));
    Symbol_release(game, &fourth.symbol);
}

GT_FUNCTION(0x089CD180u, get_list_item_height, Float, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    const u32 answer = self->style.style;
    return float_at(game, self + (answer != 0u ? 0x15Cu : 0x158u));
}

GT_FUNCTION(0x089CD19Cu, func_089CD19C, Float, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    const u32 answer = self->style.style;
    return float_at(game, self + (answer != 0u ? 0x158u : 0x15Cu));
}

// get_list_item_height with other constants:
GT_FUNCTION(0x089CD1B8u, func_089CD1B8, Float, (Game &game, Ptr<Object_089CD1B8> self)) {
    const u32 answer = self->f120;
    return float_at(game, self + (answer != 0u ? 0x13Cu : 0x138u));
}

GT_FUNCTION(0x089CD1D4u, func_089CD1D4, Float, (Game &game, Ptr<Object_089CD1D4> self)) {
    const u32 answer = self->f120;
    return float_at(game, self + (answer != 0u ? 0x138u : 0x13Cu));
}

GT_FUNCTION(0x089CD1F0u, func_089CD1F0, Float, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    const u32 answer = self->style.style;
    return float_at(game, self + (answer != 0u ? 0x148u : 0x144u));
}

GT_FUNCTION(0x089CD20Cu, func_089CD20C, Float, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    const u32 answer = self->style.style;
    return float_at(game, self + (answer != 0u ? 0x144u : 0x148u));
}

GT_FUNCTION(0x089CD228u, is_previous_item_key, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 code)) {
    bool inside = false;
    if (self->style.style != 0u) {
        if (code == 0xFF52u) inside = true;
        else if (static_cast<s32>(0xFF52u) < static_cast<s32>(code)) inside = code == 0xFF97u;
        else inside = code - 0xFEE4u < 2u;
    } else {
        if (code == 0xFEE6u) inside = true;
        else if (static_cast<s32>(0xFEE6u) < static_cast<s32>(code)) inside = code == 0xFF51u || code == 0xFF96u;
        else inside = code == 0xFEE4u;
    }
    return inside ? 1u : 0u;
}

GT_FUNCTION(0x089CD49Cu, copy_member_under_lock, Void, (Game &game, u32 self, Ptr<Object_0896E9F4_1> object)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    func_08969178(game, self, object + 0x154u);
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
}

GT_FUNCTION(0x089CD560u, func_089CD560, Word, (Game &game, u32 target, u32 source)) {
    return func_0899537C(game, target, source);
}

GT_FUNCTION(0x089CD568u, func_089CD568, Word, (Game &game, u32 target, u32 source)) {
    return func_0899537C(game, target, source);
}

GT_FUNCTION(0x089CD570u, func_089CD570, Word, (Game &game, u32 target, u32 source)) {
    return func_0899538C(game, target, source);
}

GT_FUNCTION(0x089CD578u, func_089CD578, Word, (Game &game, u32 target, u32 source)) {
    return func_0899538C(game, target, source);
}

GT_FUNCTION(0x089CD580u, mListBox_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089CD580_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mListBox_holder_class(game);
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

GT_FUNCTION(0x089CD62Cu, mListBox_holder_from, Void, (Game &game, u32 out, Ptr<Object_089CD580_1> source)) {
    func_0899537C(game, out, &g_empty_holder);  // a holder that holds nothing
    mListBox_take_or_empty(game, out, source);
}

// 0x089CD738 (a0 = an object, f12 = a first value, f13 = a second; nothing): spills both values to the frame (+0 the
// first, +4 the second) and calls 0x0896A9C4 with the object at +0x188 (asserted with 0x08CA6984), the two slots in
// the order word(+0x120) picks, and two zero words.
GT_FUNCTION(0x089CD738u, set_position_with_axis_swap, Void, (Game &game, Ptr<Object_0896E9F4_1> self, float first, float second)) {
    GT_FRAME(0x30u);
    const bool swap = self->style.style != 0u;
    const Ptr<Object_08808D54> object = self->style.f98;
    if (object == 0u) gt_core_null_object_check(game);
    put_float(game, frame.at(0u), first);
    put_float(game, frame.at(4u), second);
    set_bounds_2(game, object, swap ? frame.at(4u) : frame.at(0u), swap ? frame.at(0u) : frame.at(4u), 0u, 0u);
}

// 0x089CDDF8 (a0 = this, a1 = a handle, a2 = pointer to a string): under the lock 0x08CF5134 (0x08B344E0 .. 0x08B3457C) the string at
// this + 0x188 is stored through two frame strings made by 0x08969188(string, 0x08CF6ED8); the object in the first (null reports 0x08A5BB7C)
// is given the handle (0x089BA4D8) and 0x089BA6CC(object, 0). With a non-empty string a2 its object (0x08969178) gets 0x089BA6CC(object, this + 0xE8),
// bit 14 of its word +0xE0 cleared and 0x089BAA60(object, handle). The string at +0x188 then takes a2 (0x08A5BAD8) and
// 0x089AB114(handle, word +0x188) runs under the lock. v0 = the last release's result.
GT_FUNCTION(0x089CDDF8u, replace_selected_object, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08809BB0_1> handle, Ptr<u32> text)) {
    constexpr u32 kLock = &g_m_list_box_selection_mutex;
    constexpr u32 kEmptyText = &g_empty_holder;
    GT_FRAME(0x40u);
    const Ptr<u32> member = self + 0x188u;
    GT_LOCAL(Object_08A5BAD8, first, 4u);
    GT_LOCAL(u32, second, 0u);
    func_08969188(game, &first.core, kEmptyText);
    gt_libc_page_heap_heap_lock(game, kLock);
    if (address_of(first) != member) gt_core_holder_reset(game, &first, *member);
    func_08969188(game, &second, kEmptyText);
    if (member != address_of(second)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(member), second);
    // a1 = word [second] is set in the delay slot of the beq on both paths and still holds when 0x08A5B9EC runs
    gt_core_holder_destroy(game, &second);
    gt_libc_page_heap_heap_unlock(game, kLock);
    Ptr<Object_08808D54> object = first.core;
    if (object != 0u) {
        if (handle != 0u) {
            handle_object_and_grandparent(game, object, handle);
            object = first.core;
        }
        if (object == 0u) gt_core_null_object_check(game);
        set_reference_and_cached_word(game, object, 0u);
    }
    if (*text != 0u) {
        GT_LOCAL(u32, holder, 8u);
        func_08969178(game, address_of(holder), text);
        object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        set_reference_and_cached_word(game, object, self + 0xE8u);
        object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        object->state_flags &= ~(1u << 14);
        if (handle != 0u) {
            object = holder;
            if (object == 0u) gt_core_null_object_check(game);
            notify_attached_listener(game, object, handle);
        }
        gt_core_holder_destroy(game, &holder);
    }
    gt_libc_page_heap_heap_lock(game, kLock);
    if (member != text) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(member), *text);
    set_selected_object(game, handle, *member);
    gt_libc_page_heap_heap_unlock(game, kLock);
    gt_core_holder_destroy(game, &first.core);
}

// 0x089CE09C (a0 = object, a1 = value): 0x08B344E0(0x08CF5134) first, then 0x089CE03C(object, value), whose result is kept,
// and last 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CE09Cu, is_item_index_valid_locked, Word, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    const u32 result = is_item_index_valid(game, object, value);
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
    return result;
}

// 0x089CE508 (a0 = object, a1 = value, flag = flag): when 0x089CE03C(object, value) is non-zero, node = 0x089CE1F4(object, value)
// and bit 20 of node's word at +0x20 becomes the lowest bit of the flag.
GT_FUNCTION(0x089CE508u, set_item_flag_bit20_2, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value, u32 flag)) {
    const u32 bit = flag & 0xFFu;
    GT_FRAME(0x10u);
    if (is_item_index_valid(game, object, value) != 0u) {
        const Ptr<Object_089CE508_node> node = get_active_array_element(game, object, value);
        const u32 flags = ((node->flags & ~(1u << 20u)) | ((bit & 1u) << 20u));
        node->flags = flags;
    }
}

// 0x089CE694 (a0 = object, a1 = value, bit_word = flag): as 0x089CE508, with bit 19 of node's word at +0x20 set from the flag.
GT_FUNCTION(0x089CE694u, set_item_flag_bit19_2, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value, u32 bit_word)) {
    const u32 bit = bit_word & 0xFFu;
    GT_FRAME(0x10u);
    if (is_item_index_valid(game, object, value) != 0u) {
        const Ptr<Object_089CE694_node> node = get_active_array_element(game, object, value);
        const u32 flags = ((node->flags & ~(1u << 19u)) | ((bit & 1u) << 19u));
        node->flags = flags;
    }
}

// mListBox_set_focus_index(this, x): under the lock 0x08CF5134 (gt_libc_page_heap_heap_lock / gt_libc_page_heap_heap_unlock): set_current_item_index(this, x).
GT_FUNCTION(0x089CE914u, mListBox_set_focus_index, Void, (Game &game, Ptr<Object_0896E9F4_1> self, u32 x)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
        (void)set_current_item_index(game, self, x);
    }
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
}

GT_FUNCTION(0x089CE964u, set_item_flags, Void, (Game &game, Ptr<Object_0896E9F4_1> self, u32 key, u32 value)) {
    GT_FRAME(0x10u);
    if (is_item_index_valid(game, self, key) != 0u) Ptr<Object_089CE964_given>(get_active_array_element(game, self, key))->f20 = value;
}

// 0x089CEAE8 (a0 = object, a1 = value, flag = flag): as 0x089CE508, with bit 18 of node's word at +0x20 set from the flag.
GT_FUNCTION(0x089CEAE8u, set_item_flag_bit18_2, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value, u32 flag)) {
    const u32 bit = flag & 0xFFu;
    GT_FRAME(0x10u);
    if (is_item_index_valid(game, object, value) != 0u) {
        const Ptr<Object_089CEAE8_node> node = get_active_array_element(game, object, value);
        const u32 flags = ((node->flags & ~(1u << 18u)) | ((bit & 1u) << 18u));
        node->flags = flags;
    }
}

// 0x089CEC74 (a0 = object, a1 = value, flag = flag): as 0x089CE508, with bit 17 of node's word at +0x20 set from the flag.
GT_FUNCTION(0x089CEC74u, set_item_flag_bit17_2, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value, u32 flag)) {
    const u32 bit = flag & 0xFFu;
    GT_FRAME(0x10u);
    if (is_item_index_valid(game, object, value) != 0u) {
        const Ptr<Object_089CEC74_node> node = get_active_array_element(game, object, value);
        const u32 flags = ((node->flags & ~(1u << 17u)) | ((bit & 1u) << 17u));
        node->flags = flags;
    }
}

// 0x089CEE00 (a0 = object, a1 = value, bit_word = flag): as 0x089CE508, with bit 16 of node's word at +0x20 set from the flag.
GT_FUNCTION(0x089CEE00u, set_item_flag_bit16, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value, u32 bit_word)) {
    const u32 bit = bit_word & 0xFFu;
    GT_FRAME(0x10u);
    if (is_item_index_valid(game, object, value) != 0u) {
        const Ptr<Object_089CEE00_node> node = get_active_array_element(game, object, value);
        const u32 flags = ((node->f20 & ~(1u << 16u)) | ((bit & 1u) << 16u));
        node->f20 = flags;
    }
}

// 0x089CEF8C (a0 = object, f12 / f13 = two floats): node = 0x089CE1F4(object, a1), v1 = node, and v0 = the word at object + 0x120.
// A non-zero word stores f12 at node + 0x14 and f13 at node + 0x10; zero stores f13 at +0x14 and f12 at +0x10.
GT_FUNCTION(0x089CEF8Cu, set_item_floats_by_orientation, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value, float first, float second)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089CEF8C_node> node = get_active_array_element(game, object, value);
    const u32 flag = object->style.style;
    if (flag != 0u) {
        node->f14 = first;
        node->f10 = second;
    } else {
        node->f14 = second;
        node->f10 = first;
    }
}

// 0x089CF084 (a0 = object, a1 = value): 0x08B344E0(0x08CF5134) first, then 0x089CF030(object, value), whose result is kept,
// and last 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CF084u, get_record_flag_bit20_locked, Word, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    const u32 result = get_record_flag_bit20(game, object, value);
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
    return result;
}

// 0x089CF134 (a0 = object, a1 = value): 0x08B344E0(0x08CF5134), then 0x089CF0E0(object, value) kept, then 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CF134u, get_record_flag_bit19_locked, Word, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    const u32 result = get_record_flag_bit19(game, object, value);
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
    return result;
}

// 0x089CF190 (a0 = object, a1 = a value): a frame record is built (0x08969188(sp, 0x08CF6ED8)), 0x089CDDF8 fills it from
// (a0, a1) and 0x08A5B9EC releases it. When the pending index at +0x1A0 is non-negative and differs from the one at
// +0x198, 0x089CF134 gates an optional 0x089CE6F0(a0, pending), then 0x089CCA54's answer goes to 0x089CE6F0 with the low
// bit of +0x14C and +0x1C0 is raised. The pending index becomes -1 and v0 = -1 on every path.
GT_FUNCTION(0x089CF190u, replace_object_and_apply_pending, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08809BB0_1> argument_value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    func_08969188(game, &local_0, &g_empty_holder);
    replace_selected_object(game, self, argument_value, &local_0);
    gt_core_holder_destroy(game, &local_0);
    const s32 pending = static_cast<s32>(self->style.fB0);
    if (pending >= 0 && self->style.fA8 != static_cast<u32>(pending)) {
        if (get_record_flag_bit19_locked(game, self, static_cast<u32>(pending)) != 0u) {
            set_item_flag_bit19_locked(game, self, self->style.fB0, 0u);
        }
        const u32 value = mListBox_get_focus_index(game, self);
        set_item_flag_bit19_locked(game, self, value, self->style.f5C & 1u);
        self->style.fCC.end = 1u;
    }
    self->style.fB0 = 0xFFFFFFFFu;
}

// mListBox_notify_and_restore_current_item(this, x): mWidget_notify_item_and_call_handler(this, x); with the index +0x1A0 non-negative: replace_object_and_apply_pending(this, x) and mListBox_set_focus_index(this, index);
// then mListBox_set_focus_index(this, the word +0x198) -> 1.
GT_FUNCTION(0x089CF244u, mListBox_notify_and_restore_current_item, Word, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08809BB0_1> x, u32 owner)) {
    GT_FRAME(0x10u);
    (void)mWidget_notify_item_and_call_handler(game, pointer_cast<Object_08808D54>(self), x, owner);
    const u32 index = self->style.fB0;
    if (static_cast<s32>(index) >= 0) {
        (void)replace_object_and_apply_pending(game, self, x);
        (void)mListBox_set_focus_index(game, self, index);
    }
    (void)mListBox_set_focus_index(game, self, self->style.fA8);
    return 1u;
}

GT_FUNCTION(0x089CF7C8u, get_item_flags, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (is_item_index_valid(game, self, argument_value) != 0u) {
        const Ptr<Object_089CF7C8_found> found = get_active_array_element_copy(game, self, argument_value);
        result = static_cast<u32>(found->flags);
    }
    return result;
}

// 0x089CF818 (a0 = object, a1 = value): 0x08B344E0(0x08CF5134), then 0x089CF7C8(object, value) kept, then 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CF818u, get_item_flags_locked, Word, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    const u32 result = get_item_flags(game, object, value);
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
    return result;
}

// 0x089CF8C8 (a0 = object, a1 = value): 0x08B344E0(0x08CF5134), then 0x089CF874(object, value) kept, then 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CF8C8u, get_record_flag_bit18_locked, Word, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    const u32 result = get_record_flag_bit18(game, object, value);
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
    return result;
}

// 0x089CF978 (a0 = object, a1 = value): 0x08B344E0(0x08CF5134), then 0x089CF924(object, value) kept, then 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CF978u, get_record_flag_bit17_locked, Word, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    const u32 result = get_record_flag_bit17(game, object, value);
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
    return result;
}

// 0x089CFC00 (a0 = object, a1 = value): 0x08B344E0(0x08CF5134), then 0x089CFBAC(object, value) kept, then 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CFC00u, get_record_flag_bit0_locked, Word, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    const u32 result = get_record_flag_bit0(game, object, value);
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
    return result;
}

// Calls 089CEFE8 on self; returns the float at +0x18 of its result, or +0x1C when the word at +0x120 of self is zero.
GT_FUNCTION(0x089CFC5Cu, get_item_first_oriented_value, Float, (Game &game, Ptr<Object_0896E9F4_1> self, u32 index)) {
    GT_FRAME(0x10u);
    const u32 obj = get_active_array_element_copy(game, self, index);
    const u32 flag = self->style.style;
    const float returned = float_at(game, obj + (flag != 0u ? 0x18u : 0x1Cu));
    return returned;
}

// Calls 089CEFE8 on self; returns the float at +0x1C of its result, or +0x18 when the word at +0x120 of self is zero.
GT_FUNCTION(0x089CFC94u, get_item_second_oriented_value, Float, (Game &game, Ptr<Object_0896E9F4_1> self, u32 index)) {
    GT_FRAME(0x10u);
    const u32 obj = get_active_array_element_copy(game, self, index);
    const u32 flag = self->style.style;
    const float returned = float_at(game, obj + (flag != 0u ? 0x1Cu : 0x18u));
    return returned;
}

// 0x089CFCCC (a0 = object, a1 = value): 0x08B344E0(0x08CF5134), then 0x089CE170(object, value) kept, then 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CFCCCu, normalize_entry_index_locked, Word, (Game &game, Ptr<Object_0896E9F4_1> object, u32 value)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    const u32 result = normalize_entry_index(game, object, value);
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
    return result;
}

// func_08A1B388 with other constants:
GT_FUNCTION(0x089CFE60u, mListBox_real_focus_index, Word, (Game &game, Ptr<Object_0896E9F4_1> object)) {
    return normalize_entry_index_locked(game, object, object->style.fA8);
}

// 0x089CFE68 (a0 = object, a1 = flag, a2 = count): resizes the current one of the object's two element vectors (selected by the word at
// +0x178, vector records of begin/end/capacity at +0x160 + 12 * selector) to `count` elements by building the other one (copying the
// first elements, creating fresh 0x24-byte ones), switches the selector, then destroys the surplus of the old vector and, with the flag,
// registers a new entry in a map. v0 = the last call's result, or the vector's begin when the size already matched.
GT_FUNCTION(0x089CFE68u, set_item_count_2, Void, (Game &game, Ptr<Object_0896E9F4_1> self, u32 flag, u32 count)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A5BAB8_1, local_4, 4u);
    GT_LOCAL(Object_08A5BAB8_1, local_8, 8u);
    GT_LOCAL(Object_08A5BAB8, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_08A5BAB8, local_14, 0x14u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    GT_LOCAL(u32, local_20, 0x20u);
    const u32 selector = self->style.f88;
    const Ptr<Object_089CFE68_current> current = self + (selector << 4) - (selector << 2) + 0x160u;
    put(game, frame.at(0x44u), flag);
    const u32 old_size = static_cast<u32>(static_cast<s32>(current->f4 - current->f0) >> 2);
    put(game, frame.at(0x40u), old_size);
    if (old_size == count) {
        return;
    }
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_mutex);
    const u32 other_selector = 1u - self->style.f88;
    const Ptr<Object_089E8408_current> other = self + (other_selector << 4) - (other_selector << 2) + 0x160u;
    const u32 fresh = allocate_memory(game, 0x24u, 4u);
    Class_08CD0678_construct(game, fresh);
    local_8.f0 = fresh;
    gt_core_holder_copy_2(game, &local_C, &local_8);
    const Ptr<Object_08BF0C9C_1> other_end = other->f0[1u];
    const Ptr<Object_08BF0C9C_1> other_begin = other->f0[0u];
    const u32 other_size = static_cast<u32>(static_cast<s32>(other_end - other_begin) >> 2);
    if (count < other_size) {
        const u32 bytes = count << 2;
        put(game, frame.at(0x48u), bytes);
        erase_box_vector_elements(game, other, other_begin + bytes, address_of(other_end->elements[0u].f0));
    } else {
        fill_insert_holders(game, other, other_end, count - other_size, address_of(local_C));
        put(game, frame.at(0x48u), count << 2);
    }
    gt_core_holder_destroy(game, &local_C.core_holder);
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            if (static_cast<s32>(index) < static_cast<s32>(word(game, frame.at(0x40u)))) {
                const u32 destination = offset + other->f0[0u];
                const Ptr<Object_089CFE68_source> source = offset + current->f0;
                if (destination != source) gt_core_holder_reset(game, destination, source->f0);
            } else {
                const Ptr<Object_08BF0C9C_1> begin = other->f0[0u];
                const u32 element = allocate_memory(game, 0x24u, 4u);
                Class_08CD0678_construct(game, element);
                local_4.f0 = element;
                const u32 destination = offset + begin;
                gt_core_holder_copy_2(game, &local_14, &local_4);
                if (destination != address_of(local_14)) gt_core_holder_reset(game, destination, local_14.core_holder);
                gt_core_holder_destroy(game, &local_14.core_holder);
            }
            ++index;
            offset += 4u;
        } while (count != index);
    }
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    const u32 toggled = 1u - self->style.f88;
    const u32 mark = self->style.fA8;
    self->style.f88 = toggled;
    mListBox_set_focus_index(game, self, mark);
    self->style.fB4 = 0xFFFFFFFFu;
    if (word(game, frame.at(0x44u)) != 0u) {
        local_20 = methods_08CCFD88;
        put(game, frame.at(0x38u), 0u);
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x2Cu), 0u);
        put(game, frame.at(0x30u), frame.at(0x28u));
        put(game, frame.at(0x34u), frame.at(0x28u));
        const u32 key = mNodeEvent_the_class(game);
        local_0 = key;
        const Ptr<Object_08B5F174> node = find_event_tree_lower_bound(game, frame.at(0x24u), address_of(local_0));
        Ptr<Object_08B5F174> entry = node;
        if (node == frame.at(0x28u) || local_0 < node->entry.f0) {
            local_18[0] = local_0;
            local_18[1] = 0u;
            entry = hint_insert_first_tree_family(game, frame.at(0x24u), node, address_of(local_18[0]));
        }
        const Ptr<Object_08A5D460> block = static_cast<u32>(operator_new(game, 0xCu));
        block->method_table = pointer_cast<Object_08C27E30_table>(methods_08CCF278);
        block->function = 0x08C02440u;
        block->adjustment = 0u;
        entry->entry.key = block;
        local_20 = methods_08CCF268;
        put(game, frame.at(0x3Cu), self);
        func_089A9314(game, word(game, frame.at(0x44u)), address_of(local_20));
        local_20 = methods_08CCF268;
        destroy_tree_object_registry(game, pointer_cast<Object_089FD794>(&local_20));
    }
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
    func_08B1C47C(game);
    const u32 old_selector = 1u - self->style.f88;
    const Ptr<Object_089CFE68_surplus> surplus = self + (old_selector << 4) - (old_selector << 2) + 0x160u;
    u32 offset = word(game, frame.at(0x48u));
    u32 index = count;
    while (index < static_cast<u32>(static_cast<s32>(surplus->end - surplus->begin) >> 2)) {
        u32 element = word(game, offset + surplus->begin);
        if (element == 0u) gt_core_null_object_check(game);
        func_08969178(game, address_of(local_20), element + 0xCu);
        element = word(game, offset + surplus->begin);
        if (element == 0u) gt_core_null_object_check(game);
        element += 0xCu;
        func_08969188(game, &local_10, &g_empty_holder);
        if (element != address_of(local_10)) gt_core_holder_reset(game, element, local_10);
        gt_core_holder_destroy(game, &local_10);
        Ptr<Object_08808D54> entry = local_20;
        if (entry != 0u) {
            const Ptr<Object_08809BB0_1> pending = word(game, frame.at(0x44u));
            if (pending != 0u) {
                handle_object_and_grandparent(game, entry, pending);
                entry = local_20;
            }
            if (entry == 0u) gt_core_null_object_check(game);
            set_reference_and_cached_word(game, entry, 0u);
        }
        gt_core_holder_destroy(game, &local_20);
        ++index;
        offset += 4u;
    }
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_mutex);
}

} // namespace gt::game
