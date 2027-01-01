// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/types/08BB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void chunk_pool_ready(Game &game) {
    constexpr u32 kChunkGuard = &g_pool_state_is_ready;
    constexpr u32 kChunkState = &g_pool_state;
    constexpr u32 kChunkRing = &g_pool_list_sentinel;
    if (u8_at(game, kChunkGuard) != 0u) return;
    if (static_cast<u32>(cxa_guard_acquire(game, kChunkGuard)) == 0u) return;
    put(game, kChunkState + 0x18u, 0x1001u);
    put(game, kChunkState + 0x0Cu, kChunkRing);
    put(game, kChunkState + 0x10u, 0u);
    put(game, kChunkState + 0x04u, 0u);
    put(game, kChunkState + 0x08u, 0u);
    put(game, kChunkState + 0x14u, kChunkRing);
    put(game, kChunkState + 0x1Cu, 0u);
    put(game, kChunkState + 0x20u, 0u);
    put(game, kChunkState + 0x24u, 0u);
    put(game, kChunkState, 0u);
    cxa_guard_release(game, kChunkGuard);
    libc_atexit(game, 0x088B8234u);
}

u32 chunk_reserve(Game &game, u32 need, u32 slot) {
    constexpr u32 kChunkState = &g_pool_state;
    chunk_pool_ready(game);
    u32 previous = word(game, kChunkState + 0x14u);
    u32 block = word(game, previous);
    u32 found_size = word(game, block + 4u);
    u32 pointer = 0u;
    for (;;) {
        if (!(found_size < need)) {
            u32 chosen = block;
            if (need == found_size) {
                put(game, previous, word(game, block));
            } else {
                const u32 rest = found_size - need;
                put(game, block + 4u, rest);
                chosen = block + (rest << 3);
                put(game, chosen + 4u, need);
            }
            const u32 used = need + word(game, kChunkState + 0x20u);
            const u32 peak = word(game, kChunkState + 0x24u);
            put(game, kChunkState + 0x14u, previous);
            put(game, kChunkState + 0x20u, used);
            if (peak < used) put(game, kChunkState + 0x24u, used);
            pointer = chosen + 8u;
            break;
        }
        if (word(game, kChunkState + 0x14u) != block) {  // walk to the next ring node
            previous = block;
            block = word(game, previous);
            found_size = word(game, block + 4u);
            continue;
        }
        u32 units = word(game, kChunkState + 0x18u);
        if (!(need < units)) units = need;
        const u32 memory = allocate_aligned_with_retry(game, 0x10u, units << 3);
        put(game, slot, memory);
        if (memory == 0u) break;
        const u32 growth = word(game, kChunkState + 0x18u);
        u32 end = word(game, kChunkState + 0x04u);
        const u32 capacity = word(game, kChunkState + 0x08u);
        put(game, kChunkState + 0x18u, growth + (growth >> 1));
        if (end == capacity) {
            insert_word_with_malloc_growth(game, kChunkState, end, slot);
        } else {
            if (end != 0u) {
                put(game, end, memory);
                end = word(game, kChunkState + 0x04u);
            }
            put(game, kChunkState + 0x04u, end + 4u);
        }
        const u32 fresh = word(game, slot);
        put(game, kChunkState + 0x1Cu, units + word(game, kChunkState + 0x1Cu));
        put(game, fresh + 4u, units);
        const u32 total = units + word(game, kChunkState + 0x20u);
        put(game, kChunkState + 0x20u, total);
        if (fresh + 8u != 0u) {  // place the new block in the address-ordered ring, merging both neighbours it touches
            u32 at = word(game, kChunkState + 0x14u);
            for (;;) {
                const bool below = at < fresh;
                const u32 next = word(game, at);
                if (below && fresh < next) break;
                if (at < next) {
                    at = next;
                    continue;
                }
                if (below || fresh < next) break;
                at = next;
            }
            put(game, kChunkState + 0x20u, total - word(game, fresh + 4u));
            const u32 fresh_size = word(game, fresh + 4u);
            const u32 after = word(game, at);
            if (fresh + (fresh_size << 3) != after) {
                put(game, fresh, after);
            } else {
                const u32 after_size = word(game, after + 4u);
                const u32 after_next = word(game, after);
                put(game, fresh + 4u, fresh_size + after_size);
                put(game, fresh, after_next);
            }
            const u32 at_size = word(game, at + 4u);
            if (fresh != at + (at_size << 3)) {
                put(game, at, fresh);
            } else {
                const u32 merged = word(game, fresh + 4u);
                const u32 merged_next = word(game, fresh);
                put(game, at + 4u, at_size + merged);
                put(game, at, merged_next);
            }
            put(game, kChunkState + 0x14u, at);
        }
        previous = word(game, kChunkState + 0x14u);
        if (previous == 0u) break;
        block = word(game, previous);
        found_size = word(game, block + 4u);
    }
    return pointer;
}

