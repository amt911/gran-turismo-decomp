// Structured rewrites of functions from 088E8A44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x089000C4 with self+0xC, the unchanged mode and a2 = 0.
GT_FUNCTION(0x0890013Cu, func_0890013C, Word, (Game &game, Ptr<Object_089000CC> self, u32 mode)) {
    return func_089000C4(game, address_of(self->fog_control), mode, 0u);
}

} // namespace gt::game
