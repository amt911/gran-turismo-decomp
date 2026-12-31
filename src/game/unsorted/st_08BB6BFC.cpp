// Structured rewrites of functions from 08BB6BFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D75.hpp"
#include "gt/types/08BB.hpp"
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
GT_FUNCTION(0x08BB6BFCu, free_heap_block_2, Void, (Game &game, u32 pointer)) {
    GT_FRAME(0x10u);
    constexpr Ptr<s8> guard = pointer_cast<s8>(&g_pool_state_is_ready);
    constexpr Ptr<Object_08BB6BFC_state> state = pointer_cast<Object_08BB6BFC_state>(&g_pool_state);
    constexpr Ptr<Object_08BB6BFC_block> sentinel = pointer_cast<Object_08BB6BFC_block>(&g_pool_list_sentinel);
      // the `lui` of the guard's address
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        state->f18 = 0x1001u;
        state->fC = sentinel;
        state->f10 = 0u;
        state->f4 = 0u;
        state->f8 = 0u;
        state->f14 = sentinel;
        state->f1C = 0u;
        state->f20 = 0u;
        state->f24 = 0u;
        state->f0 = 0u;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        libc_atexit(game, 0x088B8234u);
    }
    if (pointer == 0u) return;
    Ptr<Object_08BB6BFC_block> ring = state->f14;
    const Ptr<Object_08BB6BFC_block> block = pointer - 8u;
    for (;;) {
        const Ptr<Object_08BB6BFC_block> next = ring->next;
        if (ring < block && block < next) break;
        // The wrap-around of the ring: the block lies past its highest node or before its lowest.
        if (!(ring < next) && (ring < block || block < next)) break;
        ring = next;
    }
    state->f20 -= block->size;

    const u32 size = block->size;
    const Ptr<Object_08BB6BFC_block> following = ring->next;
    if (block + size * 8u == following) {
        const u32 following_size = following->size;
        const Ptr<Object_08BB6BFC_block> following_next = following->next;
        block->size = size + following_size;
        block->next = following_next;
    } else {
        block->next = following;
    }

    const u32 ring_size = ring->size;
    if (block == ring + ring_size * 8u) {
        const u32 block_size = block->size;
        const Ptr<Object_08BB6BFC_block> block_next = block->next;
        ring->size = ring_size + block_size;
        ring->next = block_next;
    } else {
        ring->next = block;
    }
    state->f14 = ring;
}

} // namespace gt::game
