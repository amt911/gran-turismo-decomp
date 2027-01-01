// Functions from 08C04000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C04484u, push_static_table_node, Word, (Game &game, Ptr<Object_08C04484> node)) {
    if (node != 0u) {
        node->next = g_static_table_node_list;
        g_static_table_node_list = node;
    }
    return g_static_table_node_list;
}

GT_FUNCTION(0x08C044A0u, init_static_table_global_node, Word, (Game &game, Ptr<Object_08C04484> self, u32 label, Ptr<Object_08C044A0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->label = label;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return push_static_table_node(game, self);
}

GT_FUNCTION(0x08C044BCu, get_static_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_static_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_static_map_is_ready)) != 0u) {
            g_08D76E14 = &g_08D76E08;
            g_08D76E18 = 0u;
            g_08D76E08 = 0u;
            g_static_map_property_root = 0u;
            g_08D76E10 = &g_08D76E08;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_map_is_ready));
            (void)libc_atexit(game, 0x089D7D04u);
        }
    }
    return &g_static_map_property_map;
}

GT_FUNCTION(0x08C0453Cu, mInterpolator_get_attribute_name, Word, (Game &, u32 self)) {
    return self + 120u;
}

GT_FUNCTION(0x08C04544u, mInterpolator_get_loop_count, Word, (Game &game, Ptr<mInterpolator> self)) {
    return self->loop_count;
}

GT_FUNCTION(0x08C0454Cu, mInterpolator_set_loop_count, Void, (Game &game, Ptr<mInterpolator> self, u32 value)) {
    self->loop_count = value;
}

GT_FUNCTION(0x08C04554u, mInterpolator_get_use_sync_timer, Word, (Game &game, Ptr<Object_08C04554> self)) {
    return self->use_sync_timer;
}

GT_FUNCTION(0x08C0455Cu, mInterpolator_get_total_time, Float, (Game &game, Ptr<Object_08C0455C> self)) {
    return self->total_time;
}

GT_FUNCTION(0x08C04564u, mInterpolator_get_time, Float, (Game &game, Ptr<Object_08C04564> self)) {
    return self->time;
}

// Difference of the floats at +0x9C and +0x90.
GT_FUNCTION(0x08C0456Cu, mInterpolator_get_ramain_time, Float, (Game &game, Ptr<Object_08C0456C> self)) {
    const float low = self->remaining_time;
    const float high = self->total_time;
    return high - low;
}

GT_FUNCTION(0x08C0457Cu, push_minterpolator_global_node, Word, (Game &game, Ptr<Object_08C0457C> node)) {
    if (node != 0u) {
        node->next = g_minterpolator_global_node_list;
        g_minterpolator_global_node_list = node;
    }
    return g_minterpolator_global_node_list;
}

// calls mInterpolator_call_member on the object that begins 0x38 bytes before `subobject`
GT_FUNCTION(0x08C04598u, func_08C04598, Word, (Game &game, u32 subobject, Ptr<Object_089D83B8_1> pointer, u32 argument_value)) {
    return mInterpolator_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C045A0u, init_minterpolator_global_node, Word, (Game &game, Ptr<Object_08C0457C> self, u32 name, Ptr<Object_08C045A0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->name = name;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return push_minterpolator_global_node(game, self);
}

GT_FUNCTION(0x08C045BCu, func_08C045BC, Word, (Game &)) {
    return data_08C8D18C;
}

GT_FUNCTION(0x08C045C8u, func_08C045C8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C045D0u, func_08C045D0, Word, (Game &)) {
    return data_08C8D18C;
}

GT_FUNCTION(0x08C045DCu, func_08C045DC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C045E4u, func_08C045E4, Word, (Game &)) {
    return data_08C8D18C;
}

GT_FUNCTION(0x08C045F0u, func_08C045F0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C045F8u, func_08C045F8, Word, (Game &)) {
    return data_08C8D18C;
}

GT_FUNCTION(0x08C04604u, func_08C04604, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0460Cu, func_08C0460C, Word, (Game &)) {
    return data_08C8D18C;
}

GT_FUNCTION(0x08C04618u, func_08C04618, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C04620u, func_08C04620, Word, (Game &)) {
    return data_08C8D18C;
}

GT_FUNCTION(0x08C0462Cu, func_08C0462C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C04634u, func_08C04634, Word, (Game &)) {
    return data_08C8D18C;
}

GT_FUNCTION(0x08C04640u, func_08C04640, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C046E0u, mInterpolator_set_attribute_name, Word, (Game &game, Ptr<mInterpolator> self, Ptr<u32> a1)) {
    return String_assign(game, address_of(self->attribute_name), a1);
}

GT_FUNCTION(0x08C046E8u, get_first_two_words, DoubleWord, (Game &game, Ptr<Object_08C046E8> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C04730u, func_08C04730, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C04740u, Class_08CCF4F0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C0477Cu, func_08C0477C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0478Cu, Class_08CCF580_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C047C8u, func_08C047C8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C047D8u, Class_08CCF538_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C0491Cu, bind_minterpolator_native_method, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C0491C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8D1DC;
    const u32 static_lo = method_08C8D1D8[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    create_minterpolator_native_method(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C04F54u, mInterpolator_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mInterpolator_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C04F5Cu, mInterpolator_destroy_from_part, Word, (Game &game, u32 self)) {
    return mInterpolator_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C04F64u, get_minterpolator_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_minterpolator_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_minterpolator_property_map_is_ready)) != 0u) {
            g_08D76E3C = &g_08D76E30;
            g_08D76E40 = 0u;
            g_08D76E30 = 0u;
            g_minterpolator_map_root = 0u;
            g_08D76E38 = &g_08D76E30;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_minterpolator_property_map_is_ready));
            (void)libc_atexit(game, 0x089D8EA8u);
        }
    }
    return &g_minterpolator_property_map;
}

