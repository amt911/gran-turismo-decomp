// Structured rewrites of functions from 089AC618 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089AC618 {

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
        bool first = true;
        const float half = psp_mul(width, 0.5f);
        put(rt, frame.at(0xA0u), 1u);
        put(rt, frame.at(0xACu), points + 8u);
        call(rt, ctx, 0x08B4AC54u, {frame.at(0u), points, transform});
        for (s32 i = 1; i < segments; ++i) {
            const u32 point = points + static_cast<u32>(i) * 8u;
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
            if (first) {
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
            if (first && word(rt, style + 8u) != 0u) {
                if (start_length == 0.0f) start_length = half;
                const float a = psp_mul(start_length, -(step_x / length));
                const float b = psp_mul(start_length, -(step_y / length));
                const float ratio_x = psp_mul(a, start_ratio);
                const float ratio_y = psp_mul(b, start_ratio);
                const float ext_x = a + prev_x;
                const float ext_y = b + prev_y;
                put_float(rt, frame.at(0x58u), ratio_y + prev_x);
                put_float(rt, frame.at(0x5Cu), prev_y - ratio_x);
                put_float(rt, frame.at(0x60u), prev_x - ratio_y);
                put_float(rt, frame.at(0x64u), ratio_x + prev_y);
                put_float(rt, frame.at(0x68u), ratio_y + ext_x);
                put_float(rt, frame.at(0x6Cu), ext_y - ratio_x);
                put_float(rt, frame.at(0x70u), ext_x - ratio_y);
                put_float(rt, frame.at(0x74u), ratio_x + ext_y);
            }
            if (i == segments - 1 && word(rt, style + 4u) != 0u) {
                if (end_length == 0.0f) end_length = half;
                const float b = psp_mul(end_length, step_y / length);
                const float a = psp_mul(end_length, step_x / length);
                const float ext_y = b + cur_y;
                const float ext_x = a + cur_x;
                const float ratio_y = psp_mul(b, end_ratio);
                const float ratio_x = psp_mul(a, end_ratio);
                put_float(rt, frame.at(0x38u), ratio_y + cur_x);
                put_float(rt, frame.at(0x3Cu), cur_y - ratio_x);
                put_float(rt, frame.at(0x40u), cur_x - ratio_y);
                put_float(rt, frame.at(0x44u), ratio_x + cur_y);
                put_float(rt, frame.at(0x48u), ratio_y + ext_x);
                put_float(rt, frame.at(0x4Cu), ext_y - ratio_x);
                put_float(rt, frame.at(0x50u), ext_x - ratio_y);
                put_float(rt, frame.at(0x54u), ratio_x + ext_y);
            }
            first = false;
            put(rt, frame.at(0xA0u), 0u);
            put_float(rt, frame.at(0u), cur_x);
            put_float(rt, frame.at(4u), cur_y);
            for (u32 k = 0u; k != 0x10u; k += 4u) put(rt, quad + k, word(rt, quad + 0x10u + k));
        }
    }
    for (const auto &[texture_offset, cap] : {std::pair{8u, 0x58u}, std::pair{4u, 0x38u}}) {
        const u32 texture = word(rt, style + texture_offset);
        if (texture == 0u) continue;
        put8(rt, drawer + 0x118u, 1u);
        if (texture == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50A4u});
        call(rt, ctx, 0x089E4BC4u, {texture, binding, 0u});
        put(rt, drawer + 0x11Cu, word(rt, style + texture_offset));
        draw(frame.at(cap), binding);
    }
    call(rt, ctx, 0x089A8C24u, {drawer});
    call_virtual(rt, ctx, drawer, 0x154u, {drawer});
}

