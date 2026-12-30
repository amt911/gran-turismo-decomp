// Structured rewrites of functions from 088F6A74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Divides `vec` by 1 + coefficient * step * its length (not when that is zero), then takes step * fall from its y.
GT_FUNCTION(0x088F6A74u, apply_drag_and_fall, Void, (Game &game, Ptr<Vector3> vec, float coefficient, float fall, float step)) {
    const float y = vec->y;
    const float x = vec->x;
    const float z = vec->z;
    const float length = __builtin_sqrtf(x * x + y * y + z * z);
    const float divisor = coefficient * step * length + 1.0f;
    const float drop = step * fall;
    float divided_y = y;
    if (divisor != 0.0f) {
        vec->z = z / divisor;
        vec->x = x / divisor;
        divided_y = y / divisor;
        vec->y = divided_y;
    }
    vec->y = divided_y - drop;
}

} // namespace gt::game
