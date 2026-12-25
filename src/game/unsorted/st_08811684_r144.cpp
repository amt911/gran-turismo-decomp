// Structured rewrites of functions from 08811684 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08811684_r144 {

using namespace gt::game::structured;

// Lays out a lap time (milliseconds) as glyphs of the font self+0x224 in the text object (nothing when text is null):
// rebuilds the layout (20 slots with a sign column, else 18) when the window's slot count differs, then draws the
// digits with 0x089DB078 (seven dashes past 336 hours) and ends in the tail call 0x089DB5CC.
void func_08811684(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const s32 time = static_cast<s32>(argument(ctx, 2));
    const u32 unsigned_tail = argument(ctx, 3);
    const u32 signed_tail = argument(ctx, 4);
    const u32 sign_mode = argument(ctx, 5);
    if (text == 0u) return;
    u32 tail;
    {
        GuestFrame frame(ctx, 0x50u);
        put(rt, frame.at(0u), unsigned_tail);
        const u32 slots = sign_mode != 0u ? 0x14u : 0x12u;
        const s32 rest = std::max(time, -time);  // INT32_MIN stays INT32_MIN, as `max`
        const u32 font = self + 0x224u;
        if (call(rt, ctx, 0x089DDC94u, {text}) != slots) {
            put(rt, text + 0xE8u, 6u);
            call(rt, ctx, 0x089DE054u, {text, slots});
            call(rt, ctx, 0x089DE1BCu, {text, slots});
            float x = call_float(rt, ctx, 0x0880E024u, {font, text, 0xCu, 0x30u}, {0.0f, 0.0f}) + 0.0f;
            x += call_float(rt, ctx, 0x0880E024u, {font, text, 0xAu, 0x30u}, {x, 0.0f});
            x += call_float(rt, ctx, 0x0880E024u, {font, text, 0xEu, 0x27u}, {x, 0.0f});
            x += call_float(rt, ctx, 0x0880E024u, {font, text, 8u, 0x30u}, {x, 0.0f});
            x += call_float(rt, ctx, 0x0880E024u, {font, text, 6u, 0x30u}, {x, 0.0f});
            x += call_float(rt, ctx, 0x0880E024u, {font, text, 0x10u, 0x2Eu}, {x, 0.0f});
            x += call_float(rt, ctx, 0x0880E024u, {font, text, 4u, 0x30u}, {x, 0.0f});
            const float last = x + call_float(rt, ctx, 0x0880E024u, {font, text, 2u, 0x30u}, {x, 0.0f});
            call_float(rt, ctx, 0x0880E024u, {font, text, 0u, 0x30u}, {last, 0.0f});
            if (sign_mode == 1u) {
                call_float(rt, ctx, 0x0880E024u, {font, text, 0x12u, 0x2Du}, {0.0f, 0.0f});
            } else if (sign_mode == 2u) {
                call_float(rt, ctx, 0x0880E024u, {font, text, 0x12u, 0x2Au}, {-19.0f, 0.5f});
            }
            put(rt, text + 0xE0u, word(rt, text + 0xE0u) | 0x4000u);
        }
        const auto first_code = [&] { return ctx.fpu_float_to_word(float_at(rt, word(rt, font) + 8u), 1u); };
        const auto record_of = [&](u32 code, u32 first) { return word(rt, font) + (code - (first - 1u)) * 16u; };
        // 0x089DB078(text, slot, ...) with the four floats of the record at `record`
        const auto glyph = [&](std::initializer_list<u32> arguments, u32 record) {
            call_float(rt, ctx, 0x089DB078u, arguments,
                       {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
        };
        if (static_cast<s32>(0x481907FEu) < rest) {
            for (u32 slot = 0u; slot != 0xEu; slot += 2u) {
                const u32 first = first_code();
                give(ctx, (0x2Eu - first) * 16u);
                glyph({text, slot, first}, record_of(0x2Du, first));
            }
            tail = word(rt, self + 0x23Cu);
        } else {
            s32 value = rest;
            s32 digit;
            if (static_cast<s32>(0x005B8D7Fu) < value) {
                value = 0x927BF;
                digit = 9;
            } else {
                digit = value % 10;
                value /= 10;
            }
            float sign_x = -8.0f;
            {
                const u32 first = first_code();
                const u32 base = record_of(static_cast<u32>(digit), first);
                glyph({text, 0u, base, first}, base + 0x300u);
            }
            {
                const u32 first = first_code();
                const s32 next = value / 10;
                const u32 base = record_of(static_cast<u32>(value - next * 10), first);
                glyph({text, 2u, base, first}, base + 0x300u);
                value = next;
            }
            {
                const u32 first = first_code();
                const s32 next = value / 10;
                const u32 base = record_of(static_cast<u32>(value - next * 10), first);
                glyph({text, 4u, base}, base + 0x300u);
                value = next;
            }
            {
                const u32 first = first_code();
                const s32 next = value / 10;
                const u32 base = record_of(static_cast<u32>(value - next * 10), first);
                glyph({text, 6u, base}, base + 0x300u);
                value = next;
            }
            {
                const u32 first = first_code();
                const s32 next = value / 6;
                const u32 base = record_of(static_cast<u32>(value - next * 6), first);
                glyph({text, 8u}, base + 0x300u);
                value = next;
            }
            {
                const u32 first = first_code();
                const s32 next = value / 10;
                const u32 base = record_of(static_cast<u32>(value - next * 10), first);
                glyph({text, 0xAu, base}, base + 0x300u);
                value = next;
            }
            if (value == 0) sign_x = 2.0f;
            {
                const s32 tens = value % 10;
                u32 record = 0x08CE29F0u;
                if (tens != 0) record = record_of(static_cast<u32>(tens), first_code()) + 0x300u;
                glyph({text, 0xCu}, record);
            }
            if (sign_mode == 1u) {
                const u32 first = first_code();
                const u32 base = record_of(time < 0 ? 0x2Du : 0x2Bu, first);
                glyph({text, 0x12u, base, first}, base);
                call_float(rt, ctx, 0x089DAEA0u, {text, 0x12u}, {sign_x, 0.0f, 9.0f, 16.0f});
            }
            give(ctx, time < 0 ? 1u : 0u);
            tail = time < 0 ? signed_tail : word(rt, frame.at(0u));
        }
    }
    tail_call(ctx, 0x089DB5CCu, {text, tail});
}

// Registers an error table: with a0 == 1 gives v0 = 0xFFFF, and when a1 is also 0xFFFF it logs two messages
// (0x08B2095C) and tail-calls 0x08A92114 with the handler table; otherwise v0 is 1 (or 0xFFFF after a0 == 1).
void func_08817A68(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0);
    const u32 code = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (selector != 1u) {
            give(ctx, 1u);
            return;
        }
        give(ctx, 0xFFFFu);
        if (code != 0xFFFFu) return;
        call(rt, ctx, 0x08B2095Cu, {0x08CE2AA4u, 0x08C87DD0u, 5u});
        call(rt, ctx, 0x08B2095Cu, {0x08CE2A9Cu, 0x08C87DA8u, 5u});
    }
    tail_call(ctx, 0x08A92114u, {0x08CE2A80u, 0x08C98D3Cu, 0x1Cu, 0x08817A1Cu, 0x08818C2Cu, 0x08817A40u});
}

