// Structured rewrites of functions from 08B1A9E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Shutdown walk: under the heap lock sets the shutdown flag 0x08D689E0, reads and sets the walked flag 0x08D68A2F,
// then unless the walk was already done calls the +8 hook of every entry in the list at 0x08D773DC with its +0xC
// argument, and finally tail-calls the finalizer at 0x08D68A28 when there is one. v0 ends as the finalizer address.
GT_FUNCTION(0x08B1A9E4u, func_08B1A9E4, Void, (Game &game)) {
    constexpr u32 kShutdownLock = 0x08D689E4u;
    constexpr u32 kShutdownFlag = 0x08D689E0u;
    constexpr u32 kWalkedFlag = 0x08D68A2Fu;
    constexpr u32 kShutdownList = 0x08D773DCu;
    constexpr u32 kFinalizer = 0x08D68A28u;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, kShutdownLock);
    put8(game, kShutdownFlag, 1u);
    const u32 walked = u8_at(game, kWalkedFlag);
    gt_libc_page_heap_heap_unlock(game, kShutdownLock);
    put8(game, kWalkedFlag, 1u);
    if (walked != 0u) {
        return;
    }
    for (u32 node = word(game, kShutdownList); node != 0u; node = word(game, node)) {
        const u32 entry = word(game, node + 4u);
        const u32 callback = word(game, entry + 8u);
        if (callback != 0u) call_pointer(game, callback, {word(game, entry + 0xCu)});
    }
    const u32 finalizer = word(game, kFinalizer);
    if (finalizer != 0u) {
        frame.close();
        call_address(game, finalizer, {});
        return;
    }
}

// Initialises the 16-byte node at `node`: the rank at +4 is set to `rank`, the links/fields to -1 or 0.
GT_FUNCTION(0x08B26C84u, func_08B26C84, Void, (Game &game, u32 node, u32 rank)) {
    put16(game, node + 4u, rank);
    put16(game, node + 0xAu, 0xFFFFu);
    put16(game, node + 0xEu, 0u);
    put(game, node, 0u);
    put16(game, node + 6u, 0xFFFFu);
    put16(game, node + 8u, 0xFFFFu);
    put16(game, node + 0xCu, 0u);
}

// Clears the object: words +0x4, +0x8, +0xC and the 16 words from +0x10 to +0x4C, then +0x54 = -1 and +0x50 = 0.
// Returns -1.
GT_FUNCTION(0x08B2C2E0u, func_08B2C2E0, Word, (Game &game, u32 self)) {
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    for (u32 i = 0u; i < 16u; ++i) put(game, self + 0x10u + 4u * i, 0u);
    put(game, self + 0x54u, 0xFFFFFFFFu);
    put(game, self + 0x50u, 0u);
    return 0xFFFFFFFFu;
}

} // namespace gt::game