GT_FUNCTION(0x08C04FE4u, func_08C04FE4, Word, (Game &game, u32 self)) {
    return mInterpolator_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C04FECu, func_08C04FEC, Word, (Game &game, Ptr<Object_08C04620> self)) {
    self->method_table = methods_08CCDBB8;
    return func_08A982D4(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C04FFCu, Class_08CCF4A8_destroy, Void, (Game &game, Ptr<Object_08C04620> self)) {
    self->method_table = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

// Builds a holder object from the owner, text and two word pairs, stores it in the frame and passes it to the callbacks.
GT_FUNCTION(0x08C05038u, register_three_method_property_2, Void, (Game &game, u32 self, u32 text, Ptr<Object_08C05038_2> pair_words, Ptr<Object_08C05038_3> third, Ptr<Object_08C05038_4> fourth)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    put(game, frame.at(0x10u), self);
    const u32 temporary = frame.at(8u);
    GT_LOCAL(Object_08A7C5C8_1, slot, 4u);
    const u32 first = pair_words->f0;
    const u32 second = pair_words->f4;
    const u32 third_first = third->f0;
    const u32 fourth_first = fourth->f0;
    const u32 third_second = third->f4;
    const u32 fourth_second = fourth->f4;
    Symbol_from_text(game, temporary, text);
    const Ptr<Object_08C04620> object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, address_of(object->method_table), temporary);
    object->method_table = methods_08CCF4A8;
    object->adjust = second;
    object->function = first;
    object->second_adjust = third_second;
    object->second_function = third_first;
    object->f28 = fourth_second;
    object->f24 = fourth_first;
    Symbol_release(game, temporary);
    local_0 = object;
    func_08A5D414(game, &slot.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, word(game, frame.at(0x10u)), &slot);
    gt_core_holder_destroy(game, &slot.value_holder);
}

GT_FUNCTION(0x08C051B4u, func_08C051B4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C051C4u, Class_08CCF460_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C05200u, func_08C05200, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C05210u, Class_08CCF610_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C05354u, func_08C05354, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C05354_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8D20C;
    const u32 static_lo = method_08C8D208[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return func_08C0524C(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C0539Cu, func_08C0539C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C053ACu, Class_08CCF5C8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C063D8u, mImageShape_get_outline, Word, (Game &game, Ptr<mImageShape> self)) {
    return (self->render_flags >> 3) & 1u;
}

GT_FUNCTION(0x08C063E4u, mImageShape_set_outline, Word, (Game &game, Ptr<mImageShape> self, u32 enabled)) {
    const u32 flags = (self->render_flags & ~(1u << 3u)) | ((enabled & 1u) << 3u);
    self->render_flags = flags;
    return flags;
}

GT_FUNCTION(0x08C063F8u, mImageShape_get_has_shadow, Word, (Game &game, Ptr<mImageShape> self)) {
    const u32 flags = self->render_flags;
    return (flags >> 4u) & 0x1u;
}

GT_FUNCTION(0x08C06404u, mImageShape_set_has_shadow, Word, (Game &game, Ptr<mImageShape> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->render_flags & ~(1u << 4)) | (bit << 4);
    self->render_flags = value;
    return value;
}

GT_FUNCTION(0x08C06418u, mImageShape_get_shadow_dx, Float, (Game &game, Ptr<mImageShape> self)) {
    return self->shadow_dx;
}

GT_FUNCTION(0x08C06420u, mImageShape_set_shadow_dx, Void, (Game &game, Ptr<Object_08C06420> self, float value)) {
    self->shadow_dx = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C06428u, mImageShape_get_shadow_dy, Float, (Game &game, Ptr<mImageShape> self)) {
    return self->shadow_dy;
}

GT_FUNCTION(0x08C06430u, mImageShape_set_shadow_dy, Void, (Game &game, Ptr<Object_08C06430> self, float value)) {
    self->shadow_dy = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C06438u, push_free_node_three, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = g_free_node_three_list;
        g_free_node_three_list = node;
    }
    return g_free_node_three_list;
}

// calls mImageShape_call_member on the object that begins 0x38 bytes before `subobject`
GT_FUNCTION(0x08C06454u, func_08C06454, Word, (Game &game, u32 subobject, Ptr<Object_089DA950_1> pointer, u32 argument_value)) {
    return mImageShape_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C06478u, func_08C06478, Word, (Game &)) {
    return data_08C8D300;
}

GT_FUNCTION(0x08C06484u, func_08C06484, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0648Cu, func_08C0648C, Word, (Game &)) {
    return data_08C8D300;
}

GT_FUNCTION(0x08C06498u, func_08C06498, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C064A0u, func_08C064A0, Word, (Game &)) {
    return data_08C8D300;
}

GT_FUNCTION(0x08C064ACu, func_08C064AC, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C064B4u, func_08C064B4, Word, (Game &)) {
    return data_08C8D300;
}

GT_FUNCTION(0x08C064C0u, func_08C064C0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C06560u, func_08C06560, Void, (Game &, u32 cursor, Ptr<Object_08BF0C9C_1> last)) {
    while (cursor != last) cursor += 0x10u;
}

GT_FUNCTION(0x08C06684u, func_08C06684, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x10u;
}

// for each element from `first` up to `last`, copy_vec4_over_default_2 gets its place in `dest` and the element; no call for a null place
GT_FUNCTION(0x08C06694u, copy_construct_vec4_range, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    GT_FRAME(0x10u);
    for (u32 element = first; element != last; element += 0x10u, dest += 0x10u) {
        if (dest != 0u) copy_vec4_over_default_2(game, dest, element);
    }
}

// 0x08C066F4: copies 8-byte float pairs from [a0, a1) to a2, moving the words through f0/f1; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08C066F4u, copy_float_pair_range, Void, (Game &game, Ptr<Object_08C066F4> src, u32 end, Ptr<Object_08C066F4_2> dst)) {
    while (src != end) {
        if (dst != 0u) {
            const float head_value = src->f0;
            dst->head_value = bits_of(head_value);
            const float tail_value = src->tail_value;
            dst->tail_value = bits_of(tail_value);
        }
        ++src;
        ++dst;
    }
}

// for each element from `first` up to `last`, copy_vec4_over_default_2 gets its place in `dest` and the element; no call for a null place
GT_FUNCTION(0x08C0672Cu, copy_construct_vec4_range_2, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    GT_FRAME(0x10u);
    for (u32 element = first; element != last; element += 0x10u, dest += 0x10u) {
        if (dest != 0u) copy_vec4_over_default_2(game, dest, element);
    }
}

// for each element from `first` up to `last`, copy_vec4_over_default_2 gets its place in `dest` and the element; no call for a null place
GT_FUNCTION(0x08C0685Cu, copy_construct_vec4_range_3, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    GT_FRAME(0x10u);
    for (u32 element = first; element != last; element += 0x10u, dest += 0x10u) {
        if (dest != 0u) copy_vec4_over_default_2(game, dest, element);
    }
}

GT_FUNCTION(0x08C06928u, func_08C06928, DoubleWord, (Game &game, Ptr<Object_08C06928> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C06A78u, func_08C06A78, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C06A78_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8D380;
    const u32 static_lo = method_08C8D37C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C06970(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C06F34u, func_08C06F34, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C06F44u, Class_08CCF6A0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C06F80u, func_08C06F80, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C06F90u, Class_08CCF6E8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C06FCCu, func_08C06FCC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C06FDCu, Class_08CCF658_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C07018u, func_08C07018, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C07028u, Class_08CCF730_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C07064u, get_m, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_m_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_m_property_map_is_ready)) != 0u) {
            g_08D76E64 = &g_08D76E58;
            g_08D76E68 = 0u;
            g_08D76E58 = 0u;
            g_m_map_root = 0u;
            g_08D76E60 = &g_08D76E58;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_m_property_map_is_ready));
            (void)libc_atexit(game, 0x089DB73Cu);
        }
    }
    return &g_m_property_map;
}

