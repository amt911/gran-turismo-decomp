// Structured rewrites of functions from 089343A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089343A8 {

using namespace gt::game::structured;

namespace {

// One FPU instruction each, kept out of line so the operand order and the sign of a NaN stay as the original's.
[[gnu::noinline]] static float mul_r387(float fs, float ft) { return psp_mul(fs, ft); }
[[gnu::noinline]] static float add_r387(float fs, float ft) { return fs + ft; }
[[gnu::noinline]] static float sub_r387(float fs, float ft) { return fs - ft; }
[[gnu::noinline]] static float div_r387(float fs, float ft) { return fs / ft; }

} // namespace

// Picks a scale (*a2) and a value (*a3) from the curve at 0x08CF2990, using the input number key/2 (a1) of this and the distance at
// +0x34 of the entry 0x08955300(this) gives. An entry with mode byte 0 gets scale 0 and the flat value.
void func_0893B160(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 curve = 0x08CF2990u;
    const u32 self = argument(ctx, 0);
    const s32 key = signed_of(argument(ctx, 1));
    const u32 out_scale = argument(ctx, 2);
    const u32 out_value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 inputs = word(rt, self + 0xCu);
    const u32 entry = call(rt, ctx, 0x08955300u, {self, argument(ctx, 1)});
    if (u8_at(rt, entry + 0x10Cu) == 0u) {
        put(rt, out_value, word(rt, 0x08CF29D8u));
        put(rt, out_scale, 0u);
        give(ctx, 0x08CF0000u);
        return;
    }
    const float input = float_at(rt, inputs + static_cast<u32>(key >> 1) * 4u + 0x328u);
    const float low_edge = float_of(0x3E0A3D71u);
    float axis;
    if (input < low_edge) {
        axis = float_at(rt, curve + 0x34u);
    } else if (float_of(0x3EB5C290u) < input) {
        axis = float_at(rt, curve + 0x38u);
    } else {
        const float low = float_at(rt, curve + 0x34u);
        const float high = float_at(rt, curve + 0x38u);
        axis = add_r387(low, div_r387(mul_r387(sub_r387(input, low_edge), sub_r387(high, low)), float_of(0x3E6147AFu)));
    }
    float distance = float_at(rt, entry + 0x34u);
    if (distance < 0.0f) distance = -distance;
    const float normalized = distance / 100.0f;
    const float gain = float_at(rt, curve + 0x3Cu);
    const float near = float_at(rt, curve + 0x40u);
    float scale = mul_r387(axis, mul_r387(mul_r387(normalized, normalized), gain));
    float value;
    if (distance < near) {
        value = float_at(rt, curve + 0x48u);
    } else {
        const float far = float_at(rt, curve + 0x44u);
        if (far < distance) {
            value = float_at(rt, curve + 0x4Cu);
        } else {
            const float start = float_at(rt, curve + 0x48u);
            const float end = float_at(rt, curve + 0x4Cu);
            value = add_r387(start, div_r387(mul_r387(sub_r387(distance, near), sub_r387(end, start)), sub_r387(far, near)));
        }
    }
    const float cap = float_at(rt, curve + 0x50u);
    if (cap < scale) scale = cap;
    put_float(rt, out_value, value);
    put_float(rt, out_scale, scale);
    give(ctx, curve);
}

} // namespace st_089343A8
} // namespace gt::game

GT_DECOMP(0x0893B160u, gt::game::st_089343A8::func_0893B160, gt::ReturnKind::Word);
