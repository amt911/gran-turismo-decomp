// Structured rewrites of functions from 088FB274 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088FB274_r2027 {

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

} // namespace st_088FB274_r2027
} // namespace gt::game

GT_DECOMP(0x088FB274u, gt::game::st_088FB274_r2027::func_088FB274, gt::ReturnKind::Word);
