// Structured rewrites of functions from 08810FAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Redraws the display object a1 for the owner a0 (glyph table at +0x224): builds the fixed label slots and the
// digit slots for the capped magnitude of a2, then tail-calls 0x089DB5CC(object, owner's block).
GT_FUNCTION(0x08810FACu, func_08810FAC, Void, (Game &game, u32 owner, u32 object, u32 raw_value, u32 other, s32 highest, s32 lowest)) {
    const s32 value = static_cast<s32>(raw_value);
    Frame frame(game, 0x80u);
    if (object == 0u) return;
    const s32 digits = highest - lowest - 1;
    if (digits <= 0) {
        const u32 flags = word(game, object + 0xE0u) & ~0x4000u;
        put(game, object + 0xE0u, flags);
        return;
    }

    const u32 table = word(game, owner + 0x224u);
    const float width_scale = float_at(game, table);
    const float height_scale = float_at(game, table + 4u);
    const u32 count = static_cast<u32>(gt::trunc_word(float_at(game, table + 8u)));
    const float lift = psp_mul(float_at(game, table - ((count - 1u) << 4) + 0x30Cu), height_scale);
    const u32 magnitude = static_cast<u32>(std::max<s32>(value, static_cast<s32>(0u - raw_value)));
    const s32 glyph_count = gt::trunc_word(float_at(game, table + 8u));

    if (func_089DDC94(game, object) != 0x14u) {
        put(game, object + 0xE8u, 6u);
        func_089DE054(game, object, 0x14u);
        func_089DE1BC(game, object, 0x14u);

        // Seven fixed slots, all drawing record 0.
        const auto fixed_slot = [&](u32 slot, float x) -> float {
            const u32 table_now = word(game, owner + 0x224u);
            const u32 count_now = static_cast<u32>(gt::trunc_word(float_at(game, table_now + 8u)));
            const u32 glyph_record = table_now - ((count_now - 1u) << 4) + 0x300u;
            func_089DB078(game, object, slot, float_at(game, glyph_record), float_at(game, glyph_record + 4u), 0.0f, 0.0f);
            const float scaled = width_scale * float_at(game, glyph_record + 8u);
            func_089DAEA0(game, object, slot, x, 0.0f, scaled, lift);
            return scaled;
        };
        float offset = fixed_slot(0xCu, 0.0f) + 0.0f;
        offset += fixed_slot(0xAu, offset);
        offset += fixed_slot(8u, offset);
        offset += fixed_slot(6u, offset);
        offset += fixed_slot(4u, offset);
        const float last_width = fixed_slot(2u, offset);
        (void)fixed_slot(0u, offset + last_width);

        float answer = func_0880E0F8(game, owner + 0x224u, object, 0x10u, 0x30u, -25.0f, 1.0f, 0.9f);
        answer = func_0880E0F8(game, owner + 0x224u, object, 0x0Eu, 0x30u, answer, 1.0f, 0.9f);
        func_0880E0F8(game, owner + 0x224u, object, 0x12u, 0x3Au, answer, 1.0f, 0.9f);
    }

    // Mark the display as shown.
    const u32 shown = word(game, object + 0xE0u) | 0x4000u;
    put(game, object + 0xE0u, shown);

    // The value shown, capped at 9999999.
    u32 capped = 9999999u;
    if (!(9999999 < static_cast<s32>(magnitude))) {
        capped = static_cast<u32>(std::max<s32>(static_cast<s32>(magnitude), static_cast<s32>(0u - magnitude)));
    }

    // Seven digit slots: each iteration takes the next digit and draws it.
    u32 number = capped;
    bool reached_last = false;
    for (u32 slot = 0u; slot != 0xEu; slot += 2u) {
        const u64 both = func_08B77CD8(game, number, 0xAu);
        const u32 quotient = static_cast<u32>(both);
        const u32 digit = static_cast<u32>(both >> 32);
        number = quotient;
        const u32 table_now = word(game, owner + 0x224u);
        const u32 count_now = static_cast<u32>(gt::trunc_word(float_at(game, table_now + 8u)));
        const u32 glyph_record = table_now + ((digit - (count_now - 1u)) << 4) + 0x300u;
        if (reached_last) {
            func_089DB078(game, object, slot, float_at(game, glyph_record), float_at(game, glyph_record + 4u), 0.0f, 0.0f);
        } else {
            func_089DB078(game, object, slot, float_at(game, glyph_record), float_at(game, glyph_record + 4u), float_at(game, glyph_record + 8u), float_at(game, glyph_record + 0xCu));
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
        const u32 table_now = word(game, owner + 0x224u);
        const u32 count_now = static_cast<u32>(gt::trunc_word(float_at(game, table_now + 8u)));
        const u32 glyph_record = table_now + ((static_cast<u32>(units) - (count_now - 1u)) << 4) + 0x300u;
        func_089DB078(game, object, 0xEu, float_at(game, glyph_record), float_at(game, glyph_record + 4u), float_at(game, glyph_record + 8u), float_at(game, glyph_record + 0xCu));
    }
    {
        const u32 table_now = word(game, owner + 0x224u);
        const u32 count_now = static_cast<u32>(gt::trunc_word(float_at(game, table_now + 8u)));
        const u32 glyph_record = tens != 0 ? table_now + ((static_cast<u32>(tens) - (count_now - 1u)) << 4) + 0x300u
                                           : 0x08CE29F0u;
        func_089DB078(game, object, 0x10u, float_at(game, glyph_record), float_at(game, glyph_record + 4u), float_at(game, glyph_record + 8u), float_at(game, glyph_record + 0xCu));
    }
    {
        // The mark after the digits comes from the table at +0 (no +0x300 offset).
        const u32 table_now = word(game, owner + 0x224u);
        const u32 count_now = static_cast<u32>(gt::trunc_word(float_at(game, table_now + 8u)));
        const u32 glyph_record = table_now + ((0x3Bu - count_now) << 4);
        func_089DB078(game, object, 0x12u, float_at(game, glyph_record), float_at(game, glyph_record + 4u), float_at(game, glyph_record + 8u), float_at(game, glyph_record + 0xCu));
    }

    // Tail call: the owner's block, or +0x60 into it when both numbers are the same positive one.
    u32 block = word(game, owner + 0x23Cu);
    if (value > 0 && raw_value == other) {
        block += 0x60u;
    }
    frame.close();
    func_089DB5CC(game, object, block);
}

} // namespace gt::game
