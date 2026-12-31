// Structured rewrites of functions from 088528A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// For the object at *self (member): when neither +0x17 nor +0x16 is set, sets the byte +0x15 to 1. Returns 1.
GT_FUNCTION(0x0885CBA4u, disable_replay, Word, (Game &game, Ptr<Object_0885CBA4> member)) {
    const Ptr<Object_0885CBA4_self> self = member->self;
    const u32 first = self->f17;
    if (first != 0u) {
        return first;
    }
    if (self->f16 != 0u) {
        return 1u;
    }
    self->replay_disabled = 1u;
    return 1u;
}

} // namespace gt::game
