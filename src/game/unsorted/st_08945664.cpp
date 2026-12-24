// Structured rewrites of functions from 08945664 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08945664 {

using namespace gt::game::structured;

// The value of 0x08945EF8, scaled by 0.625 when the word at 0x08D6950C is 1.
void func_08945F2C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    float value = call_float(rt, ctx, 0x08945EF8u, {argument(ctx, 0)});
    if (word(rt, 0x08D6950Cu) == 1u) value = value * 0.625f;
    give_float(ctx, value);
}

// min(1, throttle(+0x534) / (s / (c + (s + c)))) of the car's constants block (argument 0 is the car), where
// s = (+0x57C + +0x580) * (s16 at +0x58E) * 0x38DBC304 and c is the float at 0x08CF2EA4.
void func_08947AD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 constants = word(rt, argument(ctx, 0) + 8u);
    const float revs = static_cast<float>(s16_at(rt, constants + 0x58Eu));
    const float sum = float_at(rt, constants + 0x57Cu) + float_at(rt, constants + 0x580u);
    const float c = float_at(rt, 0x08CF2EA4u);
    const float scaled = psp_mul(psp_mul(sum, revs), float_of(0x38DBC304u));
    const float denominator = c + (scaled + c);
    float ratio = float_at(rt, constants + 0x534u) / (scaled / denominator);
    if (1.0f < ratio) ratio = 1.0f;
    give_float(ctx, ratio);
}

} // namespace st_08945664
} // namespace gt::game

GT_DECOMP(0x08945F2Cu, gt::game::st_08945664::func_08945F2C, gt::ReturnKind::Float);
GT_DECOMP(0x08947AD8u, gt::game::st_08945664::func_08947AD8, gt::ReturnKind::Float);
