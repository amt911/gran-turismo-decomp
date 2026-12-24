// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F381C_r280 {

using namespace gt::game::structured;

// Evaluates a quadratic Bezier at t: a0 is the 3-float output, a1 / a2 the control-point triples, a3 the index used
// for the two control points the parameter is compared against and f12 the parameter. f0..f2 and f12 are left as the asm leaves them.
void func_088FB274(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 index = argument(ctx, 3) << 2;
    give(ctx, index + first);
    const float at_first = float_at(rt, index + first);
    const float at_second = float_at(rt, index + second);
    const float t = (float_argument(ctx, 0) - at_first) / at_second;
    put_float(rt, out, float_at(rt, first) + psp_mul(t, float_at(rt, second)));
    put_float(rt, out + 4u, float_at(rt, first + 4u) + psp_mul(t, float_at(rt, second + 4u)));
    put_float(rt, out + 8u, float_at(rt, first + 8u) + psp_mul(t, float_at(rt, second + 8u)));
}

// Float helper on the four float arguments f12-f15: returns (1 - f13) + (1 - f13) * (1 - (1 - f12)(1 - f15)) * f14.
void func_0890010C(Runtime &rt, AllegrexContext &ctx) {
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float z = float_argument(ctx, 2);
    const float w = float_argument(ctx, 3);
    const float inv_w = 1.0f - w;
    const float inv_x = 1.0f - x;
    const float inv_y = 1.0f - y;
    const float product = inv_x * inv_w;
    const float base = 1.0f - inv_y;
    const float rest = 1.0f - product;
    const float weighted = inv_y * rest * z;
    give_float(ctx, base + weighted);
}

} // namespace st_088F381C_r280
} // namespace gt::game

GT_DECOMP(0x088FB274u, gt::game::st_088F381C_r280::func_088FB274, gt::ReturnKind::Word);
GT_DECOMP(0x0890010Cu, gt::game::st_088F381C_r280::func_0890010C, gt::ReturnKind::Float);
