// Functions from 08BF4000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BF4020u, func_08BF4020, Word, (Game &game, Ptr<Object_08BF3AF8> self)) {
    self->method_table = methods_08CCE540;
    return func_08A982D4(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BF4030u, Class_08CCE4F8_destroy_and_free, Void, (Game &game, Ptr<Object_08BF3AF8> self)) {
    self->method_table = methods_08CCE540;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF406Cu, mSound_empty_text, Word, (Game &)) {
    return data_empty_text_14;
}

GT_FUNCTION(0x08BF4078u, mSound_object_size, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08BF4080u, mSound_get_class, Word, (Game &game, Ptr<mSound> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mSound_the_class(game);
    return value;
}

GT_FUNCTION(0x08BF409Cu, func_08BF409C, Word, (Game &game, Ptr<Object_08BF409C> node)) {
    if (node != 0u) {
        node->next = g_list_node_head_b;
        g_list_node_head_b = node;
    }
    return g_list_node_head_b;
}

// mScaleBar_call_member for the object that starts 0x38 bytes before `part`
GT_FUNCTION(0x08BF40B8u, func_08BF40B8, Word, (Game &game, u32 part, Ptr<Object_0899D5D4_1> pointer, u32 argument_value)) {
    return mScaleBar_call_member(game, part - 0x38u, pointer, argument_value);
}

GT_FUNCTION(0x08BF40C0u, set_and_push_node_3, Word, (Game &game, Ptr<Object_08BF409C> self, u32 value, Ptr<Object_08BF40C0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return func_08BF409C(game, self);
}

GT_FUNCTION(0x08BF40DCu, func_08BF40DC, Word, (Game &)) {
    return data_empty_text_14;
}

GT_FUNCTION(0x08BF40E8u, func_08BF40E8, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF4188u, func_08BF4188, DoubleWord, (Game &game, Ptr<Object_08BF4188> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF4318u, get_scale_bar_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_scale_bar_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_scale_bar_is_ready)) != 0u) {
            g_scale_bar_map_right = &g_scale_bar_map_color;
            g_scale_bar_map_count = 0u;
            g_scale_bar_map_color = 0u;
            g_scale_bar_map_root = 0u;
            g_scale_bar_map_left = &g_scale_bar_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_scale_bar_is_ready));
            (void)libc_atexit(game, 0x0899E198u);
        }
    }
    return &g_scale_bar_property_map;
}

