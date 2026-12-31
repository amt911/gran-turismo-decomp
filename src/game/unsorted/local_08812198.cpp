// Functions that share the helpers of this file.
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The FPU multiply and add with a fixed choice of which not-a-number survives: that of the first factor.
float product(float first, float second) {
    if (std::isnan(first)) return first + first;
    return psp_mul(first, second);
}
float sum(float first, float second) {
    if (std::isnan(first)) return first + first;
    return first + second;
}

} // namespace

// Lays out a number of up to seven digits in the text object `text` (nothing without one) with the font at self+0x224, building
// the 14-slot layout first if needed. A negative value shows dashes and ends with self+0x23C; otherwise the unused leading
// digits are drawn flat and it ends with `tail`.
GT_FUNCTION(0x08812198u, draw_number_digits, Void, (Game &game, Ptr<Object_0880DBCC> self, Ptr<mImageShape> text, u32 number, Ptr<Object_08811684_3> tail)) {
    if (text == 0u) return;
    const s32 value = signed_of(number);
    GT_FRAME(0x70u);
    const Ptr<Object_0880E0F8> font = address_of(self->font);
    const auto first_code = [&](Ptr<Object_0880E0F8_row> data) { return truncated_word(data->glyphs[0u].z); };
    if (get_vertex_count(game, text) != 0xEu) {
        const Ptr<Object_0880E0F8_row> table = font->row_table;
        const float height_scale = table->glyphs[0u].y;
        const float scale = table->glyphs[0u].x;
        const Ptr<Object_08812198_zero> zero = table - (first_code(table) - 1u) * 16u;
        const float glyph_height = product(zero->f30C, height_scale);
        text->digit_count = 6u;
        resize_vertices(game, text, 0xEu);
        resize_texture_coords(game, text, 0xEu);
        float x = 0.0f;
        float before_last = 0.0f;
        for (u32 slot = 0xEu; slot != 0u;) {
            slot -= 2u;
            const Ptr<Object_0880E0F8_row> data = font->row_table;
            const Ptr<Vector3> record = data - (first_code(data) - 1u) * 16u + 0x300u;
            set_texcoord_rect(game, text, slot, record->x, record->y, 0.0f, 0.0f);
            const float width = product(scale, record->z);
            if (slot == 0xCu) {
                set_vertex_rect(game, text, slot, 0.0f, 0.0f, width, glyph_height);
                x = width + 0.0f;
            } else if (slot == 2u) {
                before_last = width;
                set_vertex_rect(game, text, slot, x, 0.0f, width, glyph_height);
            } else if (slot == 0u) {
                set_vertex_rect(game, text, slot, sum(x, before_last), 0.0f, width, glyph_height);
            } else {
                set_vertex_rect(game, text, slot, x, 0.0f, width, glyph_height);
                x = sum(x, width);
            }
        }
        text->flags |= 0x4000u;
    }
    if (value < 0) {
        for (u32 slot = 0u; slot != 0xEu; slot += 2u) {
            const Ptr<Object_0880E0F8_row> data = font->row_table;
            const Ptr<Vector4> record = address_of(data->glyphs[0x2Du - (first_code(data) - 1u)]);
            const float u = record->x;
            const float v = record->y;
            if (slot < 6u) {
                set_texcoord_rect(game, text, slot, u, v, record->z, record->w);
            } else {
                set_texcoord_rect(game, text, slot, u, v, 0.0f, 0.0f);
            }
        }
        const Ptr<Object_08811684_3> dash_end = self->color;
        frame.close();
        set_color_2(game, text, dash_end);
        return;
    }
    u32 rest = static_cast<u32>(std::min(value, 0x98967F));
    bool leading = false;
    for (u32 slot = 0u; slot != 0xEu; slot += 2u) {
        const u64 division = divide_with_remainder(game, rest, 10u);
        const u32 quotient_left = static_cast<u32>(division);
        const u32 digit = static_cast<u32>(division >> 32);
        rest = quotient_left;
        const Ptr<Object_0880E0F8_row> data = font->row_table;
        const Ptr<Vector4> record = address_of(data->digit_glyphs[digit - (first_code(data) - 1u)]);
        const float u = record->x;
        const float v = record->y;
        if (leading) {
            set_texcoord_rect(game, text, slot, u, v, 0.0f, 0.0f);
        } else {
            set_texcoord_rect(game, text, slot, u, v, record->z, record->w);
        }
        if (!(0 < signed_of(quotient_left))) leading = true;
    }
    frame.close();
    set_color_2(game, text, tail);
}

} // namespace gt::game
