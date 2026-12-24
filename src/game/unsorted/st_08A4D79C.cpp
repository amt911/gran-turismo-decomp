// Structured rewrites of functions from 08A4D79C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4D79C {

using namespace gt::game::structured;

// Lays out the text a1 with the printer a0 (a2 passed on, a3 = style, t0 = measure only) and leaves the block's width at
// +0x34 and height at +0x38. Flag 0x100 of +0x58 selects aligned layout, 0x200 multiple lines.
void func_08A4D79C(Runtime &rt, AllegrexContext &ctx) {
    const u32 printer = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 style = argument(ctx, 3) & 0xFFu;
    const u32 measure_only = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 saved_colour = word(rt, printer + 0x3Cu);
    put(rt, printer + 0x34u, 0u);
    put(rt, printer + 0x38u, 0u);
    if (measure_only == 0u) {
        call(rt, ctx, 0x08A4CF6Cu, {printer});
        call(rt, ctx, 0x08A50AB8u, {printer, word(rt, printer + 0x3Cu)});
    }
    const u32 flags = word(rt, printer + 0x58u);
    if ((flags & 0x100u) != 0u) {
        u32 lines = 1u;
        float line_count = 1.0f;
        if ((flags & 0x200u) != 0u) {
            lines = 0u;
            line_count = 0.0f;
            if (text != 0u) {
                lines = 1u;
                u32 cursor = text;
                for (s32 character = s8_at(rt, cursor++); character != 0; character = s8_at(rt, cursor++)) {
                    if (character == '\n') ++lines;
                }
                line_count = static_cast<float>(signed_of(lines));
            }
        }
        const float spacing = float_at(rt, printer + 0x68u) + 14.0f;
        const float size = float_at(rt, printer + 0x24u);
        const u32 layout = u8_at(rt, printer + 0x58u);
        const float baseline = size * 11.5f;
        const float line_height = spacing * size;
        const float height = line_height * line_count;
        put_float(rt, printer + 0x38u, height);
        if ((layout & 0xCu) != 0u) {
            const float room = float_at(rt, printer + 0x54u) - float_at(rt, printer + 0x4Cu);
            const u32 vertical = bit_field(layout, 2u, 2u);
            if (vertical == 1u) {
                put_float(rt, printer + 0x2Cu, baseline + (room - height) * 0.5f);
            } else if (vertical == 2u) {
                put_float(rt, printer + 0x2Cu, baseline + (room - height));
            }
        } else {
            put_float(rt, printer + 0x2Cu, baseline);
        }
        if ((layout & 3u) == 0u) {
            put(rt, printer + 0x28u, 0u);
            call(rt, ctx, 0x08A4CFCCu, {printer, text, third, style, measure_only}, {line_height});
            put(rt, printer + 0x34u, word(rt, printer + 0x28u));
        } else if ((flags & 0x200u) != 0u) {
            call(rt, ctx, 0x08A4D0E8u, {printer, text, third, lines, style, measure_only}, {line_height});
        } else {
            call(rt, ctx, 0x08A4CFECu, {printer, text, third, style, measure_only}, {line_height});
        }
    } else {
        const float old_y = float_at(rt, printer + 0x2Cu);
        call(rt, ctx, 0x08A4CFCCu, {printer, text, third, style, measure_only});
        if (0.0f < float_at(rt, printer + 0x28u)) call(rt, ctx, 0x08A4D764u, {printer});
        const float width = float_at(rt, printer + 0x50u) - float_at(rt, printer + 0x48u);
        const float advance = float_at(rt, printer + 0x2Cu) - old_y;
        put_float(rt, printer + 0x34u, width);
        put_float(rt, printer + 0x38u, advance);
    }
    if (measure_only == 0u) {
        call(rt, ctx, 0x08A4CF7Cu, {printer});
        put(rt, printer + 0x3Cu, saved_colour);
    }
}

