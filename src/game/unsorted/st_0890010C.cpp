// Structured rewrites of functions from 0890010C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Float helper on the four float arguments f12-f15: returns (1 - f13) + (1 - f13) * (1 - (1 - f12)(1 - f15)) * f14.
GT_FUNCTION(0x0890010Cu, combine_four_factors, Float, (Game &, float x, float y, float z, float w)) {
    const float inv_w = 1.0f - w;
    const float inv_x = 1.0f - x;
    const float inv_y = 1.0f - y;
    const float product = inv_x * inv_w;
    const float base = 1.0f - inv_y;
    const float rest = 1.0f - product;
    const float weighted = inv_y * rest * z;
    return base + weighted;
}

} // namespace gt::game
