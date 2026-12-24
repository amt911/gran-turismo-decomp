// Structured rewrites of functions from 089AC618 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089AC618_r2132 {

using namespace gt::game::structured;

// Draws a thick polyline through `points` (a1) transformed by `transform` (a2) on `drawer` (a0) with `style` (a3);
// f12 is the point count, f13 the width, f14/f15 the end cap length/ratio and f16/f17 the start cap length/ratio.
// Binds the style texture when present, emits a quad per non-empty segment through virtual slot 0x10C, builds the start
// and end caps when style+8 / style+4 are set and draws them, then finishes with 0x089A8C24 and virtual slot 0x154.
void func_089AC618(Runtime &rt, AllegrexContext &ctx) {
    const u32 drawer = argument(ctx, 0);
    const u32 points = argument(ctx, 1);
    const u32 transform = argument(ctx, 2);
    const u32 style = argument(ctx, 3);
    const float count = float_argument(ctx, 0);
    const float width = float_argument(ctx, 1);
    float end_length = float_argument(ctx, 2);
    const float end_ratio = float_argument(ctx, 3);
    float start_length = float_argument(ctx, 4);
    const float start_ratio = float_argument(ctx, 5);
    GuestFrame frame(ctx, 0x110u);
    const u32 binding = frame.at(0x18u);
    const u32 quad = frame.at(0x78u);
    put(rt, frame.at(0xA8u), points);
    call_virtual(rt, ctx, drawer, 0x150u, {drawer});
    put(rt, frame.at(0xA4u), 0u);
    if (word(rt, style) != 0u) {
        call(rt, ctx, 0x089E4BC4u, {word(rt, style), binding, 0u});
        put8(rt, drawer + 0x118u, 1u);
        put(rt, frame.at(0xA4u), binding);
        put(rt, drawer + 0x11Cu, word(rt, style));
    }
    if (count == 0.0f) {
        give(ctx, 0u);
        return;
    }
    s32 segments = gt::trunc_word(count);
    if (static_cast<float>(segments) != count || count == 1.0f) ++segments;
    const auto draw = [&](u32 record, u32 texture) {
        call_virtual(rt, ctx, drawer, 0x10Cu, {drawer, word(rt, 0x08C8CC14u), 4u, record, texture, 0u});
    };
    if (segments > 0) {
        const float half = psp_mul(width, 0.5f);
        put(rt, frame.at(0xA0u), 1u);
        put(rt, frame.at(0xACu), word(rt, frame.at(0xA8u)) + 8u);
        u32 point = word(rt, frame.at(0xACu));
        call(rt, ctx, 0x08B4AC54u, {frame.at(0u), word(rt, frame.at(0xA8u)), transform});
        for (s32 i = 1; i < segments; ++i, point += 8u) {
            call(rt, ctx, 0x08B4AC54u, {frame.at(8u), point, transform});
            if (i == segments - 1) {
                const float t = count - static_cast<float>(i);
                const float x0 = float_at(rt, point - 8u), y0 = float_at(rt, point - 4u);
                const float last_y = y0 + psp_mul(t, float_at(rt, point + 4u) - y0);
                const float last_x = x0 + psp_mul(t, float_at(rt, point) - x0);
                put_float(rt, frame.at(0x14u), last_y);
                put_float(rt, frame.at(0x10u), last_x);
                call(rt, ctx, 0x08B4AC54u, {frame.at(8u), frame.at(0x10u), transform});
            }
            const float prev_x = float_at(rt, frame.at(0u)), prev_y = float_at(rt, frame.at(4u));
            const float cur_x = float_at(rt, frame.at(8u)), cur_y = float_at(rt, frame.at(0xCu));
            const float step_x = cur_x - prev_x;
            const float step_y = cur_y - prev_y;
            const float length = std::sqrt(psp_mul(step_x, step_x) + psp_mul(step_y, step_y));
            if (length == 0.0f) continue;
            const float scale = half / length;
            const float across_y = psp_mul(step_y, scale);
            const float across_x = psp_mul(step_x, scale);
            const float out = 0.0f <= across_y ? across_y + 1.0f : across_y - 1.0f;
            if (word(rt, frame.at(0xA0u)) != 0u) {
                const float a = prev_x - out;
                const float b = out + prev_x;
                const float c = prev_y - across_x;
                const float d = across_x + prev_y;
                put_float(rt, quad + 8u, a);
                put_float(rt, quad, b);
                put_float(rt, quad + 4u, c);
                put_float(rt, quad + 0xCu, d);
            }
            {
                const float a = cur_x - out;
                const float b = out + cur_x;
                const float c = cur_y - across_x;
                const float d = across_x + cur_y;
                put_float(rt, quad + 0x18u, a);
                put_float(rt, quad + 0x10u, b);
                put_float(rt, quad + 0x14u, c);
                put_float(rt, quad + 0x1Cu, d);
            }
            draw(quad, word(rt, frame.at(0xA4u)));
            if (word(rt, frame.at(0xA0u)) != 0u && word(rt, style + 8u) != 0u) {
                const float from_x = float_at(rt, frame.at(0u)), from_y = float_at(rt, frame.at(4u));
                if (start_length == 0.0f) start_length = half;
                const float a = psp_mul(start_length, -(step_x / length));
                const float b = psp_mul(start_length, -(step_y / length));
                const float ratio_x = psp_mul(a, start_ratio);
                const float ratio_y = psp_mul(b, start_ratio);
                const float ext_x = a + from_x;
                const float ext_y = b + from_y;
                put_float(rt, frame.at(0x58u), ratio_y + from_x);
                put_float(rt, frame.at(0x5Cu), from_y - ratio_x);
                put_float(rt, frame.at(0x60u), from_x - ratio_y);
                put_float(rt, frame.at(0x64u), ratio_x + from_y);
                put_float(rt, frame.at(0x68u), ratio_y + ext_x);
                put_float(rt, frame.at(0x6Cu), ext_y - ratio_x);
                put_float(rt, frame.at(0x70u), ext_x - ratio_y);
                put_float(rt, frame.at(0x74u), ratio_x + ext_y);
            }
            if (i == segments - 1 && word(rt, style + 4u) != 0u) {
                const float to_x = float_at(rt, frame.at(8u)), to_y = float_at(rt, frame.at(0xCu));
                if (end_length == 0.0f) end_length = half;
                const float b = psp_mul(end_length, step_y / length);
                const float a = psp_mul(end_length, step_x / length);
                const float ext_y = b + to_y;
                const float ext_x = a + to_x;
                const float ratio_y = psp_mul(b, end_ratio);
                const float ratio_x = psp_mul(a, end_ratio);
                put_float(rt, frame.at(0x38u), ratio_y + to_x);
                put_float(rt, frame.at(0x3Cu), to_y - ratio_x);
                put_float(rt, frame.at(0x40u), to_x - ratio_y);
                put_float(rt, frame.at(0x44u), ratio_x + to_y);
                put_float(rt, frame.at(0x48u), ratio_y + ext_x);
                put_float(rt, frame.at(0x4Cu), ext_y - ratio_x);
                put_float(rt, frame.at(0x50u), ext_x - ratio_y);
                put_float(rt, frame.at(0x54u), ratio_x + ext_y);
            }
            put(rt, frame.at(0xA0u), 0u);
            put(rt, frame.at(0u), word(rt, frame.at(8u)));
            put(rt, quad, word(rt, quad + 0x10u));
            put(rt, frame.at(4u), word(rt, frame.at(0xCu)));
            for (u32 k = 4u; k != 0x10u; k += 4u) put(rt, quad + k, word(rt, quad + 0x10u + k));
        }
    }
    for (const auto &[texture_offset, cap] : {std::pair{8u, 0x58u}, std::pair{4u, 0x38u}}) {
        if (word(rt, style + texture_offset) == 0u) continue;
        put8(rt, drawer + 0x118u, 1u);
        const u32 texture = word(rt, style + texture_offset);
        if (texture == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50A4u});
        call(rt, ctx, 0x089E4BC4u, {texture, binding, 0u});
        put(rt, drawer + 0x11Cu, word(rt, style + texture_offset));
        draw(frame.at(cap), binding);
    }
    call(rt, ctx, 0x089A8C24u, {drawer});
    call_virtual(rt, ctx, drawer, 0x154u, {drawer});
}

