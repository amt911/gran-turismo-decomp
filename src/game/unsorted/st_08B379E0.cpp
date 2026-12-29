// Structured rewrites of functions from 08B379E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/commands.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;
using render::Command;

// Appends one float command to the display list at state + 0x5C: top byte (a + b) << 24 with bits 8..31 of f12;
// v0 is the command with its top byte cleared (the shifted float bits before `ins`).
GT_FUNCTION(0x08B577F8u, func_08B577F8, Void, (Game &game, Ptr<Object_08B577F8> state, u32 a, u32 b, float f0)) {
    const u32 float_bits = bits_of(f0);
    const u32 shifted = float_bits >> 8;
    const u32 command = render::command(Command(a + b), shifted);
    const Ptr<Object_08B577F8_cursor> cursor = state->f5C;
    cursor->f0 = command;
    state->f5C = cursor + 4u;
}

} // namespace gt::game
