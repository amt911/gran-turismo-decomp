// Structured rewrites of functions from 08AACE40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AB.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor (self = this, value = a1): writes vtable 0x08CD5FB8, links the node at self+4 in front of the list head at
// 0x08D77180, calls 0x08C3C138(self+0xC, self, 0x08D70000) and stores value at +0x18; returns what 0x08C3C138 returns.
GT_FUNCTION(0x08AB9F60u, func_08AB9F60, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD5FB8u);
    const u32 node = self + 4u;
    const u32 previous = word(game, 0x08D77180u);
    put(game, node + 4u, self);
    put(game, node, previous);
      // v0 holds the node address when the call starts; the callee may hand it back
    put(game, 0x08D77180u, node);
    func_08C3C138(game, self + 0xCu, self);
    put(game, self + 0x18u, value);
}

} // namespace gt::game
