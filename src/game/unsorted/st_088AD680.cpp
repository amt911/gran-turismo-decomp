// Structured rewrites of functions from 088AD680 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Scales the 2D vector `pair` into `out` by a collision-like impulse factor: -(1 + k) * along / (1/m + p*p/i), where m and i
// are the object's +0x42C / +0x430. Arguments: object, out, vector, pair, other.
GT_FUNCTION(0x088AD680u, compute_impulse_vector, Void, (Game &game, Ptr<Object_088AB42C> object, Ptr<Object_088AD680_1> out, u32 vector, Ptr<Object_088AB868_2> pair, Ptr<Object_088AB868_2> other)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float[2], local_0, 0u);
    const float restitution = g_impulse_restitution;
      // the upper half of that constant's address
    const float lever = cross_vector2(game, other, pair);
    const float lever_squared = psp_mul(lever, lever);
    const float inverse_inertia = 1.0f / object->inertia;
    const float inverse_mass = 1.0f / object->mass;
    const float angular = psp_mul(lever_squared, inverse_inertia);
    const float denominator = inverse_mass + angular;
    float factor = 0.0f;
    if (denominator != 0.0f) {
        const float along = dot_vector2(game, vector, pointer_cast<Object_08B4ABCC_1>(pair));
        const float bounce = -(restitution + 1.0f);
        factor = psp_mul(bounce, along) / denominator;
    }
    const float y = pair->y;
    const float x = pair->x;
    local_0[1] = y;
    local_0[0] = x;
    scale_vector2(game, &local_0[0], factor);
    const float result_y = local_0[1];
    const float result_x = local_0[0];
    out->f4 = result_y;
    out->x_component = result_x;
}

} // namespace gt::game
