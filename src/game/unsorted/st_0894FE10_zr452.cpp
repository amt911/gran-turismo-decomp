// Structured rewrites of functions from 0894FE10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894FE10_zr452 {

using namespace gt::game::structured;

namespace {

// The gain curve the original has inlined twice: 1 up to the low knee, then rising to at most 2 (mode word 0) or falling to
// at least 0 (any other mode) along the line to the high knee. The mode word lies just before the low knee in the table.
static float gain_curve_zr452(Runtime &rt, float value, u32 low_offset, u32 high_offset) {
    const u32 table = 0x08CF2F54u;
    const float low = float_at(rt, table + low_offset);
    if (!(low < value)) return 1.0f;
    const u32 mode = word(rt, table + low_offset - 4u);
    const float high = float_at(rt, table + high_offset);
    const float position = (value - low) / (high - low);
    if (mode == 0u) {
        const float gain = position + 1.0f;
        return 2.0f < gain ? 2.0f : gain;
    }
    const float gain = 1.0f - position;
    return gain < 0.0f ? 0.0f : gain;
}

} // namespace

// Computes the object's two per-car ratios: a0 = object, a1 = float* ratio out, a2 = byte* flag out, a3 = float*
// value out, t0 = float* other out, f12 = an input float, f13 = the curve value. Writes data+0x564 and calls 0x0895B8C4
// with the ratio; returns 0 when the ratios are disabled, else 1.
void func_0894FE10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out_ratio = argument(ctx, 1);
    const u32 out_flag = argument(ctx, 2);
    const u32 out_value = argument(ctx, 3);
    const u32 out_other = argument(ctx, 4);
    const float input = float_argument(ctx, 0);
    float value = float_argument(ctx, 1);  // f13, the curve value
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x0u), out_value);  // the caller's a3, kept in the frame

    const u32 data = word(rt, self + 8u);
    const float scale = float_at(rt, data + 0x6C4u);
    u32 enabled = word(rt, 0x08CF2F54u) != 0u ? 1u : 0u;
    if ((u8_at(rt, word(rt, self + 0xCu) + 0x270u) ^ 0xBu) == 0u) enabled = 1u;

    const auto finish = [&](u32 result) {
        put_float(rt, data + 0x564u, value);
        call(rt, ctx, 0x0895B8C4u, {self}, {float_at(rt, out_ratio), value});
        give(ctx, result);
    };

    float sum = 0.0f;
    for (u32 i = 0u; i < 4u; ++i)
        sum = sum + float_at(rt, call(rt, ctx, 0x08955300u, {self, i}) + 0x54u);

    if (sum == 0.0f || !(float_of(0x4031C71Du) < scale)) {
        put_float(rt, out_ratio, 0.0f);
        put8(rt, out_flag, 0u);
        put_float(rt, out_other, float_at(rt, data + 0x520u));
        value = 1.0f;
        finish(0u);
        return;
    }

    float total = 0.0f;
    const u32 record = word(rt, self + 0xCu);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 slot = call(rt, ctx, 0x08955300u, {self, i});
        const u32 index = u8_at(rt, slot + 0xE9u);
        total = total + float_at(rt, call(rt, ctx, 0x0894268Cu, {record, i, index}));
    }

    float current = float_at(rt, data + 0x51Cu);
    const u32 flagged = call(rt, ctx, 0x0895BB08u, {self});
    const float product = current * input;
    if (flagged != 0u) {
        if (0.0f < product) current = current + input * float_at(rt, 0x08CF2F54u + 4u);
        else current = current + input * float_at(rt, 0x08CF2F54u + 8u);
    }

    const float sine = call_float(rt, ctx, 0x08B49F68u, {}, {current * 0.5f});
    const float base = float_at(rt, record);
    float ratio = scale * sine / base;
    const float span = total / (scale * 4.0f);

    put8(rt, out_flag, 0u);
    put_float(rt, out_value, span);
    put_float(rt, out_other, float_at(rt, data + 0x520u));
    if (span < ratio) {
        put8(rt, out_flag, 1u);
        const float angle = call_float(rt, ctx, 0x08B4A430u, {}, {span * float_at(rt, record), float_at(rt, data + 0x6C4u)});
        put_float(rt, out_other, angle + angle);
        if (enabled != 0u) ratio = span;
    } else if (ratio < -span) {
        put8(rt, out_flag, 1u);
        const float angle = call_float(rt, ctx, 0x08B4A430u, {}, {span * float_at(rt, record), float_at(rt, data + 0x6C4u)});
        put_float(rt, out_other, angle * -2.0f);
        if (enabled != 0u) ratio = -span;
    }

    const float limit_span = float_at(rt, data + 0x6F8u);
    const float work = ratio * limit_span;
    if (work <= 0.0f) {
        float extent = scale * limit_span * 4.0f / total;
        if (extent < 0.0f) extent = -extent;
        value = gain_curve_zr452(rt, extent, 0x10u, 0x14u);
        put_float(rt, out_ratio, ratio);
        finish(1u);
        return;
    }

    float distance = 0.0f;
    bool saturates = false;
    if (ratio < 0.0f) {
        if (limit_span < ratio) {
            distance = limit_span - ratio;
            saturates = true;
        }
    } else if (ratio > 0.0f) {
        if (ratio < limit_span) {
            distance = limit_span - ratio;
            saturates = true;
        }
    }
    if (saturates) {
        float extent = scale * distance * 4.0f / total;
        if (extent < 0.0f) extent = -extent;
        value = gain_curve_zr452(rt, extent, 0x1Cu, 0x20u);
        put_float(rt, out_ratio, ratio);
        finish(1u);
        return;
    }

    const u32 mode = word(rt, 0x08CF2F54u + 0x24u);
    value = limit_span / ratio;
    if (mode == 0u) {
        put_float(rt, out_ratio, ratio);
        finish(1u);
        return;
    }
    float raw = ratio * scale * 4.0f / total;
    if (raw < 0.0f) raw = -raw;
    const float low = float_at(rt, 0x08CF2F54u + 0x28u);
    const float high = float_at(rt, 0x08CF2F54u + 0x2Cu);
    float curve;
    if (raw < low) curve = 0.0f;
    else if (high < raw) curve = 1.0f;
    else curve = (raw - low) / (high - low);
    if (mode == 2u) curve = curve * curve;
    float weight;
    if (1.0f <= value) weight = 0.0f;
    else if (value <= 0.0f) weight = 1.0f;
    else weight = 1.0f - value;
    value = 1.0f - curve * weight;
    put_float(rt, out_ratio, ratio);
    finish(1u);
}