bool refill(Game &game, u32 record, u32 reserve_slot, u32 slot) {
    constexpr u32 kRecordClass = 0x10u;
    constexpr u32 kRecordBlocks = 0x14u;
    constexpr u32 kRecordFree = 0x0Cu;
    constexpr u32 kRecordTotal = 0x18u;
    const u32 block_size = ((word(game, record + kRecordClass) - 1u) & ~3u) + 4u;
    const u32 blocks = word(game, record + kRecordBlocks);
    const u32 need = (((block_size * blocks) + 7u) >> 3) + 1u;
    const u32 pointer = chunk_reserve(game, need, reserve_slot);
    if (pointer == 0u) return false;
    put(game, slot, pointer);
    u32 end = word(game, record + 0x04u);
    if (end == word(game, record + 0x08u)) {
        insert_word_into_pool_vector(game, record, end, slot);
    } else {
        if (end != 0u) {
            put(game, end, pointer);
            end = word(game, record + 0x04u);
        }
        put(game, record + 0x04u, end + 4u);
    }
    put(game, record + kRecordFree, pointer);
    put(game, record + kRecordTotal, word(game, record + kRecordTotal) + blocks);
    put(game, record + kRecordBlocks, blocks + (blocks >> 1));
    const u32 last = pointer + block_size * (blocks - 1u);
    put(game, last, 0u);
    if (last != pointer) {
        u32 below = last - block_size;
        if (below != pointer) {
            put(game, below, below + block_size);
            while (below - block_size != pointer) {
                below -= block_size;
                put(game, below, below + block_size);
            }
        }
        put(game, pointer, pointer + block_size);
    }
    return true;
}

u32 take_block(Runtime &rt, u32 record) {
    constexpr u32 kRecordFree = 0x0Cu;
    constexpr u32 kRecordCount = 0x1Cu;
    constexpr u32 kRecordPeak = 0x20u;
    const u32 block = word(rt, record + kRecordFree);
    if (block != 0u) put(rt, record + kRecordFree, word(rt, block));
    const u32 count = word(rt, record + kRecordCount) + 1u;
    put(rt, record + kRecordCount, count);
    if (word(rt, record + kRecordPeak) < count) put(rt, record + kRecordPeak, count);
    return block;
}

u32 make_record(Game &game, u32 pool, u32 found, const Frame &frame) {
    constexpr u32 kRecordFree = 0x0Cu;
    constexpr u32 kRecordBlocks = 0x14u;
    constexpr u32 kPoolDefaultBlocks = 0x38u;
    constexpr u32 kRecordPeak = 0x20u;
    constexpr u32 kRecordClass = 0x10u;
    constexpr u32 kRecordTotal = 0x18u;
    constexpr u32 kRecordCount = 0x1Cu;
    if (word(game, pool + kRecordFree) == 0u) refill(game, pool, frame.at(0x0Cu), frame.at(0x10u));
    const u32 slot = frame.at(0x08u);
    const u32 record = take_block(game, pool);
    if (record == 0u) return 0u;
    put(game, record + kRecordBlocks, word(game, pool + kPoolDefaultBlocks));
    put(game, record + kRecordPeak, 0u);
    put(game, record + kRecordClass, 4u);
    put(game, record + 0x00u, 0u);
    put(game, record + 0x04u, 0u);
    put(game, record + 0x08u, 0u);
    put(game, record + kRecordFree, 0u);
    put(game, record + kRecordTotal, 0u);
    put(game, record + kRecordCount, 0u);
    put(game, slot, record);
    const u32 at = insert_word_returning_slot(game, pool + 0x24u, found, slot);
    put(game, pool + 0x34u, word(game, word(game, pool + 0x24u)));
    const u32 inserted = word(game, at);
    put(game, pool + 0x30u, inserted);
    return inserted;
}

} // namespace

// 0x08BB5D50 (out, key): pushes a copy of the 4-byte key {byte, byte, u16} onto the vector `out`, the copy taken from the
// allocator's size class 4. The class-4 record comes from the pool's +0x30 cache, else from the record array (a class-4
// record found by find_upper_bound is cached, one of another class — or none — means insert_word_returning_slot inserts a new class-4
// record carved from the pool, and that one is cached too). With an empty free chain the record's chunk is refilled by
// the chunk allocator first, then its chain head becomes the new block. The key is copied in (half at +2, then the two
// bytes), the block goes on `out` (insert_pooled_element_into_key_vector when the vector is full) and v0 = out.
GT_FUNCTION(0x08BB5D50u, push_pooled_key_copy, Void, (Game &game, Ptr<Object_08BB4C74> out, Ptr<Object_08BB5D50_1> key)) {
    constexpr u32 kRecordClass = 0x10u;
    constexpr u32 kRecordFree = 0x0Cu;
    Frame frame(game, 0x60u);
    const Ptr<Object_08BB3B64> pool = get_size_class_pools(game);  // no arguments read: a0/a1 stay as the caller's
    put(game, frame.at(4u), 4u);
    Ptr<Object_08BB3B64> record = pool->pool;
    const bool cached = record != 0u && record->f10 == 4u;
    if (!cached) {
        const Ptr<Object_08BB5D50_found> found = find_upper_bound(game, pointer_cast<u32>(pool->map.begin), pool->map.end, frame.at(4u), 0x08BB1B40u);
        record = 0u;
        if (pool->map.end != found) {  // a record of that class is already in the array
            record = found->record;
            if (record->f10 != 4u) record = 0u;
        }
        if (record != 0u) {
            pool->pool = record;
        } else {
            record = make_record(game, pool, found, frame);
        }
    }
    Ptr<Object_08BB5D50_block> block = 0u;
    if (record != 0u) {
        // The original has one copy of the refill per path, each with its own two frame slots.
        if (record->record_copy == 0u) {
            if (cached)
                refill(game, record, frame.at(0x08u), frame.at(0x10u));
            else
                refill(game, record, frame.at(0x10u), frame.at(0x0Cu));
        }
        block = take_block(game, record);
    }
    block->f2 = key->f2;
    block->f0 = key->f0;
    block->f1 = key->f1;
    const Ptr<Object_08BB4C74_1> end = out->end;
    if (end == out->f8) {
        put(game, frame.at(0u), block);
        insert_pooled_element_into_key_vector(game, out, end, frame.at(0u));
    } else {
        if (end != 0u) end->block = block;
        out->end = end + 4u;
    }
}

} // namespace gt::game
