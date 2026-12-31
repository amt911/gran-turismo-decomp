// Structured rewrites of functions from 089AC618 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/lists.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/shapes.hpp"
#include "gt/render/textures.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Draws a thick polyline through `points` (a1) transformed by `transform` (a2) on `drawer` (a0) with `style` (a3);
// f12 is the point count, f13 the width, f14/f15 the end cap length/ratio and f16/f17 the start cap length/ratio.
// Binds the style texture when present, emits a quad per non-empty segment through virtual slot 0x10C, builds the start
// and end caps when style+8 / style+4 are set and draws them, then finishes with 0x089A8C24 and virtual slot 0x154.
GT_FUNCTION(0x089AC618u, draw_thick_polyline, Void,
            (Game &game, Ptr<Object_08809BB0_1> drawer, Ptr<Object_089A90B4_1> points, u32 transform, Ptr<Object_089AC618_3> style, float count, float width, float end_length, float end_ratio, float start_length, float start_ratio)) {
    GT_FRAME(0x110u);
    GT_LOCAL(Object_08B4AC54, local_8, 8u);
    const u32 binding = frame.at(0x18u);
    const u32 quad = frame.at(0x78u);
    put(game, frame.at(0xA8u), points);
    call_virtual(game, drawer, 0x150u, {drawer});
    put(game, frame.at(0xA4u), 0u);
    if (style->f0 != 0u) {
        func_089E4BC4(game, style->f0, binding, 0u);
        drawer->drawn = 1u;
        put(game, frame.at(0xA4u), binding);
        drawer->delegate = pointer_cast<Object_089E02C4_2>(style->f0);
    }
    if (count == 0.0f) {
        return;
    }
    s32 segments = gt::trunc_word(count);
    if (static_cast<float>(segments) != count || count == 1.0f) ++segments;
    const auto draw = [&](u32 record, u32 texture) {
        call_virtual(game, drawer, 0x10Cu, {drawer, g_quad_texture, 4u, record, texture, 0u});
    };
    if (segments > 0) {
        const float half = psp_mul(width, 0.5f);
        put(game, frame.at(0xA0u), 1u);
        put(game, frame.at(0xACu), word(game, frame.at(0xA8u)) + 8u);
        u32 point = word(game, frame.at(0xACu));
        multiply_vector2_componentwise(game, frame.at(0u), word(game, frame.at(0xA8u)), transform);
        for (s32 i = 1; i < segments; ++i, point += 8u) {
            multiply_vector2_componentwise(game, &local_8, point, transform);
            if (i == segments - 1) {
                const float t = count - static_cast<float>(i);
                const float x0 = float_at(game, point - 8u), y0 = float_at(game, point - 4u);
                const float last_y = y0 + psp_mul(t, float_at(game, point + 4u) - y0);
                const float last_x = x0 + psp_mul(t, float_at(game, point) - x0);
                put_float(game, frame.at(0x14u), last_y);
                put_float(game, frame.at(0x10u), last_x);
                multiply_vector2_componentwise(game, &local_8, frame.at(0x10u), transform);
            }
            const float prev_x = float_at(game, frame.at(0u)), prev_y = float_at(game, frame.at(4u));
            const float cur_x = local_8.f0, cur_y = local_8.f4;
            const float step_x = cur_x - prev_x;
            const float step_y = cur_y - prev_y;
            const float length = std::sqrt(psp_mul(step_x, step_x) + psp_mul(step_y, step_y));
            if (length == 0.0f) continue;
            const float scale = half / length;
            const float across_y = psp_mul(step_y, scale);
            const float across_x = psp_mul(step_x, scale);
            const float out = 0.0f <= across_y ? across_y + 1.0f : across_y - 1.0f;
            if (word(game, frame.at(0xA0u)) != 0u) {
                const float a = prev_x - out;
                const float b = out + prev_x;
                const float c = prev_y - across_x;
                const float d = across_x + prev_y;
                put_float(game, quad + 8u, a);
                put_float(game, quad, b);
                put_float(game, quad + 4u, c);
                put_float(game, quad + 0xCu, d);
            }
            {
                const float a = cur_x - out;
                const float b = out + cur_x;
                const float c = cur_y - across_x;
                const float d = across_x + cur_y;
                put_float(game, quad + 0x18u, a);
                put_float(game, quad + 0x10u, b);
                put_float(game, quad + 0x14u, c);
                put_float(game, quad + 0x1Cu, d);
            }
            draw(quad, word(game, frame.at(0xA4u)));
            if (word(game, frame.at(0xA0u)) != 0u && style->f8 != 0u) {
                const float from_x = float_at(game, frame.at(0u)), from_y = float_at(game, frame.at(4u));
                if (start_length == 0.0f) start_length = half;
                const float a = psp_mul(start_length, -(step_x / length));
                const float b = psp_mul(start_length, -(step_y / length));
                const float ratio_x = psp_mul(a, start_ratio);
                const float ratio_y = psp_mul(b, start_ratio);
                const float ext_x = a + from_x;
                const float ext_y = b + from_y;
                put_float(game, frame.at(0x58u), ratio_y + from_x);
                put_float(game, frame.at(0x5Cu), from_y - ratio_x);
                put_float(game, frame.at(0x60u), from_x - ratio_y);
                put_float(game, frame.at(0x64u), ratio_x + from_y);
                put_float(game, frame.at(0x68u), ratio_y + ext_x);
                put_float(game, frame.at(0x6Cu), ext_y - ratio_x);
                put_float(game, frame.at(0x70u), ext_x - ratio_y);
                put_float(game, frame.at(0x74u), ratio_x + ext_y);
            }
            if (i == segments - 1 && style->f4 != 0u) {
                const float to_x = local_8.f0, to_y = local_8.f4;
                if (end_length == 0.0f) end_length = half;
                const float b = psp_mul(end_length, step_y / length);
                const float a = psp_mul(end_length, step_x / length);
                const float ext_y = b + to_y;
                const float ext_x = a + to_x;
                const float ratio_y = psp_mul(b, end_ratio);
                const float ratio_x = psp_mul(a, end_ratio);
                put_float(game, frame.at(0x38u), ratio_y + to_x);
                put_float(game, frame.at(0x3Cu), to_y - ratio_x);
                put_float(game, frame.at(0x40u), to_x - ratio_y);
                put_float(game, frame.at(0x44u), ratio_x + to_y);
                put_float(game, frame.at(0x48u), ratio_y + ext_x);
                put_float(game, frame.at(0x4Cu), ext_y - ratio_x);
                put_float(game, frame.at(0x50u), ext_x - ratio_y);
                put_float(game, frame.at(0x54u), ratio_x + ext_y);
            }
            put(game, frame.at(0xA0u), 0u);
            put(game, frame.at(0u), bits(local_8.f0));
            put(game, quad, word(game, quad + 0x10u));
            put(game, frame.at(4u), bits(local_8.f4));
            for (u32 k = 4u; k != 0x10u; k += 4u) put(game, quad + k, word(game, quad + 0x10u + k));
        }
    }
    for (const auto &[texture_offset, cap] : {std::pair{8u, 0x58u}, std::pair{4u, 0x38u}}) {
        if (word(game, style + texture_offset) == 0u) continue;
        drawer->drawn = 1u;
        const Ptr<Object_089E4BC4> texture = word(game, style + texture_offset);
        if (texture == 0u) gt_core_null_object_check(game);
        func_089E4BC4(game, texture, binding, 0u);
        drawer->delegate = word(game, style + texture_offset);
        draw(frame.at(cap), binding);
    }
    clear_state_fields(game, drawer);
    call_virtual(game, drawer, 0x154u, {drawer});
}

