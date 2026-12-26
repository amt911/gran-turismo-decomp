// Structured rewrites of functions from 088FB338 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds three components in a0 from the pair at a1 / a2 and the parameter f12: the component at index a3 is the
// parameter itself, the others are the linear combination of the two arrays. v0 ends as 2 (the last index compared).
GT_FUNCTION(0x088FB338u, func_088FB338, Void, (Game &game, u32 out, u32 first, u32 second, u32 index, float parameter)) {
    const u32 offset = index << 2;
    const float a = float_at(game, offset + first);
    const float b = float_at(game, offset + second);
    const float inverse = 1.0f / (b - a);
    const float weight_first = inverse * (b - parameter);
    const float weight_second = inverse * (parameter - a);
    for (u32 k = 0u; k < 3u; ++k) {
        float component = parameter;
        if (index != k) {
            component = psp_mul(weight_first, float_at(game, first + k * 4u)) + psp_mul(weight_second, float_at(game, second + k * 4u));
        }
        put_float(game, out + k * 4u, component);
    }
}

} // namespace gt::game
