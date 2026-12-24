// Structured rewrites of functions from 08A38418 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A38418 {

using namespace gt::game::structured;

// (self, holder, count, object): a positive count asks the object's entry (virtual +0x3C) and stores the answer in the holder's
// element (+0x14); otherwise the element's word at +0x9D8 goes into a new integer object that `self` receives.
void func_08A38418(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (count > 0) {
        call(rt, ctx, 0x08A85940u, {frame.at(0xCu), object});
        const u32 entry = word(rt, frame.at(0xCu));
        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD294u});
        const u32 answer = call_virtual(rt, ctx, entry, 0x3Cu, {entry});
        call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
        call(rt, ctx, 0x08A38038u, {frame.at(0x8u), holder});
        const u32 element = word(rt, frame.at(0x8u));
        if (element == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD29Cu});
        call(rt, ctx, 0x08B1ED7Cu, {element + 0x14u, answer});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x8u)});
    } else {
        call(rt, ctx, 0x08A38038u, {frame.at(0x4u), holder});
        const u32 element = word(rt, frame.at(0x4u));
        if (element == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD29Cu});
        const u32 value = word(rt, element + 0x9D8u);
        put(rt, frame.at(0x10u), value);
        call(rt, ctx, guest::holder_destroy, {frame.at(0x4u)});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), word(rt, frame.at(0x10u))});
        if (self != frame.at(0u)) call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(0u))});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
}

