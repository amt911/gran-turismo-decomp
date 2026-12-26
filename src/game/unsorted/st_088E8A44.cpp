// Structured rewrites of functions from 088E8A44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x089000C4 with self+0xC, the unchanged a1 and a2 = 0.
GT_FUNCTION(0x0890013Cu, func_0890013C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089000C4(game, a0 + 0xCu, a1, 0u);
}

} // namespace gt::game
