// Structured rewrites of functions from 08B08D30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If `flag` (a1) is set, tail-calls 0x08B08B60 with the word at *`object` (a0) as its argument.
GT_FUNCTION(0x08B08D30u, func_08B08D30, Void, (Game &game, u32 object, u32 flag)) {
    if (flag == 0u) return;
    func_08B08B60(game, word(game, object), flag);
}

// Maps the mode in a1: 0x10 gives 4, 0x100 gives 5, others 1, returned in both v0 and v1.
GT_FUNCTION(0x08B093A4u, func_08B093A4, DoubleWord, (Game &, u32, u32 mode)) {
    u32 kind = 1u;
    if (mode == 0x10u) kind = 4u;
    else if (mode == 0x100u) kind = 5u;
    return pair(kind, kind);
}

// Calls 0x08B3453C on the string at 0x08D473E8 and returns the low byte of its result.
GT_FUNCTION(0x08B0976Cu, func_08B0976C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B3453C(game, 0x08D473E8u) & 0xFFu;
}

// Returns slot `index` (a1) at +0xC4 of the object at *a0 when index < 4, otherwise 1.
GT_FUNCTION(0x08B099A4u, func_08B099A4, Word, (Game &game, u32 object, u32 index)) {
    if (index >= 4u) {
        return 1u;
    }
    return word(game, word(game, object) + index * 4u + 0xC4u);
}

// Locks the heap mutex 0x08D473C0, clears the byte at +0x28 of the sub-object at +0xD4 when its +0x29 byte is set,
// and tail-calls guest::heap_unlock with the same mutex.
GT_FUNCTION(0x08B09A7Cu, func_08B09A7C, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        gt_libc_page_heap_heap_lock(game, 0x08D473C0u);
        const u32 sub = word(game, object) + 0xD4u;
        if (u8_at(game, sub + 0x29u) != 0u) {
            if (u8_at(game, sub + 0x28u) != 0u) put8(game, sub + 0x28u, 0u);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08D473C0u));
}

} // namespace gt::game