// Emits a grid of vertices through 0x089AC2A8(emitter, record, vertices + 16 * k, descriptor; x, y): `columns` and `rows` are
// float arrays (begin at +0, end at +4). Each row (y * rows[r], then a closing row at y) runs over each column (x * columns[j],
// then a closing column at x), updating the record on the stack before each call.
void func_089ACCA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 emitter = argument(ctx, 0);
    const u32 columns = argument(ctx, 1);
    const u32 rows = argument(ctx, 2);
    const u32 vertices = argument(ctx, 3);
    const u32 descriptor = argument(ctx, 4);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 record = frame.at(0u);
    put(rt, frame.at(0x18u), rows);
    const s32 column_count = signed_of(word(rt, columns + 4u) - word(rt, columns)) >> 2;
    const s32 row_count = signed_of(word(rt, rows + 4u) - word(rt, rows)) >> 2;
    put(rt, frame.at(0x14u), static_cast<u32>(row_count));
    put(rt, record, 0u);
    put(rt, frame.at(0x10u), static_cast<u32>(column_count + 1));
    put(rt, record + 8u, 0u);
    put(rt, record + 0xCu, 0u);
    put(rt, record + 4u, 0u);
    const auto emit_row = [&](u32 first_vertex) {
        u32 column = 0u;
        if (column_count > 0) {
            for (; column != static_cast<u32>(column_count); ++column) {
                const u32 values = word(rt, columns);
                const u32 base = word(rt, vertices);
                put_float(rt, record + 8u, psp_mul(x, float_at(rt, values + column * 4u)));
                call(rt, ctx, 0x089AC2A8u, {emitter, record, base + (first_vertex + column) * 16u, descriptor}, {x, y});
                put_float(rt, record, float_at(rt, record + 8u));
            }
        }
        const u32 base = word(rt, vertices);
        put_float(rt, record + 8u, x);
        call(rt, ctx, 0x089AC2A8u, {emitter, record, base + (column + first_vertex) * 16u, descriptor}, {x, y});
    };
    u32 row = 0u;
    if (row_count > 0) {
        do {
            const u32 values = word(rt, word(rt, frame.at(0x18u)));
            const float value = float_at(rt, values + row * 4u);
            put(rt, record, 0u);
            put_float(rt, record + 0xCu, psp_mul(y, value));
            emit_row(row * word(rt, frame.at(0x10u)));
            ++row;
            put_float(rt, record + 4u, float_at(rt, record + 0xCu));
        } while (word(rt, frame.at(0x14u)) != row);
    }
    const u32 first_vertex = row * word(rt, frame.at(0x10u));
    put_float(rt, record + 0xCu, y);
    put(rt, record, 0u);
    emit_row(first_vertex);
}

// Builds and installs self's fields +0xB8, +0xBC and +0xC0 from guest factories, then calls 0x089AF5E8(self, 1) and
// 0x08BFA998(self + 0x12C, 10); the temporaries are destroyed in turn. v0 is the last destroy's.
void func_089AF6A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 a = frame.at(0x14u);
    const u32 t = frame.at(0xCu);
    const u32 r = frame.at(0x10u);
    const u32 b = frame.at(0x18u);
    const u32 c = frame.at(0x1Cu);
    const u32 n1 = frame.at(8u);
    const u32 n2 = frame.at(4u);
    const u32 field_b8 = self + 0xB8u;

    call(rt, ctx, 0x089C9C34u, {a});
    const u32 handle = word(rt, a);
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA518Cu});
    call(rt, ctx, 0x08B85EB8u, {t, 0x08CA51DCu, frame.at(1u)});
    call(rt, ctx, 0x089C5D04u, {r, handle, t});
    if (field_b8 != r) call(rt, ctx, 0x08A5BAD8u, {field_b8, word(rt, r)});
    call(rt, ctx, 0x08A5B9ECu, {r});
    {
        const u32 block = word(rt, t);
        if (block - 0xCu != 0x08D74FD0u &&
            static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(0u)});
        }
    }

    call(rt, ctx, 0x089A5CF0u, {b});
    const u32 owner = word(rt, self + 0xB8u);
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA50D4u});
    call(rt, ctx, 0x08A69B3Cu, {n1, 0x08CA51ECu});
    call(rt, ctx, 0x08A7BFD0u, {owner, b, n1});
    call(rt, ctx, 0x08A69D68u, {n1});

    put(rt, self + 0xBCu, word(rt, b));
    call(rt, ctx, 0x089E2350u, {c});
    const u32 target = word(rt, b);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5170u});
    call(rt, ctx, 0x08A69B3Cu, {n2, 0x08CA51F8u});
    call(rt, ctx, 0x08A7BFD0u, {target, c, n2});
    call(rt, ctx, 0x08A69D68u, {n2});

    const u32 holder = word(rt, c);
    if (holder != 0u) {
        put(rt, self + 0xC0u, holder);
    } else {
        const u32 source = word(rt, b);
        if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5170u});
        put(rt, self + 0xC0u, word(rt, source + 0xF4u));
    }

    call(rt, ctx, 0x089AF5E8u, {self, 1u});
    call(rt, ctx, 0x08BFA998u, {self + 0x12Cu, 0xAu});
    call(rt, ctx, 0x08A5B9ECu, {c});
    call(rt, ctx, 0x08A5B9ECu, {b});
    call(rt, ctx, 0x08A5B9ECu, {a});
}

} // namespace st_089AC618
} // namespace gt::game

GT_DECOMP(0x089AC618u, gt::game::st_089AC618::func_089AC618, gt::ReturnKind::Word);
GT_DECOMP(0x089ACCA0u, gt::game::st_089AC618::func_089ACCA0, gt::ReturnKind::Void);
GT_DECOMP(0x089AF6A0u, gt::game::st_089AC618::func_089AF6A0, gt::ReturnKind::Word);
