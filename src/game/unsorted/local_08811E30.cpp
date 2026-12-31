// Functions that share the helpers of this file.
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

#include <array>

namespace gt::game {

using namespace structured;

namespace {

// The four floats of one row of a table of 16-byte rows: rows = trunc(table[8]), the row is table + ((index - (rows - 1)) << 4) and the floats sit at row + base + 0 / 4 / 8 / 0xC.
inline std::array<float, 4> table_row(Game &game, u32 table, u32 index, u32 base) {
    const u32 rows = truncated_word(float_at(game, table + 8u));
    const u32 row = table + ((index - (rows - 1u)) << 4u) + base;
    return {float_at(game, row), float_at(game, row + 4u), float_at(game, row + 8u), float_at(game, row + 0xCu)};
}
// The static all-zero-or-default record a digit window uses for a leading zero (0x08CE29F0): its floats sit at +0 / 4 / 8 / 0xC.
inline std::array<float, 4> record_floats(Game &game, u32 row) {
    return {float_at(game, row), float_at(game, row + 4u), float_at(game, row + 8u), float_at(game, row + 0xCu)};
}

} // namespace

// update_elapsed_time_display(self, n): the elapsed-time display of the milliseconds n (a window found through self[0x178]).
// n >= self[0x290]: bit 14 of self[0x178][0xE0] is cleared. Otherwise s = n / 1000 (nothing more when s equals self[0x294]); self[0x294] = s;
// sp[4] is built with Symbol_from_text(sp, 0x08C98878), func_08969160(sp + 4), lookup_named_value_by_key(self[0x178], sp + 4, sp), w = sp[4]
// (nothing more than gt_core_holder_destroy(sp + 4) and Symbol_release(sp) when it is 0). When get_vertex_count(w) is not 0xA:
// w[0xE8] = 6, resize_vertices(w, 0xA), resize_texture_coords(w, 0xA) and glyph widths set_glyph_quad(self + 0x224, w, i, c) with f12 = running x,
// f13 = 0.0f for (i, c) = (6, 0x30), (4, 0x30), (8, 0x3A), (2, 0x30), (0, 0x30), x += width. Then table = self[0x224], digits of s
// as rows at +0x300: set_texcoord_rect(w, 0; s % 10), index 2 (s / 10 % 6), index 4 (s / 60 % 10) and index 6 (s / 600 % 10, record
// 0x08CE29F0 when 0); finally self[0x178][0xE0] |= 0x4000.
GT_FUNCTION(0x08811E30u, update_elapsed_time_display, Void, (Game &game, Ptr<Object_08811E30> self, u32 n)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    if (!(n < self->limit)) {
        const Ptr<Object_08811E30_overlay> overlay = self->overlay;
        const u32 flags = overlay->flags & ~0x4000u;
        overlay->flags = flags;
        return;
    }
    const u32 high = high_product(n, 0x10624DD3u);
    const u32 seconds = high >> 6u;
    if (seconds == self->last_seconds) return;
    const Ptr<Object_08811E30_overlay> overlay = self->overlay;
    self->last_seconds = seconds;
    GT_LOCAL(u32, record, 4u);
    Symbol_from_text(game, &local_0, text_08C98878);
    func_08969160(game, &record);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(overlay), address_of(record), address_of(local_0));
    const Ptr<mImageShape> window = record;
    gt_core_holder_destroy(game, &record);
    Symbol_release(game, &local_0.symbol);
    if (window == 0u) return;
    const Ptr<u32> list = address_of(self->list);
    if (get_vertex_count(game, window) != 0xAu) {
        window->digit_count = 6u;
        resize_vertices(game, window, 0xAu);
        resize_texture_coords(game, window, 0xAu);
        const auto glyph = [&](float at, u32 slot, u32 code) {
            return set_glyph_quad(game, pointer_cast<Object_0880E024>(list), window, slot, code, at, 0.0f);
        };
        float x = glyph(0.0f, 6u, 0x30u) + 0.0f;
        x = x + glyph(x, 4u, 0x30u);
        x = x + glyph(x, 8u, 0x3Au);
        x = x + glyph(x, 2u, 0x30u);
        (void)glyph(x, 0u, 0x30u);
    }
    const u32 tens = seconds / 10u;
    {
        const auto f = table_row(game, *list, seconds - 10u * tens, 0x300u);
        set_texcoord_rect(game, window, 0u, f[0], f[1], f[2], f[3]);
    }
    const u32 hundreds = tens / 6u;
    {
        const auto f = table_row(game, *list, tens - 6u * hundreds, 0x300u);
        set_texcoord_rect(game, window, 2u, f[0], f[1], f[2], f[3]);
    }
    const u32 thousands = hundreds / 10u;
    {
        const auto f = table_row(game, *list, hundreds - 10u * thousands, 0x300u);
        set_texcoord_rect(game, window, 4u, f[0], f[1], f[2], f[3]);
    }
    const u32 last = thousands - 10u * (thousands / 10u);
    std::array<float, 4> f;
    if (last != 0u) f = table_row(game, *list, last, 0x300u);
    else f = record_floats(game, &g_blank_display_record);
    set_texcoord_rect(game, window, 6u, f[0], f[1], f[2], f[3]);
    const u32 flags = self->overlay->flags | 0x4000u;
    self->overlay->flags = flags;
}

} // namespace gt::game
