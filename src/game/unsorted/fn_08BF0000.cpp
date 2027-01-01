// Functions from 08BF0000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BF023Cu, func_08BF023C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE210;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF024Cu, Class_08CCE1C8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE210;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF0288u, func_08BF0288, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF0298u, Class_08CCE258_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF0628u, mTextFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mTextFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF06B0u, func_08BF06B0, Word, (Game &game, u32 self)) {
    return mTextFace_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0874u, mTextFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mTextFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF087Cu, push_list_node_2, Word, (Game &game, Ptr<Object_08BF087C> node)) {
    if (node != 0u) {
        node->next = g_list_node_2_head;
        g_list_node_2_head = node;
    }
    return g_list_node_2_head;
}

// mTextBoxFace_call_member for the object that starts 0x38 bytes before `part`
GT_FUNCTION(0x08BF0898u, func_08BF0898, Word, (Game &game, u32 part, Ptr<Object_0898DA18_1> pointer, u32 argument_value)) {
    return mTextBoxFace_call_member(game, part - 0x38u, pointer, argument_value);
}

// mTextBoxFace_dispatch_value_to_members for the object that starts 0x38 bytes before `part`
GT_FUNCTION(0x08BF08A0u, func_08BF08A0, Word, (Game &game, u32 part, u32 first, u32 second)) {
    return mTextBoxFace_dispatch_value_to_members(game, part - 0x38u, first, second);
}

// func_XXXXXXXX (empty container accessor): see get_empty_container (guard, object, destructor).
GT_FUNCTION(0x08BF08A8u, get_empty_textbox_face_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_textbox_face_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_textbox_face_is_ready)) != 0u) {
            g_textbox_face_map_right = &g_textbox_face_map_color;
            g_textbox_face_map_count = 0u;
            g_textbox_face_map_color = 0u;
            g_08D76B44 = 0u;
            g_textbox_face_map_left = &g_textbox_face_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_textbox_face_is_ready));
            (void)libc_atexit(game, 0x0898FF78u);
        }
    }
    return &g_empty_textbox_face_property_map;
}

GT_FUNCTION(0x08BF0928u, func_08BF0928, Word, (Game &game, u32 self)) {
    return mTextBoxFace_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0930u, mTextBoxFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mTextBoxFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0938u, mTextBoxFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mTextBoxFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0940u, mSequenceActor_destroy_from_part, Word, (Game &game, u32 self)) {
    return mSequenceActor_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0948u, mSequenceActor_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mSequenceActor_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0950u, mScrolledWindow_destroy_from_part, Word, (Game &game, u32 self)) {
    return mScrolledWindow_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0958u, mScrolledWindow_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mScrolledWindow_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0960u, push_list_node_3, Word, (Game &game, Ptr<Object_08BF0960> node)) {
    if (node != 0u) {
        node->next = g_list_node_3_head;
        g_list_node_3_head = node;
    }
    return g_list_node_3_head;
}

// mScrollbar_call_member for the object that starts 0x38 bytes before `part`
GT_FUNCTION(0x08BF097Cu, func_08BF097C, Word, (Game &game, u32 part, Ptr<Object_08993278_1> pointer, u32 argument_value)) {
    return mScrollbar_call_member(game, part - 0x38u, pointer, argument_value);
}

GT_FUNCTION(0x08BF0984u, initialize_list_node, Word, (Game &game, Ptr<Object_08BF0960> self, u32 label, Ptr<Object_08BF0984_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->label = label;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return push_list_node_3(game, self);
}

GT_FUNCTION(0x08BF09A0u, mScrollbar_destroy_from_part, Word, (Game &game, u32 self)) {
    return mScrollbar_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF09A8u, mScrollbar_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mScrollbar_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF09B0u, get_empty_scrollbar_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_scrollbar_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_scrollbar_map_is_ready)) != 0u) {
            g_scrollbar_map_right = &g_scrollbar_map_color;
            g_scrollbar_map_count = 0u;
            g_scrollbar_map_color = 0u;
            g_08D76B6C = 0u;
            g_scrollbar_map_left = &g_scrollbar_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_scrollbar_map_is_ready));
            (void)libc_atexit(game, 0x089941E0u);
        }
    }
    return &g_empty_scrollbar_property_map;
}

