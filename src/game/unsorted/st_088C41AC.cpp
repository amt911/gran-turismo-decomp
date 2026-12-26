// Structured rewrites of functions from 088C41AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088C.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Stores value (a1) at self + 0x18 (or clears it when zero) and, when set, looks up the three names 0x08CA0A7C,
// 0x08CA0A8C and 0x08CA0AA0 with 0x08AF6EA8(value, name), storing the results at +0x1C, +0x20 and +0x24.
// v0 = value on entry and on exit.
GT_FUNCTION(0x088C9630u, func_088C9630, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    put(game, self + 0x18u, 0u);
    if (value == 0u) return;
    put(game, self + 0x18u, value);
    put(game, self + 0x1Cu, func_08AF6EA8(game, value, 0x08CA0A7Cu));
    put(game, self + 0x20u, func_08AF6EA8(game, word(game, self + 0x18u), 0x08CA0A8Cu));
    put(game, self + 0x24u, func_08AF6EA8(game, word(game, self + 0x18u), 0x08CA0AA0u));
}

} // namespace gt::game
