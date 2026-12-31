// Functions from 089E4000 on, in address order.
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Class_08CCF8B0_construct(this): base constructor Class_08CCFD98_construct, the vtable, then 1.0 at +0x18 / +0x1C and the
// halfwords at +0x12 / +0x14 cleared.
GT_FUNCTION(0x089E4AECu, Class_08CCF8B0_construct, Void, (Game &game, Ptr<Object_089E4AEC> self, u32 source)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CCFD98_construct(game, pointer_cast<Object_089E4B34>(self), source);
    }
    const u32 one = std::bit_cast<u32>(1.0f);
    self->f1C = one;
    self->method_table = methods_08CCF8B0;
    self->f12 = 0u;
    self->f14 = 0u;
    self->f18 = one;
}

GT_FUNCTION(0x089E4B7Cu, Class_08CCF8B0_destroy_and_free, Void, (Game &game, Ptr<Object_089E4AEC> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_08CCF8B0;
            func_089FE3F4(game, pointer_cast<Object_089E4B34>(self));
        }
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089E4BB8u, func_089E4BB8, Void, (Game &game, Ptr<u32> target)) {
    constexpr u32 kLookupTable = &g_empty_holder; func_089FE2D8(game, target, kLookupTable); }

// func_089E4BC4(this, out, flag): out = {0, 0, x, 0, ...} with x = this->+0x18 and y = this->+0x1C laid out in one of two
// orders: flag set -> +0x10 x, +0x14 y, +0x18 0, +0x1C y; clear -> +0x10 0, +0x14 y, +0x18 x, +0x1C y.
GT_FUNCTION(0x089E4BC4u, func_089E4BC4, Void, (Game &game, Ptr<Object_089E4BC4> self, Ptr<Object_089E4BC4_1> out, u32 flag)) {
    const u32 x = self->f18;
    const u32 flag_byte = flag & 0xFFu;
    const u32 y = self->y;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = x;
    out->fC = 0u;
    if (flag_byte != 0u) {
        out->f1C = y;
        out->f10 = x;
        out->f14 = y;
        out->f18 = 0u;
    } else {
        out->f1C = y;
        out->f18 = x;
        out->f10 = 0u;
        out->f14 = y;
    }
}

GT_FUNCTION(0x089E4C0Cu, func_089E4C0C, Word, (Game &game, u32 target, u32 source)) {
    return func_089FE2D8(game, target, source);
}

GT_FUNCTION(0x089E4C14u, func_089E4C14, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_089FE2D8(game, target, source);
}

GT_FUNCTION(0x089E4C1Cu, func_089E4C1C, Word, (Game &game, u32 target, u32 source)) {
    return func_089FE2E8(game, target, source);
}

GT_FUNCTION(0x089E4C24u, func_089E4C24, Void, (Game &game, u32 target, u32 source)) {
    func_089FE2E8(game, target, source);
}

GT_FUNCTION(0x089E4C2Cu, Class_08CD03E0_new_object_for, Void, (Game &game, u32 self, u32 owner)) {
    const u32 x = false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(owner))) : owner;
    GT_FRAME(0x20u);
    const Ptr<Object_089E4AEC> object = allocate_memory(game, 40u, 4u);
    (void)Class_08CD03E0_construct_2(game, object, x);
    put(game, frame.at(0u), object);
    func_089FE2D8(game, self, frame.at(0u));
}

GT_FUNCTION(0x089E4C8Cu, func_089E4C8C, Word, (Game &game, u32 target)) {
    return func_089FE2D8(game, target, &g_empty_holder);
}

GT_FUNCTION(0x089E4C98u, func_089E4C98, Word, (Game &game, Ptr<Object_089E4AEC> self)) {
    self->method_table = methods_08CCF8B0;
    return func_089FE3F4(game, pointer_cast<Object_089E4B34>(self));
}

GT_FUNCTION(0x089E4CA8u, Class_08CCF8B0_destroy, Word, (Game &game, Ptr<Object_089E4AEC> self)) {
    self->method_table = methods_08CCF8B0;
    return func_089FE3F4(game, pointer_cast<Object_089E4B34>(self));
}

