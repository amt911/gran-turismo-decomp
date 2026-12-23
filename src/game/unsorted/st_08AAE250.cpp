// Structured rewrites of functions from 08AAE250 on, in address order (each was a register-style body before; same address, same behaviour).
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

// a0 = the object: releases the weak reference at +0xC through 0x08A5B930 and clears the field.
void func_08AAE250(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 weak = word(rt, self + 0xCu);
    give(ctx, weak);
    if (weak != 0u) call(rt, ctx, 0x08A5B930u, {weak});
    put(rt, self + 0xCu, 0u);
}

// Initialiser for the object at `self`: formats the text 0x08CB3BD8, passes it to the object's virtual +0x108 method,
// replaces the handle at +0x38 with the one from 0x08A70C44 (releasing the old), and registers four callbacks.
void func_08AB3034(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 table = word(rt, self);
    give(ctx, table);
    const u32 method = word(rt, table + 0x108u);  // read before the formatting call
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3BD8u, frame.at(1u)});
    call(rt, ctx, method, {self, text});
    release_string_r23(rt, ctx, word(rt, text), frame.at(0u));
    const u32 handle = call(rt, ctx, 0x08A70C44u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, self + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08AB2F70u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x08AB2E20u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3BE4u, 0x08AB3168u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3BF0u, 0x08AB3420u});
}

// (array of row pointers, rows, columns, stride in words, float outputs at t0/t1/t2): folds the min, max and squared sums of
// the rows, then writes max(|max|, |min|), sqrt(largest row sum/columns) and, if t2 is set, sqrt(total/(rows*columns)).
void func_08AB8FD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 array = argument(ctx, 0);
    const s32 rows = signed_of(argument(ctx, 1));
    const s32 columns = signed_of(argument(ctx, 2));
    const u32 stride = argument(ctx, 3) * 4u;
    const u32 peak_output = argument(ctx, 4);
    const u32 row_output = argument(ctx, 5);
    const u32 total_output = argument(ctx, 6);
    GuestFrame frame(ctx, 0x30u);
    float minimum = 0.0f;
    float maximum = 0.0f;
    float max_row = 0.0f;
    float total = 0.0f;
    for (s32 row = 0; row < rows; ++row) {
        u32 cursor = word(rt, array + static_cast<u32>(row) * 4u);
        float sum = 0.0f;
        for (s32 column = 0; column < columns; ++column) {
            const float value = float_at(rt, cursor);
            cursor += stride;
            sum = sum + psp_mul(value, value);
            if (!(minimum < value)) minimum = value;
            if (maximum < value) maximum = value;
        }
        total = total + sum;
        if (max_row < sum) max_row = sum;
        give(ctx, cursor);
    }
    const float absmax = std::fabs(maximum);
    const float absmin = std::fabs(minimum);
    put_float(rt, peak_output, (absmax < absmin) ? absmin : absmax);
    const float row_level = call_float(rt, ctx, 0x08B49D7Cu, {}, {max_row / static_cast<float>(columns)});
    put_float(rt, row_output, row_level);
    if (total_output != 0u) {
        const u32 count = static_cast<u32>(rows) * static_cast<u32>(columns);
        give(ctx, count);
        const float level = call_float(rt, ctx, 0x08B49D7Cu, {}, {total / static_cast<float>(signed_of(count))});
        put_float(rt, total_output, level);
    }
}

// (object, value): links `object` at the head of the list at 0x08D77180 (vtable 0x08CD5FB8, next, self), then
// 0x08C3C138(object+0xC, object) runs and value goes to object+0x18.
void func_08ABA0BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    constexpr u32 kHead = 0x08D77180u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, object, 0x08CD5FB8u);
    const u32 node = object + 4u;
    const u32 old_head = word(rt, kHead);
    put(rt, object + 8u, object);
    put(rt, object + 4u, old_head);
    put(rt, kHead, node);
    give(ctx, node);
    call(rt, ctx, 0x08C3C138u, {object + 0xCu, object, 0x08D70000u});
    put(rt, object + 0x18u, value);
}

// (selector, value): when value is 0xFFFF, selector 1 registers the 0x08CFFA70 / 0x08CB432C pair (4) and tail-calls
// 0x08B28DCC(0x08CFFA2C); selector 0 releases 0x08CFFA2C and tail-calls 0x08C3C284(0x08CFFA70). Else returns 0xFFFF or 1.
void func_08ABA6A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    if (selector != 1u && selector != 0u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 0xFFFFu);
    if (value != 0xFFFFu) return;
    if (selector == 1u) {
        {
            GuestFrame frame(ctx, 0x10u);
            call(rt, ctx, 0x08C3C230u, {0x08CFFA70u, 0x08CB432Cu, 4u});
            call(rt, ctx, 0x08C3C1B4u, {0x08CFFA54u});
        }
        tail_call(ctx, 0x08B28DCCu, {0x08CFFA2Cu});
        return;
    }
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B28DC4u, {0x08CFFA2Cu});
        call(rt, ctx, 0x08C3C274u, {0x08CFFA54u});
    }
    tail_call(ctx, 0x08C3C284u, {0x08CFFA70u});
}

// Initialises the global command buffer at 0x08CFFB2C with 0x08B7C830(0x08CFFB2C, self = a0, 0x10) and records its
// address at 0x08CFFB24.
void func_08ABDCBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B7C830u, {0x08CFFB2Cu, self, 0x10u});
    put(rt, 0x08CFFB24u, 0x08CFFB2Cu);
    give(ctx, 0x08D00000u);
}

} // namespace st_08AAE250
} // namespace gt::game

GT_DECOMP(0x08AAE250u, gt::game::st_08AAE250::func_08AAE250, gt::ReturnKind::Word);
GT_DECOMP(0x08AB3034u, gt::game::st_08AAE250::func_08AB3034, gt::ReturnKind::Word);
GT_DECOMP(0x08AB8FD8u, gt::game::st_08AAE250::func_08AB8FD8, gt::ReturnKind::Word);
GT_DECOMP(0x08ABA0BCu, gt::game::st_08AAE250::func_08ABA0BC, gt::ReturnKind::Word);
GT_DECOMP(0x08ABA6A4u, gt::game::st_08AAE250::func_08ABA6A4, gt::ReturnKind::Word);
GT_DECOMP(0x08ABDCBCu, gt::game::st_08AAE250::func_08ABDCBC, gt::ReturnKind::Word);
