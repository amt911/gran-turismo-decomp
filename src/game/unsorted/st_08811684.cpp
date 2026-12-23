// Structured rewrites of functions from 08811684 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08811684 {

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
    GuestFrame frame(ctx, 0x50u);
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
            glyph({text, slot, first}, record_of(0x2Du, first));
        }
        tail_call(ctx, 0x089DB5CCu, {text, word(rt, self + 0x23Cu)});
        return;
    }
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
    tail_call(ctx, 0x089DB5CCu, {text, time < 0 ? signed_tail : unsigned_tail});
}

// Lays out one key of an on-screen keyboard on the window self[0x48] (nothing when null): prepares the window (4 slots)
// when needed, draws the two halves of the key record self[0x23C] into the colour copy on the frame (alpha 0 when
// index < 0, else dimmed by self[0x10] when dim != 0; 1.0f or 0.5f when flag == 0) and the key's glyph.
void func_08812A8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    const u32 dim = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 window = word(rt, self + 0x48u);
    if (window == 0u) return;
    const u32 list = self + 0x21Cu;
    if (call(rt, ctx, 0x089DDC94u, {window}) != 4u) {
        put(rt, window + 0xE8u, 6u);
        call(rt, ctx, 0x089DCCD0u, {window, 4u});
        call(rt, ctx, 0x089DE054u, {window, 4u});
        call(rt, ctx, 0x089DE1BCu, {window, 4u});
        call_float(rt, ctx, 0x0880E024u, {list, window, 0u, 0x30u}, {7.0f, 8.0f});
        call(rt, ctx, 0x089DB204u, {window, 1u, word(rt, self + 0x23Cu) + 0x40u});
        call_float(rt, ctx, 0x0880E024u, {list, window, 2u, 0x30u}, {31.0f, 8.0f});
        call(rt, ctx, 0x089DB204u, {window, 3u, word(rt, self + 0x23Cu) + 0x20u});
    }
    const u32 colour = frame.at(0u);
    call(rt, ctx, 0x0896418Cu, {colour, word(rt, self + 0x23Cu) + 0x40u});
    const auto glyph = [&](u32 table, u32 entry_index, u32 slot) {
        const u32 rows = ctx.fpu_float_to_word(float_at(rt, table + 8u), 1u);
        const u32 record = table + (entry_index - (rows - 1u)) * 16u + 0x300u;
        call_float(rt, ctx, 0x089DB078u, {window, slot},
                   {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
    };
    if (static_cast<s32>(index) < 0) {
        put(rt, colour + 0xCu, 0u);
    } else {
        if (dim != 0u) {
            const u32 scaled = (word(rt, self + 0x10u) << 4u) & 0xFFu;
            put_float(rt, colour + 0xCu, static_cast<float>(static_cast<s32>(scaled)) / 255.0f);
        }
        glyph(word(rt, self + 0x21Cu), index, 0u);
    }
    call(rt, ctx, 0x089DB204u, {window, 1u, colour});
    u32 selected;
    if (key == 0x4Eu) selected = 0xBu;
    else if (key == 0x52u) selected = 0xCu;
    else if (key == 0x44u) selected = 0xAu;
    else selected = key - 0x30u;
    call(rt, ctx, 0x089641C4u, {colour, word(rt, self + 0x23Cu) + 0x20u});
    put_float(rt, colour + 0xCu, flag != 0u ? 1.0f : 0.5f);
    glyph(word(rt, list), selected, 2u);
    call(rt, ctx, 0x089DB204u, {window, 3u, colour});
}

// Builds a new object on the frame with 0x0880F0C0(frame, holder) (null is an error, 0x08A5BB7C), hands (first, second)
// to its owned member at +0xE8 (0x08813284) and releases the record (0x08A5B9EC); v0 is the release's result.
void func_088152F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0880F0C0u, {frame.at(0u), holder});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C986F4u});
    call(rt, ctx, 0x08813284u, {word(rt, object + 0xE8u), first, second});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Registers an error table: with a0 == 1 gives v0 = 0xFFFF, and when a1 is also 0xFFFF it logs two messages
// (0x08B2095C) and tail-calls 0x08A92114 with the handler table; otherwise v0 is 1 (or 0xFFFF after a0 == 1).
void func_08817A68(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    u32 result = 1u;
    if (selector == 1u) {
        result = 0xFFFFu;
        if (arg1 == 0xFFFFu) {
            call(rt, ctx, 0x08B2095Cu, {0x08CE2AA4u, 0x08C87DD0u, 5u});
            call(rt, ctx, 0x08B2095Cu, {0x08CE2A9Cu, 0x08C87DA8u, 5u});
            give(ctx, result);
            tail_call(ctx, 0x08A92114u,
                      {0x08CE2A80u, 0x08C98D3Cu, 0x1Cu, 0x08817A1Cu, 0x08818C2Cu, 0x08817A40u});
            return;
        }
    }
    give(ctx, result);
}

// Builds a call description on the frame (type 2 at +4, a1 as the first word, a2/a3/t0 as bytes at +5..+7, t1 at +8)
// and passes it to 0x08818168 with a0 unchanged.
void func_08818264(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xB0u);
    put(rt, frame.at(0u), argument(ctx, 1));
    put8(rt, frame.at(4u), 2u);
    put8(rt, frame.at(5u), argument(ctx, 2));
    put8(rt, frame.at(6u), argument(ctx, 3));
    put8(rt, frame.at(7u), argument(ctx, 4));
    put(rt, frame.at(8u), argument(ctx, 5));
    call(rt, ctx, 0x08818168u, {self, frame.at(0u)});
}

// Builds a call description on the frame out of the argument registers (type 1 at +4, a1 at +0, a2 at +5, t0 at +8,
// t2 at +0xC, t3 at +0x10), fills +0x14 with 0x08B7C830(*stack[0], 0x80) and passes it to 0x08818168(self, block).
void func_088183D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xB0u);
    const u32 source = word(rt, frame.at(0xB0u));
    put(rt, frame.at(0u), argument(ctx, 1));
    put8(rt, frame.at(4u), 1u);
    put8(rt, frame.at(5u), argument(ctx, 2));
    put(rt, frame.at(8u), argument(ctx, 4));
    put8(rt, frame.at(0xCu), argument(ctx, 6));
    put(rt, frame.at(0x10u), argument(ctx, 7));
    call(rt, ctx, 0x08B7C830u, {frame.at(0x14u), word(rt, source), 0x80u});
    call(rt, ctx, 0x08818168u, {self, frame.at(0u)});
}

} // namespace st_08811684
} // namespace gt::game

GT_DECOMP(0x08811684u, gt::game::st_08811684::func_08811684, gt::ReturnKind::Word);
GT_DECOMP(0x08812A8Cu, gt::game::st_08811684::func_08812A8C, gt::ReturnKind::Word);
GT_DECOMP(0x088152F8u, gt::game::st_08811684::func_088152F8, gt::ReturnKind::Word);
GT_DECOMP(0x08817A68u, gt::game::st_08811684::func_08817A68, gt::ReturnKind::Word);
GT_DECOMP(0x08818264u, gt::game::st_08811684::func_08818264, gt::ReturnKind::Word);
GT_DECOMP(0x088183D4u, gt::game::st_08811684::func_088183D4, gt::ReturnKind::Word);