GT_FUNCTION(0x08BF0A30u, func_08BF0A30, Word, (Game &game, u32 self)) {
    return mScrollbar_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0A38u, mScrollable_destroy_from_part, Word, (Game &game, u32 self)) {
    return mScrollable_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0A40u, mScrollable_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mScrollable_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0A48u, push_list_node_4, Word, (Game &game, Ptr<Object_08BF0A48> node)) {
    if (node != 0u) {
        node->next = g_list_node_4_head;
        g_list_node_4_head = node;
    }
    return g_list_node_4_head;
}

// mScrollRange_call_member for the object that starts 0x38 bytes before `part`
GT_FUNCTION(0x08BF0A64u, func_08BF0A64, Word, (Game &game, u32 part, Ptr<Object_089950FC_1> pointer, u32 argument_value)) {
    return mScrollRange_call_member(game, part - 0x38u, pointer, argument_value);
}

GT_FUNCTION(0x08BF0A6Cu, set_and_push_node_2, Word, (Game &game, Ptr<Object_08BF0A48> self, u32 name, Ptr<Object_08BF0A6C_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->name = name;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return push_list_node_4(game, self);
}

GT_FUNCTION(0x08BF0A88u, mScrollRange_destroy_from_part, Word, (Game &game, u32 self)) {
    return mScrollRange_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0A90u, mScrollRange_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mScrollRange_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0A98u, get_empty_scroll_range_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_scroll_range_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_scroll_range_is_ready)) != 0u) {
            g_scroll_range_map_right = &g_scroll_range_map_color;
            g_scroll_range_map_count = 0u;
            g_scroll_range_map_color = 0u;
            g_08D76B94 = 0u;
            g_scroll_range_map_left = &g_scroll_range_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_scroll_range_is_ready));
            (void)libc_atexit(game, 0x089959C4u);
        }
    }
    return &g_empty_scroll_range_property_map;
}

GT_FUNCTION(0x08BF0B18u, func_08BF0B18, Word, (Game &game, u32 self)) {
    return mScrollRange_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0B20u, mScrollClip_get_interpolate_ratio, Float, (Game &game, Ptr<mScrollClip> self)) {
    return self->interpolate_ratio;
}

GT_FUNCTION(0x08BF0B28u, mScrollClip_set_interpolate_ratio, Void, (Game &game, Ptr<Object_08BF0B28> self, float value)) {
    self->interpolate_ratio = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08BF0B30u, mScrollClip_get_interpolate_unit, Float, (Game &game, Ptr<mScrollClip> self)) {
    return self->interpolate_unit;
}

GT_FUNCTION(0x08BF0B38u, mScrollClip_set_interpolate_unit, Void, (Game &game, Ptr<Object_08BF0B38> self, float value)) {
    self->interpolate_unit = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08BF0B40u, mScrollClip_get_scroll_mode, Word, (Game &game, Ptr<mScrollClip> self)) {
    return self->scroll_mode;
}

GT_FUNCTION(0x08BF0B48u, mScrollClip_set_scroll_mode, Void, (Game &game, Ptr<mScrollClip> self, u32 value)) {
    self->scroll_mode = value;
}

GT_FUNCTION(0x08BF0B50u, mScrollClip_get_edge_scroll_x, Word, (Game &game, Ptr<mScrollClip> self)) {
    return self->flags & 1u;
}

// mScaleBar_set_horizontal with other constants:
GT_FUNCTION(0x08BF0B5Cu, mScrollClip_set_edge_scroll_x, Word, (Game &game, Ptr<mScrollClip> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->flags & ~(1u << 0)) | (bit << 0);
    self->flags = value;
    return value;
}

GT_FUNCTION(0x08BF0B70u, mScrollClip_get_manual_target_x, Float, (Game &game, Ptr<mScrollClip> self)) {
    return self->manual_target_x;
}

GT_FUNCTION(0x08BF0B78u, mScrollClip_get_manual_target_y, Float, (Game &game, Ptr<mScrollClip> self)) {
    return self->manual_target_y;
}

GT_FUNCTION(0x08BF0B80u, mScrollClip_get_manual_target_w, Float, (Game &game, Ptr<mScrollClip> self)) {
    return self->manual_target_w;
}

GT_FUNCTION(0x08BF0B88u, mScrollClip_get_manual_target_h, Float, (Game &game, Ptr<mScrollClip> self)) {
    return self->manual_target_h;
}

