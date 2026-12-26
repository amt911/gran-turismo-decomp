// Structured rewrites of functions from 08BB515C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BB515C {

using namespace gt::game::structured;

namespace {

// The next free chunk of a pool (free list head at +0xC), counted in the live count (+0x1C) and its peak (+0x20).
static u32 pool_pop_zr914(Runtime &rt, u32 pool) {
    const u32 chunk = word(rt, pool + 0xCu);
    if (chunk != 0u) put(rt, pool + 0xCu, word(rt, chunk));
    const u32 live = word(rt, pool + 0x1Cu) + 1u;
    const u32 peak = word(rt, pool + 0x20u);
    put(rt, pool + 0x1Cu, live);
    if (peak < live) put(rt, pool + 0x20u, live);
    return chunk;
}

// The size of a slab request: a register in the original, except for the holder's own pool, which keeps it in the stack
// frame (`slot`, else 0) and reads it again after calls.
static u32 slab_bytes_zr914(Runtime &rt, u32 bytes, u32 slot) { return slot != 0u ? word(rt, slot) : bytes; }

// First-fit allocation of `bytes` from the shared heap at 0x08D75F5C (a circular free list of 8-byte units, built on first
// use). When nothing fits it takes another block from the system, noted through `block_slot`. Returns 0 when that fails.
static u32 heap_allocate_zr914(Runtime &rt, AllegrexContext &ctx, u32 bytes, u32 bytes_slot, u32 block_slot) {
    constexpr u32 guard = 0x08D75F50u, heap = 0x08D75F5Cu, base = 0x08D75F68u;
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, heap + 0x18u, 0x1001u);
        put(rt, heap + 0xCu, base);
        put(rt, heap + 0x10u, 0u);
        put(rt, heap + 0x4u, 0u);
        put(rt, heap + 0x8u, 0u);
        put(rt, heap + 0x14u, base);
        put(rt, heap + 0x1Cu, 0u);
        put(rt, heap + 0x20u, 0u);
        put(rt, heap + 0x24u, 0u);
        put(rt, heap, 0u);
        call(rt, ctx, 0x08B64494u, {guard});
        call(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
    }
    u32 previous = word(rt, heap + 0x14u);
    const u32 units = ((slab_bytes_zr914(rt, bytes, bytes_slot) + 7u) >> 3) + 1u;
    while (true) {
        u32 chunk = word(rt, previous);
        const u32 size = word(rt, chunk + 4u);
        if (size >= units) {
            if (size == units) {
                put(rt, previous, word(rt, chunk));
            } else {
                const u32 rest = size - units;
                put(rt, chunk + 4u, rest);
                chunk += rest * 8u;
                put(rt, chunk + 4u, units);
            }
            const u32 used = word(rt, heap + 0x20u);
            const u32 peak = word(rt, heap + 0x24u);
            put(rt, heap + 0x14u, previous);
            put(rt, heap + 0x20u, used + units);
            if (peak < used + units) put(rt, heap + 0x24u, used + units);
            return chunk + 8u;
        }
        if (chunk != word(rt, heap + 0x14u)) {
            previous = chunk;
            continue;
        }
        u32 grown = word(rt, heap + 0x18u);
        if (units >= grown) grown = units;
        const u32 block = call(rt, ctx, 0x08B2B4D8u, {0x10u, grown * 8u});
        put(rt, block_slot, block);
        if (block == 0u) return 0u;
        const u32 step = word(rt, heap + 0x18u);
        u32 end = word(rt, heap + 0x4u);
        const u32 capacity = word(rt, heap + 0x8u);
        put(rt, heap + 0x18u, step + (step >> 1));
        if (end != capacity) {
            if (end != 0u) {
                put(rt, end, block);
                end = word(rt, heap + 0x4u);
            }
            put(rt, heap + 0x4u, end + 4u);
        } else {
            call(rt, ctx, 0x08BB13D4u, {heap, end, block_slot});
        }
        put(rt, heap + 0x1Cu, grown + word(rt, heap + 0x1Cu));
        const u32 header = word(rt, block_slot);
        put(rt, header + 4u, grown);
        const u32 total = grown + word(rt, heap + 0x20u);
        put(rt, heap + 0x20u, total);
        if (header + 8u != 0u) {
            // Put the new block on the free list, merging it with its neighbours.
            u32 spot = word(rt, heap + 0x14u);
            u32 next = word(rt, spot);
            while (!(spot < header && header < next)) {
                if (spot >= next && (spot < header || header < next)) break;
                spot = next;
                next = word(rt, spot);
            }
            put(rt, heap + 0x20u, total - word(rt, header + 4u));
            const u32 length = word(rt, header + 4u);
            const u32 after = word(rt, spot);
            if (header + length * 8u == after) {
                put(rt, header + 4u, length + word(rt, after + 4u));
                put(rt, header, word(rt, after));
            } else {
                put(rt, header, after);
            }
            const u32 before = word(rt, spot + 4u);
            if (header == spot + before * 8u) {
                const u32 joined = before + word(rt, header + 4u);
                const u32 link = word(rt, header);
                put(rt, spot + 4u, joined);
                put(rt, spot, link);
            } else {
                put(rt, spot, header);
            }
            put(rt, heap + 0x14u, spot);
        }
        previous = word(rt, heap + 0x14u);
        if (previous == 0u) return 0u;
        chunk = word(rt, previous);
        if (word(rt, chunk + 4u) >= units) continue;
        if (chunk != word(rt, heap + 0x14u)) previous = chunk;
    }
}

