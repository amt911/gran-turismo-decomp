// Structured rewrites of functions from 088528A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0885.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// For the object at *self (a0): when neither +0x17 nor +0x16 is set, sets the byte +0x15 to 1. Returns 1.
GT_FUNCTION(0x0885CBA4u, func_0885CBA4, Word, (Game &game, u32 a0)) {
    const u32 self = word(game, a0);
    const u32 first = u8_at(game, self + 0x17u);
    if (first != 0u) {
        return first;
    }
    if (u8_at(game, self + 0x16u) != 0u) {
        return 1u;
    }
    put8(game, self + 0x15u, 1u);
    return 1u;
}

} // namespace gt::game
