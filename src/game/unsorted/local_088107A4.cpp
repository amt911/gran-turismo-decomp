// Functions that share the helpers of this file.
#include "gt/globals/08CE2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Rows of the digit atlas: the float at +8 of the atlas, truncated.
u32 glyph_rows(Game &game, u32 atlas) {
    return truncated_word(float_at(game, atlas + 8u));
}
// Gives quad `slot` of `object` the rectangle stored as four floats at `record`.
void set_quad(Game &game, u32 object, u32 slot, u32 record) {
    set_texcoord_rect(game, object, slot, float_at(game, record), float_at(game, record + 4u), float_at(game, record + 8u),
                  float_at(game, record + 0xCu));
}

} // namespace

// Draws the time-like number `value` and the count high_limit - low_limit - 1 into the quads of `object` (text at self + 0x224,
// tables at self + 0x23C); `compared` picks the table of the final call when it equals value.
GT_FUNCTION(0x088107A4u, draw_time_and_count, Void, (Game &game, Ptr<Object_088107A4> self, Ptr<mImageShape> object, u32 value, u32 compared, u32 high_limit, u32 low_limit)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = compared;  // read back before the final call
    if (object == 0u) return;
    const s32 remaining = signed_of(high_limit - low_limit - 1u);
    if (signed_of(low_limit) > 0 && remaining <= 0) {
        object->flags &= ~(1u << 14);
        return;
    }
    const u32 negated = 0u - value;
    const s32 magnitude = signed_of(value) >= signed_of(negated) ? signed_of(value) : signed_of(negated);
    const Ptr<Object_0880E0F8> text = address_of(self->text);
    if (get_vertex_count(game, object) != 0x18u) {
        object->digit_count = 6u;
        resize_vertices(game, object, 0x18u);
        resize_texture_coords(game, object, 0x18u);
        float x = set_glyph_quad(game, pointer_cast<Object_0880E024>(text), object, 0xCu, 0x30u, 0.0f, 0.0f) + 0.0f;
        x += set_glyph_quad(game, pointer_cast<Object_0880E024>(text), object, 0xAu, 0x30u, x, 0.0f);
        x += set_glyph_quad(game, pointer_cast<Object_0880E024>(text), object, 0x14u, 0x27u, x, 0.0f);
        x += set_glyph_quad(game, pointer_cast<Object_0880E024>(text), object, 0x8u, 0x30u, x, 0.0f);
        x += set_glyph_quad(game, pointer_cast<Object_0880E024>(text), object, 0x6u, 0x30u, x, 0.0f);
        x += set_glyph_quad(game, pointer_cast<Object_0880E024>(text), object, 0x16u, 0x2Eu, x, 0.0f);
        x += set_glyph_quad(game, pointer_cast<Object_0880E024>(text), object, 0x4u, 0x30u, x, 0.0f);
        const float step = set_glyph_quad(game, pointer_cast<Object_0880E024>(text), object, 0x2u, 0x30u, x, 0.0f);
        set_glyph_quad(game, pointer_cast<Object_0880E024>(text), object, 0u, 0x30u, x + step, 0.0f);
        const float last = set_scaled_glyph_quad(game, text, object, 0x10u, 0x30u, -25.0f, 1.0f, 0.9f);
        const float previous = set_scaled_glyph_quad(game, text, object, 0xEu, 0x30u, last, 1.0f, 0.9f);
        set_scaled_glyph_quad(game, text, object, 0x12u, 0x3Au, previous, 1.0f, 0.9f);
    }
    object->flags |= 0x4000u;
    const Ptr<Vector4> blank = &g_blank_display_record;
    if (magnitude > 0x481907FE) {
        // Too large to draw: every quad is blanked.
        set_color_2(game, object, self->color);
        for (u32 slot = 0u; slot != 0xEu; slot += 2u) {
            const Ptr<Object_0880E0F8_row> atlas = text->row_table;
            const u32 rows = glyph_rows(game, atlas);
            set_quad(game, object, slot, atlas + ((0x2Du - (rows - 1u)) << 4));
        }
        set_quad(game, object, 0xEu, blank);
        set_quad(game, object, 0x10u, blank);
        const float x = blank->x;
        const float y = blank->y;
        const float w = blank->z;
        const float h = blank->w;
        frame.close();
        return set_texcoord_rect(game, object, 0x12u, x, y, w, h);
    }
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
        const Ptr<Object_0880E0F8_row> atlas = text->row_table;
        const u32 rows = glyph_rows(game, atlas);
        set_quad(game, object, slot, atlas + ((static_cast<u32>(digit) - (rows - 1u)) << 4) + 0x300u);
    }
    // The last digit of the time is left blank when it is zero.
    next_digit(10);
    Ptr<Vector4> record = blank;
    if (digit != 0) {
        const Ptr<Object_0880E0F8_row> atlas = text->row_table;
        record = address_of(atlas->digit_glyphs[static_cast<u32>(digit) - (glyph_rows(game, atlas) - 1u)]);
    }
    set_quad(game, object, 0xCu, record);

    s32 units = 9;
    s32 tens = 9;
    if (remaining < 100) {
        units = remaining % 10;
        tens = remaining / 10;
    }
    const Ptr<Object_0880E0F8_row> units_atlas = text->row_table;
    const u32 units_rows = glyph_rows(game, units_atlas);
    set_quad(game, object, 0xEu, units_atlas + ((static_cast<u32>(units) - (units_rows - 1u)) << 4) + 0x300u);
    record = blank;
    if (tens != 0) {
        const Ptr<Object_0880E0F8_row> atlas = text->row_table;
        record = address_of(atlas->digit_glyphs[static_cast<u32>(tens) - (glyph_rows(game, atlas) - 1u)]);
    }
    set_quad(game, object, 0x10u, record);
    const Ptr<Object_0880E0F8_row> atlas = text->row_table;
    const u32 rows = glyph_rows(game, atlas);
    set_quad(game, object, 0x12u, atlas + ((0x3Bu - rows) << 4));

    const u32 expected = local_0;  // the calls may have changed it
    u32 table;
    if (signed_of(value) < 0) {
        table = self->color + 0x40u;
    } else if (value != expected) {
        table = self->color;
    } else {
        table = self->color + 0x60u;
    }
    frame.close();
    return set_color_2(game, object, table);
}

} // namespace gt::game
