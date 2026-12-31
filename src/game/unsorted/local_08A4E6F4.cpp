// Functions that share the helpers of this file.
#include "gt/types/08A5.hpp"
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// Quad from (x0, y0) to (x1, y1): textured with the four texture coordinates at `uv`, or flat when `uv` is zero.
static void draw_layout_quad(Game &game, u32 self, u32 uv, float x0, float y0, float x1, float y1) {
    if (uv != 0u) {
        draw_sprite_quad_3(game, self, x0, y0, x1, y1, float_at(game, uv + 0xCu), float_at(game, uv + 8u), float_at(game, uv + 4u),
                      float_at(game, uv));
    } else {
        func_08A50EA8(game, self, x0, y0, x1, y1);
    }
}

// Four copies of the quad shifted by half_x / half_y in the outline colour (+0x44), then the quad itself in the fill colour
// (+0x3C). The shifted edges are kept in the stack words from `slots` downwards and read back after each call.
static void draw_outlined_layout_quad(Game &game, u32 self, u32 uv, u32 slots, float x0, float y0, float x1, float y1,
                                      float half_x, float half_y) {
    put_float(game, slots, x0 - half_x);
    put_float(game, slots - 4u, x1 - half_x);
    const u32 outline_colour = word(game, self + 0x44u);
    put_float(game, slots - 8u, x1 + half_x);
    const float top0 = y0 - half_y;
    const float bottom0 = y1 - half_y;
    const float left1 = x0 + half_x;
    func_08A50AB8(game, self, outline_colour);
    put_float(game, slots - 0xCu, y1 + half_y);
    const float top1 = y0 + half_y;
    draw_layout_quad(game, self, uv, float_at(game, slots), top0, float_at(game, slots - 4u), bottom0);
    draw_layout_quad(game, self, uv, left1, top0, float_at(game, slots - 8u), bottom0);
    draw_layout_quad(game, self, uv, left1, top1, float_at(game, slots - 8u), float_at(game, slots - 0xCu));
    draw_layout_quad(game, self, uv, float_at(game, slots), top1, float_at(game, slots - 4u), float_at(game, slots - 0xCu));
    func_08A50AB8(game, self, word(game, self + 0x3Cu));
    draw_layout_quad(game, self, uv, x0, y0, x1, y1);
}

// Draws one entry's quad: the drop shadow (+0x5C, colour +0x40) if any, then the quad, outlined when +0x60 gives a width.
static void draw_layout_entry(Game &game, u32 self, u32 uv, u32 slots, float x0, float y0, float x1, float y1) {
    const float shadow = float_at(game, self + 0x5Cu);
    const float scale_x = float_at(game, self + 0x20u);
    const float scale_y = float_at(game, self + 0x24u);
    if (uv != 0u) {  // the textured path clears these two words of the object
        put(game, self + 0x84u, 0u);
        put(game, self + 0x8Cu, 0u);
    }
    const float shadow_x = shadow * scale_x;
    const float shadow_y = shadow * scale_y;
    if (0.0f < shadow_x || 0.0f < shadow_y) {
        func_08A50AB8(game, self, word(game, self + 0x40u));
        draw_layout_quad(game, self, uv, x0 + shadow_x, y0 + shadow_y, x1 + shadow_x, y1 + shadow_y);
    }
    const float outline = float_at(game, self + 0x60u);
    const float outline_x = outline * float_at(game, self + 0x20u);
    const float outline_y = outline * float_at(game, self + 0x24u);
    if (0.0f < outline_x || 0.0f < outline_y) {
        draw_outlined_layout_quad(game, self, uv, slots, x0, y0, x1, y1, outline_x, outline_y);
    } else {
        func_08A50AB8(game, self, word(game, self + 0x3Cu));
        draw_layout_quad(game, self, uv, x0, y0, x1, y1);
    }
}

} // namespace

