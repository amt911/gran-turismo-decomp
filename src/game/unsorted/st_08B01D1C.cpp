// Structured rewrites of functions from 08B01D1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B4.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self): tail-calls the virtual method at slot +0x20 of `self` with self; v0 keeps self's table for the jump.
GT_FUNCTION(0x08B40148u, func_08B40148, Void, (Game &game, Ptr<Object_08B40148> self)) {
    const Ptr<Object_08B40148_table> table = self->method_table;
    call_address(game, table->f20, {self});
}

} // namespace gt::game
