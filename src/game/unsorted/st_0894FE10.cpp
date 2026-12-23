// Structured rewrites of functions from 0894FE10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894FE10 {

using namespace gt::game::structured;

namespace {

// The gain curve shared by the two saturating blocks of 0x0894FE10: below the table's `limit` offset the result is 1;
// above it a ramp between the two table bounds, subtracted from 1 when the mode word is non-zero (clamped at 0) or
// added to 1 and capped at 2 otherwise. The curve lives in the float table at 0x08CF2F54.
static float gain_curve_559(Runtime &rt, float extent, u32 limit_offset, u32 mode_offset, u32 high_offset) {
    const float limit = float_at(rt, 0x08CF2F54u + limit_offset);
    if (!(limit < extent)) return 1.0f;
    const float high = float_at(rt, 0x08CF2F54u + high_offset);
    if (word(rt, 0x08CF2F54u + mode_offset) != 0u) {
        const float ramp = 1.0f - (extent - limit) / (high - limit);
        return ramp < 0.0f ? 0.0f : ramp;
    }
    const float ramp = (extent - limit) / (high - limit) + 1.0f;
    return 2.0f < ramp ? 2.0f : ramp;
}

} // namespace

// Reads the mode byte at (self+0xC)+0x280, runs self's time / count / two float getters, sets *state (t0) to 1 when
// non-null, and picks three byte flags (a1, a2, a3) from windows of the time and the floats. Returns 1.
void func_08950438(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag_a = argument(ctx, 1);
    const u32 flag_b = argument(ctx, 2);
    const u32 flag_c = argument(ctx, 3);
    const u32 state = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);

    const u32 block = word(rt, self + 0x0Cu) + 0x270u;
    const s32 time = signed_of(call(rt, ctx, 0x08949E8Cu, {self}));
    const u32 mode = u8_at(rt, block + 0x10u);
    const u32 count = call(rt, ctx, 0x0895534Cu, {self});
    const float first = call_float(rt, ctx, 0x08955960u, {self});
    const float second = call_float(rt, ctx, 0x0895596Cu, {self});

    if (state != 0u) put(rt, state, 1u);

    u32 window = (1u << 16) | 0x869Fu;
    if (count != 0u && mode != count && call(rt, ctx, 0x08955760u, {self}) != 0u)
        window = call(rt, ctx, 0x0895DD1Cu, {self, count});

    const bool small = signed_of(count) < 2;
    u32 threshold;
    if (!small) {
        threshold = call(rt, ctx, 0x0895DCB8u, {self, count});
    } else if (count != 1u) {
        threshold = 0xFFFE7961u;
    } else {
        if (signed_of(window - 0x3E8u) < time && 0.2f < first) put8(rt, flag_a, count);
        if (time < static_cast<s32>(0xFFFE7579u)) put8(rt, flag_b, 1u);
        give(ctx, 1u);
        return;
    }

    if (signed_of(window - 0x12Cu) < time && 0.7f < first) put8(rt, flag_a, 1u);
    if (0.0f < first) {
        if (time < signed_of(threshold)) put8(rt, flag_b, 1u);
    } else if (second == 0.0f) {
        if (time < signed_of(threshold + 0x1F4u)) put8(rt, flag_b, 1u);
    } else {
        if (time < signed_of(threshold + 0x3E8u)) put8(rt, flag_b, 1u);
        if (!small) put8(rt, flag_c, 1u);
    }
    give(ctx, 1u);
}

// Three parameters of entry a1 of the byte tables at a0 + 0x1C8..0x1E4: *a3 = 5 * byte +0x1C8 thousandths (10 when 0),
// times the percentage byte +0x1E4 when neither 0 nor 100; *t0 = *a3 * byte +0x1CC * 0.05, less half the signed byte
// +0x1E2 in units of 0.0254 when not 0 (bounded so the sum keeps 0.0254, result at least 0.0127); *a2, returned, =
// byte +0x1CA * 0.0254 * 0.05 plus *t0 before that adjustment.
void func_089514A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = argument(ctx, 1) + argument(ctx, 0);
    const u32 total_out = argument(ctx, 2);
    const u32 base_out = argument(ctx, 3);
    const u32 part_out = argument(ctx, 4);
    const float inch = 0.0254f;
    const float twentieth = 0.05f;
    const u32 steps = u8_at(rt, entry + 0x1C8u) * 5u;
    const float units = steps == 0u ? 10.0f : static_cast<float>(signed_of(steps));
    const float base = units * 0.001f;
    put_float(rt, base_out, base);
    const float width = static_cast<float>(u8_at(rt, entry + 0x1CCu));
    const float extra = static_cast<float>(u8_at(rt, entry + 0x1CAu)) * inch * twentieth;
    const float part = base * width * twentieth;
    put_float(rt, part_out, part);
    put_float(rt, total_out, extra + part);
    const s32 shift = s8_at(rt, entry + 0x1E2u);
    if (shift != 0) {
        float half = static_cast<float>(shift) * inch * 0.5f;
        if (extra + half < inch) half = inch - extra;
        const float floor_value = 0.0127f;
        const float adjusted = float_at(rt, part_out) - half;
        put_float(rt, part_out, adjusted < floor_value ? floor_value : adjusted);
    }
    const u32 percent = u8_at(rt, entry + 0x1E4u);
    if (percent != 0u && percent != 100u)
        put_float(rt, base_out, float_at(rt, base_out) * (static_cast<float>(percent) / 100.0f));
    give_float(ctx, float_at(rt, total_out));
}