GT_FUNCTION(0x089E4D18u, mIconBox_the_class, Word, (Game &game)) {
    return g_m_icon_box_class;
}

GT_FUNCTION(0x089E4D24u, mIconBox_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_icon_box_class = result;
    return result;
}

GT_FUNCTION(0x089E4D48u, mIconBox_forget_class, Word, (Game &game)) {
    g_m_icon_box_class = 0u;
    return ((data_icon_box_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089E4D54u, mIconBox_holder_class, Word, (Game &game)) {
    return mIconBox_the_class(game);
}

GT_FUNCTION(0x089E4D5Cu, copy_first_holder, Void, (Game &game, u32 self, Ptr<Object_089E4D5C_1> object)) {
    GT_FRAME(0x10u);
    Holder_copy_3(game, self, address_of(object->f184));
}

GT_FUNCTION(0x089E4D88u, copy_second_holder, Void, (Game &game, u32 self, Ptr<Object_089E4D88_1> object)) {
    GT_FRAME(0x10u);
    Holder_copy_3(game, self, address_of(object->f188));
}

GT_FUNCTION(0x089E4DB4u, copy_third_holder, Void, (Game &game, u32 self, Ptr<Object_089E4DB4_1> object)) {
    GT_FRAME(0x10u);
    Holder_copy_3(game, self, address_of(object->holder));
}

// func_089E4E28 with other constants:
GT_FUNCTION(0x089E4E14u, func_089E4E14, Float, (Game &game, Ptr<Object_089E4E14> self)) {
    const float count_bits = self->f154;
    const float scale = self->f160;
    const float answer = static_cast<float>(static_cast<s32>(bits_of(count_bits)));
    return hot::psp_mul(scale, answer);
}

GT_FUNCTION(0x089E4E28u, func_089E4E28, Float, (Game &game, Ptr<Object_089699D8> self)) {
    const float count_bits = self->source.f8[0u].f0;
    const float scale = self->source.f14;
    const float answer = static_cast<float>(static_cast<s32>(bits_of(count_bits)));
    return hot::psp_mul(scale, answer);
}

// Product of two fields.
GT_FUNCTION(0x089E4E8Cu, func_089E4E8C, Word, (Game &game, Ptr<Object_089E4E8C> self)) {
    const u32 result = self->f154 * self->f158;
    self->f158;
    return result;
}

// mIconBox_flag_event_from_own_object(this, a, x) -> 1: mWidget_notify_object_of_child(this, a, x); +0x1D8 = 1 when x's owner (virtual +0x118) is
// this.
GT_FUNCTION(0x089E4EF0u, mIconBox_flag_event_from_own_object, Word, (Game &game, Ptr<mIconBox> self, Ptr<Object_08809BB0_1> child, Ptr<Object_089E4EF0_2> x)) {
    GT_FRAME(0x10u);
    (void)mWidget_notify_object_of_child(game, pointer_cast<Object_08808D54>(self), child, x);
    if (call_pointer(game, x->method_table->f118, {x}).v0 == self) self->state = 1u;
    return 1u;
}

GT_FUNCTION(0x089E5084u, mIconBox_call_member, Word, (Game &game, Ptr<mIconBox> self, Ptr<Object_089E5084_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089E5084_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089E5084_slot> slot = object->f0 + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Copy assignment: base class, then eight words and five one-bit flags.
GT_FUNCTION(0x089E50C0u, mIconBox_copy_from, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_0896E9F4_1> source)) {
    GT_FRAME(0x10u);
    mScrollArea_copy_from(game, pointer_cast<mScrollArea>(self), source);
    if (source == 0u) return;
    u32 values[9];
    for (u32 index = 0u; index < 9u; ++index) values[index] = word(game, source + 0x12Cu + index * 4u);
    for (u32 index = 0u; index < 9u; ++index) self->step_min[index] = values[index];
    u32 bit = source->style.f60;
    u32 flags = (self->flags & ~1u) | (bit & 1u);
    self->flags = flags;
    for (u32 position = 1u; position <= 4u; ++position) {
        bit = (source->style.f60 >> position) & 1u;
        flags = (flags & ~(1u << position)) | (bit << position);
        self->flags = flags;
    }
}

GT_FUNCTION(0x089E5190u, mIconBox_postRedraw, Word, (Game &game, Ptr<Object_089E5190> self)) {
    self->redraw_flag = static_cast<u8>(1u);
    return 1u;
}

// 0x089E556C: f0 = self->[0x160] plus a blend of the signed half at +0x128 and the count at +0x154; when the count
// is positive the blend is (base + (float)half) * (float)(count - 1), otherwise f0 = 0.
GT_FUNCTION(0x089E556Cu, get_total_width, Float, (Game &game, Ptr<Object_089699D8> self)) {
    const float base = self->source.f8[0u].f8;
    const s32 half = s16_at(game, self + 0x128u);
    const s32 count = static_cast<s32>(self->source.f4);
    float result = 0.0f;
    const float blended = base + static_cast<float>(half);
    if (count > 0) result = base + hot::psp_mul(blended, static_cast<float>(count - 1));
    return result;
}

// 0x089E55A8: the same blend as 0x089E556C on the second pair of fields — signed half at +0x12A, count at +0x158,
// base at +0x164.
GT_FUNCTION(0x089E55A8u, get_total_height, Float, (Game &game, Ptr<Object_089699D8> self)) {
    const float base = self->source.f14;
    const s32 half = s16_at(game, self + 0x12Au);
    const s32 count = static_cast<s32>(bits(self->source.f8[0u].f0));
    float result = 0.0f;
    const float blended = base + static_cast<float>(half);
    if (count > 0) result = base + hot::psp_mul(blended, static_cast<float>(count - 1));
    return result;
}

GT_FUNCTION(0x089E583Cu, place_item_widget, Word, (Game &game, Ptr<Object_089699D8> self, u32 index)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    float stretch = 1.0f;
    float offset = 0.0f;
    if ((self->source.f0 & 8u) != 0u && 0.0f < self->source.f14) {
        const s32 total = s16_at(game, self + 0x120u) + s16_at(game, self + 0x122u);
        stretch = get_height_minus_margins(game, pointer_cast<Object_089E4E3C>(self));
        stretch = stretch / func_089E4E28(game, self);
        const float phase = get_width_minus_margins(game, self);
        offset = hot::psp_mul(phase, self->horizontal_scale) + static_cast<float>(total);
    }
    Ptr<Object_08808D54> child = word(game, self + 0x190u);
    if (child == 0u || index != self->focus_index) {
        child = Ptr<Object_089E583C_given_v2>(get_current_array_element(game, self, index))->fC;
        if (child == 0u) {
            child = self->source.f8[0u].f4;
            if (child == 0u) {
                return 0u;
            }
        }
    }
    u32 record = get_current_array_element(game, self, index);
    const float x = Ptr<Object_089E583C_record>(record)->f10;
    const float y = Ptr<Object_089E583C_record>(record)->f14;
    const float z = Ptr<Object_089E583C_record>(record)->f18;
    const float w = Ptr<Object_089E583C_record>(record)->f1C;
    local_C = offset + hot::psp_mul(stretch, x - offset);
    local_8 = hot::psp_mul(stretch, y) + 0.0f;
    local_4 = hot::psp_mul(stretch, z);
    local_0 = hot::psp_mul(stretch, w);
    set_bounds_2(game, child, &local_C, &local_8, &local_4, &local_0);
    const u32 flags = Ptr<Object_089E583C_given>(get_current_array_element(game, self, index))->f20;
    const u32 locked = ((flags & 0x10000u) != 0u && (flags & 0x20000u) != 0u) ? 1u : 0u;
    child->state_flags = (child->state_flags & ~(1u << 14)) | (locked << 14);
    record = get_current_array_element(game, self, index);
    mWidget_set_active(game, child, (Ptr<Object_089E583C_record_v2>(record)->f20 >> 19) & 1u);
    record = get_current_array_element(game, self, index);
    mWidget_set_insensitive(game, child, (Ptr<Object_089E583C_record_v3>(record)->f20 >> 20) & 1u);
    return child;
}

GT_FUNCTION(0x089E5AB0u, mIconBox_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_089E5AB0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = mIconBox_holder_class(game);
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

GT_FUNCTION(0x089E5D98u, copy_member_under_lock_3, Void, (Game &game, u32 self, Ptr<Object_089E5D98_1> object)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_icon_box_items_mutex);
    func_08969178(game, self, address_of(object->f15C));
    gt_libc_page_heap_heap_unlock(game, &g_m_icon_box_items_mutex);
}

GT_FUNCTION(0x089E5DF0u, func_089E5DF0, Word, (Game &game, u32 target, u32 source)) {
    return func_0899AE08(game, target, source);
}

GT_FUNCTION(0x089E5DF8u, func_089E5DF8, Word, (Game &game, u32 target, u32 source)) {
    return func_0899AE08(game, target, source);
}

GT_FUNCTION(0x089E5E00u, func_089E5E00, Word, (Game &game, u32 target, u32 source)) {
    return func_0899AE18(game, target, source);
}

GT_FUNCTION(0x089E5E08u, func_089E5E08, Word, (Game &game, u32 target, u32 source)) {
    return func_0899AE18(game, target, source);
}

GT_FUNCTION(0x089E5E10u, mIconBox_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_0899AE08(game, out, &g_empty_holder);  // a holder that holds nothing
    mIconBox_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089E5E50u, mIconBox_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_0899AE08(game, out, &g_empty_holder);  // a holder that holds nothing
    mIconBox_take_or_empty(game, out, source);
}

// --- 0x089E63F0: three calls on a temporary, then two state words -------------------------------------------------------
GT_FUNCTION(0x089E63F0u, enter_drag_mode, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08809BB0_1> argument_value, u32 third)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    local_0 = third;  // the first `jal`'s delay slot
    func_08969188(game, &local_4, address_of(local_0));
    replace_selection_object(game, self, argument_value, &local_4);
    gt_core_holder_destroy(game, &local_4);
    self->state = 2u;
    put(game, self + 0x1A4u, word(game, self + 0x19Cu));
}

GT_FUNCTION(0x089E6748u, func_089E6748, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_m_2_map_root;
    StringTree_erase_subtree(game, &g_m_2_property_map, argument_value);
}

GT_FUNCTION(0x089E6798u, func_089E6798, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_m_2(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089E67DCu, func_089E67DC, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_m_2(game);
    }
    func_089E6624(game, object);
}

GT_FUNCTION(0x089E6EECu, leave_drag_mode, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08809BB0_1> argument_value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, ref, 0u);
    func_08969188(game, &ref, &g_empty_holder);
    replace_selection_object(game, self, argument_value, &ref);
    gt_core_holder_destroy(game, &ref);
    const s32 pending = static_cast<s32>(word(game, self + 0x1A4u));
    if (pending >= 0 && word(game, self + 0x19Cu) != static_cast<u32>(pending)) {
        const u32 marked = has_item_flag_bit19(game, pointer_cast<Object_089699D8>(self), static_cast<u32>(pending));
        if (marked != 0u) set_item_flag_bit19(game, pointer_cast<Object_089699D8>(self), word(game, self + 0x1A4u), 0u);
        const s32 current = static_cast<s32>(word(game, self + 0x19Cu));
        if (current >= 0)
            set_item_flag_bit19(game, pointer_cast<Object_089699D8>(self), static_cast<u32>(current), self->flags & 1u);
        self->state = 1u;
    }
    put(game, self + 0x1A4u, 0xFFFFFFFFu);
}

// set_item_widget(self, index, flag, entry): with the lock 0x08CF575C held, the (negative) index bounds and the current
// entry's +0xC compared with *entry decide the early unlock; otherwise the lock is dropped, a temporary object in the
// frame (func_08969178) is filled from entry (set_reference_and_cached_word with self+0xE8, mWidget_set_active, mWidget_set_insensitive), its +0x60
// gets bit 3, notify_attached_listener(flag) runs, and the temporary is destroyed. A ledger in the frame is built by
// func_08969188(ledger, 0x08CF6ED8); the lock is taken again, the entry's value is assigned through gt_core_holder_reset,
// self+0x1D8 is set to 1 when index equals self+0x19C, the lock is dropped, the ledger is adjusted
// (handle_object_and_grandparent(flag), set_reference_and_cached_word(ledger, 0)) and destroyed. v0/v1 are the last call's.
GT_FUNCTION(0x089E778Cu, set_item_widget, Void, (Game &game, Ptr<Object_089699D8> self, u32 index, Ptr<Object_08809BB0_1> flag, Ptr<u32> entry)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A5BAD8, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 lock = &g_m_icon_box_items_mutex;
    gt_libc_page_heap_heap_lock(game, lock);
    if (signed_of(index) < 0) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return;
    }
    if (!(signed_of(index) < signed_of(get_item_count(game, self)))) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return;
    }
    const Ptr<Object_089E778C_slot> slot = get_current_array_element(game, self, index);
    if (*entry == slot->fC) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    if (*entry != 0u) {
        func_08969178(game, address_of(local_4), entry);
        Ptr<Object_08808D54> temporary = local_4;
        if (temporary == 0u) gt_core_null_object_check(game);
        set_reference_and_cached_word(game, temporary, address_of(self->item_widget));
        temporary = local_4;
        if (temporary == 0u) gt_core_null_object_check(game);
        u32 value = has_item_flag_bit19(game, self, index);
        mWidget_set_active(game, temporary, value);
        temporary = local_4;
        if (temporary == 0u) gt_core_null_object_check(game);
        value = has_item_flag_bit20(game, self, index);
        mWidget_set_insensitive(game, temporary, value);
        temporary = local_4;
        if (temporary == 0u) gt_core_null_object_check(game);
        temporary->flags |= 8u;
        if (flag != 0u) {
            temporary = local_4;
            if (temporary == 0u) gt_core_null_object_check(game);
            notify_attached_listener(game, temporary, flag);
        }
        gt_core_holder_destroy(game, &local_4);
    }
    func_08969188(game, &local_0.core, &g_empty_holder);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 current = get_current_array_element(game, self, index);
    if (address_of(local_0) != current + 0xCu) gt_core_holder_reset(game, &local_0, Ptr<Object_089E778C_current>(current)->fC);
    current = get_current_array_element(game, self, index);
    const u32 target = current + 0xCu;
    if (entry != target) gt_core_holder_reset(game, target, *entry);
    if (index == self->focus_index) self->f1D8 = 1u;
    gt_libc_page_heap_heap_unlock(game, lock);
    Ptr<Object_08808D54> ledger = local_0.core;
    if (ledger != 0u) {
        if (flag != 0u) {
            handle_object_and_grandparent(game, ledger, flag);
            ledger = local_0.core;
        }
        if (ledger == 0u) gt_core_null_object_check(game);
        set_reference_and_cached_word(game, ledger, 0u);
    }
    gt_core_holder_destroy(game, &local_0.core);
}

