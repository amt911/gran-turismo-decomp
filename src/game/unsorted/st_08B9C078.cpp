// Structured rewrites of functions from 08B9C078 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns the cached word at self+0x94; when it is zero, tail-calls the virtual method at slot +0x20 of self.
GT_FUNCTION(0x08BA5EECu, func_08BA5EEC, Word, (Game &game, u32 self)) {
    const u32 cached = word(game, self + 0x94u);
    if (cached != 0u) {
        return cached;
    }
    const u32 table = word(game, self);
    const u32 target = word(game, table + 0x20u);
    return call_pointer(game, target, {self}).v0;
}

// Erases [a1, a2) from the pair vector a0 (end pointer at +4): assigns the following pairs down, destroys the leftover ones
// with 0x08BA7C74 and moves the end back. Returns a1.
GT_FUNCTION(0x08BA7D2Cu, func_08BA7D2C, Void, (Game &game, u32 vector, u32 position, u32 from)) {
    Frame frame(game, 0x50u);
    const Saved saved(game.rt, game.ctx, frame, {{30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {17u, 0x24u}, {31u, 0x44u},
                                       {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}});
    u32 destination = position;
    const s32 count = signed_of(word(game, vector + 4u) - from) >> 3;
    put(game, frame.at(0x10u), from);
    if (count > 0) {
        u32 source = from;
        for (s32 index = 0; index != count; ++index, source += 8u, destination += 8u) {
            put(game, destination, word(game, source));
            const u32 previous = word(game, destination + 4u);
            const u32 block = word(game, source + 4u);
            if (block == previous) continue;
            retain_block(game, block);
            release_block(game, word(game, destination + 4u));
            put(game, destination + 4u, block);
        }
    }
    func_08BA7C74(game, destination, word(game, vector + 4u), frame.at(0u));
    const u32 removed = (word(game, frame.at(0x10u)) - position) & ~7u;
    put(game, vector + 4u, word(game, vector + 4u) - removed);
}

// Tail call to the virtual method at slot 0x80 of the object at *self with argument 1.
GT_FUNCTION(0x08BADF04u, func_08BADF04, Word, (Game &game, u32 self)) {
    const u32 object = word(game, self);
    const u32 target = word(game, object + 0x80u);
    low_word_before(game, object);
    return call_address(game, target, {self, 1u}).v0;
}

} // namespace gt::game
