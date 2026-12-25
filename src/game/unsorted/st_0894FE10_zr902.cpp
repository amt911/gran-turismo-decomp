// Structured rewrites of functions from 0894FE10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894FE10_zr902 {

using namespace gt::game::structured;

namespace {

static float magnitude_zr902(float value) { return value < 0.0f ? -value : value; }

// Gain for an extent past the table's limit: 1 up to the limit, then a ramp towards the upper bound that goes down to 0
// (mode word set) or up to 2 (mode word clear).
static float gain_curve_zr902(Runtime &rt, float extent, u32 limit_offset, u32 mode_offset, u32 high_offset) {
    const u32 table = 0x08CF2F54u;
    const float limit = float_at(rt, table + limit_offset);
    if (!(limit < extent)) return 1.0f;
    const u32 falling = word(rt, table + mode_offset);
    const float high = float_at(rt, table + high_offset);
    if (falling != 0u) {
        const float ramp = 1.0f - (extent - limit) / (high - limit);
        return ramp < 0.0f ? 0.0f : ramp;
    }
    const float ramp = (extent - limit) / (high - limit) + 1.0f;
    return 2.0f < ramp ? 2.0f : ramp;
}

} // namespace

// Per-car ratio and gain: (object, float *ratio, u8 *flag, float *span, float *angle, float input, float gain kept by some paths).
// Stores the clamped gain in the data object, passes the ratio to 0x0895B8C4 and returns 0 when there is nothing to compute, else 1.
void func_0894FE10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out_ratio = argument(ctx, 1);
    const u32 out_flag = argument(ctx, 2);
    const u32 out_span = argument(ctx, 3);
    const u32 out_angle = argument(ctx, 4);
    const float input = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);

    const u32 car = word(rt, self + 0xCu);
    const u32 data = word(rt, self + 8u);
    const u32 kind = u8_at(rt, car + 0x270u);
    bool limited = word(rt, 0x08CF2F54u) != 0u;
    const float scale = float_at(rt, data + 0x6C4u);
    if (kind == 0xBu) limited = true;
    put(rt, frame.at(0x0u), out_span);

    float sum = 0.0f;
    for (u32 i = 0u; i < 4u; ++i)
        sum = sum + float_at(rt, call(rt, ctx, 0x08955300u, {self, i}) + 0x54u);

    float gain;
    u32 computed;
    if (sum == 0.0f || !(float_of(0x4031C71Du) < scale)) {
        put_float(rt, out_ratio, 0.0f);
        gain = 1.0f;
        computed = 0u;
        put8(rt, out_flag, 0u);
        put_float(rt, out_angle, float_at(rt, data + 0x520u));
    } else {
        float total = 0.0f;
        const u32 record = word(rt, self + 0xCu);
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 slot = call(rt, ctx, 0x08955300u, {self, i});
            const u32 index = u8_at(rt, slot + 0xE9u);
            total = total + float_at(rt, call(rt, ctx, 0x0894268Cu, {record, i, index}));
        }

        float current = float_at(rt, data + 0x51Cu);
        const u32 boosted = call(rt, ctx, 0x0895BB08u, {self});
        if (boosted != 0u) {
            if (0.0f < current * input) current = current + psp_mul(input, float_at(rt, 0x08CF2F58u));
            else current = current + psp_mul(input, float_at(rt, 0x08CF2F5Cu));
        }

        const float sine = call_float(rt, ctx, 0x08B49F68u, {}, {current * 0.5f});
        float ratio = psp_mul(scale, sine) / float_at(rt, record);
        const float span = total / (scale * 4.0f);
        put8(rt, out_flag, 0u);
        put_float(rt, word(rt, frame.at(0x0u)), span);
        put_float(rt, out_angle, float_at(rt, data + 0x520u));
        if (span < ratio) {
            put8(rt, out_flag, 1u);
            const float base = float_at(rt, record);
            const float angle = call_float(rt, ctx, 0x08B4A430u, {}, {psp_mul(span, base), float_at(rt, data + 0x6C4u)});
            put_float(rt, out_angle, angle + angle);
            if (limited) ratio = span;
        } else if (ratio < -span) {
            put8(rt, out_flag, 1u);
            const float base = float_at(rt, record);
            const float angle = call_float(rt, ctx, 0x08B4A430u, {}, {psp_mul(span, base), float_at(rt, data + 0x6C4u)});
            put_float(rt, out_angle, angle * -2.0f);
            if (limited) ratio = -span;
        }

        const float limit_span = float_at(rt, data + 0x6F8u);
        if (ratio * limit_span <= 0.0f) {
            const float extent = magnitude_zr902(scale * limit_span * 4.0f / total);
            gain = gain_curve_zr902(rt, extent, 0x10u, 0xCu, 0x14u);
        } else {
            bool saturates;
            if (!(ratio <= 0.0f)) saturates = ratio < limit_span;
            else saturates = !(0.0f <= ratio) && limit_span < ratio;

            if (saturates) {
                const float extent = magnitude_zr902(scale * (limit_span - ratio) * 4.0f / total);
                gain = gain_curve_zr902(rt, extent, 0x1Cu, 0x18u, 0x20u);
            } else {
                const u32 mode = word(rt, 0x08CF2F78u);
                gain = limit_span / ratio;
                if (mode != 0u) {
                    const float raw = magnitude_zr902(ratio * scale * 4.0f / total);
                    const float low = float_at(rt, 0x08CF2F7Cu);
                    float curve = 0.0f;
                    if (!(raw < low)) {
                        const float high = float_at(rt, 0x08CF2F80u);
                        if (high < raw) curve = 1.0f;
                        else curve = (raw - low) / (high - low);
                    }
                    if (mode == 2u) curve = curve * curve;
                    float weight;
                    if (1.0f <= gain) weight = 0.0f;
                    else if (gain <= 0.0f) weight = 1.0f;
                    else weight = 1.0f - gain;
                    gain = 1.0f - curve * weight;
                }
            }
        }
        computed = 1u;
        put_float(rt, out_ratio, ratio);
    }

    put_float(rt, data + 0x564u, gain);
    call(rt, ctx, 0x0895B8C4u, {self}, {float_at(rt, out_ratio), gain});
    give(ctx, computed);
}

} // namespace st_0894FE10_zr902
} // namespace gt::game

GT_DECOMP(0x0894FE10u, gt::game::st_0894FE10_zr902::func_0894FE10, gt::ReturnKind::Word);