// Draws the object `self` when `count` (a1) is not negative: a rich path when `flags` (t0) is set, `self[0x118]` is non-zero
// and `self[0x152]` is 1, a table-driven path when the scale at +0x170/+0x174 is positive, else the plain draw with the
// second argument (t1) passed along. a2/a3 are forwarded to the draw helpers. v0 is the last call's.
GT_FUNCTION(0x089C5FE0u, mRenderContextPSP_draw_textured_points, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 count, u32 arg2, Ptr<Object_089C5148_3> arg3, Ptr<Object_089C5148_4> flags, u32 extra)) {
    GT_FRAME(0x100u);
    GT_LOCAL(Object_08AFA5C0, local_0, 0u);
    if (signed_of(count) < 0) return;
    if (flags == 0u || self->drawn == 0u) {
        render::disable(game, 2u);
        render::send_pending(game);
        const u32 state = func_089A8B20(game, self);
        const float value = mRenderContext_get_opacity(game, self);
        render::draw_textured_points(game, count, state, arg2, arg3, flags, extra, value);
        return;
    }
    if (self->f152 == 1) {
        const Ptr<Object_089C5FE0_record> record = &g_psp_textured_points_record;
        local_0.picture[0].fC = record->fC;
        local_0.picture[0].f8 = record->f8;
        local_0.picture[0].f4 = record->f4;
        local_0.picture[0].f0 = record->f0;
        const float value = mRenderContext_get_opacity(game, self);
        const u32 handle = pack_color_scaled_alpha(game, self + 0x160u, value);
        render::enable(game, 0x64u);
        render::set_ambient(game, 0u, 0xFF000000u);
        render::set_separate_specular(game, 3u, 1u);
        render::enable(game, 0x65u);
        render::set_light_colour(game, 0x65u, 0u, 0xFF000000u);
        render::set_light_colour(game, 0x65u, 1u, 0xFF000000u);
        render::set_light_colour(game, 0x65u, 4u, 0xFFFFFFFFu);
        render::set_light(game, 0x65u, 0xDu, pointer_cast<float>(&local_0));
        render::set_material_colour(game, 1u, 1u, handle & 0xFF000000u);
        render::set_material_colour(game, 1u, 4u, handle);
        render::set_material_shine(game, 1u, 0.0f);
        render::enable(game, 2u);
        forward_value_to_delegate(game, self, 0u);
        draw_transformed_textured_vertices(game, self, count, arg2, arg3, flags);
        render::disable(game, 2u);
        render::set_separate_specular(game, 3u, 0u);
        render::disable(game, 0x65u);
        render::disable(game, 0x64u);
        return;
    }
    render::enable(game, 2u);
    forward_value_to_delegate(game, self, 0u);
    if (0.0f < self->tex_blur_x || 0.0f < self->tex_blur_y) {
        const u32 sink = func_08AFAA04(game);
        Class_08CD77F0_construct(game, &local_0);
        create_textured_picture(game, &local_0, 0x40u, 1u, 2u, 0u, 0u);
        call_virtual_with_zero(game, &local_0);
        const Ptr<Object_089C5FE0_entry> entry = apply_picture_size(game, &local_0);
        entry->fC = 1.0f;
        entry->f8 = 1.0f;
        render::use_texture(game, pointer_cast<Object_08AF6CE0>(entry));
        const Ptr<u16> table = call_virtual(game, address_of(local_0), 0x48u, {address_of(local_0), 0u, 0u, 0u, 0u}).v0;
        for (u32 i = 0u; i != 0x40u; ++i) table[i] = 0xFFFFFFFFu;
        render::flush_texture(game);
        call_virtual(game, sink, 0x18u, {sink});
        render::set_colour(game, 0xFFFFFFFFu);
        set_blend_mode(game, self, self->colour_state.fC);
        render::set_texture_option(game, 2u, 0x8000u);
        subdivide_pairs_2(game, 0.0f, 0.0f, 100.0f, 100.0f, 0.0f, 0.0f, 64.0f, 1.0f);
        Class_08CD77F0_destroy(game, &local_0);
        render::disable(game, 2u);
        return;
    }
    render::send_pending(game);
    const u32 state = func_089A8B20(game, self);
    const float value = mRenderContext_get_opacity(game, self);
    render::draw_textured_points(game, count, state, arg2, arg3, flags, extra, value);
    render::disable(game, 2u);
}

} // namespace gt::game
