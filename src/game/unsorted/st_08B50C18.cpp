// Structured rewrites of functions from 08B50C18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x08B50BF8 with a0 copied into a1 in the delay slot (a0 stays as it was).
GT_FUNCTION(0x08B50C18u, func_08B50C18, Float, (Game &game, Ptr<Vector4> a0)) {
    return func_08B50BF8(game, a0, a0);
}

// Tail call to 0x08B50C20 with a0 copied into a1 in the delay slot (a0 stays as it was).
GT_FUNCTION(0x08B50C84u, func_08B50C84, Void, (Game &game, Ptr<Object_08B507D8> a0)) {
    func_08B50C20(game, a0, a0);
}

// Tail call to 0x08B50C8C with a0 copied into a1 in the delay slot (a0 stays as it was).
GT_FUNCTION(0x08B50D70u, func_08B50D70, Void, (Game &game, Ptr<Object_0886CBE8_1> a0)) {
    func_08B50C8C(game, a0, address_of(a0->f0));
}

} // namespace gt::game
