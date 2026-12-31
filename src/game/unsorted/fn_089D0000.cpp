// Functions from 089D0000 on, in address order.
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089D027Cu, set_live_target_item_count, Void, (Game &game, Ptr<Object_0896E9F4_1> self, u32 second)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = get_live_target_word(game, self);
    }
    set_item_count_2(game, self, result, second);
}

// 0x089D02B8 (a0 = the key, a2 = the mode, a3 = the record): only mode 1 does anything: 0x089CD62C(sp) gives a key
// (asserted at 0x08CA69B8), the record at *a3 (asserted at 0x08CA697C) answers its virtual at +0x3C, and
// 0x089D027C(key, answer) runs; then sp is destroyed. Every other mode returns without touching anything.
GT_FUNCTION(0x089D02B8u, MListBox_setItemCount, Word, (Game &game, u32, u32 key_source, u32 mode, Ptr<Object_089D02B8_3> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode != 1u) return 1u;
    mListBox_holder_from(game, address_of(local_0), key_source);
    const Ptr<Object_0896E9F4_1> key = local_0;
    if (key == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089D02B8_record> record = source->f0;
    if (record == 0u) gt_core_null_object_check(game);
    const u32 answer = call_pointer(game, record->method_table->f3C, {record}).v0;
    set_live_target_item_count(game, key, answer);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x089D0348u, func_089D0348, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_listbox_map_root;
    StringTree_erase_subtree(game, &g_listbox_property_map, argument_value);
}

GT_FUNCTION(0x089D0398u, func_089D0398, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_listbox_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

// --- the destructors ------------------------------------------------------------------------------------------
// 0x089D05FC (a0 = this): stores the two vtables (0 and +0x38), releases the four handles at +0x188..+0x17C, then walks the
// two 0xC-byte elements at +0x16C and +0x160 downwards from end (+0x178) to begin (+0x160) releasing each one's block,
// releases +0x154, then the block at +0x150 (unless it is the empty sentinel 0x08D74FD0) and finally 0x08995714(this).
GT_FUNCTION(0x089D05FCu, mListBox_destroy_2, Word, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089CDFC4_vector> begin = self + 0x160u;
    self->method_table = methods_of_mListBox;
    self->f38 = methods_08CC9FB8;
    gt_core_holder_destroy(game, self + 0x188u);
    gt_core_holder_destroy(game, self + 0x184u);
    gt_core_holder_destroy(game, self + 0x180u);
    gt_core_holder_destroy(game, self + 0x17Cu);
    if (begin != 0u) {
        u32 cursor = self + 0x178u;
        while (begin != cursor) {
            cursor -= 0xCu;
            const u32 first = Ptr<Object_089D05FC_cursor>(cursor)->f0;
            const u32 last = Ptr<Object_089D05FC_cursor>(cursor)->f4;
              // a1 = [s0+4] and a2 = s3 (sp+1) are what the original leaves for this call
            destroy_listbox_vector_holders(game, first, last, frame.at(1u));
            const u32 block = Ptr<Object_089D05FC_cursor>(cursor)->f0;
              // the original's a1 after the sll (a1 = bytes), a2 = 4 set before the release call
            if (block != 0u) free_memory(game, block);
        }
    }
    gt_core_holder_destroy(game, self + 0x154u);
    const u32 stored = self->style.f60;
    const u32 minus_twelve = stored - 0xCu;
    if (minus_twelve != &g_empty_string_sentinel) {
          // addiu a1, zero, -1 in the delay slot of the 0x08B60804 call
        if (static_cast<s32>(exchange_and_add(game, stored - 4u, 0xFFFFFFFFu)) <= 0) {
              // addu a1, sp, zero in the delay slot of the 0x08B8542C call
            String_free_block(game, minus_twelve);
        }
    }
    return mScrollRange_destroy_2(game, pointer_cast<mScrollRange>(self));
}

GT_FUNCTION(0x089D0860u, mListBox_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0896E9F4_1> object = allocate_memory(game, 0x1D0u, 0x4u);
    mListBox_construct(game, object);
    put(game, frame.at(0u), object);
    func_0899537C(game, out, frame.at(0u));
}

// 0x089D08B0 (size 0x1D0): mListBox_construct, then func_0899537C(this, &block).
GT_FUNCTION(0x089D08B0u, mListBox_new_object_2, Word, (Game &game, u32 container)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0896E9F4_1> object = allocate_memory(game, 0x1D0u, 4u);
    mListBox_construct(game, object);
    put(game, frame.at(0u), object);
    return func_0899537C(game, container, frame.at(0u));
}

GT_FUNCTION(0x089D0900u, mListBox_construct_2, Void, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    {
        GT_FRAME(0x10u);
        mScrollRange_construct(game, pointer_cast<mScrollRange>(self));
        self->method_table = methods_of_mListBox;
        self->f38 = methods_08CC9FB8;
        const u32 flags = (self->style.f5C | 1u) & ~0x7Eu;
        self->style.f44 = float_of(0x3E4CCCCDu);
        self->style.f5C = flags;
        self->style.f60 = &g_empty_string_table;
        self->style.f40 = 1u;
        self->style.f4C = float_of(0x3F800000u);
        put(game, self + 0x12Cu, 1u);
        self->style.f48 = float_of(0x3F800000u);
        self->style.f50 = float_of(0x3F000000u);
        self->style.f54 = 0u;
        self->style.f58 = 0u;
        func_08969188(game, self + 0x154u, &g_empty_holder);
        self->style.f6C = float_of(0x41800000u);
        self->style.f68 = float_of(0x41800000u);
        for (u32 i = 0; i < 6u; ++i) self->style.f70[i] = 0u;
        self->style.f88 = 0u;
        Holder_make_empty(game, self + 0x17Cu);
        Holder_make_empty(game, self + 0x180u);
        Holder_make_empty(game, self + 0x184u);
        func_08969188(game, self + 0x188u, &g_empty_holder);
        const u32 e0 = self->flags;
        self->style.fCC.begin = 0xFFFFFFFFu;
        self->flags = e0 & ~(1u << 24);
        self->style.f9C = 0.0f;
        self->style.nextline_offset = 0.0f;
        self->style.type_spacing = 0.0f;
        self->style.fA8 = 0u;
        self->style.fAC = 0xFFFFFFFFu;
        self->style.fB0 = 0xFFFFFFFFu;
        self->style.fB4 = 0xFFFFFFFFu;
        self->style.fB8 = 0xFFFFFFFFu;
        self->style.fC0 = 0u;
        self->style.fC4 = 0xFFFFFFFFu;
        self->style.fC8 = 0u;
        self->style.fCC.end = 0u;
        self->style.fD4 = 0u;
    }
    mWidget_set_pack_children(game, pointer_cast<Object_08808D54>(self), 1u);
}

GT_FUNCTION(0x089D0B80u, walk_static_property_map, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_listbox_property_map(game);
    }
    walk_list_2(game, object);
}

GT_FUNCTION(0x089D0BA0u, mListBox_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mListBox_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// mListBox_reload_and_reset_items(this, a1): mScrollable_reset_tree_and_holders(this); this[0x1A4] = normalize_entry_index_locked(this, this[0x198]); set_item_count_2(this, a1, 0); the vectors at this + 0x160 and this + 0x16C are cleared and released (destroy_listbox_vector_holders destroys their elements, free_memory frees the blocks); two temporaries made by func_08969188(&t, D_08CF6ED8)
// go to replace_attached_object_2(this, a1, &t) and replace_selected_object(this, a1, &t) and are destroyed (gt_core_holder_destroy); then the string slots this[0x17C], this[0x180] and this[0x184] each take a fresh Holder_copy_2(&t, D_08CF6ED8) value (gt_core_holder_reset(slot, *t)) and the temporary is destroyed. v0 = the last call's result.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (self + slot != frame.at(temp)) (void)call_set(rt, ctx, 0x08A5BAD8u, {self + slot, word(rt, frame.at(temp))`
GT_FUNCTION(0x089D1720u, mListBox_reload_and_reset_items, Word, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08809BB0_1> extra)) {
    GT_FRAME(0x50u);
    mScrollable_reset_tree_and_holders(game, self, extra);
    const u32 made = normalize_entry_index_locked(game, self, self->style.fA8);
    self->style.fB4 = made;
    set_item_count_2(game, self, extra, 0u);
    {
        Ptr<Object_089CDFC4_vector> vector = self + 0x160u;
        u32 slot = frame.at(1u);
        const u32 begin = vector->f0;
        const u32 end = vector->f4;
        const u32 capacity = vector->f8;
        vector->f0 = 0u;
        vector->f4 = 0u;
        vector->f8 = 0u;
        put(game, frame.at(0x24u), begin);
        put(game, frame.at(0x24u + 8u), capacity);
        put(game, frame.at(0x24u + 4u), end);  // the delay slot of the jal
        destroy_listbox_vector_holders(game, begin, end, slot);
        const u32 block = word(game, frame.at(0x24u));
        const u32 words = static_cast<u32>(signed_of(word(game, frame.at(0x24u + 8u)) - block) >> 2);
        if (block != 0u) (void)free_memory(game, block);
    }
    {
        Ptr<Object_089D1720_vector> vector = self + 0x16Cu;
        u32 slot = frame.at(0u);
        const u32 begin = vector->f0;
        const u32 end = vector->f4;
        const u32 capacity = vector->f8;
        vector->f0 = 0u;
        vector->f4 = 0u;
        vector->f8 = 0u;
        put(game, frame.at(0x18u), begin);
        put(game, frame.at(0x18u + 8u), capacity);
        put(game, frame.at(0x18u + 4u), end);  // the delay slot of the jal
        destroy_listbox_vector_holders(game, begin, end, slot);
        const u32 block = word(game, frame.at(0x18u));
        const u32 words = static_cast<u32>(signed_of(word(game, frame.at(0x18u + 8u)) - block) >> 2);
        if (block != 0u) (void)free_memory(game, block);
    }
    const u32 first = frame.at(0x14u);
    GT_LOCAL(u32, second, 0x10u);
    func_08969188(game, first, &g_empty_holder);
    replace_attached_object_2(game, self, extra, first);
    gt_core_holder_destroy(game, first);
    func_08969188(game, &second, &g_empty_holder);
    replace_selected_object(game, self, extra, &second);
    u32 result = gt_core_holder_destroy(game, &second);
    for (const auto [slot, temp] : {std::pair<u32, u32>{0x17Cu, 0xCu}, {0x180u, 8u}, {0x184u, 4u}}) {
        Holder_copy_2(game, frame.at(temp), &g_empty_holder);
        if (self + slot != frame.at(temp)) (void)gt_core_holder_reset(game, self + slot, word(game, frame.at(temp)));
        result = gt_core_holder_destroy(game, frame.at(temp));
    }
    return result;
}

// mListBox_update_visible_rows(this, x): after mComposite_update_children_inherit_flags, a visible list (mWidget_get_visible) under the lock 0x08CF5134 —
// when its cursor is valid (normalize_entry_index) — refreshes (update_list_scroll) and lays out its rows
// +0x1B0..+0x1B4 (apply_record_to_target_2; update_child_and_inherit_flags unless the row is the header +0x154); the cursor row, when
// focus is pending (+0x1C0, unless bit 24 of +0xE0), focuses its target (+0x188 or the row; mWidget_get_can_focus,
// set_widget_focus_locked) — pending cleared.
GT_FUNCTION(0x089D27A8u, mListBox_update_visible_rows, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08809BB0_1> x)) {
    constexpr u32 kLock = &g_m_list_box_selection_mutex;
    {
        GT_FRAME(0x20u);
        (void)mComposite_update_children_inherit_flags(game, pointer_cast<Object_08A00AB0>(self), x);
        if (mWidget_get_visible(game, pointer_cast<mWidget>(self)) == 0u) return;
        (void)gt_libc_page_heap_heap_lock(game, kLock);
        if (static_cast<s32>(normalize_entry_index(game, self, self->style.fA8)) >= 0) {
            (void)update_list_scroll(game, self, x);
            for (auto row = static_cast<s32>(self->style.fC0); !(static_cast<s32>(self->style.fC4) < row); ++row) {
                const auto index = static_cast<u32>(row);
                Ptr<Object_08808D54> item = apply_record_to_target_2(game, self, index);
                if (item != 0u) {
                    const Ptr<Object_08808D54> header = self->style.f64;
                    if (header == 0u || item != header) (void)update_child_and_inherit_flags(game, pointer_cast<Object_08A009CC>(self), x, item);
                }
                if (mWidget_get_focus(game, pointer_cast<mWidget>(self)) == 0u || index != self->style.fA8) continue;
                if (self->style.fCC.end != 0u && (self->flags & 0x1000000u) == 0u) {
                    if (const Ptr<Object_08808D54> target = self->style.f98; target != 0u) item = target;
                    if (item != 0u && mWidget_get_can_focus(game, item) != 0u) (void)set_widget_focus_locked(game, x, item);
                }
                self->style.fCC.end = 0u;
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
}

// 0x089D291C(self = a0, value = a1): rebuilds the self's two object lists under the heap lock at 0x08CF5134.
// Lock; take first = self->+0x198 and last = self->+0x19C (storing `first` back to +0x19C when they differ, else
// last = -1); unlock; 0x089CE09C(self, first) zero returns 0. A map at sp+0x20 (0x08A983D8(..., 0x08CF6ED8)) is
// filled: when 0x089CFC00(self, first) is zero, 0x089CEE5C(self, first, 1), 0x089CE9B8(self, first, 0), 0x089CF978 and
// 0x089CF8C8 (both non-zero to go on), then holder slots sp+0x1C / sp+0x18: 0x08A98C1C(&slot, 1) -> reset the map's
// value, reset slot +0x14 of the map's word to the new holder; every path continues where the map's word at +0 and the
// holder at sp+0x20 are non-zero: two holders at sp+0x28 / sp+0x2C (0x08A76AA0), a holder from `value` at sp+0x14 with
// 0x08A76AAC, the map reset, a holder at sp+0x24 and the virtual at vtable +0xCC of self->+0x180 with (self->+0x180,
// &sp+0x24, 2, &sp+0x28); then, when self->+0x184 is set and last != first, the same with three holders (sp+0x28,
// sp+0x2C, sp+0x30), two integer holders from `first` / `last` (0x08A85B1C), slot 0xCC with (..., &sp+0x24, 3,
// &sp+0x28). Every holder is destroyed (0x08A5B9EC) and the map's holder too; v0 is 0x089CE09C's zero or the last
// destroy's.
// The compared cases need a0 = a live self with +0x180/+0x184 object pointers (shapes: a0 struct 416, those + ptr).
GT_FUNCTION(0x089D291Cu, fire_item_activation_events, Void, (Game &game, Ptr<Object_0896E9F4_1> self, u32 value)) {
    u32 loaded = 0u;
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(Object_08A5BAD8, local_2C, 0x2Cu);
    GT_LOCAL(Object_08A5BAD8, map, 0x20u);
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    const u32 first = self->style.fA8;
    u32 last = self->style.fAC;
    if (first != last) self->style.fAC = first;
    else last = 0xFFFFFFFFu;
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
    if (is_item_index_valid_locked(game, self, first) == 0u) {
        return;
    }
    func_08A983D8(game, &map.core, &g_empty_holder);
    bool skip_construction = get_record_flag_bit0_locked(game, self, first) != 0u;
    if (!skip_construction) {
        set_item_flag_bit16_locked(game, self, first, 1u);
        set_item_flags_locked(game, self, first, 0u);
        skip_construction = get_record_flag_bit17_locked(game, self, first) == 0u ||
                            get_record_flag_bit18_locked(game, self, first) == 0u;
    }
    if (!skip_construction) {
        GT_LOCAL(u32, temp, 0x1Cu);
        ArrayObject_make(game, &temp, 1u);
        gt_core_holder_reset(game, &map, temp);
        gt_core_holder_destroy(game, &temp);
        const u32 next = word(game, map.core + 0x14u);
        adhoc_new_integer_object(game, address_of(local_18), first);
        if (next != address_of(local_18)) (void)gt_core_holder_reset(game, next, local_18);
        gt_core_holder_destroy(game, &local_18);
    }
    if (self->style.f90 != 0u && map.core != 0u) {
        const u32 first_slot = frame.at(0x28u);
        for (u32 slot = first_slot; slot != frame.at(0x30u); slot += 4u) (void)Holder_make_empty(game, slot);
        local_10 = value;
        Holder_copy_2(game, address_of(local_14), address_of(local_10));
        if (first_slot != address_of(local_14))
            gt_core_holder_reset(game, first_slot, local_14);
        gt_core_holder_destroy(game, &local_14);
        if (frame.at(0x2Cu) != address_of(map)) (void)gt_core_holder_reset(game, frame.at(0x2Cu), map.core);
        Holder_make_empty(game, address_of(local_24));
        const Ptr<Object_089D291C_object> object = self->style.f90;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_089D291C_table> table = object->f0;
        loaded = table->fCC;
        call_address(game, loaded, {object, address_of(local_24), 2u, first_slot});
        gt_core_holder_destroy(game, &local_24);
        for (u32 slot = frame.at(0x2Cu);;) {
            gt_core_holder_destroy(game, slot);
            if (slot == first_slot) break;
            slot -= 4u;
        }
    }
    if (self->style.f94 != 0u && last != first) {
        const u32 second_slot = frame.at(0x28u);
        for (u32 slot = second_slot; slot != frame.at(0x34u); slot += 4u) (void)Holder_make_empty(game, slot);
        local_8 = value;
        Holder_copy_2(game, address_of(local_C), address_of(local_8));
        if (second_slot != address_of(local_C))
            gt_core_holder_reset(game, second_slot, local_C);
        gt_core_holder_destroy(game, &local_C);
        adhoc_new_integer_object(game, address_of(local_4), first);
        if (address_of(local_2C) != address_of(local_4))
            gt_core_holder_reset(game, &local_2C, local_4);
        gt_core_holder_destroy(game, &local_4);
        adhoc_new_integer_object(game, address_of(local_0), last);
        if (frame.at(0x30u) != address_of(local_0))
            gt_core_holder_reset(game, frame.at(0x30u), local_0);
        gt_core_holder_destroy(game, &local_0);
        Holder_make_empty(game, address_of(local_24));
        const Ptr<Object_089CD060_present> object = self->style.f94;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_089D291C_table_v2> table = object->f0;
        loaded = table->fCC;
        call_address(game, loaded, {object, address_of(local_24), 3u, second_slot});
        gt_core_holder_destroy(game, &local_24);
        for (u32 slot = frame.at(0x30u);;) {
            gt_core_holder_destroy(game, slot);
            if (slot == second_slot) break;
            slot -= 4u;
        }
    }
    gt_core_holder_destroy(game, &map.core);
}

GT_FUNCTION(0x089D2EA8u, set_update_notify, Void, (Game &game, u32 owner, Ptr<Object_089D2EA8_1> object)) {
    const u32 member = owner + 0x17Cu;
    if (member == object) return;
    gt_core_holder_reset(game, member, object->holder);
}

GT_FUNCTION(0x089D2FB0u, set_visible_notify, Void, (Game &game, u32 owner, Ptr<Object_089D2FB0_1> object)) {
    const u32 member = owner + 0x180u;
    if (member == object) return;
    gt_core_holder_reset(game, member, object->f0);
}

GT_FUNCTION(0x089D30B8u, set_focus_notify, Void, (Game &game, u32 owner, Ptr<Object_089D30B8_1> object)) {
    const u32 member = owner + 0x184u;
    if (member == object) return;
    gt_core_holder_reset(game, member, object->f0);
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
GT_FUNCTION(0x089D3CBCu, visit_member_via_descriptor, Void, (Game &game, u32 self, Ptr<Object_089D3CBC_1> visitor)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089D3CBC_table> table = visitor->table;
    put(game, frame.at(0x8u), &g_empty_string_table);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x4u), methods_08CCD9F0);
    put(game, frame.at(0x10u), self + 0x140u);
    call_pointer(game, table->method, {visitor, frame.at(0x4u), self + 0x140u, table});
    const u32 text = word(game, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(game, frame.at(0x4u), methods_08CCD990);
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, header);
}

} // namespace gt::game
