// Structured rewrites of functions from 0890F838 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x0890F664(a0, object, a3, a3), then 0x08AB8774(object, 0), then tail-calls 0x08AB8768(object) with f12 = 30.0f.
// object is a1; a0 and a3 are the caller's arguments.
GT_FUNCTION(0x0890F838u, func_0890F838, Word, (Game &game, Ptr<Object_0890F664> a0, Ptr<Object_0890F664_1> object, u32, u32 a3)) {
    {
        Frame frame(game, 0x10u);
        func_0890F664(game, a0, object, a3);
        func_08AB8774(game);
    }
    return func_08AB8768(game, object, 30.0f);
}

} // namespace gt::game
