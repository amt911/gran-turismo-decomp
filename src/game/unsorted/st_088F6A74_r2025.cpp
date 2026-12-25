// Structured rewrites of functions from 088F6A74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F6A74_r2025 {

using namespace gt::game::structured;

// Normalises the 3-float vector at vec by d = |v| * (f12 * f14) + 1 (f14 first scaled by f13), stores the components
// divided by d when d is non-zero, then writes the y component minus the scaled f14 back as y and returns it in f0.
void func_088F6A74(Runtime &rt, AllegrexContext &ctx) {
    const u32 vec = argument(ctx, 0);
    const float y = float_at(rt, vec + 4u);
    const float x = float_at(rt, vec);
    const float z = float_at(rt, vec + 8u);
    const float length = __builtin_sqrtf(x * x + y * y + z * z);
    const float d = float_argument(ctx, 0) * float_argument(ctx, 2) * length + 1.0f;
    const float scale = float_argument(ctx, 2) * float_argument(ctx, 1);
    float new_y = y;
    if (d != 0.0f) {
        put_float(rt, vec + 8u, z / d);
        put_float(rt, vec, x / d);
        new_y = y / d;
        put_float(rt, vec + 4u, new_y);
    }
    const float result = new_y - scale;
    put_float(rt, vec + 4u, result);
    give_float(ctx, result);
}

} // namespace st_088F6A74_r2025
} // namespace gt::game

GT_DECOMP(0x088F6A74u, gt::game::st_088F6A74_r2025::func_088F6A74, gt::ReturnKind::Word);
