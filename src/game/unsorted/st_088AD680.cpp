// Structured rewrites of functions from 088AD680 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Scales the 2D vector `pair` into `out` by a collision-like impulse factor: -(1 + k) * along / (1/m + p*p/i), where m and i
// are the object's +0x42C / +0x430. Arguments: object, out, vector, pair, other.
GT_FUNCTION(0x088AD680u, func_088AD680, Void, (Game &game, u32 object, u32 out, u32 vector, u32 pair, u32 other)) {
    Frame frame(game, 0x40u);
    const float restitution = float_at(game, 0x08CDD108u);
      // the upper half of that constant's address
    const float lever = func_08B4ABEC(game, other, pair);
    const float lever_squared = psp_mul(lever, lever);
    const float inverse_inertia = 1.0f / float_at(game, object + 0x430u);
    const float inverse_mass = 1.0f / float_at(game, object + 0x42Cu);
    const float angular = psp_mul(lever_squared, inverse_inertia);
    const float denominator = inverse_mass + angular;
    float factor = 0.0f;
    if (denominator != 0.0f) {
        const float along = func_08B4ABCC(game, vector, pair);
        const float bounce = -(restitution + 1.0f);
        factor = psp_mul(bounce, along) / denominator;
    }
    const float y = float_at(game, pair + 4u);
    const float x = float_at(game, pair);
    put_float(game, frame.at(4u), y);
    put_float(game, frame.at(0u), x);
    func_08B4A560(game, frame.at(0u), factor);
    const float result_y = float_at(game, frame.at(4u));
    const float result_x = float_at(game, frame.at(0u));
    put_float(game, out + 4u, result_y);
    put_float(game, out, result_x);
}

} // namespace gt::game