// Gives a pool a new slab of `bytes` from the heap, notes it in the pool's slab list and chains its `unit` byte chunks.
static void pool_grow_zr914(Runtime &rt, AllegrexContext &ctx, u32 pool, u32 unit, u32 bytes, u32 bytes_slot, u32 block_slot,
                            u32 slab_slot) {
    const u32 slab = heap_allocate_zr914(rt, ctx, bytes, bytes_slot, block_slot);
    put(rt, slab_slot, slab);
    if (slab == 0u) return;
    u32 end = word(rt, pool + 0x4u);
    if (end != word(rt, pool + 0x8u)) {
        if (end != 0u) {
            put(rt, end, slab);
            end = word(rt, pool + 0x4u);
        }
        put(rt, pool + 0x4u, end + 4u);
    } else {
        call(rt, ctx, 0x08BB3B64u, {pool, end, slab_slot});
    }
    const u32 size = slab_bytes_zr914(rt, bytes, bytes_slot);
    const u32 count = word(rt, pool + 0x14u);
    const u32 total = word(rt, pool + 0x18u);
    const u32 head = word(rt, slab_slot);
    put(rt, pool + 0xCu, head);
    put(rt, pool + 0x18u, total + count);
    put(rt, pool + 0x14u, count + (count >> 1));
    u32 chunk = word(rt, slab_slot) + (unit != 0u ? unit * ((size - unit) / unit) : 0u);
    put(rt, chunk, 0u);
    if (chunk == word(rt, slab_slot)) return;
    u32 next = chunk;
    chunk -= unit;
    while (chunk != word(rt, slab_slot)) {
        put(rt, chunk, next);
        next = chunk;
        chunk -= unit;
    }
    put(rt, chunk, next);
}

} // namespace

} // namespace st_08BB515C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BB515C;

// Takes a 0x14 byte record from the pool of its class (finding or creating that pool in the holder's map), stores `value` at
// +0xC with a use count of 1 at +0x10, and writes it to *out. Arguments: out, value. Returns out.
GT_FUNCTION(0x08BB515Cu, func_08BB515C, Void, (Game &game, u32 out, u32 value)) {
    Frame frame(game, 0x50u);
    const u32 holder = func_08BB1F48(game);
    put(game, frame.at(0x0u), 0x14u);
    u32 pool = word(game, holder + 0x30u);
    u32 record = 0u;
    if (pool != 0u && word(game, pool + 0x10u) == 0x14u) {
        if (word(game, pool + 0xCu) == 0u) {
            const u32 bytes = word(game, pool + 0x14u) * 0x14u;
            pool_grow_zr914(game.rt, game.ctx, pool, 0x14u, bytes, 0u, frame.at(0x4u), frame.at(0xCu));
        }
        record = pool_pop_zr914(game, pool);
    } else {
        const u32 map = holder + 0x24u;
        const u32 found = func_08BB1D0C(game, word(game, holder + 0x24u), word(game, holder + 0x28u), frame.at(0x0u), 0x08BB1B40u);
        bool have_pool = false;
        if (word(game, holder + 0x28u) != found) {
            pool = word(game, found);
            if (word(game, pool + 0x10u) == word(game, frame.at(0x0u))) {
                put(game, holder + 0x30u, pool);
                have_pool = true;
            }
        }
        if (!have_pool) {
            // No pool of this size yet: the holder's own chunks hold the new pool object.
            if (word(game, holder + 0xCu) == 0u) {
                const u32 unit = ((word(game, holder + 0x10u) - 1u) & ~3u) + 4u;
                const u32 bytes = unit * word(game, holder + 0x14u);
                put(game, frame.at(0x10u), bytes);
                pool_grow_zr914(game.rt, game.ctx, holder, unit, bytes, frame.at(0x10u), frame.at(0x8u), frame.at(0xCu));
            }
            const u32 created = pool_pop_zr914(game, holder);
            put(game, frame.at(0x4u), created);
            if (created != 0u) {
                put(game, created + 0x14u, word(game, holder + 0x38u));
                put(game, created + 0x20u, 0u);
                put(game, created + 0x10u, word(game, frame.at(0x0u)));
                put(game, created, 0u);
                put(game, created + 0x4u, 0u);
                put(game, created + 0x8u, 0u);
                put(game, created + 0xCu, 0u);
                put(game, created + 0x18u, 0u);
                put(game, created + 0x1Cu, 0u);
                const u32 slot = func_08BB3AE4(game, map, found, frame.at(0x4u));
                put(game, holder + 0x34u, word(game, word(game, map)));
                pool = word(game, slot);
                put(game, holder + 0x30u, pool);
                have_pool = true;
            }
        }
        if (have_pool) {
            if (word(game, pool + 0xCu) == 0u) {
                const u32 unit = ((word(game, pool + 0x10u) - 1u) & ~3u) + 4u;
                const u32 bytes = unit * word(game, pool + 0x14u);
                pool_grow_zr914(game.rt, game.ctx, pool, unit, bytes, 0u, frame.at(0xCu), frame.at(0x8u));
            }
            record = pool_pop_zr914(game, pool);
        }
    }
    put(game, record + 0x10u, 0u);
    put(game, record + 0xCu, value);
    put(game, record, 0u);
    put(game, record + 0x4u, 0u);
    put(game, record + 0x8u, 0u);
    put(game, out, record);
    put(game, record + 0x10u, word(game, record + 0x10u) + 1u);
}

} // namespace gt::game
