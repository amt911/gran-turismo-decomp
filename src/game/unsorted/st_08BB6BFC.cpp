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

// Erases the 0x60-byte element at a1 from the vector a0: the later ones move down, the last is destroyed. Gives back a1.
void func_08C111CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    u32 end = word(rt, vector + 4u);
    u32 source = position + 0x60u;
    if (source != end) {
        // The exact division by 0x60 as compiled (shift, then the inverse of 3): a rest gives another count.
        const s32 count = signed_of(static_cast<u32>(signed_of(end - source) >> 5) * 0xAAAAAAABu);
        if (count > 0) {
            u32 destination = position;
            for (s32 index = 0; index != count; ++index) {
                const u32 field_4 = word(rt, source + 4u);
                const u32 field_8 = word(rt, source + 8u);
                const float x = float_at(rt, source + 0xCu);
                const float y = float_at(rt, source + 0x10u);
                const float z = float_at(rt, source + 0x14u);
                const float w = float_at(rt, source + 0x18u);
                const float extra = float_at(rt, source + 0x1Cu);
                put(rt, destination + 4u, field_4);
                put(rt, destination + 8u, field_8);
                put_float(rt, destination + 0xCu, x);
                put_float(rt, destination + 0x10u, y);
                put_float(rt, destination + 0x14u, z);
                put_float(rt, destination + 0x18u, w);
                put_float(rt, destination + 0x1Cu, extra);
                for (u32 offset = 0x20u; offset <= 0x40u; offset += 0x20u) {
                    const u32 to = destination + offset;
                    const u32 from = source + offset;
                    if (to != from) {
                        call(rt, ctx, 0x089641C4u, {to, from});
                        put(rt, to + 0x10u, word(rt, from + 0x10u));
                    }
                }
                source += 0x60u;
                destination += 0x60u;
            }
            end = word(rt, vector + 4u);
        }
    }
    const u32 last = end - 0x60u;
    put(rt, vector + 4u, last);
    call_virtual(rt, ctx, last, 0u, {last});
    give(ctx, position);
}

} // namespace st_08BB6BFC
} // namespace gt::game

GT_DECOMP(0x08BB6BFCu, gt::game::st_08BB6BFC::func_08BB6BFC, gt::ReturnKind::Word);
GT_DECOMP(0x08C111CCu, gt::game::st_08BB6BFC::func_08C111CC, gt::ReturnKind::Word);
