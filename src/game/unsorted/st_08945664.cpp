// Structured rewrites of functions from 08945664 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D69.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// The value of 0x08945EF8, scaled by 0.625 when the word at 0x08D6950C is 1.
GT_FUNCTION(0x08945F2Cu, get_scaled_value_or_difference, Float, (Game &game, Ptr<Car> self, u32 index)) {
    GT_FRAME(0x10u);
    float value = get_value_or_difference(game, self, index);
    if (g_unit_system->state == 1u) value = value * 0.625f;
    return value;
}

} // namespace gt::game
