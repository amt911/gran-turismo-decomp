// Functions from 08C00000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C00200u, func_08C00200, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C00210u, Class_08CCF0C8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C0024Cu, func_08C0024C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0025Cu, Class_08CCF080_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C00754u, get_move_actor_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_move_actor_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_move_actor_property_map_is_ready)) != 0u) {
            g_08D76D9C = &g_08D76D90;
            g_08D76DA0 = 0u;
            g_08D76D90 = 0u;
            g_move_actor_map_root = 0u;
            g_08D76D98 = &g_08D76D90;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_move_actor_property_map_is_ready));
            (void)libc_atexit(game, 0x089C2C98u);
        }
    }
    return &g_move_actor_property_map;
}

GT_FUNCTION(0x08C007D4u, func_08C007D4, Word, (Game &game, u32 self)) {
    return mMoveActor_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C007DCu, hFileStream_empty_text, Word, (Game &)) {
    return table_08C8CC2C;
}

GT_FUNCTION(0x08C007E8u, hFileStream_object_size, Word, (Game &)) {
    return 328u;
}

GT_FUNCTION(0x08C007F0u, hFileStream_get_class, Word, (Game &game, Ptr<Object_08A88C48> self)) {
    const u32 value = self->type_id;
    if (value == 0u) return hFileStream_the_class(game);
    return value;
}

// func_XXXXXXXX (erase a subtree): see tree_erase.
GT_FUNCTION(0x08C00860u, erase_subtree, Void, (Game &game, Ptr<Object_08C00860> owner, Ptr<Object_08B5F174> node)) {
    if (node == 0u) return;
    GT_FRAME(0x20u);
    do {
        (void)erase_subtree(game, owner, node->rightmost.f0);
        const Ptr<Object_08B5F174> left = node->leftmost.leftmost;
        (void)gt_core_holder_destroy(game, node + 0x14u);
        (void)Symbol_release(game, node + 0x10u);
        free_memory(game, node);
        node = left;
    } while (node != 0u);
}

// find_last_substring(text, needle, position, length) -> the last index <= position (and <= size - length) where the length
// bytes of needle sit in the shared string text->+0 (size at -0xC), compared by gt_libc_memcmp; -1 when none or when the
// string is shorter than length.
GT_FUNCTION(0x08C008DCu, find_last_substring, Word, (Game &game, Ptr<Object_08C008DC> self, Ptr<Object_08838DA8_1> needle, u32 position, u32 length)) {
    const u32 data = self->f0;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_10, 0x10u);
    local_10 = position;
    const u32 size = word(game, data - 0xCu);
    if (size < length) return 0xFFFFFFFFu;
    const u32 last = size - length;
    local_0 = last;
    u32 index = position < last ? position : last;
    for (;;) {
        local_10 = index;
        if (gt_libc_memcmp(game, data + index, needle, length) == 0u) {
            return index;
        }
        if (--index == 0xFFFFFFFFu) break;
    }
    local_10 = index;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C00A04u, copy_holder_from_source_2, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_089BAC2C(game, address_of(local_0), source);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