// mIconBox_set_focus_index(this, i): under the lock 0x08CF575C: the selection +0x19C takes i (clamped to the count get_item_count(this): negative -> 0 when the count
// is positive, i >= count -> count - 1), +0x1D8 = 1, and set_item_flag_bit19(this, selection, flag +0x150 & 1) runs when the selection is valid and +0x1A4 isn't.
GT_FUNCTION(0x089E7C4Cu, mIconBox_set_focus_index, Void, (Game &game, Ptr<Object_089699D8> self, u32 index)) {
    constexpr u32 kLock = &g_m_icon_box_items_mutex;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kLock);
        const u32 before = self->focus_index;
        if (static_cast<s32>(before) >= 0 && static_cast<s32>(self->f1A4) < 0)
            (void)set_item_flag_bit19(game, self, before, 0u);
        self->focus_index = index;
        if (static_cast<s32>(index) >= 0) {
            const u32 count = get_item_count(game, self);
            if (!(static_cast<s32>(index) < static_cast<s32>(count))) self->focus_index = count - 1u;
        } else {
            const u32 count = get_item_count(game, self);
            if (static_cast<s32>(count) > 0) self->focus_index = 0u;
        }
        const u32 selection = self->focus_index;
        self->f1D8 = 1u;
        if (static_cast<s32>(selection) >= 0 && static_cast<s32>(self->f1A4) < 0)
            (void)set_item_flag_bit19(game, self, selection, self->source.f0 & 1u);
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
}

} // namespace gt::game
