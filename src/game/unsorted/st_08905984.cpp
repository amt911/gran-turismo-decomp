// Structured rewrites of functions from 08905984 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0888.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If a0 is null returns with a2 = 0 and v0 unchanged; otherwise tail-calls 08AF8174(a0, word(a0 + 0x68), 0).
GT_FUNCTION(0x08905984u, func_08905984, Void, (Game &game, Ptr<Object_088853F0_1> object)) {
    if (object == 0u) return;
    call_entry_handlers(game, object, object->track, 0u);
}

} // namespace gt::game
