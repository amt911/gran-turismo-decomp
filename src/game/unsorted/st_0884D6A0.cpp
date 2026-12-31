// Structured rewrites of functions from 0884D6A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE2.hpp"
#include "gt/functions/0884.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x0884E9D4 with the object at 0x08CE2CE0; v0 is set to 0x08CE0000 before the jump.
GT_FUNCTION(0x0884ED38u, mCarDriverParameter_fill_class, Word, (Game &game)) {
    return mCarDriverParameter_register_members(game, g_mcardriverparameter_class);
}

} // namespace gt::game
