// Structured rewrites of functions from 08BA3EEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Allocates 0x1C bytes (0x08AF1060); on success fills them with vtable 0x08CC1710, the pointer at *owner (a0) at
// +4/+8/+0xC, its words +0x40/+0x44 at +0x10/+0x14 and the count 1 at +0x18. Returns the block (or 0).
GT_FUNCTION(0x08BA6614u, func_08BA6614, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x10u);
    const u32 block = func_08AF1060(game, 0x1Cu);
    if (block != 0u) {
        const u32 source = word(game, owner);
        put(game, block, 0x08CC1710u);
        put(game, block + 4u, source);
        put(game, block + 8u, source);
        put(game, block + 0xCu, source);
        put(game, block + 0x10u, word(game, source + 0x40u));
        const u32 field_44 = word(game, source + 0x44u);
        put(game, block + 0x18u, 1u);
        put(game, block + 0x14u, field_44);
    }
    return block;
}

} // namespace gt::game