GT_FUNCTION(0x08BF0B90u, mScrollClip_set_manual_target_x, Void, (Game &game, Ptr<Object_08BF0B90> self, float value)) {
    self->manual_target_x = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08BF0B98u, mScrollClip_set_manual_target_y, Void, (Game &game, Ptr<Object_08BF0B98> self, float value)) {
    self->manual_target_y = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08BF0BA0u, mScrollClip_set_manual_target_w, Void, (Game &game, Ptr<Object_08BF0BA0> self, float value)) {
    self->manual_target_w = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08BF0BA8u, mScrollClip_set_manual_target_h, Void, (Game &game, Ptr<Object_08BF0BA8> self, float value)) {
    self->manual_target_h = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08BF0BB0u, push_registered_name_node, Word, (Game &game, Ptr<Object_08BF0BB0> node)) {
    if (node != 0u) {
        node->next = g_registered_name_node_head;
        g_registered_name_node_head = node;
    }
    return g_registered_name_node_head;
}

// mScrollClip_call_member for the object that starts 0x38 bytes before `part`
GT_FUNCTION(0x08BF0BCCu, func_08BF0BCC, Word, (Game &game, u32 part, Ptr<Object_08995EA0_1> pointer, u32 argument_value)) {
    return mScrollClip_call_member(game, part - 0x38u, pointer, argument_value);
}

// func_XXXXXXXX (node initialiser): see node_init_then (the tail target).
GT_FUNCTION(0x08BF0BD4u, init_scroll_clip_member_node, Word, (Game &game, Ptr<Object_08BF0BB0> self, u32 value, Ptr<Object_08BF0BD4_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return push_registered_name_node(game, self);
}

GT_FUNCTION(0x08BF0BF0u, func_08BF0BF0, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x8u;
}

GT_FUNCTION(0x08BF0C00u, func_08BF0C00, Word, (Game &)) {
    return data_08C8C1E4;
}

GT_FUNCTION(0x08BF0C0Cu, func_08BF0C0C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF0C14u, func_08BF0C14, Word, (Game &)) {
    return data_08C8C1E4;
}

GT_FUNCTION(0x08BF0C20u, func_08BF0C20, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF0C28u, func_08BF0C28, Word, (Game &)) {
    return data_08C8C1E4;
}

GT_FUNCTION(0x08BF0C34u, func_08BF0C34, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF0C3Cu, func_08BF0C3C, Word, (Game &)) {
    return data_08C8C1E4;
}

GT_FUNCTION(0x08BF0C48u, func_08BF0C48, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF0C50u, func_08BF0C50, Word, (Game &)) {
    return data_08C8C1E4;
}

GT_FUNCTION(0x08BF0C5Cu, func_08BF0C5C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF0C64u, func_08BF0C64, Word, (Game &)) {
    return data_08C8C1E4;
}

GT_FUNCTION(0x08BF0C70u, func_08BF0C70, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF0C78u, func_08BF0C78, Word, (Game &)) {
    return data_08C8C1E4;
}

GT_FUNCTION(0x08BF0C84u, func_08BF0C84, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF0C8Cu, func_08BF0C8C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x24u;
}

// Copies 8-byte float pairs from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
GT_FUNCTION(0x08BF0C9Cu, move_tail_float_pairs, Void, (Game &game, Ptr<Object_08BF0C9C> src, Ptr<Object_08BF0C9C_1> end, Ptr<Object_08BF0C9C_2> dst)) {
    while (src != end) {
        if (dst != 0u) {
            dst->f0 = bits_of(src->f0);
            dst->f4 = bits_of(src->f4);
        }
        ++src;
        ++dst;
    }
}

// 0x08BF0DA0: copies 8-byte elements from a2 into [a0, a1), advancing 8 bytes at a time;
// returns the end pointer (v0).
GT_FUNCTION(0x08BF0DA0u, fill_float_pairs, Void, (Game &game, Ptr<Object_08BF0DA0> dest, Ptr<Object_08BF0C9C_1> last, Ptr<Object_08BF0DA0_2> source)) {
    if (last != dest) {
        do {
            const float head_value = source->f0;
            bits(dest->head_value) = bits_of(head_value);
            const float tail_value = source->f4;
            bits(dest->tail_value) = bits_of(tail_value);
            ++dest;
        } while (last != dest);
    }
}

// 0x08BF0DCC: copies 8-byte float pairs from [a0, a1) to a2, moving the words through f0/f1; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BF0DCCu, copy_uninit_float_pairs, Void, (Game &game, Ptr<Object_08BF0DA0> src, Ptr<Object_08BF0C9C_1> end, Ptr<Object_08BF0DCC_2> dst)) {
    while (src != end) {
        if (dst != 0u) {
            const float head_value = src->head_value;
            dst->f0 = bits_of(head_value);
            const float tail_value = src->tail_value;
            dst->f4 = bits_of(tail_value);
        }
        ++src;
        ++dst;
    }
}