// func_XXXXXXXX (build two holders): see build_two_holders.
GT_FUNCTION(0x08C00A44u, define_value_under_key, Void, (Game &game, Ptr<Object_08808D54> out, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A7C5C8_1, local_8, 8u);
    (void)func_089BAC2C(game, address_of(local_0), y);
    (void)copy_holder_from_source_2(game, address_of(local_4), address_of(local_0));
    (void)build_defined_value_pair(game, address_of(local_8), x, address_of(local_4));
    (void)call_method_with_resolved_value(game, out, &local_8);
    (void)gt_core_holder_destroy(game, &local_8.value_holder);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

// stores in `result` what create_chars_from_range answers for the `length` bytes at `begin`
GT_FUNCTION(0x08C00AD4u, create_chars_from_bytes, Void, (Game &game, Ptr<mBlob> result, Ptr<u8> begin, u32 length, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0880D054_2> answer = create_chars_from_range(game, begin, length + begin);
    result->method_table = answer;
}

// hFileStream_get_string_copy(o, p) -> o: String_copy(o, p + 28).
GT_FUNCTION(0x08C00FC0u, hFileStream_get_string_copy, Word, (Game &game, Ptr<Object_08A88C48> o, Ptr<Object_08C00FC0_1> object)) {
    GT_FRAME(0x10u);
    (void)String_copy(game, pointer_cast<Object_08B88F44>(o), address_of(object->string));
    return o;
}

// 0x08C01094 (a0 = this, a1 = a flag, a2 = another container, a3 = a record): with no flag and a2 not this + 4, the two
// headers (record's first word, a2's +0x10) give their +0xC adjustments, the shorter one is compared with 0x08B36170 and
// the answer (when nonzero) is the score; a negative score selects 1. A 0x1C-byte block then gets 0x08B88F44(+0x10,
// record), the record's +4 word at +0x14 and 0x089BAC2C(+0x18, record + 8) before 0x08B5F2B8(selector, block, a2, this+4),
// and this's +0x14 counter is bumped. v0 = the block.
GT_FUNCTION(0x08C01094u, insert_string_keyed_record, Word, (Game &game, Ptr<Object_08C01094> self, u32 flag, Ptr<Object_08C01094_2> other, Ptr<Object_08C01094_3> record)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 self4 = self + 4u;
    u32 selector = 1u;
    if (flag == 0u && other != self4) {
        selector = 0u;
        const Ptr<Object_08838DA8_1> left = record->left;
        const Ptr<Object_08838DA8_1> right = other->right;
        const u32 left_adjust = word(game, left - 0xCu);
        const u32 right_adjust = word(game, right - 0xCu);
        local_0 = left_adjust;
        local_4 = right_adjust;
        const u32 shortest = right_adjust < left_adjust ? right_adjust : left_adjust;
        const u32 difference = left_adjust - right_adjust;
        const u32 answer = gt_libc_memcmp(game, left, right, shortest);
        const u32 score = answer != 0u ? answer : difference;
        if (static_cast<s32>(score) < 0) selector = 1u;
    }
    const Ptr<Object_08C01094_result> block = allocate_memory(game, 0x1Cu, 4u);
    if (block + 0x10u != 0u) {
        String_copy(game, block + 0x10u, address_of(record->left));
        block->f14 = record->f4;
        func_089BAC2C(game, block + 0x18u, record + 8u);
    }
    tree_insert_and_rebalance(game, selector, pointer_cast<Object_08B5F2B8_1>(block), pointer_cast<Object_08B5F2B8_1>(other), self4);
    self->record_count += 1u;
    return block;
}

GT_FUNCTION(0x08C01C34u, destroy_mmanager_item_subtree, Void, (Game &game, Ptr<Object_08C01C34> context, Ptr<Object_08C01C34_1> node)) {
    GT_FRAME(0x30u);
    if (node != 0u) {
        do {
            destroy_mmanager_item_subtree(game, context, node->child);
            const Ptr<Object_08C01C34_1> next = node->next;
            gt_core_holder_destroy(game, address_of(node->holder));
            {
                u32 data = node->f10;
                const u32 representation = data - 0xCu;
                if (representation != &g_empty_string_sentinel) {
                    const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                    if (remaining <= 0) String_free_block(game, representation);
                }
            }
            free_memory(game, node);
            node = next;
        } while (node != 0u);
    }
}

GT_FUNCTION(0x08C01D9Cu, push_free_node_2, Word, (Game &game, Ptr<Object_08C01D9C> node)) {
    if (node != 0u) {
        node->next = g_free_node_2_list;
        g_free_node_2_list = node;
    }
    return g_free_node_2_list;
}

// calls mMBox_call_member on the object that begins 0x38 bytes before `subobject`
GT_FUNCTION(0x08C01DB8u, func_08C01DB8, Word, (Game &game, u32 subobject, Ptr<Object_089CA724_1> pointer, u32 argument_value)) {
    return mMBox_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C01DC0u, init_and_push_free_node, Word, (Game &game, Ptr<Object_08C01D9C> self, u32 value, Ptr<Object_08C01DC0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return push_free_node_2(game, self);
}

GT_FUNCTION(0x08C01E78u, fill_n_bytes, Void, (Game &game, u32 dest, u32 count, Ptr<u8> source)) {
    if (count == 0u) return;
    const u32 end = dest + count;
    do {
        if (dest != 0u) {
            const u32 answer = *source;
            *Ptr<u8>{dest} = answer;
        }
        ++dest;
    } while (end != dest);
}

// walk_empty_loop(first, last) -> (last - first) + 1 for a non-empty range (the original counts up to it one step at a time); untouched v0 for an
// empty range.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a non-empty range (v0 = last - first + 1).
GT_FUNCTION(0x08C01F00u, walk_empty_loop, Void, (Game &, u32 range_begin, u32 range_end)) {
    if (range_begin == range_end) return;
}

GT_FUNCTION(0x08C01F54u, fill_n_bytes_2, Void, (Game &game, u32 dest, u32 count, Ptr<u8> source)) {
    if (count == 0u) return;
    const u32 end = dest + count;
    do {
        if (dest != 0u) {
            const u32 answer = *source;
            *Ptr<u8>{dest} = answer;
        }
        ++dest;
    } while (end != dest);
}

// 0x08C01F80: copies (a1 - a0) bytes from a0 to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08C01F80u, copy_byte_range_skipping_null_destination, Void, (Game &game, Ptr<u8> src, u32 end, Ptr<u8> dst)) {
    if (src != end) {
        const u32 out_end = dst + (end - src);
        while (dst != out_end) {
            if (dst != 0u) {
                const u32 value = *src;
                *dst = value;
            }
            ++src;
            ++dst;
        }
    }
}

GT_FUNCTION(0x08C021D0u, get_mbox_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_mbox_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_mbox_property_map_is_ready)) != 0u) {
            g_08D76DC4 = &g_08D76DB8;
            g_08D76DC8 = 0u;
            g_08D76DB8 = 0u;
            g_mbox_map_root = 0u;
            g_08D76DC0 = &g_08D76DB8;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_mbox_property_map_is_ready));
            (void)libc_atexit(game, 0x089CB0B0u);
        }
    }
    return &g_mbox_property_map;
}

