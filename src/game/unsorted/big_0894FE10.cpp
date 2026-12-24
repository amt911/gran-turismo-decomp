// Fuzz-found draft, fixed against the asm and verified by synthetic cases (hand-built layout, config/synth_corpus/0894FE10.txt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <cstdint>
#include <initializer_list>
#include <bit>

namespace gt::game {
namespace big_0894FE10 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call with float arguments ($f12, $f13) and a float result ($f0).
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<float> arguments) {
    return call_guest(rt, ctx, target, {}, arguments).f0;
}
// Absolute value the way the asm does it (`c.lt.s f, 0; neg.s`): a NaN keeps its sign bit, which
// `fabsf` would clear.
float magnitude_of(float value) { return value < 0.0f ? -value : value; }

// 0x0894FE10 (a0 = object, a1 = float* ratio out, a2 = byte* flag out, a3 = float* value out,
// t0 = float* other out, f12 = an input float): the object's two per-car ratios, normalised.
//
// Evidence and shape, from the asm: the object's data object is at word +8 (`lw s4, 8(a0)`) and the
// record at word +0xC; when the sum of four values at +0x54 of 0x08955300(a0, i) is zero, or when the
// scale at data+0x6C4 does not exceed 2.777 (0x4031C71D), the function stores +0.0 through a1, a zero
// byte through a2, data+0x520 through t0, leaves a3 alone and returns 0. Otherwise it builds two
// ratios (`f21` = scale * sine(...) / word+0 of the record, `f20` = sum / (scale * 4)), writes
// `f20` through a3, a floor/ceiling flag through a2, the atan2-based angle through t0 when one ratio
// dominates, and finally a clamped 0..2 gain through data+0x564 before calling 0x0895B8C4(a0, a1's
// value); it returns 1. The four gain curves come from the float table at 0x08CF2F54 (+0x10..+0x2C,
// with the words at +0xC, +0x18 and +0x24 selecting the curve shape).
//
// `f13` is an input of the two paths that reach the linear gain (they never write it): it is the value
// that gets clamped to 0..1 there, so it is read from the entry context and kept in `value`.
void func_0894FE10(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 self = ctx.gpr[4];
    const u32 out_ratio = ctx.gpr[5];
    const u32 out_flag = ctx.gpr[6];
    const u32 out_value = ctx.gpr[7];
    const u32 out_other = ctx.gpr[8];
    const float input = ctx.fpr[12];
    float value = ctx.fpr[13];

    const u32 data = word(rt, self + 8u);
    const float scale = float_at(rt, data + 0x6C4u);
    u32 enabled = word(rt, 0x08CF2F54u) != 0u ? 1u : 0u;
    if ((rt.memory().load8(word(rt, self + 0xCu) + 0x270u) ^ 0xBu) == 0u) enabled = 1u;

    // The tail every path shares: store the clamped value on the data object and hand a1's value on.
    const auto finish = [&](u32 result) {
        put_float(rt, data + 0x564u, value);
        call_guest(rt, ctx, 0x0895B8C4u, {self}, {float_at(rt, out_ratio)});
        ctx.gpr[2] = result;
    };

    float sum = 0.0f;
    for (u32 i = 0u; i < 4u; ++i)
        sum = sum + float_at(rt, call(rt, ctx, 0x08955300u, {self, i}) + 0x54u);

    if (sum == 0.0f || !(std::bit_cast<float>(0x4031C71Du) < scale)) {
        put_float(rt, out_ratio, 0.0f);
        rt.memory().store8(out_flag, 0u);
        put_float(rt, out_other, float_at(rt, data + 0x520u));
        value = 1.0f;
        finish(0u);
        return;
    }

    // The weighted sum over the record at word +0xC: each term is indexed by the byte at +0xE9 of the
    // four records the first loop walked.
    float total = 0.0f;
    const u32 record = word(rt, self + 0xCu);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 slot = call(rt, ctx, 0x08955300u, {self, i});
        const u32 index = rt.memory().load8(slot + 0xE9u);
        total = total + float_at(rt, call(rt, ctx, 0x0894268Cu, {record, i, index}));
    }

    float current = float_at(rt, data + 0x51Cu);
    const u32 flagged = call(rt, ctx, 0x0895BB08u, {self});
    const float product = psp_mul(current, input);
    if (flagged != 0u) {
        if (0.0f < product) current = current + psp_mul(input, float_at(rt, 0x08CF2F54u + 4u));
        else current = current + psp_mul(input, float_at(rt, 0x08CF2F54u + 8u));
    }

    const float sine = call_float(rt, ctx, 0x08B49F68u, {psp_mul(current, std::bit_cast<float>(0x3F000000u))});
    const float base = float_at(rt, record);
    float ratio = psp_mul(scale, sine) / base;
    const float span = total / psp_mul(scale, std::bit_cast<float>(0x40800000u));

    rt.memory().store8(out_flag, 0u);
    put_float(rt, out_value, span);
    put_float(rt, out_other, float_at(rt, data + 0x520u));
    if (span < ratio) {
        rt.memory().store8(out_flag, 1u);
        const float angle =
            call_float(rt, ctx, 0x08B4A430u, {psp_mul(span, base), float_at(rt, data + 0x6C4u)});
        put_float(rt, out_other, angle + angle);
        if (enabled != 0u) ratio = span;
    } else if (ratio < -span) {
        rt.memory().store8(out_flag, 1u);
        const float angle =
            call_float(rt, ctx, 0x08B4A430u, {psp_mul(span, base), float_at(rt, data + 0x6C4u)});
        put_float(rt, out_other, psp_mul(angle, std::bit_cast<float>(0xC0000000u)));
        if (enabled != 0u) ratio = -span;
    }

    // The gain curve shared by the two saturating blocks (0x08CF2F54 + the three offsets they pass):
    // below `limit` a flat 1, above it a ramp between the two table bounds, either subtracted from 1
    // (mode word non-zero) or added to it and capped at 2.
    const auto clamped_over = [&](float extent, u32 limit_offset, u32 mode_offset, u32 high_offset) {
        const float limit = float_at(rt, 0x08CF2F54u + limit_offset);
        if (!(limit < extent)) return 1.0f;
        const float high = float_at(rt, 0x08CF2F54u + high_offset);
        if (word(rt, 0x08CF2F54u + mode_offset) != 0u) {
            const float ramp = 1.0f - (extent - limit) / (high - limit);
            return ramp < 0.0f ? 0.0f : ramp;
        }
        const float capped = std::bit_cast<float>(0x40000000u);
        const float ramp = (extent - limit) / (high - limit) + 1.0f;
        return capped < ramp ? capped : ramp;
    };

    const float limit_span = float_at(rt, data + 0x6F8u);
    const float work = psp_mul(ratio, limit_span);
    // asm 0x0895003C: `c.le.s work, 0; bc1f` takes the other path when work > 0 (or NaN), so this block runs for work <= 0.
    if (work <= 0.0f) {
        const float extent = magnitude_of(psp_mul(psp_mul(scale, limit_span), std::bit_cast<float>(0x40800000u)) / total);
        value = clamped_over(extent, 0x10u, 0xCu, 0x14u);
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
        const float extent = magnitude_of(psp_mul(psp_mul(scale, distance), std::bit_cast<float>(0x40800000u)) / total);
        value = clamped_over(extent, 0x1Cu, 0x18u, 0x20u);
        put_float(rt, out_ratio, ratio);
        finish(1u);
        return;
    }

    // The linear gain: a direct ratio when the table's +0x24 word is 0, else the ratio scaled by a
    // curve between +0x28 and +0x2C (squared when that word is 2) and by (1 - f13) clamped to 0..1.
    const u32 mode = word(rt, 0x08CF2F54u + 0x24u);
    // asm 0x089501D8: `div.s f13, f1, f21` sits in the delay slot of the `beqz` on the mode word, so it runs on
    // both paths: f13 = limit_span / ratio also feeds the (1 - f13) weight below (the draft kept the entry f13).
    value = limit_span / ratio;
    if (mode == 0u) {
        put_float(rt, out_ratio, ratio);
        finish(1u);
        return;
    }
    const float raw = psp_mul(psp_mul(ratio, scale), std::bit_cast<float>(0x40800000u)) / total;
    const float extent = magnitude_of(raw);
    const float low = float_at(rt, 0x08CF2F54u + 0x28u);
    const float high = float_at(rt, 0x08CF2F54u + 0x2Cu);
    float curve;
    if (extent < low) curve = 0.0f;
    else if (high < extent) curve = 1.0f;
    else curve = (extent - low) / (high - low);
    if (mode == 2u) curve = psp_mul(curve, curve);
    float weight;
    if (1.0f <= value) weight = 0.0f;
    else if (value <= 0.0f) weight = 1.0f;
    else weight = 1.0f - value;
    value = 1.0f - psp_mul(curve, weight);
    put_float(rt, out_ratio, ratio);
    finish(1u);
}

} // namespace
} // namespace big_0894FE10
} // namespace gt::game

#define BIG16(address, name, kind) GT_DECOMP(address, gt::game::big_0894FE10::name, gt::ReturnKind::kind)
BIG16(0x0894FE10u, func_0894FE10, Word);