// 0x08BF0E04: copies a1 pairs of floats from a2 to a0, skipping the write when a0 is 0; v0 = a1 (0 when a1 is 0).
GT_FUNCTION(0x08BF0E04u, fill_n_float_pairs, Void, (Game &game, Ptr<Object_08BF0E04> destination, u32 count, Ptr<Object_08BF0E04_2> source)) {
    if (count == 0u) {  return; }
    u32 copied = 0u;
    do {
        ++copied;
        if (destination != 0u) {
            destination->f0 = source->f0;
            destination->f4 = source->f4;
        }
        ++destination;
    } while (count != copied);
}

// 0x08BF0E8C, besides the copy: v1, f0 and f1 end as the original's last copy leaves them (v1 = that source record + 0x20,
// f0 = its float at +0x20, f1 = its float at +0x1C); they keep the caller's values when nothing is copied.
GT_FUNCTION(0x08BF0E8Cu, copy_record_prefix_for_fill_insert, Word, (Game &game, Ptr<Object_08BF0E8C> source, u32 end, Ptr<Object_08BF0E8C> destination)) {
    if (source != end) {
        do {
            if (destination != 0u) {
                // lwc1/swc1 move the bits of each word: the copy is word for word (no float value is rebuilt on the way),
                // while f0/f1 keep the loaded floats as the asm leaves them.
                for (u32 offset = 0u; offset < 0x20u; offset += 8u) {
                    put(game, destination + offset, word(game, source + offset));
                    put(game, destination + offset + 4u, word(game, source + offset + 4u));
                }
                destination->f20 = source->f20;
            }
            ++source;
            ++destination;
        } while (source != end);
    }
    return destination;
}

GT_FUNCTION(0x08BF0F4Cu, func_08BF0F4C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x24u;
}

GT_FUNCTION(0x08BF100Cu, move_record_tail_to_new_block, Void, (Game &game, u32 source, u32 end, u32 out)) {
    constexpr u32 kRecord = 0x24u;
    if (source == end) {
        return;
    }
    for (;;) {
        if (out != 0u) {
            for (u32 offset = 0u; offset <= 0x20u; offset += 4u) put(game, out + offset, word(game, source + offset));
        }
        source += kRecord;
        out += kRecord;
        if (source == end) break;
    }
}

GT_FUNCTION(0x08BF1070u, func_08BF1070, Void, (Game &, Ptr<Object_08BF1070> cursor, u32 last)) {
    while (cursor != last) ++cursor;
}

// 0x08BF111C: copies a1 pairs of floats from a2 to a0, skipping the write when a0 is 0; v0 = a1 (0 when a1 is 0).
GT_FUNCTION(0x08BF111Cu, fill_n_float_pairs_2, Void, (Game &game, Ptr<Object_08BF111C> destination, u32 count, Ptr<Object_08BF111C_2> source)) {
    if (count == 0u) {  return; }
    u32 copied = 0u;
    do {
        ++copied;
        if (destination != 0u) {
            destination->f0 = source->f0;
            destination->f4 = source->f4;
        }
        ++destination;
    } while (count != copied);
}

// 0x08BF114C: copies 8-byte float pairs from [a0, a1) to a2, moving the words through f0/f1; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BF114Cu, copy_float_pairs_for_insertion, Word, (Game &game, Ptr<Object_08BF114C> src, u32 end, Ptr<Object_08BF1070> dst)) {
    while (src != end) {
        if (dst != 0u) {
            const float head_value = src->f0;
            bits(dst->f0) = bits_of(head_value);
            const float tail_value = src->f4;
            bits(dst->f4) = bits_of(tail_value);
        }
        ++src;
        ++dst;
    }
    return dst;
}

GT_FUNCTION(0x08BF1250u, func_08BF1250, DoubleWord, (Game &game, Ptr<Object_08BF1250> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF19D4u, get_empty_scroll_clip_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_scroll_clip_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_scroll_clip_is_ready)) != 0u) {
            g_scroll_clip_map_right = &g_scroll_clip_map_color;
            g_scroll_clip_map_count = 0u;
            g_scroll_clip_map_color = 0u;
            g_08D76BBC = 0u;
            g_scroll_clip_map_left = &g_scroll_clip_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_scroll_clip_is_ready));
            (void)libc_atexit(game, 0x089978B8u);
        }
    }
    return &g_empty_scroll_clip_property_map;
}