GT_FUNCTION(0x08C02250u, func_08C02250, Word, (Game &game, u32 self)) {
    return mMBox_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C02258u, mMBox_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mMBox_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C02260u, mMBox_destroy_from_part, Word, (Game &game, u32 self)) {
    return mMBox_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C02268u, func_08C02268, Word, (Game &)) {
    return data_08C8CCC0;
}

GT_FUNCTION(0x08C02274u, func_08C02274, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C0227Cu, mListBox_get_step_min, Word, (Game &game, Ptr<mListBox> self)) {
    return self->step_min;
}

GT_FUNCTION(0x08C02284u, mListBox_set_step_min, Void, (Game &game, Ptr<mListBox> self, u32 value)) {
    self->step_min = value;
}

GT_FUNCTION(0x08C0228Cu, mListBox_get_step_max, Word, (Game &game, Ptr<mListBox> self)) {
    return self->step_max;
}

GT_FUNCTION(0x08C02294u, mListBox_set_step_max, Void, (Game &game, Ptr<mListBox> self, u32 value)) {
    self->step_max = value;
}

GT_FUNCTION(0x08C0229Cu, mListBox_get_interpolate_ratio, Float, (Game &game, Ptr<mListBox> self)) {
    return self->interpolate_ratio;
}

GT_FUNCTION(0x08C022A4u, mListBox_set_interpolate_ratio, Void, (Game &game, Ptr<Object_08C022A4> self, float value)) {
    self->interpolate_ratio = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C022ACu, mListBox_get_h_magnify, Float, (Game &game, Ptr<mListBox> self)) {
    return self->h_magnify;
}

GT_FUNCTION(0x08C022B4u, mListBox_set_h_magnify, Void, (Game &game, Ptr<Object_08C022B4> self, float value)) {
    self->h_magnify = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C022BCu, mListBox_get_v_magnify, Float, (Game &game, Ptr<mListBox> self)) {
    return self->v_magnify;
}

GT_FUNCTION(0x08C022C4u, mListBox_set_v_magnify, Void, (Game &game, Ptr<Object_08C022C4> self, float value)) {
    self->v_magnify = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C022CCu, mListBox_get_scroll_point, Float, (Game &game, Ptr<mListBox> self)) {
    return self->scroll_point;
}

