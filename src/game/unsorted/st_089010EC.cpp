// Structured rewrites of functions from 089010EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089010EC {

using namespace gt::game::structured;

namespace {

// The same three angles as angle_ratio_546: v0 = 1 when 0 < r1, r2 < 0, r3 >= 0; -1 when r1 < 0, r2 > 0, r3 <= 0; else 0.
static u32 angle_sign_546(Game &game, u32 object, float first, float second, float third) {
    const float r1 = subtract_and_wrap(game, object, 0u, third, second);
    const float r2 = subtract_and_wrap(game, object, 0u, second, first);
    const float r3 = subtract_and_wrap(game, object, 0u, third, first);
    if (0.0f < r1 && r2 < 0.0f && 0.0f <= r3) return 1u;
    if (r1 < 0.0f && 0.0f < r2 && r3 <= 0.0f) return 0xFFFFFFFFu;
    return 0u;
}

} // namespace

} // namespace st_089010EC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089010EC;

// a0 = object, f12/f13/f14 = three floats; returns 1, -1 or 0 from the sign pattern of the three angles.
GT_FUNCTION(0x089011E4u, get_angle_sign_pattern, Word, (Game &game, u32 object, float first, float second, float third)) {
    GT_FRAME(0x20u);
    return angle_sign_546(game, object, first, second, third);  // v0
}

} // namespace gt::game