// (self, scroll flag, draw flag): updates the scroll offset when +0x58's 0x300 field is 0x200, then draws the visible entries
// at +0x98 (count at +0x9C), textured or as font glyphs, each with optional shadow and outline.
void func_08A4E6F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 scroll_flag = argument(ctx, 1) & 0xFFu;
    const u32 draw_flag = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0xA0u);
    give(ctx, 0x200u);

    float shift_x = 0.0f;
    float shift_y = 0.0f;
    if ((word(rt, self + 0x58u) & 0x300u) == 0x200u) {
        if (scroll_flag == 0u) {
            put_float(rt, self + 0xA0u, float_at(rt, self + 0x28u));
        } else {
            const float pending = float_at(rt, self + 0xA0u);
            if (0.0f < pending) {
                shift_x = -pending;
                shift_y = (float_at(rt, self + 0x68u) + 14.0f) * float_at(rt, self + 0x24u);
                put_float(rt, self + 0xA0u, 0.0f);
            } else {
                const float line = float_at(rt, self + 0x68u) + 14.0f;
                const float scale_y = float_at(rt, self + 0x24u);
                put_float(rt, self + 0x28u, 0.0f);
                call_float(rt, ctx, 0x08A4CF24u, {self, scroll_flag}, {line * scale_y});
            }
        }
    } else {
        put_float(rt, self + 0xA0u, 0.0f);
    }

    if (draw_flag != 0u) {
        const float base_x = float_at(rt, self + 0x4Cu);
        const s32 first_count = s32_at(rt, self + 0x9Cu);
        const float base_y = float_at(rt, self + 0x48u);
        put_float(rt, frame.at(0x28u), base_x);
        const float bound_x = float_at(rt, self + 0x04u);
        const float origin_x = float_at(rt, self + 0x00u);
        const float extent = float_at(rt, self + 0x08u);
        put_float(rt, frame.at(0x24u), bound_x);
        const float bound_y = float_at(rt, self + 0x0Cu);
        put_float(rt, frame.at(0x20u), bound_y);
        const u32 sprite_table = word(rt, self + 0x78u);
        give(ctx, static_cast<u32>(first_count));
        if (first_count > 0) {
            const float edge_right = origin_x + extent;
            put_float(rt, frame.at(0x4Cu), edge_right);
            s32 index = 0;
            do {
                const u32 offset = static_cast<u32>(index) * 16u;
                const u32 source = word(rt, self + 0x98u) + offset;
                put(rt, frame.at(0x8u), word(rt, source + 8u));
                const u32 kind = u16_at(rt, source + 0xCu);
                put16(rt, frame.at(0xCu), kind);
                if (kind == 2u && word(rt, self + 0xA4u) != 0u) {
                    const u32 info = call(rt, ctx, 0x08A4DC8Cu, {word(rt, self + 0xA4u), u16_at(rt, frame.at(0x8u))});
                    const float glyph_width = static_cast<float>(s16_at(rt, info + 6u));
                    const u32 entry = word(rt, self + 0x98u) + offset;
                    const float glyph_height = static_cast<float>(s16_at(rt, info + 8u));
                    const float left = shift_x + float_at(rt, entry);
                    const float top = shift_y + float_at(rt, entry + 4u);
                    const float right = left + glyph_width * float_of(0x3F22E8BAu) * float_at(rt, self + 0x20u);
                    const float bottom = top + glyph_height * float_of(0x3F22E8BAu) * float_at(rt, self + 0x24u);
                    const bool in_view = base_y + left < edge_right && origin_x < base_y + right &&
                                         base_x + top < bound_x + bound_y && bound_x < base_x + bottom;
                    if (in_view) {
                        const float width = call_float(rt, ctx, 0x08A4DD0Cu, {word(rt, self + 0xA4u)});
                        const float height = call_float(rt, ctx, 0x08A4DD24u, {word(rt, self + 0xA4u)});
                        const float u_start = static_cast<float>(s16_at(rt, info + 2u)) / width;
                        const float v_start = static_cast<float>(s16_at(rt, info + 4u)) / height;
                        const float u_end = u_start + static_cast<float>(s16_at(rt, info + 6u)) / width;
                        const float v_end = v_start + static_cast<float>(s16_at(rt, info + 8u)) / height;
                        put_float(rt, frame.at(0x1Cu), u_start);
                        put_float(rt, frame.at(0x18u), v_start);
                        put_float(rt, frame.at(0x14u), u_end);
                        put_float(rt, frame.at(0x10u), v_end);
                        call(rt, ctx, 0x08A4DD3Cu, {word(rt, self + 0xA4u)});
                        const float shadow = float_at(rt, self + 0x5Cu);
                        const float shadow_x = shadow * float_at(rt, self + 0x20u);
                        const float shadow_y = shadow * float_at(rt, self + 0x24u);
                        put(rt, self + 0x84u, 0u);
                        put(rt, self + 0x8Cu, 0u);
                        if (0.0f < shadow_x || 0.0f < shadow_y) {
                            call(rt, ctx, 0x08A50AB8u, {self, word(rt, self + 0x40u)});
                            call(rt, ctx, 0x08A50CF4u, {self},
                                 {left + shadow_x, top + shadow_y, right + shadow_x, bottom + shadow_y, u_start, v_start, u_end,
                                  v_end});
                        }
                        const float outline = float_at(rt, self + 0x60u);
                        const float outline_x = outline * float_at(rt, self + 0x20u);
                        const float outline_y = outline * float_at(rt, self + 0x24u);
                        if (0.0f < outline_x || 0.0f < outline_y) {
                            const float minus_left = left - outline_x;
                            const float minus_right = right - outline_x;
                            const float plus_right = right + outline_x;
                            const float minus_top = top - outline_y;
                            const float minus_bottom = bottom - outline_y;
                            const float plus_left = left + outline_x;
                            put_float(rt, frame.at(0x48u), minus_left);
                            put_float(rt, frame.at(0x44u), minus_right);
                            put_float(rt, frame.at(0x40u), plus_right);
                            call(rt, ctx, 0x08A50AB8u, {self, word(rt, self + 0x44u)});
                            const float plus_bottom = bottom + outline_y;
                            const float plus_top = top + outline_y;
                            put_float(rt, frame.at(0x3Cu), plus_bottom);
                            call(rt, ctx, 0x08A50CF4u, {self},
                                 {minus_left, minus_top, minus_right, minus_bottom, u_start, v_start, u_end, v_end});
                            call(rt, ctx, 0x08A50CF4u, {self},
                                 {plus_left, minus_top, plus_right, minus_bottom, u_start, v_start, u_end, v_end});
                            call(rt, ctx, 0x08A50CF4u, {self},
                                 {plus_left, plus_top, plus_right, plus_bottom, u_start, v_start, u_end, v_end});
                            call(rt, ctx, 0x08A50CF4u, {self},
                                 {minus_left, plus_top, minus_right, plus_bottom, u_start, v_start, u_end, v_end});
                        }
                        call(rt, ctx, 0x08A50AB8u, {self, word(rt, self + 0x3Cu)});
                        call(rt, ctx, 0x08A50CF4u, {self}, {left, top, right, bottom, u_start, v_start, u_end, v_end});
                    }
                } else {
                    call(rt, ctx, 0x08A50634u, {sprite_table, frame.at(0x8u), frame.at(0u), frame.at(0x4u)});
                    const float glyph_height = static_cast<float>(s32_at(rt, frame.at(0x4u)));
                    const u32 entry = word(rt, self + 0x98u) + offset;
                    const float scale_x = float_at(rt, self + 0x20u);
                    const float glyph_width = static_cast<float>(s32_at(rt, frame.at(0u)));
                    const float left = shift_x + float_at(rt, entry);
                    const float top = shift_y + float_at(rt, entry + 4u);
                    const float bottom = top + float_at(rt, self + 0x24u) * 14.0f;
                    const float right = left + psp_mul(psp_mul(14.0f / glyph_height, glyph_width), scale_x);
                    const bool in_view = base_y + left < edge_right && origin_x < base_y + right &&
                                         base_x + top < bound_x + bound_y && bound_x < base_x + bottom;
                    if (in_view) {
                        call(rt, ctx, 0x08A50AC0u, {self, sprite_table, frame.at(0x8u)});
                        const float shadow = float_at(rt, self + 0x5Cu);
                        const float shadow_x = shadow * float_at(rt, self + 0x20u);
                        const float shadow_y = shadow * float_at(rt, self + 0x24u);
                        if (0.0f < shadow_x || 0.0f < shadow_y) {
                            call(rt, ctx, 0x08A50AB8u, {self, word(rt, self + 0x40u)});
                            call(rt, ctx, 0x08A50EA8u, {self},
                                 {left + shadow_x, top + shadow_y, right + shadow_x, bottom + shadow_y});
                        }
                        const float outline = float_at(rt, self + 0x60u);
                        const float outline_x = outline * float_at(rt, self + 0x20u);
                        const float outline_y = outline * float_at(rt, self + 0x24u);
                        if (0.0f < outline_x || 0.0f < outline_y) {
                            const float minus_left = left - outline_x;
                            const float minus_right = right - outline_x;
                            const float plus_right = right + outline_x;
                            const float minus_top = top - outline_y;
                            const float minus_bottom = bottom - outline_y;
                            const float plus_left = left + outline_x;
                            put_float(rt, frame.at(0x38u), minus_left);
                            put_float(rt, frame.at(0x34u), minus_right);
                            put_float(rt, frame.at(0x30u), plus_right);
                            call(rt, ctx, 0x08A50AB8u, {self, word(rt, self + 0x44u)});
                            const float plus_bottom = bottom + outline_y;
                            const float plus_top = top + outline_y;
                            put_float(rt, frame.at(0x2Cu), plus_bottom);
                            call(rt, ctx, 0x08A50EA8u, {self}, {minus_left, minus_top, minus_right, minus_bottom});
                            call(rt, ctx, 0x08A50EA8u, {self}, {plus_left, minus_top, plus_right, minus_bottom});
                            call(rt, ctx, 0x08A50EA8u, {self}, {plus_left, plus_top, plus_right, plus_bottom});
                            call(rt, ctx, 0x08A50EA8u, {self}, {minus_left, plus_top, minus_right, plus_bottom});
                        }
                        call(rt, ctx, 0x08A50AB8u, {self, word(rt, self + 0x3Cu)});
                        call(rt, ctx, 0x08A50EA8u, {self}, {left, top, right, bottom});
                    }
                }
                ++index;
            } while (index < s32_at(rt, self + 0x9Cu));
            give(ctx, 0u);
        }
    }

    const float next_x = shift_x + float_at(rt, self + 0x28u);
    const float next_y = shift_y + float_at(rt, self + 0x2Cu);
    put(rt, self + 0x9Cu, 0u);
    put_float(rt, self + 0x28u, next_x);
    put_float(rt, self + 0x2Cu, next_y);
}

