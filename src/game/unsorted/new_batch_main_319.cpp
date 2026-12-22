// New batch main 319: one drafted function, hand-written from `tools.disasm` (draft: the gate has not run it yet).
// func_08BB5D50 is a container insert with the whole allocator inlined: it takes a 4-byte key, copies it into a block of
// the pool's size class 4, and pushes the block onto the vector `out`. The pool machinery (record lookup / creation and
// the chunk refill of a class's free chain) appears three times in the 773 instructions; the helpers below are that
// machinery, each copied from the code the asm shows and, where a verified sibling exists, from its verified decomp.
// Inputs it needs to be comparable: a0 = the vector (empty is the clean path), a1 = the 4 bytes of the key.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_319 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// The chunk allocator func_08BB3B64 draws from: a guard byte at 0x08D75F50 (its address is also the lock the set-up
// takes) and the state at 0x08D75F5C — +0x4/+0x8 the chunks' vector, +0x14 the ring head (free blocks sorted by address,
// each a size word at +4 and its client area at +8), +0x18 units asked per chunk (x1.5 after each), +0x1C units taken,
// +0x20 units in use, +0x24 the peak. 0x08D75F68 is the static empty ring node the set-up points both ends at.
constexpr u32 kChunkGuard = 0x08D75F50u;
constexpr u32 kChunkState = 0x08D75F5Cu;
constexpr u32 kChunkRing = 0x08D75F68u;

// The block pool (`func_08BB1F48` returns it, 0x08D75F9C): itself the size-class record for 0x24-byte blocks, from which
// the per-class records are carved, plus +0x24/+0x28 the sorted array of those records (one per class, searched by
// func_08BB1D0C with the comparator 0x08BB1B40), +0x30/+0x34 cached records, +0x38 the blocks a new record starts with.
// A record: +0x4/+0x8 its chunks' vector, +0xC the free chain, +0x10 the class size, +0x14 blocks per chunk, +0x18
// blocks total, +0x1C count, +0x20 peak.
constexpr u32 kPoolDefaultBlocks = 0x38u;
constexpr u32 kRecordClass = 0x10u;
constexpr u32 kRecordFree = 0x0Cu;
constexpr u32 kRecordBlocks = 0x14u;
constexpr u32 kRecordTotal = 0x18u;
constexpr u32 kRecordCount = 0x1Cu;
constexpr u32 kRecordPeak = 0x20u;

