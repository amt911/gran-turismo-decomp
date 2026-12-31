// Structured rewrites of functions from 08B69EBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If object->+8 holds a function pointer, tail-calls it with (1, object); otherwise returns leaving v0 untouched.
GT_FUNCTION(0x08B733F0u, run_exception_cleanup, Void, (Game &game, Ptr<Object_08B733F0> object)) {
    const u32 target = object->target;
    if (target == 0u) return;
    call_address(game, target, {1u, object});
}

} // namespace gt::game
