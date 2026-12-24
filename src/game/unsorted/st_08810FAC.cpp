// Structured rewrites of functions from 08810FAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08810FAC {

using namespace gt::game::structured;

// Redraws the display object a1 for the owner a0 (glyph table at +0x224): builds the fixed label slots and the
// digit slots for the capped magnitude of a2, then tail-calls 0x089DB5CC(object, owner's block).
void func_08810FAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 raw_value = argument(ctx, 2);
    const s32 value = static_cast<s32>(raw_value);
    const u32 other = argument(ctx, 3);
    const s32 highest = static_cast<s32>(argument(ctx, 4));
    const s32 lowest = static_cast<s32>(argument(ctx, 5));
    GuestFrame frame(ctx, 0x80u);
    if (object == 0u) return;
    const s32 digits = highest - lowest - 1;
    if (digits <= 0) {
        const u32 flags = word(rt, object + 0xE0u) & ~0x4000u;
        put(rt, object + 0xE0u, flags);
        give(ctx, flags);
        return;
    }

    const u32 table = word(rt, owner + 0x224u);
    const float width_scale = float_at(rt, table);
    const float height_scale = float_at(rt, table + 4u);
    const u32 count = static_cast<u32>(gt::trunc_word(float_at(rt, table + 8u)));
    const float lift = psp_mul(float_at(rt, table - ((count - 1u) << 4) + 0x30Cu), height_scale);
    const u32 magnitude = static_cast<u32>(std::max<s32>(value, static_cast<s32>(0u - raw_value)));
    const s32 glyph_count = gt::trunc_word(float_at(rt, table + 8u));

    if (call(rt, ctx, 0x089DDC94u, {object, raw_value, static_cast<u32>(glyph_count)}) != 0x14u) {
        put(rt, object + 0xE8u, 6u);
        call(rt, ctx, 0x089DE054u, {object, 0x14u});
        call(rt, ctx, 0x089DE1BCu, {object, 0x14u});

        // Seven fixed slots, all drawing record 0.
        const auto fixed_slot = [&](u32 slot, float x) -> float {
            const u32 table_now = word(rt, owner + 0x224u);
            const u32 count_now = static_cast<u32>(gt::trunc_word(float_at(rt, table_now + 8u)));
            const u32 glyph_record = table_now - ((count_now - 1u) << 4) + 0x300u;
            call(rt, ctx, 0x089DB078u, {object, slot},
                 {float_at(rt, glyph_record), float_at(rt, glyph_record + 4u), 0.0f, 0.0f});
            const float scaled = width_scale * float_at(rt, glyph_record + 8u);
            call(rt, ctx, 0x089DAEA0u, {object, slot}, {x, 0.0f, scaled, lift});
            return scaled;
        };
        float offset = fixed_slot(0xCu, 0.0f) + 0.0f;
        offset += fixed_slot(0xAu, offset);
        offset += fixed_slot(8u, offset);
        offset += fixed_slot(6u, offset);
        offset += fixed_slot(4u, offset);
        const float last_width = fixed_slot(2u, offset);
        (void)fixed_slot(0u, offset + last_width);

        float answer = call_float(rt, ctx, 0x0880E0F8u, {owner + 0x224u, object, 0x10u, 0x30u}, {-25.0f, 1.0f, 0.9f});
        answer = call_float(rt, ctx, 0x0880E0F8u, {owner + 0x224u, object, 0x0Eu, 0x30u}, {answer, 1.0f, 0.9f});
        (void)call_float(rt, ctx, 0x0880E0F8u, {owner + 0x224u, object, 0x12u, 0x3Au}, {answer, 1.0f, 0.9f});
    }

    // Mark the display as shown.
    const u32 shown = word(rt, object + 0xE0u) | 0x4000u;
    put(rt, object + 0xE0u, shown);
    give(ctx, shown);

    // The value shown, capped at 9999999.
    u32 capped = 9999999u;
    if (!(9999999 < static_cast<s32>(magnitude))) {
        capped = static_cast<u32>(std::max<s32>(static_cast<s32>(magnitude), static_cast<s32>(0u - magnitude)));
    }

    // Seven digit slots: each iteration takes the next digit and draws it.
    u32 number = capped;
    bool reached_last = false;
    for (u32 slot = 0u; slot != 0xEu; slot += 2u) {
        const u32 quotient = call(rt, ctx, 0x08B77CD8u, {number, 0xAu});
        const u32 digit = given_high(ctx);
        number = quotient;
        const u32 table_now = word(rt, owner + 0x224u);
        const u32 count_now = static_cast<u32>(gt::trunc_word(float_at(rt, table_now + 8u)));
        const u32 glyph_record = table_now + ((digit - (count_now - 1u)) << 4) + 0x300u;
        if (reached_last) {
            call(rt, ctx, 0x089DB078u, {object, slot},
                 {float_at(rt, glyph_record), float_at(rt, glyph_record + 4u), 0.0f, 0.0f});
        } else {
            call(rt, ctx, 0x089DB078u, {object, slot},
                 {float_at(rt, glyph_record), float_at(rt, glyph_record + 4u), float_at(rt, glyph_record + 8u),
                  float_at(rt, glyph_record + 0xCu)});
        }
        if (!(static_cast<s32>(quotient) > 0)) reached_last = true;
    }

    // Tens and units of the digit count, or a pair of nines when it is 100 or more.
    s32 units = 9;
    s32 tens = 9;
    if (digits < 100) {
        tens = digits / 10;
        units = digits - tens * 10;
    }
    {
        const u32 table_now = word(rt, owner + 0x224u);
        const u32 count_now = static_cast<u32>(gt::trunc_word(float_at(rt, table_now + 8u)));
        const u32 glyph_record = table_now + ((static_cast<u32>(units) - (count_now - 1u)) << 4) + 0x300u;
        call(rt, ctx, 0x089DB078u, {object, 0xEu},
             {float_at(rt, glyph_record), float_at(rt, glyph_record + 4u), float_at(rt, glyph_record + 8u),
              float_at(rt, glyph_record + 0xCu)});
    }
    {
        const u32 table_now = word(rt, owner + 0x224u);
        const u32 count_now = static_cast<u32>(gt::trunc_word(float_at(rt, table_now + 8u)));
        const u32 glyph_record = tens != 0 ? table_now + ((static_cast<u32>(tens) - (count_now - 1u)) << 4) + 0x300u
                                           : 0x08CE29F0u;
        call(rt, ctx, 0x089DB078u, {object, 0x10u},
             {float_at(rt, glyph_record), float_at(rt, glyph_record + 4u), float_at(rt, glyph_record + 8u),
              float_at(rt, glyph_record + 0xCu)});
    }
    {
        // The mark after the digits comes from the table at +0 (no +0x300 offset).
        const u32 table_now = word(rt, owner + 0x224u);
        const u32 count_now = static_cast<u32>(gt::trunc_word(float_at(rt, table_now + 8u)));
        const u32 glyph_record = table_now + ((0x3Bu - count_now) << 4);
        call(rt, ctx, 0x089DB078u, {object, 0x12u},
             {float_at(rt, glyph_record), float_at(rt, glyph_record + 4u), float_at(rt, glyph_record + 8u),
              float_at(rt, glyph_record + 0xCu)});
    }

    // Tail call: the owner's block, or +0x60 into it when both numbers are the same positive one.
    u32 block = word(rt, owner + 0x23Cu);
    u32 result = raw_value;
    if (value > 0 && raw_value == other) {
        result = block;
        block += 0x60u;
    }
    give(ctx, result);
    tail_call(ctx, 0x089DB5CCu, {object, block});
}

} // namespace st_08810FAC
} // namespace gt::game

GT_DECOMP(0x08810FACu, gt::game::st_08810FAC::func_08810FAC, gt::ReturnKind::Word);