GT_FUNCTION(0x08BF1A54u, func_08BF1A54, Word, (Game &game, u32 self)) {
    return mScrollClip_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF1A5Cu, mScrollClip_destroy_from_part, Word, (Game &game, u32 self)) {
    return mScrollClip_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF1A64u, mScrollClip_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mScrollClip_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF1A6Cu, func_08BF1A6C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF1A7Cu, Class_08CCE2E8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF1AB8u, func_08BF1AB8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF1AC8u, Class_08CCE330_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF1B04u, func_08BF1B04, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF1B14u, Class_08CCE450_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF1B50u, func_08BF1B50, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF1B60u, Class_08CCE408_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF2294u, add_scroll_clip_native_method, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08BF2294_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8C25C;
    const u32 static_lo = method_08C8C258[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08BF218C(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BF2FB0u, func_08BF2FB0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BF2FC0u, Class_08CCE3C0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF3104u, add_method_binding, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08BF3104_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8C26C;
    const u32 static_lo = method_08C8C268[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08BF2FFC(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BF314Cu, func_08BF314C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BF315Cu, Class_08CCE378_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF32A0u, add_named_native_method, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08BF32A0_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8C27C;
    const u32 static_lo = method_08C8C278[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08BF3198(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BF32E8u, func_08BF32E8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BF32F8u, Class_08CCE2A0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF3334u, push_name_list_node, Word, (Game &game, Ptr<Object_08BF3334> node)) {
    if (node != 0u) {
        node->next = g_name_list_node_head;
        g_name_list_node_head = node;
    }
    return g_name_list_node_head;
}

// mScrollBox_call_member for the object that starts 0x38 bytes before `part`
GT_FUNCTION(0x08BF3350u, func_08BF3350, Word, (Game &game, u32 part, Ptr<Object_08999708_1> pointer, u32 argument_value)) {
    return mScrollBox_call_member(game, part - 0x38u, pointer, argument_value);
}

GT_FUNCTION(0x08BF3358u, initialize_list_node_2, Word, (Game &game, Ptr<Object_08BF3334> self, u32 text_08CA453C, Ptr<Object_08BF3358_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->text = text_08CA453C;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return push_name_list_node(game, self);
}

GT_FUNCTION(0x08BF3374u, mScrollBox_destroy_from_part, Word, (Game &game, u32 self)) {
    return mScrollBox_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF337Cu, mScrollBox_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mScrollBox_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF3384u, get_scroll_box_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_scroll_box_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_scroll_box_is_ready)) != 0u) {
            g_scroll_box_map_right = &g_scroll_box_map_color;
            g_scroll_box_map_count = 0u;
            g_scroll_box_map_color = 0u;
            g_scroll_box_map_root = 0u;
            g_scroll_box_map_left = &g_scroll_box_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_scroll_box_is_ready));
            (void)libc_atexit(game, 0x0899A784u);
        }
    }
    return &g_scroll_box_property_map;
}

GT_FUNCTION(0x08BF3404u, func_08BF3404, Word, (Game &game, u32 self)) {
    return mScrollBox_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF3414u, mScrollArea_set_inner_pad_left, Void, (Game &game, Ptr<mScrollArea> self, u32 value)) {
    self->inner_pad_left = static_cast<u16>(value);
}

GT_FUNCTION(0x08BF3424u, mScrollArea_set_inner_pad_right, Void, (Game &game, Ptr<mScrollArea> self, u32 value)) {
    self->inner_pad_right = static_cast<u16>(value);
}

GT_FUNCTION(0x08BF3434u, mScrollArea_set_inner_pad_top, Void, (Game &game, Ptr<mScrollArea> self, u32 value)) {
    self->inner_pad_top = static_cast<u16>(value);
}

GT_FUNCTION(0x08BF3444u, mScrollArea_set_inner_pad_bottom, Void, (Game &game, Ptr<mScrollArea> self, u32 value)) {
    self->inner_pad_bottom = static_cast<u16>(value);
}

GT_FUNCTION(0x08BF3454u, mScrollArea_set_h_scacing, Void, (Game &game, Ptr<mScrollArea> self, u32 value)) {
    self->h_scacing = static_cast<u16>(value);
}

GT_FUNCTION(0x08BF3464u, mScrollArea_set_v_scacing, Void, (Game &game, Ptr<mScrollArea> self, u32 value)) {
    self->v_scacing = static_cast<u16>(value);
}

GT_FUNCTION(0x08BF346Cu, func_08BF346C, Word, (Game &game, Ptr<Object_08BF346C> node)) {
    if (node != 0u) {
        node->next = g_list_node_head_a;
        g_list_node_head_a = node;
    }
    return g_list_node_head_a;
}

// mScrollArea_call_member for the object that starts 0x38 bytes before `part`
GT_FUNCTION(0x08BF3488u, func_08BF3488, Word, (Game &game, u32 part, Ptr<Object_0899AA2C_1> pointer, u32 argument_value)) {
    return mScrollArea_call_member(game, part - 0x38u, pointer, argument_value);
}

GT_FUNCTION(0x08BF3490u, initialize_global_node_2, Word, (Game &game, Ptr<Object_08BF346C> self, u32 value, Ptr<Object_08BF3490_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return func_08BF346C(game, self);
}

GT_FUNCTION(0x08BF34ACu, func_08BF34AC, Word, (Game &)) {
    return data_08C8C374;
}

GT_FUNCTION(0x08BF34B8u, func_08BF34B8, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF3558u, func_08BF3558, DoubleWord, (Game &game, Ptr<Object_08BF3558> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF35A0u, mScrollArea_destroy_from_part, Word, (Game &game, u32 self)) {
    return mScrollArea_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF35A8u, mScrollArea_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mScrollArea_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF37C0u, get_scroll_area_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_scroll_area_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_scroll_area_is_ready)) != 0u) {
            g_scroll_area_map_right = &g_scroll_area_map_color;
            g_scroll_area_map_count = 0u;
            g_scroll_area_map_color = 0u;
            g_scroll_area_map_root = 0u;
            g_scroll_area_map_left = &g_scroll_area_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_scroll_area_is_ready));
            (void)libc_atexit(game, 0x0899B170u);
        }
    }
    return &g_scroll_area_property_map;
}

