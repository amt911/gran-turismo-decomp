// Structured rewrites of functions from 08B4D1BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4D1BC {

using namespace gt::game::structured;

// In the float array `values`: values[to] += scale * values[from], and the same two places further on. Gives &values[to].
void func_08B4D1BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 values = argument(ctx, 0);
    const u32 to = argument(ctx, 1);
    const u32 source = values + argument(ctx, 2) * 4u;
    const float scale = float_argument(ctx, 0);
    const u32 target = values + to * 4u;
    const float first = psp_mul(float_at(rt, source), scale);
    put_float(rt, target, float_at(rt, target) + first);
    const u32 second_target = values + (to + 2u) * 4u;
    const float second_source = float_at(rt, source + 8u);
    const float second_value = float_at(rt, second_target);
    put_float(rt, second_target, second_value + psp_mul(scale, second_source));
    give(ctx, target);
}

} // namespace st_08B4D1BC
} // namespace gt::game

GT_DECOMP(0x08B4D1BCu, gt::game::st_08B4D1BC::func_08B4D1BC, gt::ReturnKind::Word);