// Gives the object's sub-object (+8) a damped step: its blend is scale (+0x520) times the +0x80 float of the object's
// +0xC part when the +0x50C byte is 3, else 11.25 times scale, divided by 0x08958AA0(a0) when 0x08958904(a0) is
// non-zero. Moves +0x758 / +0x75C toward the blend, stores the velocity at +0x760; f0 = velocity.
void func_08950314(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 sub = word(rt, owner + 8u);
    const u32 mode = u8_at(rt, sub + 0x50Cu);
    const float scale = float_at(rt, sub + 0x520u);
    float blend = 0.0f;
    if (mode == 3u) {
        const u32 part = word(rt, owner + 0xCu);
        blend = float_at(rt, part + 0x80u) * scale;
    } else {
        blend = scale * 11.25f;
    }
    if (call(rt, ctx, 0x08958904u, {owner}) != 0u) {
        blend = blend / call_float(rt, ctx, 0x08958AA0u, {owner});
    }
    const float step = float_of(0x3C88AB7Cu);  // the frame time, about 1 / 59.94
    const float old_x = float_at(rt, sub + 0x758u);
    const float old_y = float_at(rt, sub + 0x75Cu);
    const float error = blend - old_x;
    const float velocity = error * 200.0f + old_y * -20.0f;
    const float y = old_y + velocity * step;
    const float x = old_x + y * step;
    put_float(rt, sub + 0x760u, velocity);
    put_float(rt, sub + 0x75Cu, y);
    put_float(rt, sub + 0x758u, x);
    give_float(ctx, velocity);
}

} // namespace st_0894FE10_zr452
} // namespace gt::game

GT_DECOMP(0x0894FE10u, gt::game::st_0894FE10_zr452::func_0894FE10, gt::ReturnKind::Word);
GT_DECOMP(0x08950314u, gt::game::st_0894FE10_zr452::func_08950314, gt::ReturnKind::Word);