// The sprite-list update of the layout object at self: scroll / draw are masked flag bytes, +0x58's 0x300 field picks the
// scroll handling, and the entries at +0x98 (count at +0x9C) are drawn with a scroll offset carried in +0x28 / +0x2C.
GT_FUNCTION(0x08A4E6F4u, update_and_draw_sprites, Void, (Game &game, Ptr<Object_08A4CDD8> self, u32 scroll, u32 draw)) {
    constexpr float texel_scale = 0.6363636f;
    const u32 scroll_flag = scroll & 0xFFu;
    const u32 draw_flag = draw & 0xFFu;
    GT_FRAME(0xA0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A50634_3, local_4, 4u);

    float shift_x = 0.0f;
    float shift_y = 0.0f;
    if ((self->flags & 0x300u) == 0x200u) {
        if (scroll_flag == 0u) {
            self->fA0 = self->f28;
        } else {
            const float pending = self->fA0;
            if (0.0f < pending) {
                shift_x = -pending;
                shift_y = psp_mul(self->line_height + 14.0f, self->y_scale);
                self->fA0 = 0.0f;
            } else {
                const float line = self->line_height + 14.0f;
                const float scale_y = self->y_scale;
                self->f28 = 0.0f;
                advance_y_position(game, self, psp_mul(line, scale_y));
            }
        }
    } else {
        self->fA0 = 0.0f;
    }

    if (draw_flag != 0u) {
        const float view_top = self->view_top;
        const s32 count = signed_of(self->entry_count);
        const float base_y = self->base_y;
        put_float(game, frame.at(0x28u), view_top);
        const float view_y = self->view_y;
        const float origin_x = self->origin_x;
        const float right = self->right_bound;
        put_float(game, frame.at(0x24u), view_y);
        put_float(game, frame.at(0x20u), self->fC);
        const Ptr<Object_08A50288> sprite_table = self->font_table;
        if (count > 0) {
            // the sum of two NaN keeps the left one, as add.s does; the compiler may swap a plain addition
            put_float(game, frame.at(0x4Cu), std::isnan(origin_x) ? origin_x + origin_x : origin_x + right);
            // The view limits live on the stack and are read back after the calls.
            const auto in_view = [&](float x0, float y0, float x1, float y1) {
                return base_y + x0 < float_at(game, frame.at(0x4Cu)) && origin_x < base_y + x1 &&
                       float_at(game, frame.at(0x28u)) + y0 < float_at(game, frame.at(0x24u)) + float_at(game, frame.at(0x20u)) &&
                       float_at(game, frame.at(0x24u)) < float_at(game, frame.at(0x28u)) + y1;
            };
            s32 index = 0;
            do {
                const u32 offset = static_cast<u32>(index) * 16u;
                const Ptr<Object_08A4E6F4_entry> entry = self->entries + offset;
                put(game, frame.at(0x8u), entry->f8);
                const u32 kind = entry->kind;
                put16(game, frame.at(0xCu), kind);
                if (kind == 2u && self->fA4 != 0u) {
                    const Ptr<Object_08A4E6F4_info> info = find_record_by_key(game, self->fA4, u16_at(game, frame.at(0x8u)));
                    const Ptr<Object_08A4E6F4_placed> placed = self->entries + offset;  // read again after the call
                    const float centre_x = shift_x + placed->f0;
                    const float centre_y = shift_y + placed->f4;
                    const float half_x = static_cast<float>(info->half_x) * texel_scale;
                    const float half_y = static_cast<float>(info->half_y) * texel_scale;
                    const float far_x = centre_x + half_x * self->x_scale;
                    const float far_y = centre_y + half_y * self->y_scale;
                    if (in_view(centre_x, centre_y, far_x, far_y)) {
                        const float width = func_08A4DD0C(game, self->fA4);
                        const float height = func_08A4DD24(game, self->fA4);
                        const float u_start = static_cast<float>(info->u_start) / width;
                        const float v_start = static_cast<float>(info->v_start) / height;
                        const float u_end = u_start + static_cast<float>(info->half_x) / width;
                        const float v_end = v_start + static_cast<float>(info->half_y) / height;
                        put_float(game, frame.at(0x1Cu), u_start);
                        put_float(game, frame.at(0x18u), v_start);
                        const Ptr<Object_08A4DC8C> texture = self->fA4;
                        put_float(game, frame.at(0x14u), u_end);
                        put_float(game, frame.at(0x10u), v_end);
                        func_08A4DD3C(game, texture);
                        draw_layout_entry(game, self, frame.at(0x10u), frame.at(0x48u), centre_x, centre_y, far_x, far_y);
                    }
                } else {
                    get_size_bytes(game, sprite_table, frame.at(0x8u), &local_0, &local_4);
                    const Ptr<Object_08A4E6F4_placed_v2> placed = self->entries + offset;
                    const float centre_x = shift_x + placed->f0;
                    const float centre_y = shift_y + placed->f4;
                    const float ratio = 14.0f / static_cast<float>(s32_at(game, address_of(local_4)));
                    const float extent_x =
                        psp_mul(psp_mul(ratio, static_cast<float>(s32_at(game, address_of(local_0)))), self->x_scale);
                    const float far_x = centre_x + extent_x;
                    const float far_y = centre_y + psp_mul(self->y_scale, 14.0f);
                    if (in_view(centre_x, centre_y, far_x, far_y)) {
                        update_glyph_palettes(game, self, sprite_table, frame.at(0x8u));
                        draw_layout_entry(game, self, 0u, frame.at(0x38u), centre_x, centre_y, far_x, far_y);
                    }
                }
                ++index;
            } while (index < signed_of(self->entry_count));
        }
    }

    const float next_x = shift_x + self->f28;
    const float next_y = shift_y + self->y_position;
    self->entry_count = 0u;
    self->f28 = next_x;
    self->y_position = next_y;
}

} // namespace gt::game
