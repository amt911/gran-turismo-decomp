// Structured rewrites of functions from 08946130 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08946130 {

using namespace gt::game::structured;

namespace {

// add.s / mul.s with the first operand's NaN winning, as the original: the host compiler may swap the operands of + and *.
static float add_r285(float a, float b) { return std::isnan(a) ? a + 0.0f : a + b; }
static float mul_r285(float a, float b) { return std::isnan(a) ? a + 0.0f : psp_mul(a, b); }

} // namespace

// Scaled ratio of the sub-record's (+8 of argument 0) +57C/+580 fields, times what 0x08947BA4 returns (called with f0 = 1 - ratio), less 1.
// -1 when the limit at +530/+534 is not above the ratio or the byte at +5F8 is not above the one at 0x08CDE05B; 0 by the other two bytes.
void func_08947E60(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 record = word(rt, argument(ctx, 0) + 0x8u);
    const float scale = static_cast<float>(s16_at(rt, record + 0x58Eu));
    const float unit = float_of(0x38DBC304u);
    const float pad = float_at(rt, 0x08CF2EA4u);
    float sum = add_r285(float_at(rt, record + 0x57Cu), float_at(rt, record + 0x580u));
    sum = mul_r285(sum, scale);
    sum = mul_r285(sum, unit);
    const float mid = sum + pad;
    const float total = pad + mid;
    const float ratio = sum / total;
    float limit = u8_at(rt, record + 0x5F9u) == 2u ? float_at(rt, record + 0x530u) : float_at(rt, record + 0x534u);
    if (limit <= ratio) {
        give_float(ctx, -1.0f);
        return;
    }
    const float complement = 1.0f - ratio;
    const float arg = (limit - ratio + (limit - ratio)) / complement;
    // f12 is still the function's own; f0 holds the complement, which a callee that leaves f0 alone hands back.
    give_float(ctx, complement);
    const float response = call_float(rt, ctx, 0x08947BA4u, {}, {float_argument(ctx, 0)});
    const float scaled = mul_r285(arg, response);
    const s32 byte_at_5f8 = static_cast<s32>(u8_at(rt, record + 0x5F8u));
    if (!(s8_at(rt, 0x08CDE05Bu) < byte_at_5f8)) {
        give_float(ctx, -1.0f);
        return;
    }
    if (1.0f < scaled) {
        const bool low = byte_at_5f8 < s8_at(rt, 0x08CDE05Du);
        const bool high = s8_at(rt, 0x08CDE05Cu) < byte_at_5f8;
        give_float(ctx, (low || high) ? 0.0f : scaled - 1.0f);
        return;
    }
    give_float(ctx, scaled - 1.0f);
}

// A signed limit for the object (a0): a magnitude from the state's (+8) speed, capped by twice a curve value of the record
// that 0x0894268C picks, with the sign of the state's float +0x520.
void func_089481FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 state = word(rt, object + 8u);
    const u32 table = word(rt, object + 0xCu);
    const float input = float_at(rt, state + 0x520u);
    const float speed = float_at(rt, state + 0x6C4u);
    const float response = call_float(rt, ctx, 0x08B49F68u, {object}, {input});
    float magnitude = mul_r285(speed, response);
    magnitude = magnitude / float_at(rt, table + 0x18u);
    magnitude = mul_r285(magnitude, float_at(rt, state + 0x6C4u));
    if (magnitude < 0.0f) magnitude = -magnitude;

    const u32 side = 0.0f < float_at(rt, state + 0x520u) ? 1u : 0u;
    const u32 wheel = call(rt, ctx, 0x08955300u, {object, side});
    const u32 target = call(rt, ctx, 0x0894268Cu, {table, side, u8_at(rt, wheel + 0xE9u)});
    float slip = float_at(rt, state + 0x520u) * 1.5f;
    if (slip < 0.0f) slip = -slip;
    const float curve = call_float(rt, ctx, 0x089467ACu, {target + 0x6Cu}, {slip});
    float bound = mul_r285(curve, float_at(rt, target));
    bound = bound + bound;
    if (bound < 0.0f) bound = -bound;
    if (bound < magnitude) magnitude = bound;
    if (float_at(rt, state + 0x520u) < 0.0f) magnitude = -magnitude;
    give_float(ctx, magnitude);
}

} // namespace st_08946130
} // namespace gt::game

GT_DECOMP(0x08947E60u, gt::game::st_08946130::func_08947E60, gt::ReturnKind::Float);
GT_DECOMP(0x089481FCu, gt::game::st_08946130::func_089481FC, gt::ReturnKind::Float);
