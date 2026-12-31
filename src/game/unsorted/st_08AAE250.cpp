// Structured rewrites of functions from 08AAE250 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAE250 {

using namespace gt::game::structured;

namespace {

// Drops one use of the string whose characters start at `text` (header 0xC below, count at text - 4); the static empty
// string 0x08D74FD0 is left alone.
static void release_string_r23(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08AAE250
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AAE250;

// a0 = the object: releases the weak reference at +0xC through 0x08A5B930 and clears the field.
GT_FUNCTION(0x08AAE250u, Class_08CD55E8_release_weak_reference, Word, (Game &game, Ptr<Object_08AAE250> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AAE5F0> weak = self->weak_reference;
    Ptr<Object_08AAE5F0> result = weak;
    if (weak != 0u) result = gt_core_object_release_weak(game, weak);
    self->weak_reference = 0u;
    return result;
}

// Initialiser for the object at `self`: formats the text 0x08CB3BD8, passes it to the object's virtual +0x108 method,
// replaces the handle at +0x38 with the one from 0x08A70C44 (releasing the old), and registers four callbacks.
GT_FUNCTION(0x08AB3034u, hTextReader_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    const Ptr<Object_0880FA20_table> table = self->method_table;
    const u32 method = table->registration_method;  // read before the formatting call
    String_from_text(game, text, text_08CB3BD8, frame.at(1u));
    call_address(game, method, {self, text});
    release_string_r23(game.rt, game.ctx, word(game, text), frame.at(0u));
    const Ptr<Object_08808D54> handle = hStreamReader_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08AB2F70u);
    register_value_member_with_pair(game, self, table_member_registrations, 0x08AB2E20u);
    register_native_method(game, self, text_08CB3BE4, 0x08AB3168u);
    return register_native_method(game, self, text_08CB3BF0, 0x08AB3420u);
}

// (array of row pointers, rows, columns, stride in words, float outputs at t0/t1/t2): folds the min, max and squared sums of
// the rows, then writes max(|max|, |min|), sqrt(largest row sum/columns) and, if t2 is set, sqrt(total/(rows*columns)).
GT_FUNCTION(0x08AB8FD8u, measure_peak_and_rms, Void,
            (Game &game, Ptr<u32> array, s32 rows, s32 columns, u32 word_stride, Ptr<float> peak_output, Ptr<float> row_output, Ptr<float> total_output)) {
    const u32 stride = word_stride * 4u;
    GT_FRAME(0x30u);
    float minimum = 0.0f;
    float maximum = 0.0f;
    float max_row = 0.0f;
    float total = 0.0f;
    for (s32 row = 0; row < rows; ++row) {
        u32 cursor = array[row];
        float sum = 0.0f;
        for (s32 column = 0; column < columns; ++column) {
            const float value = float_at(game, cursor);
            cursor += stride;
            sum = sum + psp_mul(value, value);
            if (!(minimum < value)) minimum = value;
            if (maximum < value) maximum = value;
        }
        total = total + sum;
        if (max_row < sum) max_row = sum;
    }
    const float absmax = std::fabs(maximum);
    const float absmin = std::fabs(minimum);
    *peak_output = (absmax < absmin) ? absmin : absmax;
    const float row_level = sqrt_or_zero(game, max_row / static_cast<float>(columns));
    *row_output = row_level;
    if (total_output != 0u) {
        const u32 count = static_cast<u32>(rows) * static_cast<u32>(columns);
        const float level = sqrt_or_zero(game, total / static_cast<float>(signed_of(count)));
        *total_output = level;
    }
}

// (object, value): links `object` at the head of the list at 0x08D77180 (vtable 0x08CD5FB8, next, self), then
// 0x08C3C138(object+0xC, object) runs and value goes to object+0x18.
GT_FUNCTION(0x08ABA0BCu, construct_with_value_2, Void, (Game &game, Ptr<Object_08AB9E30> object, u32 value)) {
    constexpr u32 kHead = &g_pending_items_list_head;
    GT_FRAME(0x10u);
    object->method_table = methods_08CD5FB8;
    const Ptr<Object_08AB9F60_node> node = address_of(object->node);
    const u32 old_head = word(game, kHead);
    object->node.f4 = object;
    object->node.next = old_head;
    put(game, kHead, node);
    func_08C3C138(game, address_of(object->fC), object);
    object->fC.key[0u] = value;
}

// (selector, value): when value is 0xFFFF, selector 1 registers the 0x08CFFA70 / 0x08CB432C pair (4) and tail-calls
// 0x08B28DCC(0x08CFFA2C); selector 0 releases 0x08CFFA2C and tail-calls 0x08C3C284(0x08CFFA70). Else returns 0xFFFF or 1.
GT_FUNCTION(0x08ABA6A4u, init_or_destroy_static_pair_mutex, Word, (Game &game, u32 selector, u32 value)) {
    if (selector != 1u && selector != 0u) {
        return 1u;
    }
    if (value != 0xFFFFu) return 0xFFFFu;
    if (selector == 1u) {
        {
            GT_FRAME(0x10u);
            Class_08CD6090_construct(game, &g_pool_init_config, text_08CB432C, 4u);
            Class_08CD60A8_construct(game, pointer_cast<Object_08C3C1B4>(&g_08CFFA54));
        }
        return LightMutex_create(game, &g_node_pool_lock);
    }
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, &g_node_pool_lock);
        Class_08CD60A8_destroy(game, pointer_cast<Object_08C3C1B4>(&g_08CFFA54));
    }
    return Class_08CD6090_destroy(game, &g_pool_init_config);
}

// Initialises the global command buffer at 0x08CFFB2C with 0x08B7C830(0x08CFFB2C, self = a0, 0x10) and records its
// address at 0x08CFFB24.
GT_FUNCTION(0x08ABDCBCu, set_product_number, Void, (Game &game, Ptr<u8> self)) {
    GT_FRAME(0x10u);
    libc_strncpy(game, table_product_number_buffer, self, 0x10u);
    g_product_number_table = table_product_number_buffer;
}

} // namespace gt::game
