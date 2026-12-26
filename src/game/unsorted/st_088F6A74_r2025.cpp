// Structured rewrites of functions from 088F6A74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Normalises the 3-float vector at vec by d = |v| * (f12 * f14) + 1 (f14 first scaled by f13), stores the components
// divided by d when d is non-zero, then writes the y component minus the scaled f14 back as y and returns it in f0.
GT_FUNCTION(0x088F6A74u, func_088F6A74, Void, (Game &game, u32 vec, float f0, float f1, float f2)) {
    const float y = float_at(game, vec + 4u);
    const float x = float_at(game, vec);
    const float z = float_at(game, vec + 8u);
    const float length = __builtin_sqrtf(x * x + y * y + z * z);
    const float d = f0 * f2 * length + 1.0f;
    const float scale = f2 * f1;
    float new_y = y;
    if (d != 0.0f) {
        put_float(game, vec + 8u, z / d);
        put_float(game, vec, x / d);
        new_y = y / d;
        put_float(game, vec + 4u, new_y);
    }
    const float result = new_y - scale;
    put_float(game, vec + 4u, result);
}

} // namespace gt::game