// mWidget_set_opacity with other constants:
GT_FUNCTION(0x08C022D4u, mListBox_set_scroll_point, Void, (Game &game, Ptr<Object_08C022D4> self, float x)) {
    if (x < 0.0f) x = 0.0f;
    else if (1.0f < x) x = 1.0f;
    self->scroll_point = std::bit_cast<u32>(x);
}

GT_FUNCTION(0x08C02310u, mListBox_get_x_alignment, Float, (Game &game, Ptr<mListBox> self)) {
    return self->x_alignment;
}

GT_FUNCTION(0x08C02318u, mListBox_set_x_alignment, Void, (Game &game, Ptr<Object_08C02318> self, float value)) {
    self->x_alignment = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C02320u, mListBox_get_y_alignment, Float, (Game &game, Ptr<mListBox> self)) {
    return self->y_alignment;
}

GT_FUNCTION(0x08C02328u, mListBox_set_y_alignment, Void, (Game &game, Ptr<Object_08C02328> self, float value)) {
    self->y_alignment = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C02330u, mListBox_get_focus_active, Word, (Game &game, Ptr<mListBox> self)) {
    return self->flags & 1u;
}

GT_FUNCTION(0x08C0233Cu, mListBox_set_focus_active, Word, (Game &game, Ptr<mListBox> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->flags & ~(1u << 0)) | (bit << 0);
    self->flags = value;
    return value;
}

// func_08AC2230 with other constants:
GT_FUNCTION(0x08C02350u, mListBox_get_repeat, Word, (Game &game, Ptr<mListBox> self)) {
    return (self->flags >> 1) & 1u;
}

// func_0899D050 with other constants:
GT_FUNCTION(0x08C0235Cu, mListBox_set_repeat, Word, (Game &game, Ptr<mListBox> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->flags & ~(1u << 1)) | (bit << 1);
    self->flags = value;
    return value;
}

// mNode_get_has_script with other constants:
GT_FUNCTION(0x08C02370u, mListBox_get_ring, Word, (Game &game, Ptr<mListBox> self)) {
    const u32 flags = self->flags;
    return (flags >> 2u) & 0x1u;
}

// mNode_set_has_script with other constants:
GT_FUNCTION(0x08C0237Cu, mListBox_set_ring, Word, (Game &game, Ptr<mListBox> self, u32 enabled)) {
    const u32 flags = (self->flags & ~(1u << 2u)) | ((enabled & 1u) << 2u);
    self->flags = flags;
    return flags;
}

GT_FUNCTION(0x08C02390u, mListBox_get_keep_scroll_point, Word, (Game &game, Ptr<mListBox> self)) {
    return (self->flags >> 3) & 1u;
}

GT_FUNCTION(0x08C0239Cu, mListBox_set_keep_scroll_point, Word, (Game &game, Ptr<mListBox> self, u32 enabled)) {
    const u32 flags = (self->flags & ~(1u << 3u)) | ((enabled & 1u) << 3u);
    self->flags = flags;
    return flags;
}

// mRootWindow_get_navigate_wraparound with other constants:
GT_FUNCTION(0x08C023B0u, mListBox_get_adjust_scale, Word, (Game &game, Ptr<mListBox> self)) {
    const u32 flags = self->flags;
    return (flags >> 4u) & 0x1u;
}

GT_FUNCTION(0x08C023BCu, mListBox_set_adjust_scale, Word, (Game &game, Ptr<mListBox> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->flags & ~(1u << 4)) | (bit << 4);
    self->flags = value;
    return value;
}

// mRootWindow_get_navigate_slant_move with other constants:
GT_FUNCTION(0x08C023D0u, mListBox_get_linear_interpolate, Word, (Game &game, Ptr<mListBox> self)) {
    const u32 flags = self->flags;
    return (flags >> 5u) & 0x1u;
}

// mRootWindow_set_navigate_slant_move with other constants:
GT_FUNCTION(0x08C023DCu, mListBox_set_linear_interpolate, Word, (Game &game, Ptr<mListBox> self, u32 enabled)) {
    const u32 flags = (self->flags & ~(1u << 5u)) | ((enabled & 1u) << 5u);
    self->flags = flags;
    return flags;
}

