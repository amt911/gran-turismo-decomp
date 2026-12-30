// Structured rewrites of functions from 08B4BCC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Rotates the quaternion at a0 by the angular step a1 scaled by f12: builds a delta from half the angle and the
// product of both, then combines them into a0.
GT_FUNCTION(0x08B4BCC0u, integrate_angular_step, Void, (Game &game, Ptr<Vector4> rotation, Ptr<Vector3> step, float step_scale)) {
    const float half = psp_mul(step_scale, 0.5f);
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float[4], local_8, 8u);
    compute_sine_cosine(game, address_of(local_0), &local_4, half);

    const float x = rotation->x;
    const float y = rotation->y;
    const float z = rotation->z;
    const float w = rotation->w;
    const float step_x = step->x;
    const float step_y = step->y;
    const float step_z = step->z;
    const float product_x = (psp_mul(w, step_x) - psp_mul(y, step_z)) + psp_mul(z, step_y);
    const float product_y = (psp_mul(w, step_y) + psp_mul(x, step_z)) - psp_mul(z, step_x);
    const float product_z = (psp_mul(-x, step_y) + psp_mul(y, step_x)) + psp_mul(w, step_z);
    const float product_w = (psp_mul(-x, step_x) - psp_mul(y, step_y)) - psp_mul(z, step_z);
    local_8[0] = product_x;
    local_8[1] = product_y;
    local_8[2] = product_z;
    local_8[3] = product_w;

    scale_vector4(game, &local_8[0], local_0);
    scale_vector4(game, address_of(rotation->x), local_4);
    add_vector4(game, address_of(rotation->x), address_of(rotation->x), &local_8[0]);
}

} // namespace gt::game
