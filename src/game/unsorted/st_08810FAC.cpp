// Structured rewrites of functions from 08810FAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08810FACu, draw_number_and_count, Void, (Game &game, Ptr<Object_0880DBCC> owner, Ptr<mImageShape> object, u32 raw_value, u32 other, s32 highest, s32 lowest)) {
    const s32 value = static_cast<s32>(raw_value);
    GT_FRAME(0x80u);
    if (object == 0u) return;
    const s32 digits = highest - lowest - 1;
    if (digits <= 0) {
        const u32 flags = object->flags & ~0x4000u;
        object->flags = flags;
        return;
    }

    const Ptr<Object_08810FAC_table> table = pointer_cast<Object_08810FAC_table>(owner->font.row_table);
    const float width_scale = table->width_table[0u].x;
    const float height_scale = table->width_table[0u].y;
    const u32 count = static_cast<u32>(gt::trunc_word(table->width_table[0u].z));
    const float lift = psp_mul(float_at(game, table - ((count - 1u) << 4) + 0x30Cu), height_scale);
    const u32 magnitude = static_cast<u32>(std::max<s32>(value, static_cast<s32>(0u - raw_value)));
    const s32 glyph_count = gt::trunc_word(table->width_table[0u].z);

    if (get_vertex_count(game, object) != 0x14u) {
        object->digit_count = 6u;
        resize_vertices(game, object, 0x14u);
        resize_texture_coords(game, object, 0x14u);

        // Seven fixed slots, all drawing record 0.
        const auto fixed_slot = [&](u32 slot, float x) -> float {
            const Ptr<Object_08810FAC_table> table_now = pointer_cast<Object_08810FAC_table>(owner->font.row_table);
            const u32 count_now = static_cast<u32>(gt::trunc_word(table_now->width_table[0u].z));
            const Ptr<Vector3> glyph_record = table_now - ((count_now - 1u) << 4) + 0x300u;
            set_texcoord_rect(game, object, slot, glyph_record->x, glyph_record->y, 0.0f, 0.0f);
            const float scaled = width_scale * glyph_record->z;
            set_vertex_rect(game, object, slot, x, 0.0f, scaled, lift);
            return scaled;
        };
        float offset = fixed_slot(0xCu, 0.0f) + 0.0f;
        offset += fixed_slot(0xAu, offset);
        offset += fixed_slot(8u, offset);
        offset += fixed_slot(6u, offset);
        offset += fixed_slot(4u, offset);
        const float last_width = fixed_slot(2u, offset);
        (void)fixed_slot(0u, offset + last_width);

        float answer = set_scaled_glyph_quad(game, address_of(owner->font), object, 0x10u, 0x30u, -25.0f, 1.0f, 0.9f);
        answer = set_scaled_glyph_quad(game, address_of(owner->font), object, 0x0Eu, 0x30u, answer, 1.0f, 0.9f);
        set_scaled_glyph_quad(game, address_of(owner->font), object, 0x12u, 0x3Au, answer, 1.0f, 0.9f);
    }

    // Mark the display as shown.
    const u32 shown = object->flags | 0x4000u;
    object->flags = shown;

    // The value shown, capped at 9999999.
    u32 capped = 9999999u;
    if (!(9999999 < static_cast<s32>(magnitude))) {
        capped = static_cast<u32>(std::max<s32>(static_cast<s32>(magnitude), static_cast<s32>(0u - magnitude)));
    }

    // Seven digit slots: each iteration takes the next digit and draws it.
    u32 number = capped;
    bool reached_last = false;
    for (u32 slot = 0u; slot != 0xEu; slot += 2u) {
        const u64 both = divide_with_remainder(game, number, 0xAu);
        const u32 quotient = static_cast<u32>(both);
        const u32 digit = static_cast<u32>(both >> 32);
        number = quotient;
        const Ptr<Object_08810FAC_table> table_now = pointer_cast<Object_08810FAC_table>(owner->font.row_table);
        const u32 count_now = static_cast<u32>(gt::trunc_word(table_now->width_table[0u].z));
        const Ptr<Vector4> glyph_record = address_of(table_now->glyph_records[digit - (count_now - 1u)]);
        if (reached_last) {
            set_texcoord_rect(game, object, slot, glyph_record->x, glyph_record->y, 0.0f, 0.0f);
        } else {
            set_texcoord_rect(game, object, slot, glyph_record->x, glyph_record->y, glyph_record->z, glyph_record->w);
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
        const Ptr<Object_08810FAC_table> table_now = pointer_cast<Object_08810FAC_table>(owner->font.row_table);
        const u32 count_now = static_cast<u32>(gt::trunc_word(table_now->width_table[0u].z));
        const Ptr<Vector4> glyph_record = address_of(table_now->glyph_records[static_cast<u32>(units) - (count_now - 1u)]);
        set_texcoord_rect(game, object, 0xEu, glyph_record->x, glyph_record->y, glyph_record->z, glyph_record->w);
    }
    {
        const Ptr<Object_08810FAC_table> table_now = pointer_cast<Object_08810FAC_table>(owner->font.row_table);
        const u32 count_now = static_cast<u32>(gt::trunc_word(table_now->width_table[0u].z));
        const Ptr<Vector4> glyph_record = tens != 0 ? address_of(table_now->glyph_records[static_cast<u32>(tens) - (count_now - 1u)]) : &g_blank_display_record;
        set_texcoord_rect(game, object, 0x10u, glyph_record->x, glyph_record->y, glyph_record->z, glyph_record->w);
    }
    {
        // The mark after the digits comes from the table at +0 (no +0x300 offset).
        const Ptr<Object_08810FAC_table> table_now = pointer_cast<Object_08810FAC_table>(owner->font.row_table);
        const u32 count_now = static_cast<u32>(gt::trunc_word(table_now->width_table[0u].z));
        const Ptr<Vector4> glyph_record = address_of(table_now->width_table[0x3Bu - count_now]);
        set_texcoord_rect(game, object, 0x12u, glyph_record->x, glyph_record->y, glyph_record->z, glyph_record->w);
    }

    // Tail call: the owner's block, or +0x60 into it when both numbers are the same positive one.
    u32 block = owner->color;
    if (value > 0 && raw_value == other) {
        block += 0x60u;
    }
    frame.close();
    set_color_2(game, object, block);
}

} // namespace gt::game
