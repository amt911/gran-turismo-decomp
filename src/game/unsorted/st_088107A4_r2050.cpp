// Structured rewrites of functions from 088107A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088107A4_r2050 {

using namespace gt::game::structured;

namespace {

// The number of glyph rows of an atlas (the float at +8, truncated).
static u32 glyph_rows_r2050(Runtime &rt, u32 atlas) {
    return static_cast<u32>(gt::trunc_word(float_at(rt, atlas + 8u)));
}

// Sends the four floats of a texture record to a quad of the object; the integer arguments are the registers set for the call.
static void set_quad_r2050(Runtime &rt, AllegrexContext &ctx, std::initializer_list<u32> arguments, u32 record) {
    call(rt, ctx, 0x089DB078u, arguments,
         {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
}

// Tail jump with float arguments (f12 on).
static void tail_call_float_r2050(AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                                  std::initializer_list<float> floats) {
    unsigned reg = 12u;
    for (const float value : floats) {
        if (reg <= 19u) ctx.fpr[reg++] = value;
    }
    tail_call(ctx, address, arguments);
}

} // namespace

// Draws the time-like number `value` (a2) and a count (t0 - t1 - 1) into the quads of `object` (a1); self is a0 (text at
// +0x224, tables at +0x23C) and `compared` (a3) picks the table of the final call when it equals value.
void func_088107A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const s32 value = signed_of(argument(ctx, 2));
    u32 compared = argument(ctx, 3);
    const u32 high_limit = argument(ctx, 4);
    const u32 low_limit = argument(ctx, 5);
    u32 table = 0u;
    u32 last_rows = 0u;  // still in a2 at the final jump
    bool oversized = false;  // the value is too large to draw: the quads are blanked
    {
        GuestFrame frame(ctx, 0x50u);
        put(rt, frame.at(0x0u), compared);  // the caller's a3, read back before the final call
        if (object == 0u) return;
        const s32 remaining = signed_of(high_limit - low_limit - 1u);
        if (signed_of(low_limit) > 0 && remaining <= 0) {
            const u32 flags = word(rt, object + 0xE0u) & ~(1u << 14);
            put(rt, object + 0xE0u, flags);
            give(ctx, flags);
            return;
        }
        const u32 negated = 0u - static_cast<u32>(value);
        const s32 magnitude = value >= signed_of(negated) ? value : signed_of(negated);
        const u32 text = self + 0x224u;
        give(ctx, negated);
        if (call(rt, ctx, 0x089DDC94u, {object}) != 0x18u) {
            put(rt, object + 0xE8u, 6u);
            give(ctx, 6u);
            call(rt, ctx, 0x089DE054u, {object, 0x18u});
            call(rt, ctx, 0x089DE1BCu, {object, 0x18u});
            float x = call_float(rt, ctx, 0x0880E024u, {text, object, 0xCu, 0x30u}, {0.0f, 0.0f}) + 0.0f;
            x += call_float(rt, ctx, 0x0880E024u, {text, object, 0xAu, 0x30u}, {x, 0.0f});
            x += call_float(rt, ctx, 0x0880E024u, {text, object, 0x14u, 0x27u}, {x, 0.0f});
            x += call_float(rt, ctx, 0x0880E024u, {text, object, 0x8u, 0x30u}, {x, 0.0f});
            x += call_float(rt, ctx, 0x0880E024u, {text, object, 0x6u, 0x30u}, {x, 0.0f});
            x += call_float(rt, ctx, 0x0880E024u, {text, object, 0x16u, 0x2Eu}, {x, 0.0f});
            x += call_float(rt, ctx, 0x0880E024u, {text, object, 0x4u, 0x30u}, {x, 0.0f});
            const float step = call_float(rt, ctx, 0x0880E024u, {text, object, 0x2u, 0x30u}, {x, 0.0f});
            call_float(rt, ctx, 0x0880E024u, {text, object, 0u, 0x30u}, {x + step, 0.0f});
            const float last = call_float(rt, ctx, 0x0880E0F8u, {text, object, 0x10u, 0x30u}, {-25.0f, 1.0f, 0.9f});
            const float previous = call_float(rt, ctx, 0x0880E0F8u, {text, object, 0xEu, 0x30u}, {last, 1.0f, 0.9f});
            call_float(rt, ctx, 0x0880E0F8u, {text, object, 0x12u, 0x3Au}, {previous, 1.0f, 0.9f});
        }
        put(rt, object + 0xE0u, word(rt, object + 0xE0u) | 0x4000u);
        const u32 blank = 0x08CE29F0u;
        if (magnitude > 0x481907FE) {
            give(ctx, 1u);
            call(rt, ctx, 0x089DB5CCu, {object, word(rt, self + 0x23Cu)});
            for (u32 slot = 0u; slot != 0xEu; slot += 2u) {
                const u32 atlas = word(rt, text);
                const u32 rows = glyph_rows_r2050(rt, atlas);
                const u32 offset = (0x2Du - (rows - 1u)) << 4;
                give(ctx, offset);
                set_quad_r2050(rt, ctx, {object, slot, rows}, atlas + offset);
            }
            set_quad_r2050(rt, ctx, {object, 0xEu}, blank);
            set_quad_r2050(rt, ctx, {object, 0x10u}, blank);
            oversized = true;
        } else {
            // Splits `number` into its last digit in the given base and the rest.
            s32 number = magnitude;
            s32 digit;
            const auto next_digit = [&](s32 base) {
                digit = number % base;
                number /= base;
            };
            if (magnitude > 5999999) {
                number = 599999;
                digit = 9;
            } else {
                next_digit(10);
            }
            for (u32 slot = 0u; slot != 0xCu; slot += 2u) {
                if (slot != 0u) next_digit(slot == 8u ? 6 : 10);
                const u32 atlas = word(rt, text);
                const u32 rows = glyph_rows_r2050(rt, atlas);
                const u32 offset = (static_cast<u32>(digit) - (rows - 1u)) << 4;
                const u32 base = atlas + offset;
                if (slot <= 2u) {
                    give(ctx, offset);
                    set_quad_r2050(rt, ctx, {object, slot, base, rows}, base + 0x300u);
                } else {
                    give(ctx, base + 0x300u);
                    if (slot == 8u) set_quad_r2050(rt, ctx, {object, slot}, base + 0x300u);
                    else set_quad_r2050(rt, ctx, {object, slot, base}, base + 0x300u);
                }
            }
            // The last digit of the time is left blank when it is zero.
            next_digit(10);
            u32 record = blank;
            if (digit != 0) {
                const u32 atlas = word(rt, text);
                record = atlas + ((static_cast<u32>(digit) - (glyph_rows_r2050(rt, atlas) - 1u)) << 4) + 0x300u;
            }
            give(ctx, record);
            set_quad_r2050(rt, ctx, {object, 0xCu}, record);

            s32 units = 9, tens = 9;
            if (remaining < 100) {
                units = remaining % 10;
                tens = remaining / 10;
            }
            {
                const u32 atlas = word(rt, text);
                const u32 rows = glyph_rows_r2050(rt, atlas);
                const u32 offset = (static_cast<u32>(units) - (rows - 1u)) << 4;
                give(ctx, offset);
                set_quad_r2050(rt, ctx, {object, 0xEu, atlas + offset, rows}, atlas + offset + 0x300u);
            }
            record = blank;
            if (tens != 0) {
                const u32 atlas = word(rt, text);
                record = atlas + ((static_cast<u32>(tens) - (glyph_rows_r2050(rt, atlas) - 1u)) << 4) + 0x300u;
            }
            give(ctx, record);
            set_quad_r2050(rt, ctx, {object, 0x10u}, record);
            {
                const u32 atlas = word(rt, text);
                const u32 rows = glyph_rows_r2050(rt, atlas);
                const u32 offset = (0x3Bu - rows) << 4;
                give(ctx, offset);
                set_quad_r2050(rt, ctx, {object, 0x12u, rows}, atlas + offset);
                last_rows = rows;
            }
            compared = word(rt, frame.at(0x0u));  // reloaded from the frame: the calls may have changed it
            if (value < 0) {
                const u32 tables = word(rt, self + 0x23Cu);
                give(ctx, tables);
                table = tables + 0x40u;
            } else if (static_cast<u32>(value) != compared) {
                table = word(rt, self + 0x23Cu);
            } else {
                const u32 tables = word(rt, self + 0x23Cu);
                give(ctx, tables);
                table = tables + 0x60u;
            }
        }
    }
    if (oversized) {
        // The last blank quad is sent after the frame is closed.
        const u32 blank = 0x08CE29F0u;
        tail_call_float_r2050(ctx, 0x089DB078u, {object, 0x12u},
                              {float_at(rt, blank), float_at(rt, blank + 4u), float_at(rt, blank + 8u), float_at(rt, blank + 0xCu)});
        return;
    }
    tail_call(ctx, 0x089DB5CCu, {object, table, last_rows, compared});
}

} // namespace st_088107A4_r2050
} // namespace gt::game

GT_DECOMP(0x088107A4u, gt::game::st_088107A4_r2050::func_088107A4, gt::ReturnKind::Word);
