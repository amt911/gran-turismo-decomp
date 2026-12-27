// Structured rewrites of functions from 08AAE250 on, in address order (each was a register-style body before; same address, same behaviour).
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
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08AAE250
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AAE250;

// a0 = the object: releases the weak reference at +0xC through 0x08A5B930 and clears the field.
GT_FUNCTION(0x08AAE250u, func_08AAE250, Word, (Game &game, Ptr<Object_08AAE250> self)) {
    Ptr<Object_08AAE5F0> result = 0u;
    Frame frame(game, 0x10u);
    const Ptr<Object_08AAE5F0> weak = self->fC;
    result = weak;
    if (weak != 0u) result = gt_core_object_release_weak(game, weak);
    self->fC = 0u;
    return result;
}

// Initialiser for the object at `self`: formats the text 0x08CB3BD8, passes it to the object's virtual +0x108 method,
// replaces the handle at +0x38 with the one from 0x08A70C44 (releasing the old), and registers four callbacks.
GT_FUNCTION(0x08AB3034u, func_08AB3034, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const Ptr<Object_0880FA20_table> table = self->f0;
    const u32 method = table->f108;  // read before the formatting call
    func_08B85EB8(game, text, 0x08CB3BD8u, frame.at(1u));
    call_address(game, method, {self, text});
    release_string_r23(game.rt, game.ctx, word(game, text), frame.at(0u));
    const Ptr<Object_08808D54> handle = func_08A70C44(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, handle);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08AB2F70u);
    func_08B8A004(game, self, 0x08CF6F24u, 0x08AB2E20u);
    func_08B87108(game, self, 0x08CB3BE4u, 0x08AB3168u);
    return func_08B87108(game, self, 0x08CB3BF0u, 0x08AB3420u);
}

// (array of row pointers, rows, columns, stride in words, float outputs at t0/t1/t2): folds the min, max and squared sums of
// the rows, then writes max(|max|, |min|), sqrt(largest row sum/columns) and, if t2 is set, sqrt(total/(rows*columns)).
GT_FUNCTION(0x08AB8FD8u, func_08AB8FD8, Void,
            (Game &game, Ptr<u32> array, s32 rows, s32 columns, u32 a3, Ptr<float> peak_output, Ptr<float> row_output, Ptr<float> total_output)) {
    const u32 stride = a3 * 4u;
    Frame frame(game, 0x30u);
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
    const float row_level = func_08B49D7C(game, max_row / static_cast<float>(columns));
    *row_output = row_level;
    if (total_output != 0u) {
        const u32 count = static_cast<u32>(rows) * static_cast<u32>(columns);
        const float level = func_08B49D7C(game, total / static_cast<float>(signed_of(count)));
        *total_output = level;
    }
}

// (object, value): links `object` at the head of the list at 0x08D77180 (vtable 0x08CD5FB8, next, self), then
// 0x08C3C138(object+0xC, object) runs and value goes to object+0x18.
GT_FUNCTION(0x08ABA0BCu, func_08ABA0BC, Void, (Game &game, Ptr<Object_08AB9E30> object, u32 value)) {
    constexpr u32 kHead = 0x08D77180u;
    Frame frame(game, 0x10u);
    object->f0 = 0x08CD5FB8u;
    const Ptr<Object_08AB9F60_node> node = address_of(object->f4);
    const u32 old_head = word(game, kHead);
    object->f4.f4 = object;
    object->f4.f0 = old_head;
    put(game, kHead, node);
    func_08C3C138(game, address_of(object->fC), object);
    object->fC.fC[0u] = value;
}

// (selector, value): when value is 0xFFFF, selector 1 registers the 0x08CFFA70 / 0x08CB432C pair (4) and tail-calls
// 0x08B28DCC(0x08CFFA2C); selector 0 releases 0x08CFFA2C and tail-calls 0x08C3C284(0x08CFFA70). Else returns 0xFFFF or 1.
GT_FUNCTION(0x08ABA6A4u, func_08ABA6A4, Word, (Game &game, u32 selector, u32 value)) {
    if (selector != 1u && selector != 0u) {
        return 1u;
    }
    if (value != 0xFFFFu) return 0xFFFFu;
    if (selector == 1u) {
        {
            Frame frame(game, 0x10u);
            func_08C3C230(game, 0x08CFFA70u, 0x08CB432Cu, 4u);
            func_08C3C1B4(game, 0x08CFFA54u);
        }
        return func_08B28DCC(game, 0x08CFFA2Cu);
    }
    {
        Frame frame(game, 0x10u);
        func_08B28DC4(game, 0x08CFFA2Cu);
        func_08C3C274(game, 0x08CFFA54u);
    }
    return func_08C3C284(game, 0x08CFFA70u);
}

// Initialises the global command buffer at 0x08CFFB2C with 0x08B7C830(0x08CFFB2C, self = a0, 0x10) and records its
// address at 0x08CFFB24.
GT_FUNCTION(0x08ABDCBCu, func_08ABDCBC, Void, (Game &game, Ptr<u8> self)) {
    Frame frame(game, 0x10u);
    func_08B7C830(game, 0x08CFFB2Cu, self, 0x10u);
    put(game, 0x08CFFB24u, 0x08CFFB2Cu);
}

} // namespace gt::game
