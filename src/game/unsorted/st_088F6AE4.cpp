// Structured rewrites of functions from 088F6AE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088F.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Writes the normalised direction of (x, y, z) at +0..+8 into +0x10..+0x18 (1, 0, 0 when the horizontal length is zero)
// and returns f0 = x*x + z*z + y*y.
GT_FUNCTION(0x088F6AE4u, compute_normalized_direction, Void, (Game &game, Ptr<Object_088F6AE4> vec)) {
    GT_FRAME(0x30u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u},
                                        {23u, 0x1Cu}, {24u, 0x20u}, {25u, 0x24u}});
    const float x = vec->x;
    const float y = vec->y;
    const float z = vec->z;
    const float planar = std::sqrt(x * x + z * z);
    const float sum = planar * planar + y * y;
    const float length = std::sqrt(sum);

    float out_10 = 1.0f;
    float out_14 = 0.0f;
    float out_18 = 0.0f;
    if (planar != 0.0f) {
        const float angle = compute_arctangent_of_point(game, x, z);
        const float first_part = compute_cosine_2(game, angle);
        const float second_part = compute_sine_2(game, angle);
        if (planar < y) {
            const float d = y / length;
            const float s = std::sqrt(1.0f - d * d);
            out_10 = d;
            out_14 = first_part * s;
            out_18 = second_part * s;
        } else {
            const float e = planar / length;
            const float s = std::sqrt(1.0f - e * e);
            out_10 = y < 0.0f ? -s : s;
            out_14 = first_part * e;
            out_18 = second_part * e;
        }
    }
    vec->direction_z = out_18;
    vec->direction_x = out_10;
    vec->direction_y = out_14;
}

} // namespace gt::game
