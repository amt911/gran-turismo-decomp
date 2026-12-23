// Structured rewrites of functions from 089A7120 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A7120 {

using namespace gt::game::structured;

// Decides whether `object` (a0) is active: 0 when the first probe is 0 or the second returns 3, else 0 when the third
// returns 2, otherwise 1.
void func_089A7120(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x089A70D4u, {object}) != 0u) {
        if (call(rt, ctx, 0x089A6EA4u, {object}) != 3u) {
            if (call(rt, ctx, 0x089A6F38u, {object}) != 2u) {
                give(ctx, 1u);
                return;
            }
        }
    }
    give(ctx, 0u);
}

// Tail-calls virtual slot 0xC of the object's vtable (vtable at +0, vtable slot at +0xC) found at a0+0x64, with (that object,
// a0, a1); v0 is a0, and v0 is left as a0 when the pointer is null.
void func_089A8D3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 aux = argument(ctx, 1);
    const u32 target = word(rt, object + 0x64u);
    if (target == 0u) {
        give(ctx, object);
        return;
    }
    call_virtual(rt, ctx, target, 0xCu, {target, object, aux});
}

// Updates the two floats of `object` (a0) at +0xE4 / +0xE8 from a 4-float record at +0xA0 (or the result of 0x089A3130(a1),
// or filled ext_y 0x08969B98 when non-zero), moved halfway to the previous record; passes the new pair through 0x089A8A78 under
// the lock at 0x08CF4A2C.
void func_089AAB80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 aux = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x089AA48Cu, {object});
    if (aux != 0u) call(rt, ctx, 0x089A3130u, {aux});
    const u32 result = given(ctx);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    const u32 record = object + 0xA0u;
    if (result != 0u) {
        call(rt, ctx, 0x08969B98u, {result, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu)});
    } else if (frame.at(0x10u) != record) {
        put_float(rt, frame.at(0x1Cu), float_at(rt, record + 0xCu));
        put_float(rt, frame.at(0x10u), float_at(rt, record));
        put_float(rt, frame.at(0x14u), float_at(rt, record + 4u));
        put_float(rt, frame.at(0x18u), float_at(rt, record + 8u));
    }
    const float half = float_of(0x3F000000u);
    const float y_new = float_at(rt, frame.at(0x14u)) + float_at(rt, frame.at(0x1Cu)) * half;
    const float x_new = float_at(rt, frame.at(0x10u)) + float_at(rt, frame.at(0x18u)) * half;
    put_float(rt, frame.at(4u), y_new);
    put_float(rt, frame.at(0u), x_new);
    call(rt, ctx, 0x089A8A78u, {object, frame.at(0u), frame.at(4u)});
    call(rt, ctx, guest::heap_lock, {0x08CF4A2Cu});
    const float fy = float_at(rt, frame.at(4u));
    const float fx = float_at(rt, frame.at(0u));
    put_float(rt, object + 0xE8u, fy);
    put_float(rt, object + 0xE4u, fx);
    call(rt, ctx, guest::heap_unlock, {0x08CF4A2Cu});
}

