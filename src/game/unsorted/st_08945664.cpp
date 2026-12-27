// Structured rewrites of functions from 08945664 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/car_physics.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// The value of 0x08945EF8, scaled by 0.625 when the word at 0x08D6950C is 1.
GT_FUNCTION(0x08945F2Cu, func_08945F2C, Float, (Game &game, Ptr<Object_08945EF8> a0, u32 a1)) {
    Frame frame(game, 0x10u);
    float value = func_08945EF8(game, a0, a1);
    if (word(game, 0x08D6950Cu) == 1u) value = value * 0.625f;
    return value;
}

} // namespace gt::game
