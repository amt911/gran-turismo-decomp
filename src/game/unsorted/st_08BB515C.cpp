// Structured rewrites of functions from 08BB515C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08BB.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BB515C {

using namespace gt::game::structured;

namespace {

// The next free chunk of a pool (free list head at +0xC), counted in the live count (+0x1C) and its peak (+0x20).
static u32 pool_pop_zr914(Game &game, u32 pool) {
    const u32 chunk = word(game, pool + 0xCu);
    if (chunk != 0u) put(game, pool + 0xCu, word(game, chunk));
    const u32 live = word(game, pool + 0x1Cu) + 1u;
    const u32 peak = word(game, pool + 0x20u);
    put(game, pool + 0x1Cu, live);
    if (peak < live) put(game, pool + 0x20u, live);
    return chunk;
}

// The size of a slab request: a register in the original, except for the holder's own pool, which keeps it in the stack
// frame (`slot`, else 0) and reads it again after calls.
static u32 slab_bytes_zr914(Game &game, u32 bytes, u32 slot) { return slot != 0u ? word(game, slot) : bytes; }

// First-fit allocation of `bytes` from the shared heap at 0x08D75F5C (a circular free list of 8-byte units, built on first
// use). When nothing fits it takes another block from the system, noted through `block_slot`. Returns 0 when that fails.
static u32 heap_allocate_zr914(Game &game, u32 bytes, u32 bytes_slot, u32 block_slot) {
    constexpr u32 guard = &g_pool_state_is_ready;
    constexpr u32 heap = &g_pool_state;
    constexpr u32 base = &g_pool_list_sentinel;
    if (s8_at(game, guard) == 0 && call_address(game, 0x08B6441Cu, {guard}).v0 != 0u) {
        put(game, heap + 0x18u, 0x1001u);
        put(game, heap + 0xCu, base);
        put(game, heap + 0x10u, 0u);
        put(game, heap + 0x4u, 0u);
        put(game, heap + 0x8u, 0u);
        put(game, heap + 0x14u, base);
        put(game, heap + 0x1Cu, 0u);
        put(game, heap + 0x20u, 0u);
        put(game, heap + 0x24u, 0u);
        put(game, heap, 0u);
        cxa_guard_release(game, guard);
        libc_atexit(game, 0x088B8234u);
    }
    u32 previous = word(game, heap + 0x14u);
    const u32 units = ((slab_bytes_zr914(game, bytes, bytes_slot) + 7u) >> 3) + 1u;
    while (true) {
        u32 chunk = word(game, previous);
        const u32 size = word(game, chunk + 4u);
        if (size >= units) {
            if (size == units) {
                put(game, previous, word(game, chunk));
            } else {
                const u32 rest = size - units;
                put(game, chunk + 4u, rest);
                chunk += rest * 8u;
                put(game, chunk + 4u, units);
            }
            const u32 used = word(game, heap + 0x20u);
            const u32 peak = word(game, heap + 0x24u);
            put(game, heap + 0x14u, previous);
            put(game, heap + 0x20u, used + units);
            if (peak < used + units) put(game, heap + 0x24u, used + units);
            return chunk + 8u;
        }
        if (chunk != word(game, heap + 0x14u)) {
            previous = chunk;
            continue;
        }
        u32 grown = word(game, heap + 0x18u);
        if (units >= grown) grown = units;
        const u32 block = allocate_aligned_with_retry(game, 0x10u, grown * 8u);
        put(game, block_slot, block);
        if (block == 0u) return 0u;
        const u32 step = word(game, heap + 0x18u);
        u32 end = word(game, heap + 0x4u);
        const u32 capacity = word(game, heap + 0x8u);
        put(game, heap + 0x18u, step + (step >> 1));
        if (end != capacity) {
            if (end != 0u) {
                put(game, end, block);
                end = word(game, heap + 0x4u);
            }
            put(game, heap + 0x4u, end + 4u);
        } else {
            insert_word_with_malloc_growth(game, heap, end, block_slot);
        }
        put(game, heap + 0x1Cu, grown + word(game, heap + 0x1Cu));
        const u32 header = word(game, block_slot);
        put(game, header + 4u, grown);
        const u32 total = grown + word(game, heap + 0x20u);
        put(game, heap + 0x20u, total);
        if (header + 8u != 0u) {
            // Put the new block on the free list, merging it with its neighbours.
            u32 spot = word(game, heap + 0x14u);
            u32 next = word(game, spot);
            while (!(spot < header && header < next)) {
                if (spot >= next && (spot < header || header < next)) break;
                spot = next;
                next = word(game, spot);
            }
            put(game, heap + 0x20u, total - word(game, header + 4u));
            const u32 length = word(game, header + 4u);
            const u32 after = word(game, spot);
            if (header + length * 8u == after) {
                put(game, header + 4u, length + word(game, after + 4u));
                put(game, header, word(game, after));
            } else {
                put(game, header, after);
            }
            const u32 before = word(game, spot + 4u);
            if (header == spot + before * 8u) {
                const u32 joined = before + word(game, header + 4u);
                const u32 link = word(game, header);
                put(game, spot + 4u, joined);
                put(game, spot, link);
            } else {
                put(game, spot, header);
            }
            put(game, heap + 0x14u, spot);
        }
        previous = word(game, heap + 0x14u);
        if (previous == 0u) return 0u;
        chunk = word(game, previous);
        if (word(game, chunk + 4u) >= units) continue;
        if (chunk != word(game, heap + 0x14u)) previous = chunk;
    }
}

// Gives a pool a new slab of `bytes` from the heap, notes it in the pool's slab list and chains its `unit` byte chunks.
static void pool_grow_zr914(Game &game, u32 pool, u32 unit, u32 bytes, u32 bytes_slot, u32 block_slot,
                            u32 slab_slot) {
    const u32 slab = heap_allocate_zr914(game, bytes, bytes_slot, block_slot);
    put(game, slab_slot, slab);
    if (slab == 0u) return;
    u32 end = word(game, pool + 0x4u);
    if (end != word(game, pool + 0x8u)) {
        if (end != 0u) {
            put(game, end, slab);
            end = word(game, pool + 0x4u);
        }
        put(game, pool + 0x4u, end + 4u);
    } else {
        insert_word_into_pool_vector(game, pool, end, slab_slot);
    }
    const u32 size = slab_bytes_zr914(game, bytes, bytes_slot);
    const u32 count = word(game, pool + 0x14u);
    const u32 total = word(game, pool + 0x18u);
    const u32 head = word(game, slab_slot);
    put(game, pool + 0xCu, head);
    put(game, pool + 0x18u, total + count);
    put(game, pool + 0x14u, count + (count >> 1));
    u32 chunk = word(game, slab_slot) + (unit != 0u ? unit * ((size - unit) / unit) : 0u);
    put(game, chunk, 0u);
    if (chunk == word(game, slab_slot)) return;
    u32 next = chunk;
    chunk -= unit;
    while (chunk != word(game, slab_slot)) {
        put(game, chunk, next);
        next = chunk;
        chunk -= unit;
    }
    put(game, chunk, next);
}

} // namespace

} // namespace st_08BB515C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BB515C;

