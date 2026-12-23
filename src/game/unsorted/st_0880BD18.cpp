// Structured rewrites of functions from 0880BD18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0880BD18 {

using namespace gt::game::structured;

namespace {

// The digit's record (four floats, 16 bytes each) in the table whose pointer is at `table`; the float at +8 of the table, less one,
// is the digit of the record at +0x300.
static u32 digit_record_r40(Runtime &rt, u32 table, s32 digit) {
    const u32 base = word(rt, table);
    const u32 first = static_cast<u32>(gt::trunc_word(float_at(rt, base + 8u))) - 1u;
    return base + 0x300u + (static_cast<u32>(digit) - first) * 16u;
}
// Hands the record's four floats to 0x089DB078 for one slot of the object; v0 holds the record's address when it starts.
static void draw_record_r40(Runtime &rt, AllegrexContext &ctx, u32 target, u32 slot, u32 record) {
    give(ctx, record);
    call(rt, ctx, 0x089DB078u, {target, slot},
         {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
}

} // namespace

// Constructor of the object at `self`: runs the base constructor 0x0896BDF8, then stores the vtables 0x08CBA148 and
// 0x08CBA380 and clears the words at +0xE8 and +0xEC.
void func_0880BD18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0896BDF8u, {self});
    put(rt, self, 0x08CBA148u);
    put(rt, self + 0x38u, 0x08CBA380u);
    put(rt, self + 0xECu, 0u);
    put(rt, self + 0xE8u, 0u);
    give(ctx, 0x08CBA148u);
}

// Digit display update: owner holds the table pointer at +0x224, target is the object (null does nothing), value the number
// (saturated to 99), limit the max (saturated to 99) and flag shows 0/1 for non-positive values. Splits both into tens and ones,
// switches the object's mode when it differs from the current one and draws the digit records at slots 0, 2, 6 and 8.
void func_088103DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const s32 value = signed_of(argument(ctx, 2));
    const s32 limit_in = signed_of(argument(ctx, 3));
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    if (target == 0u) return;
    s32 tens;
    s32 ones;
    if (value >= 100) {
        tens = 9;
        ones = 9;
    } else if (value <= 0 && flag != 0u) {
        tens = 0;
        ones = 1;
    } else {
        tens = value / 10;
        ones = value % 10;
    }
    const s32 limit = limit_in < 99 ? limit_in : 99;
    const u32 mode = limit < 1 ? 4u : 10u;
    const u32 table = owner + 0x224u;
    give(ctx, 4u);
    const u32 current = call(rt, ctx, 0x089DDC94u, {target, owner});
    if (mode != current) {
        put(rt, target + 0xE8u, 6u);
        give(ctx, 6u);
        call(rt, ctx, 0x089DE054u, {target, mode});
        call(rt, ctx, 0x089DE1BCu, {target, mode});
        if (limit > 0) {
            float x = call_float(rt, ctx, 0x0880E024u, {table, target, 0u, 0x30u}, {0.0f, 0.0f}) + 0.0f;
            x += call_float(rt, ctx, 0x0880E024u, {table, target, 2u, 0x30u}, {x, 0.0f});
            x += call_float(rt, ctx, 0x0880E024u, {table, target, 4u, 0x2Fu}, {x, 0.0f});
            x += call_float(rt, ctx, 0x0880E024u, {table, target, 6u, 0x30u}, {x, 0.0f});
            call_float(rt, ctx, 0x0880E024u, {table, target, 8u, 0x30u}, {x, 0.0f});
        } else {
            const float first = call_float(rt, ctx, 0x0880E024u, {table, target, 0u, 0x30u}, {20.0f, 0.0f});
            call_float(rt, ctx, 0x0880E024u, {table, target, 2u, 0x30u}, {first + 20.0f, 0.0f});
        }
    }
    const u32 tens_record = tens != 0 ? digit_record_r40(rt, table, tens) : 0x08CE29F0u;
    draw_record_r40(rt, ctx, target, 0u, tens_record);
    draw_record_r40(rt, ctx, target, 2u, digit_record_r40(rt, table, ones));
    if (limit >= 10) {
        draw_record_r40(rt, ctx, target, 6u, digit_record_r40(rt, table, limit / 10));
        draw_record_r40(rt, ctx, target, 8u, digit_record_r40(rt, table, limit % 10));
        return;
    }
    give(ctx, 1u);  // the `limit < 10` test
    if (limit <= 0) return;
    draw_record_r40(rt, ctx, target, 6u, digit_record_r40(rt, table, limit));
    draw_record_r40(rt, ctx, target, 8u, 0x08CE29F0u);
}

} // namespace st_0880BD18
} // namespace gt::game

GT_DECOMP(0x0880BD18u, gt::game::st_0880BD18::func_0880BD18, gt::ReturnKind::Word);
GT_DECOMP(0x088103DCu, gt::game::st_0880BD18::func_088103DC, gt::ReturnKind::Word);
