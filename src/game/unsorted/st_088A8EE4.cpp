// Structured rewrites of functions from 088A8EE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Asks the object at +0xC (a1 = 0), or answers 0.0 without one.
GT_FUNCTION(0x088A8EE4u, func_088A8EE4, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->fC;
    if (object == 0u) {
        return 0.0f;
    }
    return func_089558C8(game, object, 0u);
}

// Forwards to the object at +0xC when there is one; otherwise answers 1.
GT_FUNCTION(0x088A9180u, func_088A9180, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->fC;
    if (object == 0u) {
        return 1u;
    }
    return func_0895534C(game, object);
}

// Forwards to the object at +0xC when there is one; otherwise answers 1.
GT_FUNCTION(0x088A91D4u, func_088A91D4, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->fC;
    if (object == 0u) {
        return 1u;
    }
    return func_08955540(game, object);
}

} // namespace gt::game