// (object, data, selector): offers the data to 0x08A4EE1C. If taken and flag 0x4000 of +0x58 is set, offers the converted
// character 0x2E three times and returns 1; otherwise keeps the data's 6 bytes at +0x90 and returns 0.
void func_08A4F3CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 data = argument(ctx, 1);
    const u32 selector = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 accepted = call(rt, ctx, 0x08A4EE1Cu, {object, data, selector});
    if (accepted != 0u && (word(rt, object + 0x58u) & 0x4000u) != 0u) {
        const u64 converted = call_wide(rt, ctx, 0x08A4F5C0u, {0x2Eu});
        const u32 characters = static_cast<u32>(converted);
        put16(rt, frame.at(0x14u), static_cast<u32>(converted >> 32));
        const u32 last = u16_at(rt, frame.at(0x14u));
        put(rt, frame.at(0u), characters);
        put(rt, frame.at(0x10u), characters);
        put16(rt, frame.at(0x4u), last);
        call(rt, ctx, 0x08A4EE1Cu, {object, frame.at(0u), selector});
        call(rt, ctx, 0x08A4EE1Cu, {object, frame.at(0u), selector});
        call(rt, ctx, 0x08A4EE1Cu, {object, frame.at(0u), selector});
        give(ctx, 1u);
        return;
    }
    put(rt, object + 0x90u, unaligned_word(rt, data));
    put16(rt, object + 0x94u, u16_at(rt, data + 4u));
    give(ctx, 0u);
}

} // namespace st_08A38418
} // namespace gt::game

GT_DECOMP(0x08A38418u, gt::game::st_08A38418::func_08A38418, gt::ReturnKind::Word);
GT_DECOMP(0x08A4E6F4u, gt::game::st_08A38418::func_08A4E6F4, gt::ReturnKind::Void);
GT_DECOMP(0x08A4F3CCu, gt::game::st_08A38418::func_08A4F3CC, gt::ReturnKind::Word);