// For every row (0x22 bytes, pointer at table + 0x30, row count at table + 0) and each of its 32 entries with a flag nibble set, counts
// those that 0x0881A8C0 does not know yet and, when `limit` is zero, records them with 0x0881B758. Returns the count.
void func_0881B820(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 limit = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const s32 rows = s32_at(rt, table);
    put(rt, frame.at(8u), limit);
    put(rt, frame.at(0u), static_cast<u32>(rows));
    put(rt, frame.at(4u), 0u);
    if (rows > 0) {
        s32 row = 0;
        u32 offset = 0u;
        do {
            for (u32 entry = 0u; entry < 0x20u; ++entry) {
                const u32 record = word(rt, table + 0x30u) + offset;
                if ((u8_at(rt, record + entry + 2u) & 0xFu) == 0u) continue;
                const u32 key = u16_at(rt, record);
                // A nonzero answer ends the row.
                if (call(rt, ctx, 0x0892C810u, {0x08C98F20u, record, key, 0u}) != 0u) break;
                // a1 is left as the previous call left it.
                const s32 known = signed_of(call(rt, ctx, 0x0881A8C0u, {self, argument(ctx, 1), key, 0u, entry}));
                if (known > 0) continue;
                put(rt, frame.at(4u), word(rt, frame.at(4u)) + 1u);
                if (word(rt, frame.at(8u)) == 0u) call(rt, ctx, 0x0881B758u, {self, argument(ctx, 1), key, 0u, entry});
            }
            ++row;
            offset += 0x22u;
        } while (s32_at(rt, frame.at(0u)) != row);
    }
    give(ctx, word(rt, frame.at(4u)));
}

} // namespace st_08811684_r144
} // namespace gt::game

GT_DECOMP(0x08811684u, gt::game::st_08811684_r144::func_08811684, gt::ReturnKind::Word);
GT_DECOMP(0x08817A68u, gt::game::st_08811684_r144::func_08817A68, gt::ReturnKind::Word);
GT_DECOMP(0x0881B820u, gt::game::st_08811684_r144::func_0881B820, gt::ReturnKind::Word);