GT_FUNCTION(0x08C023F0u, mListBox_get_drag_index, Word, (Game &game, Ptr<mListBox> self)) {
    return self->drag_index;
}

GT_FUNCTION(0x08C023F8u, mListBox_set_drag_index, Void, (Game &game, Ptr<mListBox> self, u32 value)) {
    self->drag_index = value;
}

GT_FUNCTION(0x08C02400u, push_free_node_3, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = g_free_node_3_list;
        g_free_node_3_list = node;
    }
    return g_free_node_3_list;
}

// calls mListBox_call_member on the object that begins 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0241Cu, func_08C0241C, Word, (Game &game, u32 subobject, Ptr<Object_089CCA5C_1> pointer, u32 argument_value)) {
    return mListBox_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

// Whether the other object's id (vtable slot 0x114) is the one kept at +0x1C.
GT_FUNCTION(0x08C02440u, has_matching_id, Word, (Game &game, Ptr<Object_08C02440> self, Ptr<Object_08C02440_1> other)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C02440_table> table = other->table;
    const u32 id = call_pointer(game, table->f114, {other}).v0;
    const u32 kept = self->f1C;
    return id == kept ? 1u : 0u;
}

GT_FUNCTION(0x08C0247Cu, Class_08CCF268_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCF268;
    destroy_tree_object_registry(game, pointer_cast<Object_089FD794>(self));
}

GT_FUNCTION(0x08C0248Cu, Class_08CCF268_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCF268;
    {
        GT_FRAME(0x10u);
        destroy_tree_object_registry(game, pointer_cast<Object_089FD794>(self));
    }
    operator_delete(game, self);
}

// Member-function-pointer call (19 instructions): this[1] / this[2] is a pointer to member function {function, adjust} (adjust bit 0: virtual, so `function`
// is a vtable offset; adjust >> 1 is added to the object); the callee runs as callee(a1 + adjust >> 1, a2, a2, this). The result is the callee's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual form (bit 0 of the adjust: v1 = this[1], v0 = *receiver + v1, the callee is
// *v0 after the jump to 0x08C024F8, whose delay slot loads it); the routes only take the plain pointer (the `beqz` lands on `lw v0, 4(a3)`).
GT_FUNCTION(0x08C024C0u, Class_08CCF278_call_member_pointer, Word, (Game &game, Ptr<Object_08A5D460> self, u32 object, u32 extra)) {
    GT_FRAME(0x10u);
    const u32 adjust = self->adjustment;
    const Ptr<Object_08C024C0_receiver> receiver = object + static_cast<u32>((static_cast<s32>(adjust) >> 1));
    u32 callee;
    if ((adjust & 1u) != 0u) {
        const u32 function = self->function;
        callee = word(game, receiver->f0 + function);
    } else {
        callee = self->function;
    }
    return call_pointer(game, callee, {receiver, extra, extra, self}).v0;
}

GT_FUNCTION(0x08C0250Cu, func_08C0250C, Word, (Game &)) {
    return data_08C8CCD4;
}

GT_FUNCTION(0x08C02518u, func_08C02518, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C02520u, func_08C02520, Word, (Game &)) {
    return data_08C8CCD4;
}

GT_FUNCTION(0x08C0252Cu, func_08C0252C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C02534u, func_08C02534, Word, (Game &)) {
    return data_08C8CCD4;
}

GT_FUNCTION(0x08C02540u, func_08C02540, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C02548u, func_08C02548, Word, (Game &)) {
    return data_08C8CCD4;
}

GT_FUNCTION(0x08C02554u, func_08C02554, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0255Cu, func_08C0255C, Word, (Game &)) {
    return data_08C8CCD4;
}

GT_FUNCTION(0x08C02568u, func_08C02568, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C025F8u, func_08C025F8, Word, (Game &)) {
    return data_08C8CCD4;
}

GT_FUNCTION(0x08C02604u, func_08C02604, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0260Cu, mListBox_set_navigate_sound, Word, (Game &game, Ptr<mListBox> self, Ptr<u32> a1)) {
    return String_assign(game, address_of(self->navigate_sound), a1);
}