GT_FUNCTION(0x08BF4398u, func_08BF4398, Word, (Game &game, u32 self)) {
    return mScaleBar_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF43A0u, mScaleBar_destroy_from_part, Word, (Game &game, u32 self)) {
    return mScaleBar_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF43A8u, mScaleBar_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mScaleBar_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF452Cu, func_08BF452C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF453Cu, Class_08CCE698_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF4644u, Class_08CCE6E0_destroy, Word, (Game &game, Ptr<Object_089A0774> self)) {
    self->method_table = pointer_cast<Object_089A0774_0>(methods_08CCE6E0);
    return func_089D6684(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08BF4654u, Class_08CCE6E0_destroy_and_free, Void, (Game &game, Ptr<Object_089A0774> self)) {
    self->method_table = pointer_cast<Object_089A0774_0>(methods_08CCE6E0);
    {
        GT_FRAME(0x10u);
        func_089D6684(game, pointer_cast<u32>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BF4688u, func_08BF4688, Word, (Game &game, Ptr<Object_08BF4688> node)) {
    if (node != 0u) {
        node->next = g_list_node_head_c;
        g_list_node_head_c = node;
    }
    return g_list_node_head_c;
}

// mScalarInterpolator_call_member for a pointer to the part 0x38 bytes into the object
GT_FUNCTION(0x08BF46A4u, func_08BF46A4, Word, (Game &game, u32 part, Ptr<Object_089A0738_1> pointer, u32 argument_value)) {
    return mScalarInterpolator_call_member(game, part - 0x38u, pointer, argument_value);
}

GT_FUNCTION(0x08BF46ACu, init_scalar_interpolator_member_node, Void, (Game &game, Ptr<Object_08BF4688> self, u32 value, Ptr<Object_08BF46AC_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    func_08BF4688(game, self);
}

GT_FUNCTION(0x08BF46C8u, func_08BF46C8, Word, (Game &game, Ptr<Object_08BF46C8> node)) {
    if (node != 0u) {
        node->next = g_list_node_head_d;
        g_list_node_head_d = node;
    }
    return g_list_node_head_d;
}

GT_FUNCTION(0x08BF46E4u, initialize_global_node_3, Word, (Game &game, Ptr<Object_08BF46C8> self, u32 value, Ptr<Object_08BF46E4_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return func_08BF46C8(game, self);
}

GT_FUNCTION(0x08BF4700u, func_08BF4700, Word, (Game &)) {
    return data_08C8C4E4;
}

GT_FUNCTION(0x08BF470Cu, func_08BF470C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF4714u, func_08BF4714, Word, (Game &)) {
    return data_08C8C4E4;
}

GT_FUNCTION(0x08BF4720u, func_08BF4720, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF49C0u, func_08BF49C0, DoubleWord, (Game &game, Ptr<Object_08BF49C0> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF4A08u, mScalarInterpolator_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mScalarInterpolator_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF4A10u, mScalarInterpolator_destroy_from_part, Word, (Game &game, u32 self)) {
    return mScalarInterpolator_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF4B20u, register_void_native_method_pair, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08BF4B20_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8C52C;
    const u32 static_lo = method_08C8C528[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08BF4A18(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BF4C68u, func_08BF4C68, Word, (Game &game, u32 self)) {
    return mScalarInterpolator_property_map(game, self + 0xFFFFFFC8u);
}

// 0x08BF4C70 (a0 = begin, a1 = end of 0x28-byte records, a2 = a destination): each record is copied (words +4 / +8, floats
// +0xC..+0x1C, +0x20 / +0x24) with the vtable word 0x08CCE6E0 at +0; a null destination skips the copy. v0 = the destination
// after the last record.
GT_FUNCTION(0x08BF4C70u, copy_scalar_interpolator_records, Void, (Game &game, u32 source, Ptr<Object_08BE7828_1> end, u32 destination)) {
    if (source != end) {
        do {
            if (destination != 0u) {
                for (u32 offset = 4u; offset <= 0x1Cu; offset += 4u) put(game, destination + offset, word(game, source + offset));
                put(game, destination, methods_08CCE6E0);
                put(game, destination + 0x20u, word(game, source + 0x20u));
                put(game, destination + 0x24u, word(game, source + 0x24u));
            }
            source += 0x28u;
            destination += 0x28u;
        } while (source != end);
    }
}

GT_FUNCTION(0x08BF4F38u, func_08BF4F38, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BF4F48u, Class_08CCE778_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF508Cu, register_u32_native_method_pair, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08BF508C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8C534;
    const u32 static_lo = method_08C8C530[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return make_u32_native_method_4(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BF50D4u, func_08BF50D4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BF50E4u, Class_08CCE730_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF5534u, Class_08CCE700_destroy, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BF5598: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BF5598u, Class_08CCE700_destroy_and_free, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08BE9A88> self = value;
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

GT_FUNCTION(0x08BF560Cu, Class_08CCE718_destroy, Void, (Game &game, Ptr<Object_089A16CC> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->f0 = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BF5670: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BF5670u, Class_08CCE718_destroy_and_free, Void, (Game &game, Ptr<Object_089A16CC> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_089A16CC> self = value;
        const u32 characters = self->text;
        const u32 header = characters - 0xCu;
        self->f0 = methods_08CCD990;
        if (header != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, header);
        }
        operator_delete(game, self);
    }
}

GT_FUNCTION(0x08BF598Cu, mSBox_destroy_from_part, Word, (Game &game, u32 self)) {
    return mSBox_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF5994u, mSBox_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mSBox_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF599Cu, Class_08CCE7D8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE7D8;
    return methods_08CCE7D8;
}

GT_FUNCTION(0x08BF59ACu, Class_08CCE7D8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE7D8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BF59BCu, func_08BF59BC, Void, (Game &)) {
}

// mWidget_get_insensitive with other constants:
GT_FUNCTION(0x08BF59C4u, mRootWindow_get_navigate_start_front, Word, (Game &game, Ptr<Object_08BF59C4> self)) {
    return (self->f138 >> 3) & 1u;
}

// Sets flag bit 3 of the word at +0x138 from enabled.
GT_FUNCTION(0x08BF59D0u, mRootWindow_set_navigate_start_front, Word, (Game &game, Ptr<Object_08BF59D0> self, u32 enabled)) {
    const u32 flags = (self->flags & ~(1u << 3u)) | ((enabled & 1u) << 3u);
    self->flags = flags;
    return flags;
}

// Bit field of the word at self+0x138.
GT_FUNCTION(0x08BF59E4u, mRootWindow_get_navigate_wraparound, Word, (Game &game, Ptr<Object_08BF59E4> self)) {
    const u32 flags = self->flags;
    return (flags >> 4u) & 0x1u;
}

// func_08BFD1D0 with other constants:
GT_FUNCTION(0x08BF59F0u, mRootWindow_set_navigate_wraparound, Word, (Game &game, Ptr<Object_08BF59F0> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->flags & ~(1u << 4)) | (bit << 4);
    self->flags = value;
    return value;
}

// Bit field of the word at self+0x138.
GT_FUNCTION(0x08BF5A04u, mRootWindow_get_navigate_slant_move, Word, (Game &game, Ptr<Object_08BF5A04> self)) {
    const u32 flags = self->flags;
    return (flags >> 5u) & 0x1u;
}

// Sets flag bit 5 of the word at +0x138 from enabled.
GT_FUNCTION(0x08BF5A10u, mRootWindow_set_navigate_slant_move, Word, (Game &game, Ptr<Object_08BF5A10> self, u32 enabled)) {
    const u32 flags = (self->f138 & ~(1u << 5u)) | ((enabled & 1u) << 5u);
    self->f138 = flags;
    return flags;
}

// Bit field of the word at self+0x138.
GT_FUNCTION(0x08BF5A24u, mRootWindow_get_navigate_insensitive, Word, (Game &game, Ptr<Object_08BF5A24> self)) {
    const u32 flags = self->flags;
    return (flags >> 6u) & 0x1u;
}

// Sets flag bit 6 of the word at +0x138 from enabled.
GT_FUNCTION(0x08BF5A30u, mRootWindow_set_navigate_insensitive, Word, (Game &game, Ptr<Object_08BF5A30> self, u32 enabled)) {
    const u32 flags = (self->f138 & ~(1u << 6u)) | ((enabled & 1u) << 6u);
    self->f138 = flags;
    return flags;
}

// Bit field of the word at self+0x138.
GT_FUNCTION(0x08BF5A44u, mRootWindow_get_free_cursor_mode, Word, (Game &game, Ptr<Object_08BF5A44> self)) {
    const u32 flags = self->f138;
    return (flags >> 7u) & 0x1u;
}

// Sets flag bit 7 of the word at +0x138 from enabled.
GT_FUNCTION(0x08BF5A50u, mRootWindow_set_free_cursor_mode, Word, (Game &game, Ptr<Object_08BF5A50> self, u32 enabled)) {
    const u32 flags = (self->flags & ~(1u << 7u)) | ((enabled & 1u) << 7u);
    self->flags = flags;
    return flags;
}

GT_FUNCTION(0x08BF5A64u, mRootWindow_get_navigate_sound, Word, (Game &, u32 self)) {
    return self + 296u;
}

GT_FUNCTION(0x08BF5A6Cu, mRootWindow_get_display_priority, Word, (Game &game, Ptr<mRootWindow> self)) {
    return self->display_priority;
}

GT_FUNCTION(0x08BF5A74u, mRootWindow_set_display_priority, Void, (Game &game, Ptr<mRootWindow> self, u32 value)) {
    self->display_priority = value;
}

// Bit field of the word at self+0x138.
GT_FUNCTION(0x08BF5A7Cu, mRootWindow_get_react_event, Word, (Game &game, Ptr<Object_08BF5A7C> self)) {
    const u32 flags = self->flags;
    return (flags >> 8u) & 0x1u;
}

// func_08A4CF58 with other constants:
GT_FUNCTION(0x08BF5A88u, mRootWindow_set_react_event, Word, (Game &game, Ptr<Object_08BF5A88> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->flags & ~(1u << 8)) | (bit << 8);
    self->flags = value;
    return value;
}

GT_FUNCTION(0x08BF5A9Cu, func_08BF5A9C, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = g_list_node_head_e;
        g_list_node_head_e = node;
    }
    return g_list_node_head_e;
}

// mRootWindow_call_member for a pointer to the part 0x38 bytes into the object
GT_FUNCTION(0x08BF5AB8u, func_08BF5AB8, Word, (Game &game, u32 part, Ptr<Object_089A2BAC_1> pointer, u32 argument_value)) {
    return mRootWindow_call_member(game, part - 0x38u, pointer, argument_value);
}

// free_list_nodes(head): frees (free_memory(node, 12, 4)) each node {next, ...} of the circular list that starts at head[0], up to the head.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a non-empty list (the free loop).
GT_FUNCTION(0x08BF5ADCu, free_list_nodes, Void, (Game &game, Ptr<Object_08BF5ADC> head)) {
    Ptr<Object_08BF5ADC> node = head->next;
    if (node == head) return;
    GT_FRAME(0x10u);
    for (;;) {
        const Ptr<Object_08BF5ADC> next = node->next;
        free_memory(game, node);
        node = next;
        if (head == next) break;
    }
}

GT_FUNCTION(0x08BF5B28u, func_08BF5B28, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x10u;
}

GT_FUNCTION(0x08BF5B38u, func_08BF5B38, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2Cu;
}

GT_FUNCTION(0x08BF5B48u, func_08BF5B48, Word, (Game &)) {
    return data_08C8C574;
}

GT_FUNCTION(0x08BF5B54u, func_08BF5B54, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF5B5Cu, func_08BF5B5C, Word, (Game &)) {
    return data_08C8C574;
}

GT_FUNCTION(0x08BF5B68u, func_08BF5B68, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF5C08u, func_08BF5C08, Word, (Game &)) {
    return data_08C8C574;
}

GT_FUNCTION(0x08BF5C14u, func_08BF5C14, Word, (Game &)) {
    return 44u;
}

// Class_08CCE7C0_append_widget_if_flagged(a, b): returns 0x40000 (left in v0) unless gt_game_isInstanceOf(b, mWidget_the_class(a)) answers nonzero and b's word +0xE0 has bit 18 set;
// then append_value_node(a's word +4, b) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): gt_game_isInstanceOf answering nonzero with bit 18 set (the
// tail call).
GT_FUNCTION(0x08BF5C1Cu, Class_08CCE7C0_append_widget_if_flagged, Word, (Game &game, Ptr<Object_08BF5C1C> a, Ptr<Object_089A2FCC_1> b)) {
    u32 answer;
    {
        GT_FRAME(0x10u);
        const u32 value = mWidget_the_class(game);
        answer = gt_game_isInstanceOf(game, b, value);
    }
    if (answer == 0u || (b->flags & 0x40000u) == 0u) return 0x40000u;
    return append_value_node(game, a->f4, b);
}

GT_FUNCTION(0x08BF5C88u, func_08BF5C88, DoubleWord, (Game &game, Ptr<Object_08BF5C88> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF5CD0u, func_08BF5CD0, Word, (Game &game, Ptr<Object_08BF5C1C> self)) {
    self->method_table = methods_08CCE7D8;
    return methods_08CCE7D8;
}

GT_FUNCTION(0x08BF5CE0u, func_08BF5CE0, Void, (Game &game, Ptr<Object_08BF5C1C> self)) {
    self->method_table = methods_08CCE7D8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BF64ACu, func_08BF64AC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF64BCu, Class_08CCE880_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF64F8u, func_08BF64F8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF6508u, Class_08CCE7F0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF6544u, func_08BF6544, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF6554u, Class_08CCE838_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF6590u, mRootWindow_set_navigate_sound, Word, (Game &game, Ptr<mRootWindow> self, Ptr<u32> a1)) {
    return String_assign(game, address_of(self->navigate_sound), a1);
}

GT_FUNCTION(0x08BF6DC0u, get_root_window_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_root_window_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_root_window_is_ready)) != 0u) {
            g_root_window_map_right = &g_root_window_map_color;
            g_root_window_map_count = 0u;
            g_root_window_map_color = 0u;
            g_root_window_map_root = 0u;
            g_root_window_map_left = &g_root_window_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_root_window_is_ready));
            (void)libc_atexit(game, 0x089A4C08u);
        }
    }
    return &g_root_window_property_map;
}

GT_FUNCTION(0x08BF6E40u, func_08BF6E40, Word, (Game &game, u32 self)) {
    return mRootWindow_property_map(game, self + 0xFFFFFFC8u);
}

// 0x08BF7980 (a0 = an owner passed on, a1 = a list node): a recursive free of a singly linked list. Each node's chain
// word at +0xC is freed first (the recursive call), then the holder at +0x14 is destroyed. The block at +0x10 is
// released only when its header at -0xC is not the shared empty block 0x08D74FD0: 0x08B60804(block - 4, -1) decides
// (a positive answer skips the release) and 0x08B8542C(header, sp) frees it. 0x08A5BC54(node, 0x18, 4) releases the
// node itself and the walk goes on with the node's word at +8. v0 = that last release (the caller's when there is no
// node).
GT_FUNCTION(0x08BF7980u, destroy_holder_tree, Void, (Game &game, Ptr<Object_08BF7980> owner, Ptr<Object_08BF7980_1> node)) {
    GT_FRAME(0x30u);
    while (node != 0u) {
        destroy_holder_tree(game, owner, node->child);
        const Ptr<Object_08BF7980_1> next = node->next;
        gt_core_holder_destroy(game, address_of(node->holder));
        const u32 block = node->f10;
        const u32 header = block - 0xCu;
        if (header != &g_empty_string_sentinel) {
            const u32 kept = exchange_and_add(game, block - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(kept) <= 0) String_free_block(game, header);
        }
        free_memory(game, node);
        node = next;
    }
}

GT_FUNCTION(0x08BF7A30u, mRootWindow_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mRootWindow_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF7A38u, mRootWindow_destroy_from_part, Word, (Game &game, u32 self)) {
    return mRootWindow_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF7A40u, func_08BF7A40, Word, (Game &)) {
    return data_08C8C6A8;
}

GT_FUNCTION(0x08BF7A4Cu, func_08BF7A4C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF7A54u, func_08BF7A54, Word, (Game &, Ptr<u32> first)) {
    return first;
}

GT_FUNCTION(0x08BF7A5Cu, func_08BF7A5C, Void, (Game &)) {
}

GT_FUNCTION(0x08BF7A64u, func_08BF7A64, Word, (Game &)) {
    return data_08C8C6A8;
}

GT_FUNCTION(0x08BF7A70u, func_08BF7A70, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08BF7A78u, func_08BF7A78, Word, (Game &game)) {
    return word(game, 0x0u);
}

GT_FUNCTION(0x08BF7A80u, func_08BF7A80, Word, (Game &)) {
    return data_08C8C6A8;
}

GT_FUNCTION(0x08BF7A8Cu, func_08BF7A8C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF7A94u, func_08BF7A94, Word, (Game &, Ptr<u32> first)) {
    return first;
}

GT_FUNCTION(0x08BF7A9Cu, func_08BF7A9C, Word, (Game &)) {
    return data_08C8C6A8;
}

GT_FUNCTION(0x08BF7AA8u, func_08BF7AA8, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08BF7AB0u, Class_08CCE9A0_construct_empty_holder, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Holder_copy_3(game, self, 0u);
    return self;
}

GT_FUNCTION(0x08BF7ADCu, func_08BF7ADC, Void, (Game &)) {
}

GT_FUNCTION(0x08BF7AE4u, func_08BF7AE4, Word, (Game &)) {
    return data_08C8C6A8;
}

GT_FUNCTION(0x08BF7AF0u, func_08BF7AF0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF7AF8u, func_08BF7AF8, Word, (Game &, Ptr<u32> first)) {
    return first;
}

GT_FUNCTION(0x08BF7B98u, func_08BF7B98, Word, (Game &)) {
    return data_08C8C6A8;
}

GT_FUNCTION(0x08BF7BA4u, func_08BF7BA4, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08BF7BACu, Class_08CCE910_construct_null_holder, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    func_08A0FD38(game, self, 0u);
    return self;
}

GT_FUNCTION(0x08BF7BD8u, func_08BF7BD8, Void, (Game &)) {
}

GT_FUNCTION(0x08BF7BE0u, copy_holder_2, Void, (Game &game, u32 self, Ptr<u32> source)) {
    GT_FRAME(0x10u);
    Holder_copy_3(game, self, source);
}

GT_FUNCTION(0x08BF7C08u, construct_holder_from_source_2, Void, (Game &game, u32 self, Ptr<Object_08969500_3> source)) {
    GT_FRAME(0x10u);
    mActor_holder_from_2(game, self, source);
}

// construct_holder_from_value(o, x) -> o: Holder_copy_2(o, &x).
GT_FUNCTION(0x08BF7C30u, construct_holder_from_value, Void, (Game &game, u32 o, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    (void)Holder_copy_2(game, o, frame.at(0u));
}

// copy_holder_via_temporary(o) -> o: a value Holder_copy_3 makes, Holder_copy_3(o, value), the value destroyed.
GT_FUNCTION(0x08BF7C60u, copy_holder_via_temporary, Void, (Game &game, u32 o, Ptr<u32> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)Holder_copy_3(game, address_of(local_0), source);
    (void)Holder_copy_3(game, o, &local_0);
    (void)gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08BF7CA0u, convert_and_assign_holder, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_08A0FD38(game, address_of(local_0), source);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08BF7CE0u, func_08BF7CE0, DoubleWord, (Game &game, Ptr<Object_08BF7CE0> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF7D28u, Class_08CCEA30_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEA30;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF7D38u, Class_08CCEA30_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEA30;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF7D74u, Class_08CCE9A0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE9A0;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF7D84u, Class_08CCE9A0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE9A0;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF7DC0u, Class_08CCE910_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE910;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF7DD0u, Class_08CCE910_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE910;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF7F14u, register_root_transition_method_pair, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08BF7F14_2> second, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 second_hi = second->f4;
    const u32 second_lo = second->f0;
    const u32 static_hi = g_08C8C6D0;
    const u32 static_lo = method_08C8C6CC[0u];
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return make_root_transition_native_method(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

} // namespace gt::game
