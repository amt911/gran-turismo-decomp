// Structured rewrites of functions from 08B50C18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x08B50BF8 with self copied into a1 in the delay slot (self stays as it was).
GT_FUNCTION(0x08B50C18u, func_08B50C18, Float, (Game &game, Ptr<Vector4> self)) {
    return set_inverse_2x2(game, self, self);
}

// Tail call to 0x08B50C20 with self copied into a1 in the delay slot (self stays as it was).
GT_FUNCTION(0x08B50C84u, func_08B50C84, Void, (Game &game, Ptr<Object_08B507D8> self)) {
    set_inverse_3x3(game, self, self);
}

// Tail call to 0x08B50C8C with self copied into a1 in the delay slot (self stays as it was).
GT_FUNCTION(0x08B50D70u, func_08B50D70, Void, (Game &game, Ptr<Object_0886CBE8_1> self)) {
    set_inverse_4x4(game, self, address_of(self->m00));
}

} // namespace gt::game