// destroy_listbox_vector_holders / destroy_dom_holder_range (first, last): gt_core_holder_destroy(p) for each word p of [first, last), as destroy_structure_slot_holders.
GT_FUNCTION(0x08C02614u, destroy_listbox_vector_holders, Void, (Game &game, Ptr<u32> first, u32 last, u32)) {
    if (first == last) return;
    GT_FRAME(0x10u);
    u32 p = first;
    do {
        gt_core_holder_destroy(game, p);
        p += 4u;
    } while (last != p);
}

// for each element from `first` up to `last`, func_08A1A718 gets its place in `dest` and the element; no call for a null place
GT_FUNCTION(0x08C02658u, func_08C02658, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    GT_FRAME(0x10u);
    for (u32 element = first; element != last; element += 4u, dest += 4u) {
        if (dest != 0u) func_08A1A718(game, dest, element);
    }
}

GT_FUNCTION(0x08C026B8u, destroy_holder_range_2, Void, (Game &game, u32 at, u32 last, u32)) {
    if (last == at) return;
    GT_FRAME(0x10u);
    do {
        gt_core_holder_destroy(game, at);
        at += 4u;
    } while (last != at);
}

// for each element from `first` up to `last`, func_08A1A718 gets its place in `dest` and the element; no call for a null place
GT_FUNCTION(0x08C027C8u, copy_construct_holder_range_2, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    GT_FRAME(0x10u);
    for (u32 element = first; element != last; element += 4u, dest += 4u) {
        if (dest != 0u) func_08A1A718(game, dest, element);
    }
}

GT_FUNCTION(0x08C029B8u, func_08C029B8, DoubleWord, (Game &game, Ptr<Object_08C029B8> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C02A00u, func_08C02A00, Word, (Game &game, Ptr<Object_08A5D460> self)) {
    self->method_table = pointer_cast<Object_08C27E30_table>(methods_08CCEAA0);
    return methods_08CCEAA0;
}

GT_FUNCTION(0x08C02A10u, func_08C02A10, Void, (Game &game, Ptr<Object_08A5D460> self)) {
    self->method_table = pointer_cast<Object_08C27E30_table>(methods_08CCEAA0);
    operator_delete(game, self);
}

GT_FUNCTION(0x08C02A20u, mListBox_get_navigate_sound, Word, (Game &game, u32 self, Ptr<Object_08C02A20_1> object)) {
    GT_FRAME(0x10u);
    String_copy(game, self, address_of(object->f150));
    return self;
}

GT_FUNCTION(0x08C02CDCu, func_08C02CDC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C02CECu, Class_08CCF3B0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C02D28u, func_08C02D28, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C02D38u, Class_08CCF368_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C02D74u, func_08C02D74, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C02D84u, Class_08CCF3F8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C0333Cu, register_mlistbox_bound_method, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C0333C_2> second, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 second_hi = second->f4;
    const u32 second_lo = second->f0;
    const u32 static_hi = g_08C8CDD4;
    const u32 static_lo = method_08C8CDD0[0u];
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    create_native_method(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C03388u, func_08C03388, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C03398u, Class_08CCF320_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C034DCu, bind_mlistbox_native_method, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C034DC_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8CDDC;
    const u32 static_lo = method_08C8CDD8[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    create_mlistbox_native_method(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C03524u, get_listbox_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_listbox_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_listbox_property_map_is_ready)) != 0u) {
            g_08D76DEC = &g_08D76DE0;
            g_08D76DF0 = 0u;
            g_08D76DE0 = 0u;
            g_listbox_map_root = 0u;
            g_08D76DE8 = &g_08D76DE0;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_listbox_property_map_is_ready));
            (void)libc_atexit(game, 0x089D0348u);
        }
    }
    return &g_listbox_property_map;
}

GT_FUNCTION(0x08C035A4u, func_08C035A4, Word, (Game &game, u32 self)) {
    return mListBox_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C035ACu, mListBox_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mListBox_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C035B4u, mListBox_destroy_from_part, Word, (Game &game, u32 self)) {
    return mListBox_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C035BCu, func_08C035BC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C035CCu, Class_08CCF2D8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C03784u, func_08C03784, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C03794u, Class_08CCF290_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

} // namespace gt::game
