// Structured rewrites of functions from 0890010C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890010C {

using namespace gt::game::structured;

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

} // namespace st_0890010C
} // namespace gt::game

GT_DECOMP(0x0890010Cu, gt::game::st_0890010C::func_0890010C, gt::ReturnKind::Float);