// The sprite-list update of the layout object at self: a1 / a2 are masked flag bytes, +0x58's 0x300 field picks the
// scroll handling, and the entries at +0x98 (count at +0x9C) are drawn with a scroll offset carried in +0x28 / +0x2C.
void func_08A4E6F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 scroll_flag = argument(ctx, 1) & 0xFFu;
    const u32 draw_flag = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0xA0u);

    float shift_x = 0.0f;
    float shift_y = 0.0f;
    if ((word(rt, self + 0x58u) & 0x300u) == 0x200u) {
        if (scroll_flag == 0u) {
            put_float(rt, self + 0xA0u, float_at(rt, self + 0x28u));
        } else {
            const float pending = float_at(rt, self + 0xA0u);
            if (0.0f < pending) {
                shift_x = -pending;
                put_float(rt, self + 0xA0u, 0.0f);
                shift_y = (float_at(rt, self + 0x68u) + 14.0f) * float_at(rt, self + 0x24u);
            } else {
                put_float(rt, self + 0x28u, 0.0f);
                const float scale_y = float_at(rt, self + 0x24u);
                (void)call_float(rt, ctx, 0x08A4CF24u, {self},
                                 {(float_at(rt, self + 0x68u) + 14.0f) * scale_y});
            }
        }
    } else {
        put_float(rt, self + 0xA0u, 0.0f);
    }

    if (draw_flag != 0u) {
        const float origin_x = float_at(rt, self + 0x00u);
        const float bound_x = float_at(rt, self + 0x04u);
        const float edge_right = origin_x + float_at(rt, self + 0x08u);
        const float bound_y = float_at(rt, self + 0x0Cu);
        const float base_y = float_at(rt, self + 0x48u);
        const float base_x = float_at(rt, self + 0x4Cu);
        const u32 sprite_table = word(rt, self + 0x78u);
        const s32 count = signed_of(word(rt, self + 0x9Cu));
        for (s32 index = 0; index < count; ++index) {
            const u32 entry = word(rt, self + 0x98u) + static_cast<u32>(index) * 16u;
            put(rt, frame.at(8u), word(rt, entry + 8u));
            const u32 kind = u16_at(rt, entry + 0xCu);
            put16(rt, frame.at(0xCu), kind);
            const u32 texture = word(rt, self + 0xA4u);
            if (kind == 2u && texture != 0u) {
                const u32 info = call(rt, ctx, 0x08A4DC8Cu, {texture, u16_at(rt, frame.at(8u))});
                const float entry_x = float_at(rt, entry);
                const float entry_y = float_at(rt, entry + 4u);
                const float centre_x = shift_x + entry_x;
                const float centre_y = shift_y + entry_y;
                const float far_x = centre_x + static_cast<float>(s16_at(rt, info + 6u)) * 0.63661975f * float_at(rt, self + 0x20u);
                const float far_y = centre_y + static_cast<float>(s16_at(rt, info + 8u)) * 0.63661975f * float_at(rt, self + 0x24u);
                const bool in_view = base_y + centre_x < edge_right && origin_x < base_y + far_x &&
                                     base_x + centre_y < bound_x + bound_y && bound_x < base_x + far_y;
                if (in_view) {
                    const float width = call_float(rt, ctx, 0x08A4DD0Cu, {texture});
                    const float height = call_float(rt, ctx, 0x08A4DD24u, {texture});
                    const float tex_u0 = static_cast<float>(s16_at(rt, info + 2u)) / width;
                    const float tex_v0 = static_cast<float>(s16_at(rt, info + 4u)) / height;
                    const float tex_u1 = tex_u0 + static_cast<float>(s16_at(rt, info + 6u)) / width;
                    const float tex_v1 = tex_v0 + static_cast<float>(s16_at(rt, info + 8u)) / height;
                    const float uv[4] = {tex_u0, tex_v0, tex_u1, tex_v1};
                    (void)call(rt, ctx, 0x08A4DD3Cu, {texture});
                    put(rt, self + 0x84u, 0u);
                    put(rt, self + 0x8Cu, 0u);
                    const float shadow = float_at(rt, self + 0x5Cu);
                    const float shadow_x = shadow * float_at(rt, self + 0x20u);
                    const float shadow_y = shadow * float_at(rt, self + 0x24u);
                    if (0.0f < shadow_x || 0.0f < shadow_y) {
                        (void)call(rt, ctx, 0x08A50AB8u, {self, word(rt, self + 0x40u)});
                        (void)call(rt, ctx, 0x08A50CF4u, {self},
                                   {centre_x + shadow_x, centre_y + shadow_y, far_x + shadow_x, far_y + shadow_y, uv[0], uv[1],
                                    uv[2], uv[3]});
                    }
                    const float outline = float_at(rt, self + 0x60u);
                    const float outline_x = outline * float_at(rt, self + 0x20u);
                    const float outline_y = outline * float_at(rt, self + 0x24u);
                    if (0.0f < outline_x || 0.0f < outline_y) {
                        const float left_x = centre_x - outline_x;
                        const float right_x = far_x - outline_x;
                        const float top_x = far_x + outline_x;
                        const float bottom_x = centre_x + outline_x;
                        const float left_y = centre_y - outline_y;
                        const float bottom_y = far_y - outline_y;
                        const float right_y = far_y + outline_y;
                        const float top_y = centre_y + outline_y;
                        (void)call(rt, ctx, 0x08A50AB8u, {self, word(rt, self + 0x44u)});
                        (void)call(rt, ctx, 0x08A50CF4u, {self}, {left_x, left_y, right_x, bottom_y, uv[0], uv[1], uv[2], uv[3]});
                        (void)call(rt, ctx, 0x08A50CF4u, {self}, {top_x, left_y, right_x, right_y, uv[0], uv[1], uv[2], uv[3]});
                        (void)call(rt, ctx, 0x08A50CF4u, {self}, {top_x, bottom_y, bottom_x, right_y, uv[0], uv[1], uv[2], uv[3]});
                        (void)call(rt, ctx, 0x08A50CF4u, {self}, {left_x, bottom_y, bottom_x, top_y, uv[0], uv[1], uv[2], uv[3]});
                    }
                    (void)call(rt, ctx, 0x08A50AB8u, {self, word(rt, self + 0x3Cu)});
                    (void)call(rt, ctx, 0x08A50CF4u, {self}, {centre_x, centre_y, far_x, far_y, uv[0], uv[1], uv[2], uv[3]});
                }
            } else {
                (void)call(rt, ctx, 0x08A50634u, {sprite_table, frame.at(8u), frame.at(0u), frame.at(4u)});
                const float entry_x = float_at(rt, entry);
                const float entry_y = float_at(rt, entry + 4u);
                const float centre_x = shift_x + entry_x;
                const float centre_y = shift_y + entry_y;
                const float ratio = 14.0f / static_cast<float>(s32_at(rt, frame.at(4u)));
                const float extent_x = ratio * static_cast<float>(s32_at(rt, frame.at(0u))) * float_at(rt, self + 0x20u);
                const float far_x = centre_x + extent_x;
                const float far_y = centre_y + float_at(rt, self + 0x24u) * 14.0f;
                const bool in_view = base_y + centre_x < edge_right && origin_x < base_y + far_x &&
                                     base_x + centre_y < bound_x + bound_y && bound_x < base_x + far_y;
                if (in_view) {
                    (void)call(rt, ctx, 0x08A50AC0u, {self, sprite_table, frame.at(8u)});
                    const float shadow = float_at(rt, self + 0x5Cu);
                    const float shadow_x = shadow * float_at(rt, self + 0x20u);
                    const float shadow_y = shadow * float_at(rt, self + 0x24u);
                    if (0.0f < shadow_x || 0.0f < shadow_y) {
                        (void)call(rt, ctx, 0x08A50AB8u, {self, word(rt, self + 0x40u)});
                        (void)call(rt, ctx, 0x08A50EA8u, {self},
                                   {centre_x + shadow_x, centre_y + shadow_y, far_x + shadow_x, far_y + shadow_y});
                    }
                    const float outline = float_at(rt, self + 0x60u);
                    const float outline_x = outline * float_at(rt, self + 0x20u);
                    const float outline_y = outline * float_at(rt, self + 0x24u);
                    if (0.0f < outline_x || 0.0f < outline_y) {
                        const float left_x = centre_x - outline_x;
                        const float right_x = far_x - outline_x;
                        const float top_x = far_x + outline_x;
                        const float bottom_x = centre_x + outline_x;
                        const float left_y = centre_y - outline_y;
                        const float bottom_y = far_y - outline_y;
                        const float right_y = far_y + outline_y;
                        const float top_y = centre_y + outline_y;
                        (void)call(rt, ctx, 0x08A50AB8u, {self, word(rt, self + 0x44u)});
                        (void)call(rt, ctx, 0x08A50EA8u, {self}, {left_x, left_y, right_x, bottom_y});
                        (void)call(rt, ctx, 0x08A50EA8u, {self}, {top_x, left_y, right_x, right_y});
                        (void)call(rt, ctx, 0x08A50EA8u, {self}, {top_x, bottom_y, bottom_x, right_y});
                        (void)call(rt, ctx, 0x08A50EA8u, {self}, {left_x, bottom_y, bottom_x, top_y});
                    }
                    (void)call(rt, ctx, 0x08A50AB8u, {self, word(rt, self + 0x3Cu)});
                    (void)call(rt, ctx, 0x08A50EA8u, {self}, {centre_x, centre_y, far_x, far_y});
                }
            }
        }
    }

    const float next_x = shift_x + float_at(rt, self + 0x28u);
    const float next_y = shift_y + float_at(rt, self + 0x2Cu);
    put(rt, self + 0x9Cu, 0u);
    put_float(rt, self + 0x28u, next_x);
    put_float(rt, self + 0x2Cu, next_y);
}

} // namespace st_08A4D79C
} // namespace gt::game

GT_DECOMP(0x08A4D79Cu, gt::game::st_08A4D79C::func_08A4D79C, gt::ReturnKind::Void);
GT_DECOMP(0x08A4E6F4u, gt::game::st_08A4D79C::func_08A4E6F4, gt::ReturnKind::Void);