// func_08B6441C(lock) / func_08B64494(lock) around the set-up, then func_08B77B1C(0x088B8234) exactly as the asm ends it.
void chunk_pool_ready(Runtime &rt, AllegrexContext &ctx) {
    if (byte_u(rt, kChunkGuard) != 0u) return;
    if (call(rt, ctx, 0x08B6441Cu, {kChunkGuard}) == 0u) return;
    put(rt, kChunkState + 0x18u, 0x1001u);
    put(rt, kChunkState + 0x0Cu, kChunkRing);
    put(rt, kChunkState + 0x10u, 0u);
    put(rt, kChunkState + 0x04u, 0u);
    put(rt, kChunkState + 0x08u, 0u);
    put(rt, kChunkState + 0x14u, kChunkRing);
    put(rt, kChunkState + 0x1Cu, 0u);
    put(rt, kChunkState + 0x20u, 0u);
    put(rt, kChunkState + 0x24u, 0u);
    put(rt, kChunkState, 0u);
    call(rt, ctx, 0x08B64494u, {kChunkGuard});
    call(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
}

// The chunk allocator's `need` 8-byte units: the first free block that fits is unlinked whole or split in two (the used
// remainder stays in front), the used / peak units follow and the block's client area (+8) is returned. A pass over the
// whole ring asks func_08B2B4D8(0x10, units * 8) for a chunk of at least `need` units, records it in the chunks' vector
// (in place, or through func_08BB13D4 when that is full — the call writes the block to `slot`), grows the next request by
// half, merges the chunk into the ring and searches again. 0 when the allocator could not get a chunk.
// This is the same code func_08BB3B64 inlines (hot_batch_117, verified); the asm here differs only in its frame slots.
u32 chunk_reserve(Runtime &rt, AllegrexContext &ctx, u32 need, u32 slot) {
    chunk_pool_ready(rt, ctx);
    u32 previous = word(rt, kChunkState + 0x14u);
    u32 block = word(rt, previous);
    u32 found_size = word(rt, block + 4u);
    u32 pointer = 0u;
    for (;;) {
        if (!(found_size < need)) {
            u32 chosen = block;
            if (need == found_size) {
                put(rt, previous, word(rt, block));
            } else {
                const u32 rest = found_size - need;
                put(rt, block + 4u, rest);
                chosen = block + (rest << 3);
                put(rt, chosen + 4u, need);
            }
            const u32 used = need + word(rt, kChunkState + 0x20u);
            const u32 peak = word(rt, kChunkState + 0x24u);
            put(rt, kChunkState + 0x14u, previous);
            put(rt, kChunkState + 0x20u, used);
            if (peak < used) put(rt, kChunkState + 0x24u, used);
            pointer = chosen + 8u;
            break;
        }
        if (word(rt, kChunkState + 0x14u) != block) {  // walk to the next ring node
            previous = block;
            block = word(rt, previous);
            found_size = word(rt, block + 4u);
            continue;
        }
        u32 units = word(rt, kChunkState + 0x18u);
        if (!(need < units)) units = need;
        const u32 memory = call(rt, ctx, 0x08B2B4D8u, {0x10u, units << 3});
        put(rt, slot, memory);
        if (memory == 0u) break;
        const u32 growth = word(rt, kChunkState + 0x18u);
        u32 end = word(rt, kChunkState + 0x04u);
        const u32 capacity = word(rt, kChunkState + 0x08u);
        put(rt, kChunkState + 0x18u, growth + (growth >> 1));
        if (end == capacity) {
            call(rt, ctx, 0x08BB13D4u, {kChunkState, end, slot});
        } else {
            if (end != 0u) {
                put(rt, end, memory);
                end = word(rt, kChunkState + 0x04u);
            }
            put(rt, kChunkState + 0x04u, end + 4u);
        }
        const u32 fresh = word(rt, slot);
        put(rt, kChunkState + 0x1Cu, units + word(rt, kChunkState + 0x1Cu));
        put(rt, fresh + 4u, units);
        const u32 total = units + word(rt, kChunkState + 0x20u);
        put(rt, kChunkState + 0x20u, total);
        if (fresh + 8u != 0u) {  // place the new block in the address-ordered ring, merging both neighbours it touches
            u32 at = word(rt, kChunkState + 0x14u);
            for (;;) {
                const bool below = at < fresh;
                const u32 next = word(rt, at);
                if (below && fresh < next) break;
                if (at < next) {
                    at = next;
                    continue;
                }
                if (below || fresh < next) break;
                at = next;
            }
            put(rt, kChunkState + 0x20u, total - word(rt, fresh + 4u));
            const u32 fresh_size = word(rt, fresh + 4u);
            const u32 after = word(rt, at);
            if (fresh + (fresh_size << 3) != after) {
                put(rt, fresh, after);
            } else {
                const u32 after_size = word(rt, after + 4u);
                const u32 after_next = word(rt, after);
                put(rt, fresh + 4u, fresh_size + after_size);
                put(rt, fresh, after_next);
            }
            const u32 at_size = word(rt, at + 4u);
            if (fresh != at + (at_size << 3)) {
                put(rt, at, fresh);
            } else {
                const u32 merged = word(rt, fresh + 4u);
                const u32 merged_next = word(rt, fresh);
                put(rt, at + 4u, at_size + merged);
                put(rt, at, merged_next);
            }
            put(rt, kChunkState + 0x14u, at);
        }
        previous = word(rt, kChunkState + 0x14u);
        if (previous == 0u) break;
        block = word(rt, previous);
        found_size = word(rt, block + 4u);
    }
    return pointer;
}

// Gives `record` a fresh chunk of its class: block size ((class - 1) & ~3) + 4, `blocks` of them per chunk, so
// ((bytes + 7) >> 3) + 1 units from the chunk allocator. The chunk goes on the record's chunks' vector (in place, or
// through func_08BB3B64 with `slot` holding the block) and the record's free chain takes the first block: the last
// block's chain word zeroed, each block linked to the next one up, blocks total up, blocks per chunk x1.5. False when the
// allocator had nothing, in which case the record is left as it was.
bool refill(Runtime &rt, AllegrexContext &ctx, u32 record, u32 reserve_slot, u32 slot) {
    const u32 block_size = ((word(rt, record + kRecordClass) - 1u) & ~3u) + 4u;
    const u32 blocks = word(rt, record + kRecordBlocks);
    const u32 need = (((block_size * blocks) + 7u) >> 3) + 1u;
    const u32 pointer = chunk_reserve(rt, ctx, need, reserve_slot);
    if (pointer == 0u) return false;
    put(rt, slot, pointer);
    u32 end = word(rt, record + 0x04u);
    if (end == word(rt, record + 0x08u)) {
        call(rt, ctx, 0x08BB3B64u, {record, end, slot});
    } else {
        if (end != 0u) {
            put(rt, end, pointer);
            end = word(rt, record + 0x04u);
        }
        put(rt, record + 0x04u, end + 4u);
    }
    put(rt, record + kRecordFree, pointer);
    put(rt, record + kRecordTotal, word(rt, record + kRecordTotal) + blocks);
    put(rt, record + kRecordBlocks, blocks + (blocks >> 1));
    const u32 last = pointer + block_size * (blocks - 1u);
    put(rt, last, 0u);
    if (last != pointer) {
        u32 below = last - block_size;
        if (below != pointer) {
            put(rt, below, below + block_size);
            while (below - block_size != pointer) {
                below -= block_size;
                put(rt, below, below + block_size);
            }
        }
        put(rt, pointer, pointer + block_size);
    }
    return true;
}

// Takes the record's free chain head for a client: the chain moves to that block's next word, the count goes up and the
// peak follows it. 0 when the chain is empty (the original then writes through the 0 it got).
u32 take_block(Runtime &rt, u32 record) {
    const u32 block = word(rt, record + kRecordFree);
    if (block != 0u) put(rt, record + kRecordFree, word(rt, block));
    const u32 count = word(rt, record + kRecordCount) + 1u;
    put(rt, record + kRecordCount, count);
    if (word(rt, record + kRecordPeak) < count) put(rt, record + kRecordPeak, count);
    return block;
}

// Carves a new class-4 record where `found` (the array position func_08BB1D0C answered, the array being sorted by class)
// belongs: a 0x24-byte block from the pool's own free chain (a chunk refill when that is empty), initialised with the
// pool's default blocks per chunk, its class, count, peak and chunk vector zeroed, inserted into the record array with
// func_08BB3AE4 and cached at +0x30 next to the array's first record at +0x34. 0 when the pool could not give a block.
u32 make_record(Runtime &rt, AllegrexContext &ctx, u32 pool, u32 found, const GuestFrame &frame) {
    if (word(rt, pool + kRecordFree) == 0u) refill(rt, ctx, pool, frame.at(0x0Cu), frame.at(0x10u));
    const u32 slot = frame.at(0x08u);
    const u32 record = take_block(rt, pool);
    if (record == 0u) return 0u;
    put(rt, record + kRecordBlocks, word(rt, pool + kPoolDefaultBlocks));
    put(rt, record + kRecordPeak, 0u);
    put(rt, record + kRecordClass, 4u);
    put(rt, record + 0x00u, 0u);
    put(rt, record + 0x04u, 0u);
    put(rt, record + 0x08u, 0u);
    put(rt, record + kRecordFree, 0u);
    put(rt, record + kRecordTotal, 0u);
    put(rt, record + kRecordCount, 0u);
    put(rt, slot, record);
    const u32 at = call(rt, ctx, 0x08BB3AE4u, {pool + 0x24u, found, slot});
    put(rt, pool + 0x34u, word(rt, word(rt, pool + 0x24u)));
    const u32 inserted = word(rt, at);
    put(rt, pool + 0x30u, inserted);
    return inserted;
}

// 0x08BB5D50 (out, key): pushes a copy of the 4-byte key {byte, byte, u16} onto the vector `out`, the copy taken from the
// allocator's size class 4. The class-4 record comes from the pool's +0x30 cache, else from the record array (a class-4
// record found by func_08BB1D0C is cached, one of another class — or none — means func_08BB3AE4 inserts a new class-4
// record carved from the pool, and that one is cached too). With an empty free chain the record's chunk is refilled by
// the chunk allocator first, then its chain head becomes the new block. The key is copied in (half at +2, then the two
// bytes), the block goes on `out` (func_08BB4C74 when the vector is full) and v0 = out.
void func_08BB5D50(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    const u32 pool = call(rt, ctx, 0x08BB1F48u);  // no arguments read: a0/a1 stay as the caller's
    put(rt, frame.at(4u), 4u);
    u32 record = word(rt, pool + 0x30u);
    const bool cached = record != 0u && word(rt, record + kRecordClass) == 4u;
    if (!cached) {
        const u32 found = call(rt, ctx, 0x08BB1D0Cu,
                               {word(rt, pool + 0x24u), word(rt, pool + 0x28u), frame.at(4u), 0x08BB1B40u});
        record = 0u;
        if (word(rt, pool + 0x28u) != found) {  // a record of that class is already in the array
            record = word(rt, found);
            if (word(rt, record + kRecordClass) != 4u) record = 0u;
        }
        if (record != 0u) {
            put(rt, pool + 0x30u, record);
        } else {
            record = make_record(rt, ctx, pool, found, frame);
        }
    }
    u32 block = 0u;
    if (record != 0u) {
        // The original has one copy of the refill per path, each with its own two frame slots.
        if (word(rt, record + kRecordFree) == 0u) {
            if (cached)
                refill(rt, ctx, record, frame.at(0x08u), frame.at(0x10u));
            else
                refill(rt, ctx, record, frame.at(0x10u), frame.at(0x0Cu));
        }
        block = take_block(rt, record);
    }
    put16(rt, block + 2u, half_u(rt, key + 2u));
    put8(rt, block, byte_u(rt, key));
    put8(rt, block + 1u, byte_u(rt, key + 1u));
    const u32 end = word(rt, out + 0x04u);
    if (end == word(rt, out + 0x08u)) {
        put(rt, frame.at(0u), block);
        call(rt, ctx, 0x08BB4C74u, {out, end, frame.at(0u)});
    } else {
        if (end != 0u) put(rt, end, block);
        put(rt, out + 0x04u, end + 4u);
    }
    ctx.gpr[2] = out;
}

} // namespace
} // namespace new_batch_main_319
} // namespace gt::game

#define MAIN319(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_319::name, gt::ReturnKind::kind)
MAIN319(0x08BB5D50u, func_08BB5D50, Word);