// When `mode` (ratio_x) is zero, fills a handle at sp+0 with 0x089AB370(sp, a1, 0), reports a null handle via
// 0x08A5BB7C(0x08CA50C4), calls 0x0897BB68(handle->+0x14) and releases the handle with 0x08A5B9EC(sp); v0 is untouched when
// ratio_x is non-zero.
void func_089AB5D8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    if (mode != 0u) return;
    call(rt, ctx, 0x089AB370u, {frame.at(0u), source, mode});
    const u32 handle = word(rt, frame.at(0u));
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50C4u});
    call(rt, ctx, 0x0897BB68u, {word(rt, handle + 0x14u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Draws two segments forming a quad through virtual slot 0x10C of `object` (a0) with the vertex record built at sp from
// the float arguments f12..f15 (x0, y0, x1, y1) and the texture list 0x08C8CC14.
void func_089AC0A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float x0 = float_argument(ctx, 0), y0 = float_argument(ctx, 1);
    const float x1 = float_argument(ctx, 2), y1 = float_argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const float sum_x = x0 + x1;
    const float sum_y = y0 + y1;
    put_float(rt, frame.at(0x10u), x0);
    put_float(rt, frame.at(0x18u), sum_x);
    put_float(rt, frame.at(0x1Cu), sum_y);
    put_float(rt, frame.at(0u), x0);
    put_float(rt, frame.at(4u), y0);
    put_float(rt, frame.at(8u), sum_x);
    put_float(rt, frame.at(0xCu), y0);
    put_float(rt, frame.at(0x14u), sum_y);
    call_virtual(rt, ctx, object, 0x10Cu, {object, word(rt, 0x08C8CC14u), 4u, frame.at(0u), 0u, 0u});
}

// Draws a thick polyline through `points` (a1) transformed ext_y `transform` (ratio_x) on `drawer` (a0) with `style` (a3); f12 is
// the point count, f13 the width, f14/f15 the end cap length/ratio and f16/f17 the start cap length/ratio. Binds the
// style texture when present, emits a quad per non-empty segment through virtual slot 0x10C, builds the start and end
// caps when style+8 / style+4 are set and draws them, then finishes with 0x089A8C24 and virtual slot 0x154.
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
    call_virtual(rt, ctx, drawer, 0x150u, {drawer});
    u32 bound = 0u;
    if (word(rt, style) != 0u) {
        call(rt, ctx, 0x089E4BC4u, {word(rt, style), binding, 0u});
        put8(rt, drawer + 0x118u, 1u);
        bound = binding;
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
        call(rt, ctx, 0x08B4AC54u, {frame.at(0u), points, transform});
        for (s32 i = 1; i < segments; ++i) {
            const u32 point = points + static_cast<u32>(i) * 8u;
            call(rt, ctx, 0x08B4AC54u, {frame.at(8u), point, transform});
            if (i == segments - 1) {
                const float t = count - static_cast<float>(i);
                const float x0 = float_at(rt, point - 8u), y0 = float_at(rt, point - 4u);
                put_float(rt, frame.at(0x14u), y0 + psp_mul(t, float_at(rt, point + 4u) - y0));
                put_float(rt, frame.at(0x10u), x0 + psp_mul(t, float_at(rt, point) - x0));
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
                put_float(rt, quad + 8u, prev_x - out);
                put_float(rt, quad, out + prev_x);
                put_float(rt, quad + 4u, prev_y - across_x);
                put_float(rt, quad + 0xCu, across_x + prev_y);
            }
            put_float(rt, quad + 0x18u, cur_x - out);
            put_float(rt, quad + 0x10u, out + cur_x);
            put_float(rt, quad + 0x14u, cur_y - across_x);
            put_float(rt, quad + 0x1Cu, across_x + cur_y);
            draw(quad, bound);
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

// Writes a text into `object` (a0) through 0x08B85EB8 from `source` (a1): when source+0xC0 is set and source+0xFC is non-zero,
// 0x089DFAAC fills two stack words and the text 0x08CA510C/114/11C/128 (chosen ext_y source+0xF0/+0xF4) is written with the
// matching word at sp+4/3/2/1; otherwise the plain text 0x08C8C74C with sp+0. v0 = object.
void func_089ACBB4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 pending = word(rt, source + 0xC0u);
    if (pending != 0u && u8_at(rt, source + 0xFCu) != 0u) {
        call(rt, ctx, 0x089DFAACu, {pending, frame.at(8u), frame.at(0xCu)});
        const bool first_set = word(rt, source + 0xF0u) != 0u;
        const bool second_set = word(rt, source + 0xF4u) != 0u;
        u32 text, off;
        if (!first_set) {
            if (second_set) { text = 0x08CA5114u; off = 3u; }
            else { text = 0x08CA510Cu; off = 4u; }
        } else {
            if (second_set) { text = 0x08CA5128u; off = 1u; }
            else { text = 0x08CA511Cu; off = 2u; }
        }
        call(rt, ctx, 0x08B85EB8u, {object, text, frame.at(off)});
        give(ctx, object);
        return;
    }
    call(rt, ctx, 0x08B85EB8u, {object, 0x08C8C74Cu, frame.at(0u)});
    give(ctx, object);
}

// Emits a grid of vertices through 0x089AC2A8(a, sp, d[0] + 16*k, e; f12 = x, f13 = y): `b` (a1) and `c` (ratio_x) are float
// arrays whose entry count is (b[4] - b[0]) >> 2 and (c[4] - c[0]) >> 2, `d` (a3) the vertex array and `e` (t0) the
// descriptor. For each row r of c (y * c[r]) and a closing row (y), for each column j of b (x * b[j]) and a closing column
// (x), sets the record at sp and calls 0x089AC2A8; v0 = the last call's.
void func_089ACCA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 a = argument(ctx, 0), b = argument(ctx, 1), c = argument(ctx, 2);
    const u32 d = argument(ctx, 3), e = argument(ctx, 4);
    const float x = float_argument(ctx, 0), y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 record = frame.at(0u);
    const s32 nb = signed_of(word(rt, b + 4u) - word(rt, b)) >> 2;
    const s32 nc = signed_of(word(rt, c + 4u) - word(rt, c)) >> 2;
    put(rt, frame.at(0x10u), static_cast<u32>(nb + 1));
    put(rt, frame.at(0x14u), static_cast<u32>(nc));
    put(rt, frame.at(0x18u), c);
    put(rt, record, 0u);
    put(rt, record + 4u, 0u);
    put(rt, record + 8u, 0u);
    put(rt, record + 0xCu, 0u);
    const auto emit = [&](u32 k) {
        call(rt, ctx, 0x089AC2A8u, {a, record, word(rt, d) + k * 16u, e}, {x, y});
    };
    const auto row = [&](u32 r) {
        const u32 base = r * static_cast<u32>(nb + 1);
        put(rt, record, 0u);
        u32 j = 0u;
        for (; signed_of(j) < nb; ++j) {
            put_float(rt, record + 8u, psp_mul(x, float_at(rt, word(rt, b) + j * 4u)));
            emit(base + j);
            put(rt, record, word(rt, record + 8u));
        }
        put_float(rt, record + 8u, x);
        emit(base + j);
    };
    u32 r = 0u;
    if (nc > 0) {
        for (; signed_of(r) < nc; ++r) {
            const u32 row_values = word(rt, word(rt, frame.at(0x18u)));
            put_float(rt, record + 0xCu, psp_mul(y, float_at(rt, row_values + r * 4u)));
            row(r);
            put(rt, record + 4u, word(rt, record + 0xCu));
        }
    }
    put_float(rt, record + 0xCu, y);
    row(r);
}

// When `mode` (ratio_x) is 1: 0x089A354C fills the handle at sp+4 from a3, 0x089AB370 fills sp+0 from a1, a null handle reports
// via 0x08A5BB7C(0x08CA50C4), 0x089AFC78 takes both handles and both are released with 0x08A5B9EC. v0 = 1.
void func_089AFE00(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x089A354Cu, {frame.at(4u), extra});
    call(rt, ctx, 0x089AB370u, {frame.at(0u), source});
    const u32 handle = word(rt, frame.at(0u));
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50C4u});
    call(rt, ctx, 0x089AFC78u, {handle, word(rt, frame.at(4u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Replaces `object`'s (a0) pointer at +0x40 with `value` (a1) under the lock 0x08CF4ACC: retains value (0x08A5BA08), releases
// the old one (0x08A5B930), stores it, announces it (0x089AFE84) and tail-calls the unlock 0x08B3457C.
void func_089B0044(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    constexpr u32 kLock = 0x08CF4ACCu;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {kLock});
    if (value != 0u) call(rt, ctx, guest::object_retain_weak, {value});
    const u32 old = word(rt, object + 0x40u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x40u, value);
    call(rt, ctx, 0x089AFE84u, {object, value});
    tail_call(ctx, guest::heap_unlock, {kLock});
}

} // namespace st_089A7120
} // namespace gt::game

GT_DECOMP(0x089A7120u, gt::game::st_089A7120::func_089A7120, gt::ReturnKind::Word);
GT_DECOMP(0x089A8D3Cu, gt::game::st_089A7120::func_089A8D3C, gt::ReturnKind::Word);
GT_DECOMP(0x089AAB80u, gt::game::st_089A7120::func_089AAB80, gt::ReturnKind::Word);
GT_DECOMP(0x089AB5D8u, gt::game::st_089A7120::func_089AB5D8, gt::ReturnKind::Word);
GT_DECOMP(0x089AC0A0u, gt::game::st_089A7120::func_089AC0A0, gt::ReturnKind::Word);
GT_DECOMP(0x089AC618u, gt::game::st_089A7120::func_089AC618, gt::ReturnKind::Word);
GT_DECOMP(0x089ACBB4u, gt::game::st_089A7120::func_089ACBB4, gt::ReturnKind::Word);
GT_DECOMP(0x089ACCA0u, gt::game::st_089A7120::func_089ACCA0, gt::ReturnKind::Void);
GT_DECOMP(0x089AFE00u, gt::game::st_089A7120::func_089AFE00, gt::ReturnKind::Word);
GT_DECOMP(0x089B0044u, gt::game::st_089A7120::func_089B0044, gt::ReturnKind::Word);
