// Structured rewrites of functions from 08BB6BFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BB6BFC {

using namespace gt::game::structured;

// Frees `pointer` into the address-ordered ring of free blocks (header: next, size in 8-byte units), merging it with its
// neighbours; the allocator state at 0x08D75F5C is set up on first use.
void func_08BB6BFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 pointer = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    constexpr u32 guard = 0x08D75F50u, state = 0x08D75F5Cu, sentinel = 0x08D75F68u;
    give(ctx, 0x08D70000u);  // the `lui` of the guard's address
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, state + 0x18u, 0x1001u);
        put(rt, state + 0xCu, sentinel);
        put(rt, state + 0x10u, 0u);
        put(rt, state + 0x4u, 0u);
        put(rt, state + 0x8u, 0u);
        put(rt, state + 0x14u, sentinel);
        put(rt, state + 0x1Cu, 0u);
        put(rt, state + 0x20u, 0u);
        put(rt, state + 0x24u, 0u);
        put(rt, state, 0u);
        give(ctx, state);
        call(rt, ctx, 0x08B64494u, {guard});
        call(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
    }
    if (pointer == 0u) return;
    u32 ring = word(rt, state + 0x14u);
    const u32 block = pointer - 8u;
    for (;;) {
        const u32 next = word(rt, ring);
        if (ring < block && block < next) break;
        // The wrap-around of the ring: the block lies past its highest node or before its lowest.
        if (!(ring < next) && (ring < block || block < next)) break;
        ring = next;
    }
    put(rt, state + 0x20u, word(rt, state + 0x20u) - word(rt, block + 4u));

    const u32 size = word(rt, block + 4u), following = word(rt, ring);
    if (block + size * 8u == following) {
        const u32 following_size = word(rt, following + 4u), following_next = word(rt, following);
        put(rt, block + 4u, size + following_size);
        put(rt, block, following_next);
    } else {
        put(rt, block, following);
    }

    const u32 ring_size = word(rt, ring + 4u);
    if (block == ring + ring_size * 8u) {
        const u32 block_size = word(rt, block + 4u), block_next = word(rt, block);
        put(rt, ring + 4u, ring_size + block_size);
        put(rt, ring, block_next);
    } else {
        put(rt, ring, block);
    }
    put(rt, state + 0x14u, ring);
    give(ctx, state);
}

} // namespace st_08BB6BFC
} // namespace gt::game

GT_DECOMP(0x08BB6BFCu, gt::game::st_08BB6BFC::func_08BB6BFC, gt::ReturnKind::Word);
