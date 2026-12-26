// Structured rewrites of functions from 08B01D1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self): tail-calls the virtual method at slot +0x20 of `self` with self; v0 keeps self's table for the jump.
GT_FUNCTION(0x08B40148u, func_08B40148, Void, (Game &game, u32 self)) {
    const u32 table = word(game, self);
    call_address(game, word(game, table + 0x20u), {self});
}

} // namespace gt::game