// Classifies a car's drivetrain from bytes +0x128 / +0x129 of self (a0) into *a1 (returned), *a2, *a3 and *t0, with two
// factors: *t1 (percent byte +0x12A, adjusted per class) and *t2 (g = 9.8 * 10 * byte +0x12B, or a default).
void func_089515C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    const u32 driven = argument(ctx, 3);
    const u32 mode = argument(ctx, 4);
    const u32 factor = argument(ctx, 5);
    const u32 weight = argument(ctx, 6);
    GuestFrame frame(ctx, 0x10u);
    const float g = 9.8f;
    const auto weight_from = [&](u32 fallback) {
        u32 value = u8_at(rt, self + 0x12Bu);
        if (value == 0u) value = fallback;
        put_float(rt, weight, static_cast<float>(signed_of(value * 10u)) * g);
    };
    put8(rt, kind, 1u);
    put8(rt, flag, 0u);
    put8(rt, driven, 0u);
    put8(rt, mode, 0u);
    put(rt, factor, 0u);
    put(rt, weight, 0u);
    const u32 outer = u8_at(rt, self + 0x128u);
    if (outer == 1u) {
        put8(rt, kind, 1u);
        put8(rt, driven, 0u);
    } else if (outer == 2u) {
        put_float(rt, factor, static_cast<float>(u8_at(rt, self + 0x12Au)) * 0.01f);
        put8(rt, driven, 1u);
        switch (u8_at(rt, self + 0x129u)) {
        case 0u:
            put8(rt, kind, 2u);
            put8(rt, driven, 0u);
            put8(rt, mode, 2u);
            break;
        case 2u:
            put8(rt, kind, 4u);
            put8(rt, mode, 1u);
            if (!(u8_at(rt, self + 0x12Au) < 0x32u)) put_float(rt, factor, 1.0f);
            weight_from(8u);
            break;
        case 3u: {
            put8(rt, kind, 5u);
            put8(rt, mode, 2u);
            put_float(rt, factor, float_at(rt, factor) * 0.36f);
            const u32 six = u8_at(rt, self + 0x158u) == 6u ? 1u : 0u;
            put8(rt, flag, six);
            const float share = static_cast<float>(u8_at(rt, 0x08CDE0E4u + six)) / 100.0f;
            const float mass = static_cast<float>(signed_of(u8_at(rt, 0x08CDE0E0u + six) * 10u)) * g;
            put_float(rt, factor, share * float_at(rt, factor));
            put_float(rt, weight, mass);
            break;
        }
        case 4u: {
            put8(rt, kind, 6u);
            put8(rt, mode, 1u);
            const float angle = float_at(rt, factor);
            if (!(angle == 0.0f))
                put_float(rt, factor, 1.0f / (angle * 100.0f * 0.017453292f));
            weight_from(15u);
            break;
        }
        case 5u:
            put8(rt, kind, 7u);
            put8(rt, mode, 2u);
            call(rt, ctx, 0x089475F0u, {0x08951808u, self});
            break;
        case 6u:
            put8(rt, kind, 9u);
            put8(rt, driven, 0u);
            put8(rt, mode, 1u);
            break;
        case 7u:
            put8(rt, kind, 8u);
            put8(rt, mode, 2u);
            break;
        case 8u:
            put8(rt, kind, 10u);
            put8(rt, mode, 2u);
            put_float(rt, weight, static_cast<float>(u8_at(rt, self + 0x12Bu)) * g);
            break;
        case 9u:
            put8(rt, kind, 11u);
            put8(rt, driven, 0u);
            put8(rt, mode, 1u);
            weight_from(15u);
            break;
        default:
            put8(rt, kind, 3u);
            put8(rt, mode, 2u);
            break;
        }
    } else if (outer < 5u) {
        put8(rt, kind, 0u);
        put8(rt, driven, 1u);
    }
    give(ctx, u8_at(rt, kind));
}

// a0 = object: 0x0894D074(*a0) decides; when it answers 0, 0x08945ECC(a0). f0 = +0 either way.
void func_089556F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call(rt, ctx, 0x0894D074u, {word(rt, self)});
    if (answer == 0u) call(rt, ctx, 0x08945ECCu, {self});
    give_float(ctx, 0.0f);
}

} // namespace st_0894FE10
} // namespace gt::game

GT_DECOMP(0x08950438u, gt::game::st_0894FE10::func_08950438, gt::ReturnKind::Word);
GT_DECOMP(0x089514A4u, gt::game::st_0894FE10::func_089514A4, gt::ReturnKind::Float);
GT_DECOMP(0x089515C4u, gt::game::st_0894FE10::func_089515C4, gt::ReturnKind::Word);
GT_DECOMP(0x089556F4u, gt::game::st_0894FE10::func_089556F4, gt::ReturnKind::Float);
