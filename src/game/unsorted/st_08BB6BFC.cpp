// Structured rewrites of functions from 08BB6BFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Frees `pointer` into the address-ordered ring of free blocks (header: next, size in 8-byte units), merging it with its
// neighbours; the allocator state at 0x08D75F5C is set up on first use.
GT_FUNCTION(0x08BB6BFCu, func_08BB6BFC, Void, (Game &game, u32 pointer)) {
    Frame frame(game, 0x10u);
    constexpr u32 guard = 0x08D75F50u, state = 0x08D75F5Cu, sentinel = 0x08D75F68u;
      // the `lui` of the guard's address
    if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, state + 0x18u, 0x1001u);
        put(game, state + 0xCu, sentinel);
        put(game, state + 0x10u, 0u);
        put(game, state + 0x4u, 0u);
        put(game, state + 0x8u, 0u);
        put(game, state + 0x14u, sentinel);
        put(game, state + 0x1Cu, 0u);
        put(game, state + 0x20u, 0u);
        put(game, state + 0x24u, 0u);
        put(game, state, 0u);
        func_08B64494(game, guard);
        func_08B77B1C(game, 0x088B8234u);
    }
    if (pointer == 0u) return;
    u32 ring = word(game, state + 0x14u);
    const u32 block = pointer - 8u;
    for (;;) {
        const u32 next = word(game, ring);
        if (ring < block && block < next) break;
        // The wrap-around of the ring: the block lies past its highest node or before its lowest.
        if (!(ring < next) && (ring < block || block < next)) break;
        ring = next;
    }
    put(game, state + 0x20u, word(game, state + 0x20u) - word(game, block + 4u));

    const u32 size = word(game, block + 4u), following = word(game, ring);
    if (block + size * 8u == following) {
        const u32 following_size = word(game, following + 4u), following_next = word(game, following);
        put(game, block + 4u, size + following_size);
        put(game, block, following_next);
    } else {
        put(game, block, following);
    }

    const u32 ring_size = word(game, ring + 4u);
    if (block == ring + ring_size * 8u) {
        const u32 block_size = word(game, block + 4u), block_next = word(game, block);
        put(game, ring + 4u, ring_size + block_size);
        put(game, ring, block_next);
    } else {
        put(game, ring, block);
    }
    put(game, state + 0x14u, ring);
}

} // namespace gt::game