GT_FUNCTION(0x08C070E4u, func_08C070E4, Word, (Game &game, u32 self)) {
    return mImageShape_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C070ECu, mImageShape_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mImageShape_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C070F4u, mImageShape_destroy_from_part, Word, (Game &game, u32 self)) {
    return mImageShape_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C07FC0u, mImageFace_get_tex_env_color, Word, (Game &, u32 self)) {
    return self + 448u;
}

GT_FUNCTION(0x08C07FC8u, mImageFace_get_tex_blur_x, Float, (Game &game, Ptr<Object_08C07FC8> self)) {
    return self->tex_blur_x;
}

GT_FUNCTION(0x08C07FD0u, mImageFace_set_tex_blur_x, Void, (Game &game, Ptr<mImageFace> self, float value)) {
    self->tex_blur_x = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C07FD8u, mImageFace_get_tex_blur_y, Float, (Game &game, Ptr<Object_08C07FD8> self)) {
    return self->tex_blur_y;
}

GT_FUNCTION(0x08C07FE0u, mImageFace_set_tex_blur_y, Void, (Game &game, Ptr<mImageFace> self, float value)) {
    self->tex_blur_y = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C07FE8u, push_m, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = g_m_node_list;
        g_m_node_list = node;
    }
    return g_m_node_list;
}

} // namespace gt::game