GT_FUNCTION(0x08BF3840u, func_08BF3840, Word, (Game &game, u32 self)) {
    return mScrollArea_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF39C4u, func_08BF39C4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF39D4u, Class_08CCE4B0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF3A10u, Class_08CCE498_destroy, Void, (Game &game, Ptr<Object_089880D8> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BF3A74: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BF3A74u, Class_08CCE498_destroy_and_free, Void, (Game &game, Ptr<Object_089880D8> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_089880D8> self = value;
        const u32 characters = self->text;
        const u32 header = characters - 0xCu;
        self->method_table = methods_08CCD990;
        if (header != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, header);
        }
        operator_delete(game, self);
    }
}

GT_FUNCTION(0x08BF3AE8u, mScriptWatcher_get_count, Word, (Game &game, Ptr<mScriptWatcher> self)) {
    return self->count;
}

GT_FUNCTION(0x08BF3AF0u, mScriptWatcher_set_count, Void, (Game &game, Ptr<mScriptWatcher> self, u32 value)) {
    self->count = value;
}

GT_FUNCTION(0x08BF3AF8u, func_08BF3AF8, Word, (Game &)) {
    return data_08C8C420;
}

GT_FUNCTION(0x08BF3B04u, func_08BF3B04, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF3B0Cu, func_08BF3B0C, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BF3BACu, func_08BF3BAC, Word, (Game &)) {
    return data_08C8C420;
}

GT_FUNCTION(0x08BF3BB8u, func_08BF3BB8, Word, (Game &)) {
    return 20u;
}

// func_08BE8EE4 with other constants:
GT_FUNCTION(0x08BF3BC0u, func_08BF3BC0, Word, (Game &game)) {
    return word(game, 0x0u);
}

GT_FUNCTION(0x08BF3BC8u, func_08BF3BC8, Void, (Game &)) {
}

GT_FUNCTION(0x08BF3BD0u, assign_uint_value, Void, (Game &game, u32 self, u32 value)) {
    GT_FRAME(0x10u);
    assign_uint_object(game, self, value);
}

GT_FUNCTION(0x08BF3BF8u, func_08BF3BF8, Word, (Game &game, u32 self)) {
    return get_held_uint(game, self);
}

GT_FUNCTION(0x08BF3C00u, func_08BF3C00, DoubleWord, (Game &game, Ptr<Object_08BF3C00> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF3C48u, Class_08CCE540_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE540;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF3C58u, Class_08CCE540_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE540;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

} // namespace gt::game
