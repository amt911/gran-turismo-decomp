// Structured rewrites of functions from 089010EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089010EC {

using namespace gt::game::structured;

namespace {

// Three angles from 0x089010A0(object, 0) (third, then second with the first as extra float, then third with the first),
// and from them the ratio of two of them: -second / first when 0 < first, second < 0, third >= 0, else second / first when
// first < 0, second > 0, third <= 0, else 0. NaN in a test fails the test like in the asm.
static float angle_ratio_546(Runtime &rt, AllegrexContext &ctx, u32 object, float first, float second, float third) {
    const float r1 = call_float(rt, ctx, 0x089010A0u, {object, 0u}, {third, second});
    const float r2 = call_float(rt, ctx, 0x089010A0u, {object, 0u}, {second, first});
    const float r3 = call_float(rt, ctx, 0x089010A0u, {object, 0u}, {third, first});
    if (0.0f < r1 && r2 < 0.0f && 0.0f <= r3) return -r2 / r1;
    if (r1 < 0.0f && 0.0f < r2 && r3 <= 0.0f) return r2 / r1;
    return 0.0f;
}

// The same three angles as angle_ratio_546: v0 = 1 when 0 < r1, r2 < 0, r3 >= 0; -1 when r1 < 0, r2 > 0, r3 <= 0; else 0.
static u32 angle_sign_546(Runtime &rt, AllegrexContext &ctx, u32 object, float first, float second, float third) {
    const float r1 = call_float(rt, ctx, 0x089010A0u, {object, 0u}, {third, second});
    const float r2 = call_float(rt, ctx, 0x089010A0u, {object, 0u}, {second, first});
    const float r3 = call_float(rt, ctx, 0x089010A0u, {object, 0u}, {third, first});
    if (0.0f < r1 && r2 < 0.0f && 0.0f <= r3) return 1u;
    if (r1 < 0.0f && 0.0f < r2 && r3 <= 0.0f) return 0xFFFFFFFFu;
    return 0u;
}

} // namespace

// a0 = object, f12/f13/f14 = three floats; returns 1, -1 or 0 from the sign pattern of the three angles.
void func_089011E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    const float third = float_argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, angle_sign_546(rt, ctx, object, first, second, third));  // v0
}

} // namespace st_089010EC
} // namespace gt::game

GT_DECOMP(0x089011E4u, gt::game::st_089010EC::func_089011E4, gt::ReturnKind::Word);
