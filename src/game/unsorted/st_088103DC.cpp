// Structured rewrites of functions from 088103DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088103DC {

using namespace gt::game::structured;

namespace {

// The four floats of a digit record go in f12-f15, also for the draw that is a tail call.
static void set_rect_r368(Runtime &rt, AllegrexContext &ctx, u32 record) {
    ctx.fpr[12] = float_at(rt, record);
    ctx.fpr[13] = float_at(rt, record + 4u);
    ctx.fpr[14] = float_at(rt, record + 8u);
    ctx.fpr[15] = float_at(rt, record + 0xCu);
}
// Hands a record to 0x089DB078 for one slot of the object. v0 is what the original holds there when the call starts.
static void draw_r368(Runtime &rt, AllegrexContext &ctx, u32 target, u32 slot, u32 record, u32 v0) {
    give(ctx, v0);
    call(rt, ctx, 0x089DB078u, {target, slot},
         {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
}
// The 16-byte record of `digit` in the table behind `table`: its offset from record 0x300 of the block, and the block.
struct DigitRecord_r368 {
    u32 base;
    u32 first;
    u32 offset;
};
static DigitRecord_r368 digit_record_r368(Runtime &rt, u32 table, s32 digit) {
    const u32 base = word(rt, table);
    const u32 first = static_cast<u32>(gt::trunc_word(float_at(rt, base + 8u)));
    return {base, first, (static_cast<u32>(digit) - (first - 1u)) * 16u};
}

} // namespace

// Digit display update: owner holds the table pointer at +0x224, target is the object (null does nothing), value the number
// (saturated to 99), limit the max (saturated to 99) and flag shows 0/1 for non-positive values. Splits both into tens and ones,
// switches the object's mode when it differs from the current one and draws the digit records at slots 0, 2, 6 and 8.
void func_088103DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const s32 value = signed_of(argument(ctx, 2));
    const s32 limit_in = signed_of(argument(ctx, 3));
    const u32 flag = argument(ctx, 4) & 0xFFu;
    u32 last_record = 0x08CE29F0u;  // the blank record
    u32 last_index = 0u;
    bool two_digits = false;
    {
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
        u32 record = 0x08CE29F0u;
        if (tens != 0) {
            const DigitRecord_r368 digit = digit_record_r368(rt, table, tens);
            record = digit.base + 0x300u + digit.offset;
        }
        draw_r368(rt, ctx, target, 0u, record, record);
        const DigitRecord_r368 low = digit_record_r368(rt, table, ones);
        give(ctx, low.offset);
        call(rt, ctx, 0x089DB078u, {target, 2u, low.base + low.offset},
             {float_at(rt, low.base + low.offset + 0x300u), float_at(rt, low.base + low.offset + 0x304u),
              float_at(rt, low.base + low.offset + 0x308u), float_at(rt, low.base + low.offset + 0x30Cu)});
        if (limit >= 10) {
            const DigitRecord_r368 high = digit_record_r368(rt, table, limit / 10);
            give(ctx, high.offset);
            call(rt, ctx, 0x089DB078u, {target, 6u, high.base + high.offset},
                 {float_at(rt, high.base + high.offset + 0x300u), float_at(rt, high.base + high.offset + 0x304u),
                  float_at(rt, high.base + high.offset + 0x308u), float_at(rt, high.base + high.offset + 0x30Cu)});
            const DigitRecord_r368 units = digit_record_r368(rt, table, limit % 10);
            last_record = units.base + 0x300u + units.offset;
            last_index = units.first;
            two_digits = true;
        } else {
            give(ctx, 1u);  // the `limit < 10` test
            if (limit <= 0) return;
            const DigitRecord_r368 units = digit_record_r368(rt, table, limit);
            give(ctx, units.offset);
            call(rt, ctx, 0x089DB078u, {target, 6u, units.base + units.offset},
                 {float_at(rt, units.base + units.offset + 0x300u), float_at(rt, units.base + units.offset + 0x304u),
                  float_at(rt, units.base + units.offset + 0x308u), float_at(rt, units.base + units.offset + 0x30Cu)});
        }
    }
    give(ctx, last_record);
    set_rect_r368(rt, ctx, last_record);
    if (two_digits) {
        tail_call(ctx, 0x089DB078u, {target, 8u, last_index});
    } else {
        tail_call(ctx, 0x089DB078u, {target, 8u});
    }
}

} // namespace st_088103DC
} // namespace gt::game

GT_DECOMP(0x088103DCu, gt::game::st_088103DC::func_088103DC, gt::ReturnKind::Word);