// Draws the object `self` when `count` (a1) is not negative: a rich path when `flags` (t0) is set, `self[0x118]` is non-zero
// and `self[0x152]` is 1, a table-driven path when the scale at +0x170/+0x174 is positive, else the plain draw with the
// second argument (t1) passed along. a2/a3 are forwarded to the draw helpers. v0 is the last call's.
void func_089C5FE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 flags = argument(ctx, 4);
    const u32 extra = argument(ctx, 5);
    GuestFrame frame(ctx, 0x100u);
    if (signed_of(count) < 0) return;
    if (flags == 0u || u8_at(rt, self + 0x118u) == 0u) {
        call(rt, ctx, 0x08B54FB8u, {2u});
        call(rt, ctx, 0x08B59838u);
        const u32 state = call(rt, ctx, 0x089A8B20u, {self});
        const float value = call_float(rt, ctx, 0x089A8BF4u, {self});
        call(rt, ctx, 0x08B53978u, {count, state, arg2, arg3, flags, extra}, {value});
        return;
    }
    if (s8_at(rt, self + 0x152u) == 1) {
        const u32 record = 0x08C8CC54u;
        put(rt, frame.at(0xCu), word(rt, record + 0xCu));
        put(rt, frame.at(8u), word(rt, record + 8u));
        put(rt, frame.at(4u), word(rt, record + 4u));
        put(rt, frame.at(0u), word(rt, record));
        const float value = call_float(rt, ctx, 0x089A8BF4u,
                                       {self, word(rt, frame.at(0u)), word(rt, frame.at(4u)), word(rt, frame.at(0xCu))});
        const u32 handle = call(rt, ctx, 0x08964254u, {self + 0x160u}, {value});
        call(rt, ctx, 0x08B58874u, {0x64u});
        call(rt, ctx, 0x08B57744u, {0u, 0xFF000000u});
        call(rt, ctx, 0x08B57750u, {3u, 1u});
        call(rt, ctx, 0x08B58874u, {0x65u});
        call(rt, ctx, 0x08B57820u, {0x65u, 0u, 0xFF000000u});
        call(rt, ctx, 0x08B57820u, {0x65u, 1u, 0xFF000000u});
        call(rt, ctx, 0x08B57820u, {0x65u, 4u, 0xFFFFFFFFu});
        call(rt, ctx, 0x08B57AB8u, {0x65u, 0xDu, frame.at(0u)});
        call(rt, ctx, 0x08B5730Cu, {1u, 1u, handle & 0xFF000000u});
        call(rt, ctx, 0x08B5730Cu, {1u, 4u, handle});
        call(rt, ctx, 0x08B572C8u, {1u, 0xBu}, {0.0f});
        call(rt, ctx, 0x08B58874u, {2u});
        call(rt, ctx, 0x089A8C40u, {self, 0u});
        call(rt, ctx, 0x089C5148u, {self, count, arg2, arg3, flags});
        call(rt, ctx, 0x08B54FB8u, {2u});
        call(rt, ctx, 0x08B57750u, {3u, 0u});
        call(rt, ctx, 0x08B54FB8u, {0x65u});
        call(rt, ctx, 0x08B54FB8u, {0x64u});
        return;
    }
    call(rt, ctx, 0x08B58874u, {2u});
    call(rt, ctx, 0x089A8C40u, {self, 0u});
    if (0.0f < float_at(rt, self + 0x170u) || 0.0f < float_at(rt, self + 0x174u)) {
        const u32 sink = call(rt, ctx, 0x08AFAA04u);
        call(rt, ctx, 0x08AFB4B4u, {frame.at(0u)});
        call(rt, ctx, 0x08AFAD8Cu, {frame.at(0u), 0x40u, 1u, 2u, 0u, 0u});
        call(rt, ctx, 0x08AFA5C0u, {frame.at(0u)});
        const u32 entry = call(rt, ctx, 0x08AFAA78u, {frame.at(0u), 0u});
        put_float(rt, entry + 0xCu, 1.0f);
        put_float(rt, entry + 8u, 1.0f);
        call(rt, ctx, 0x08B52578u, {entry});
        const u32 table = call_virtual(rt, ctx, frame.at(0u), 0x48u, {frame.at(0u), 0u, 0u, 0u, 0u});
        for (u32 i = 0u; i != 0x40u; ++i) put16(rt, table + 2u * i, 0xFFFFFFFFu);
        call(rt, ctx, 0x08B55B90u, {0x40u, 0xFFFFFFFFu});
        call_virtual(rt, ctx, sink, 0x18u, {sink});
        call(rt, ctx, 0x08B57DE8u, {0xFFFFFFFFu});
        call(rt, ctx, 0x089C4810u, {self, word(rt, self + 0x184u)});
        call(rt, ctx, 0x08B55AACu, {2u, 0x8000u});
        call(rt, ctx, 0x089C5394u, {}, {0.0f, 0.0f, 100.0f, 100.0f, 0.0f, 0.0f, 64.0f, 1.0f});
        call(rt, ctx, 0x08AFB0F8u, {frame.at(0u)});
        call(rt, ctx, 0x08B54FB8u, {2u});
        return;
    }
    call(rt, ctx, 0x08B59838u);
    const u32 state = call(rt, ctx, 0x089A8B20u, {self});
    const float value = call_float(rt, ctx, 0x089A8BF4u, {self});
    call(rt, ctx, 0x08B53978u, {count, state, arg2, arg3, flags, extra}, {value});
    call(rt, ctx, 0x08B54FB8u, {2u});
}

} // namespace st_089AC618_r2132
} // namespace gt::game

GT_DECOMP(0x089AC618u, gt::game::st_089AC618_r2132::func_089AC618, gt::ReturnKind::Word);
GT_DECOMP(0x089C5FE0u, gt::game::st_089AC618_r2132::func_089C5FE0, gt::ReturnKind::Word);
