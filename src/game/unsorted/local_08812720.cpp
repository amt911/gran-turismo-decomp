// Functions that share the helpers of this file.
#include "gt/globals/08CE2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"

#include <array>
#include <bit>

namespace gt::game {

using namespace structured;

namespace {

std::array<float, 4> table_row(Game &game, u32 table, u32 index, u32 offset) {
    const u32 digit = index - 10u * static_cast<u32>(quotient(signed_of(index), 10));
    const u32 base = table + ((digit - (truncated_word(float_at(game, table + 8u)) - 1u)) << 4);
    return {float_at(game, base + offset), float_at(game, base + offset + 4u),
            float_at(game, base + offset + 8u), float_at(game, base + offset + 0xCu)};
}
std::array<float, 4> record_floats(Game &game, u32 address) {
    return {float_at(game, address), float_at(game, address + 4u),
            float_at(game, address + 8u), float_at(game, address + 0xCu)};
}

} // namespace

// draw_three_digit_number(self, n): the three digits of n on the window w = self[0x28] (nothing when null). When get_vertex_count(w) is not 0xC
// the window is prepared: w[0xE8] = 6, resize_vertices(w, 0xC), resize_texture_coords(w, 0xC), resize_vector4_list(w, 0xC) and six glyph cells
// set_glyph_quad(self + 0x210, w, 2 * i, 0x38; f12 = 0.0f / 23.0f (0x41B80000) / 46.0f (0x42380000) for i = 0..5, f13 = 1.0f),
// each followed by set_vertex_color(w, 2 * i + 1, self[0x23C] + (i < 3 ? 0xA0 : 0x80)).
// Then, with table = self[0x210] and d(x) = the four floats of the row x of the table (floats at +0x300, see table_row):
// set_texcoord_rect(w, 0xA; d(n % 10)); with m = n / 10: set_texcoord_rect(w, 8; d(m % 10)), or the static record at 0x08CE29F0
// (floats at +0) when m is 0; with h = m / 10: the tail call set_texcoord_rect(w, 6; d(h % 10)) (the record when h is 0).
// The divisions are signed (the asm multiplies by 0x66666667); v0 = the callee's.
GT_FUNCTION(0x08812720u, draw_three_digit_number, Void, (Game &game, Ptr<Object_08812720> self, u32 n)) {
    GT_FRAME(0x20u);
    const Ptr<mImageShape> window = self->window;
    if (window == 0u) return;
    const Ptr<u32> list = address_of(self->list);
    if (get_vertex_count(game, window) != 0xCu) {
        window->digit_count = 6u;
        resize_vertices(game, window, 0xCu);
        resize_texture_coords(game, window, 0xCu);
        resize_vector4_list(game, window, 0xCu);
        const float xs[3] = {0.0f, std::bit_cast<float>(0x41B80000u), std::bit_cast<float>(0x42380000u)};
        for (u32 i = 0u; i != 6u; ++i) {
            set_glyph_quad(game, pointer_cast<Object_0880E024>(list), window, 2u * i, 0x38u, xs[i % 3u], 1.0f);
            set_vertex_color(game, window, 2u * i + 1u, self->base_color + (i < 3u ? 0xA0u : 0x80u));
        }
    }
    const u32 ones = n - 10u * static_cast<u32>(quotient(signed_of(n), 10));
    const u32 m = static_cast<u32>(quotient(signed_of(n), 10));
    {
        const auto row = table_row(game, *list, ones, 0x300u);
        set_texcoord_rect(game, window, 0xAu, row[0], row[1], row[2], row[3]);
    }
    std::array<float, 4> row;
    if (m != 0u) {
        const u32 digit = m - 10u * static_cast<u32>(quotient(signed_of(m), 10));
        row = table_row(game, *list, digit, 0x300u);
    } else {
        row = record_floats(game, &g_blank_display_record);
    }
    set_texcoord_rect(game, window, 8u, row[0], row[1], row[2], row[3]);
    const u32 h = static_cast<u32>(quotient(signed_of(m), 10));
    if (h != 0u) {
        const u32 digit = h - 10u * static_cast<u32>(quotient(signed_of(h), 10));
        row = table_row(game, *list, digit, 0x300u);
    } else {
        row = record_floats(game, &g_blank_display_record);
    }
    frame.close();
    return set_texcoord_rect(game, window, 6u, row[0], row[1], row[2], row[3]);
}

} // namespace gt::game