// Takes a 0x14 byte record from the pool of its class (finding or creating that pool in the holder's map), stores `value` at
// +0xC with a use count of 1 at +0x10, and writes it to *out. Arguments: out, value. Returns out.
GT_FUNCTION(0x08BB515Cu, create_pooled_counted_record, Void, (Game &game, Ptr<Object_08BB515C> out, u32 value)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08BB1D0C_2, local_0, 0u);
    const Ptr<Object_08BB3B64> holder = get_size_class_pools(game);
    local_0.key = 0x14u;
    Ptr<Object_08BB3B64> pool = holder->pool;
    Ptr<Object_08BB515C_record> record = 0u;
    if (pool != 0u && pool->f10 == 0x14u) {
        if (pool->record_copy == 0u) {
            const u32 bytes = pool->element_size * 0x14u;
            pool_grow_zr914(game, pool, 0x14u, bytes, 0u, frame.at(0x4u), frame.at(0xCu));
        }
        record = pool_pop_zr914(game, pool);
    } else {
        const Ptr<Object_08BB35FC> map = address_of(holder->map);
        const Ptr<Object_08BB515C_found> found = find_upper_bound(game, pointer_cast<u32>(holder->map.begin), holder->map.end, &local_0, 0x08BB1B40u);
        bool have_pool = false;
        if (holder->map.end != found) {
            pool = found->pool;
            if (pool->f10 == local_0.key) {
                holder->pool = pool;
                have_pool = true;
            }
        }
        if (!have_pool) {
            // No pool of this size yet: the holder's own chunks hold the new pool object.
            if (holder->record_copy == 0u) {
                const u32 unit = ((holder->f10 - 1u) & ~3u) + 4u;
                const u32 bytes = unit * holder->element_size;
                put(game, frame.at(0x10u), bytes);
                pool_grow_zr914(game, holder, unit, bytes, frame.at(0x10u), frame.at(0x8u), frame.at(0xCu));
            }
            const Ptr<Object_08BB515C_created> created = pool_pop_zr914(game, holder);
            put(game, frame.at(0x4u), created);
            if (created != 0u) {
                created->f14 = holder->default_element_size;
                created->f20 = 0u;
                created->f10 = local_0.key;
                created->f0 = 0u;
                created->f4 = 0u;
                created->f8 = 0u;
                created->fC = 0u;
                created->f18 = 0u;
                created->f1C = 0u;
                const Ptr<Object_08BB515C_slot> slot = insert_word_returning_slot(game, map, pointer_cast<Object_08BB35FC_1>(found), frame.at(0x4u));
                holder->entry = map->begin->f0;
                pool = slot->pool;
                holder->pool = pool;
                have_pool = true;
            }
        }
        if (have_pool) {
            if (pool->record_copy == 0u) {
                const u32 unit = ((pool->f10 - 1u) & ~3u) + 4u;
                const u32 bytes = unit * pool->element_size;
                pool_grow_zr914(game, pool, unit, bytes, 0u, frame.at(0xCu), frame.at(0x8u));
            }
            record = pool_pop_zr914(game, pool);
        }
    }
    record->f10 = 0u;
    record->fC = value;
    record->f0 = 0u;
    record->f4 = 0u;
    record->f8 = 0u;
    out->f0 = record;
    record->f10 += 1u;
}

} // namespace gt::game
