// 0x08BB6D50 (a0 = table, a1 = pointer to an intrusive pointer), hand-written from `tools.disasm`.
//
// The table holds an ordered tree of nodes (+0x4 header, +0x14 count), a vector of intrusive pointers (+0x18), a current
// object (+0x28) and the block passed on to the scoring callees (+0x34). The function drops the oldest tree node, asks
// 0x088B859C for the records matching the source object, merges each of them into the tree (dropping those whose stored
// score is not beaten), and finally appends the source object to the vector. Nodes, their value boxes and the pool's own
// bookkeeping come from a size-binned pool (singleton 0x08BB1F48) whose bins refill from a first-fit heap (0x08BB1544).
// The original inlines the release, the pool allocation and the heap allocation several times; they are helpers here.
//
// Objects: +0x0 next (an intrusive pointer), +0xC value box (4 bytes, pool), +0x10 reference count.
// Bins: +0x0 chunk list (vector: end +0x4, capacity +0x8), +0xC free list, +0x10 block size, +0x14 blocks per refill,
// +0x18 total blocks, +0x1C blocks in use, +0x20 peak.
// Pool: bins vector at +0x24 (end +0x28), +0x30 / +0x34 cached bin for allocation / release.
// Heap: chunk vector at +0x0, +0x14 free-list position, +0x18 grow step, +0x1C total units, +0x20 used, +0x24 peak.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e7 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kCompare = 0x08BB1B40u;    // the pool's "bin size < wanted size" predicate
constexpr u32 kLowerBound = 0x08BB1D0Cu;  // (first, last, &size, predicate)
constexpr u32 kPool = 0x08BB1F48u;
constexpr u32 kDestroyNext = 0x08BB1FF0u;
constexpr u32 kHeap = 0x08BB1544u;
constexpr u32 kHeapMemalign = 0x08B2B4D8u;
constexpr u32 kHeapChunkPush = 0x08BB13D4u;
constexpr u32 kBinChunkPush = 0x08BB3B64u;
constexpr u32 kPoolInsertBin = 0x08BB3AE4u;
constexpr u32 kLargeAlloc = 0x08BB6964u;
constexpr u32 kTreeErase = 0x08B5F444u;
constexpr u32 kTreeNext = 0x08B5F16Cu;
constexpr u32 kNodeFree = 0x08BB6BFCu;
constexpr u32 kCollect = 0x088B859Cu;
constexpr u32 kDistance = 0x088B6E08u;
constexpr u32 kSameKey = 0x088B5D6Cu;
constexpr u32 kFindInVector = 0x08BB1D9Cu;
constexpr u32 kScore = 0x088B6B48u;
constexpr u32 kTreeInsert = 0x08BB4368u;
constexpr u32 kVectorPush = 0x08BB43C8u;
constexpr u32 kDestroyRange = 0x08BB1B10u;

constexpr u32 kBoxSize = 4u;
constexpr u32 kNodeSize = 0x14u;

// Offsets of the frame slots whose address is passed or whose value the original keeps in memory.
constexpr u32 kFrameBytes = 0xB0u;
constexpr u32 kSlotNode = 0x04u;       // intrusive pointer to the node being placed
constexpr u32 kSlotFirstSize = 0x08u;  // bin size of the first block and of the allocation
constexpr u32 kSlotChunk = 0x0Cu;      // chunk just taken from the heap / header for the pool's new bin
constexpr u32 kSlotBlock = 0x10u;      // heap block just allocated
constexpr u32 kSlotIterator = 0x14u;
constexpr u32 kSlotSize = 0x18u;       // bin size of the later releases, and a chunk
constexpr u32 kSlotResults = 0x1Cu;    // the collected records: {begin, end, capacity}

u32 heap_allocate(Runtime &rt, AllegrexContext &ctx, u32 heap, u32 units, u32 chunk_slot) {
    u32 previous = word(rt, heap + 0x14u);
    u32 start = previous;
    u32 block = word(rt, previous);
    for (;;) {
        u32 size = word(rt, block + 4u);
        if (size >= units) {
            if (size == units) {
                put(rt, previous, word(rt, block));
            } else {
                put(rt, block + 4u, size - units);
                block += (size - units) << 3;
                put(rt, block + 4u, units);
            }
            const u32 used = word(rt, heap + 0x20u);
            const u32 peak = word(rt, heap + 0x24u);
            put(rt, heap + 0x14u, previous);
            const u32 now = units + used;
            if (peak < now) put(rt, heap + 0x24u, now);
            put(rt, heap + 0x20u, now);
            return block + 8u;
        }
        if (block != start) {
            previous = block;
            block = word(rt, block);
            continue;
        }
        // The list wrapped: get more core and put it in the free list.
        u32 grow = word(rt, heap + 0x18u);
        if (grow <= units) grow = units;
        const u32 chunk = call_full(rt, ctx, kHeapMemalign, {0x10u, grow << 3}).v0;
        put(rt, ctx.gpr[29] + chunk_slot, chunk);
        if (chunk == 0u) return 0u;
        u32 step = word(rt, heap + 0x18u);
        const u32 end = word(rt, heap + 4u);
        const u32 capacity = word(rt, heap + 8u);
        step += step >> 1;
        put(rt, heap + 0x18u, step);
        if (end != capacity) {
            u32 slot = end;
            if (slot != 0u) {
                put(rt, slot, word(rt, ctx.gpr[29] + chunk_slot));
                slot = word(rt, heap + 4u);
            }
            put(rt, heap + 4u, slot + 4u);
        } else {
            (void)call_full(rt, ctx, kHeapChunkPush, {heap, end, ctx.gpr[29] + chunk_slot});
        }
        put(rt, heap + 0x1Cu, grow + word(rt, heap + 0x1Cu));
        const u32 header = word(rt, ctx.gpr[29] + chunk_slot);
        put(rt, header + 4u, grow);
        const u32 used_now = grow + word(rt, heap + 0x20u);
        put(rt, heap + 0x20u, used_now);
        if (header + 8u != 0u) {
            u32 at = word(rt, heap + 0x14u);
            for (;;) {
                const u32 next = word(rt, at);
                if (at < header && header < next) break;
                if (at >= next && (at < header || header < next)) break;
                at = next;
            }
            put(rt, heap + 0x20u, used_now - word(rt, header + 4u));
            const u32 length = word(rt, header + 4u);
            const u32 next = word(rt, at);
            if (header + (length << 3) == next) {
                put(rt, header + 4u, length + word(rt, next + 4u));
                put(rt, header, word(rt, next));
            } else {
                put(rt, header, next);
            }
            const u32 before = word(rt, at + 4u);
            if (header == at + (before << 3)) {
                put(rt, at + 4u, before + word(rt, header + 4u));
                put(rt, at, word(rt, header));
            } else {
                put(rt, at, header);
            }
            put(rt, heap + 0x14u, at);
        }
        previous = word(rt, heap + 0x14u);
        if (previous == 0u) return 0u;
        start = previous;
        block = word(rt, previous);
    }
}

// Threads the free list through the `bytes` long chunk in the frame at `chunk_slot` and hands it to the bin.
void build_free_list(Runtime &rt, AllegrexContext &ctx, u32 bin, u32 chunk_slot, u32 bytes, u32 stride) {
    const u32 per_refill = word(rt, bin + 0x14u);
    const u32 total = word(rt, bin + 0x18u);
    const u32 chunk = word(rt, ctx.gpr[29] + chunk_slot);
    put(rt, bin + 0xCu, chunk);
    put(rt, bin + 0x18u, total + per_refill);
    put(rt, bin + 0x14u, per_refill + (per_refill >> 1));
    const u32 count = stride == 0u ? 0xFFFFFFFFu : (bytes - stride) / stride;
    u32 node = word(rt, ctx.gpr[29] + chunk_slot) + stride * count;
    put(rt, node, 0u);
    const u32 first = word(rt, ctx.gpr[29] + chunk_slot);
    if (node == first) return;
    while (node - stride != first) {
        put(rt, node - stride, node);
        node -= stride;
    }
    put(rt, first, node);
}

// Pops the bin's free list (0 when empty) and counts the block.
u32 pop_free(Runtime &rt, u32 bin) {
    const u32 block = word(rt, bin + 0xCu);
    if (block != 0u) put(rt, bin + 0xCu, word(rt, block));
    const u32 used = word(rt, bin + 0x1Cu) + 1u;
    const u32 peak = word(rt, bin + 0x20u);
    put(rt, bin + 0x1Cu, used);
    if (peak < used) put(rt, bin + 0x20u, used);
    return block;
}

// Returns a block of the size stored at `size_slot` to its pool bin.
void pool_free(Runtime &rt, AllegrexContext &ctx, u32 block, u32 size, u32 size_slot) {
    const u32 pool = call_full(rt, ctx, kPool, {}).v0;
    put(rt, ctx.gpr[29] + size_slot, size);
    u32 bin = word(rt, pool + 0x34u);
    if (bin == 0u || word(rt, bin + 0x10u) != size) {
        const u32 found = call_full(rt, ctx, kLowerBound, {word(rt, pool + 0x24u), word(rt, pool + 0x28u),
                                                           ctx.gpr[29] + size_slot, kCompare}).v0;
        bin = word(rt, found);
        put(rt, pool + 0x34u, bin);
    }
    if (block != 0u) {
        const u32 used = word(rt, bin + 0x1Cu) - 1u;
        const u32 head = word(rt, bin + 0xCu);
        put(rt, bin + 0x1Cu, used);
        put(rt, block, head);
        put(rt, bin + 0xCu, block);
    }
}

void destroy(Runtime &rt, AllegrexContext &ctx, u32 object, u32 size_slot) {
    const u32 box = word(rt, object + 0xCu);
    pool_free(rt, ctx, box, kBoxSize, size_slot);
    put(rt, object + 0xCu, 0u);
    (void)call_full(rt, ctx, kDestroyNext, {object});
    pool_free(rt, ctx, object, kNodeSize, size_slot);
}

void release(Runtime &rt, AllegrexContext &ctx, u32 object, u32 size_slot) {
    if (object == 0u) return;
    const u32 count = word(rt, object + 0x10u) - 1u;
    put(rt, object + 0x10u, count);
    if (count == 0u) destroy(rt, ctx, object, size_slot);
}

void retain(Runtime &rt, u32 object) {
    if (object != 0u) put(rt, object + 0x10u, word(rt, object + 0x10u) + 1u);
}

// Refills an empty bin of node-sized blocks from the heap and pops one.
u32 refill_cached_bin(Runtime &rt, AllegrexContext &ctx, u32 bin) {
    const u32 bytes = word(rt, bin + 0x14u) * kNodeSize;
    const u32 heap = call_full(rt, ctx, kHeap, {}).v0;
    const u32 block = heap_allocate(rt, ctx, heap, ((bytes + 7u) >> 3) + 1u, kSlotChunk);
    put(rt, ctx.gpr[29] + kSlotBlock, block);
    if (block != 0u) {
        const u32 end = word(rt, bin + 4u);
        if (end != word(rt, bin + 8u)) {
            u32 slot = end;
            if (slot != 0u) {
                put(rt, slot, block);
                slot = word(rt, bin + 4u);
            }
            put(rt, bin + 4u, slot + 4u);
        } else {
            (void)call_full(rt, ctx, kBinChunkPush, {bin, end, ctx.gpr[29] + kSlotBlock});
        }
        build_free_list(rt, ctx, bin, kSlotBlock, bytes, kNodeSize);
    }
    return pop_free(rt, bin);
}

// The same for a bin that had to be looked up: the block size comes from the bin and 0x08BB6964 provides the chunk.
u32 refill_found_bin(Runtime &rt, AllegrexContext &ctx, u32 bin) {
    const u32 stride = ((word(rt, bin + 0x10u) - 1u) & ~3u) + 4u;
    const u32 bytes = stride * word(rt, bin + 0x14u);
    const u32 chunk = call_full(rt, ctx, kLargeAlloc, {bytes}).v0;
    put(rt, ctx.gpr[29] + kSlotSize, chunk);
    if (chunk != 0u) {
        const u32 end = word(rt, bin + 4u);
        if (end != word(rt, bin + 8u)) {
            u32 slot = end;
            if (slot != 0u) {
                put(rt, slot, chunk);
                slot = word(rt, bin + 4u);
            }
            put(rt, bin + 4u, slot + 4u);
        } else {
            (void)call_full(rt, ctx, kBinChunkPush, {bin, end, ctx.gpr[29] + kSlotSize});
        }
        build_free_list(rt, ctx, bin, kSlotSize, bytes, stride);
    }
    return pop_free(rt, bin);
}

// A header for a new bin of the pool, from the pool's own slab (the pool is itself laid out as a bin of headers).
u32 new_bin_header(Runtime &rt, AllegrexContext &ctx, u32 pool) {
    if (word(rt, pool + 0xCu) == 0u) {
        const u32 stride = ((word(rt, pool + 0x10u) - 1u) & ~3u) + 4u;
        const u32 bytes = stride * word(rt, pool + 0x14u);
        const u32 heap = call_full(rt, ctx, kHeap, {}).v0;
        const u32 block = heap_allocate(rt, ctx, heap, ((bytes + 7u) >> 3) + 1u, kSlotSize);
        put(rt, ctx.gpr[29] + kSlotBlock, block);
        if (block != 0u) {
            const u32 end = word(rt, pool + 4u);
            if (end != word(rt, pool + 8u)) {
                u32 slot = end;
                if (slot != 0u) {
                    put(rt, slot, block);
                    slot = word(rt, pool + 4u);
                }
                put(rt, pool + 4u, slot + 4u);
            } else {
                (void)call_full(rt, ctx, kBinChunkPush, {pool, end, ctx.gpr[29] + kSlotBlock});
            }
            build_free_list(rt, ctx, pool, kSlotBlock, bytes, stride);
        }
    }
    return pop_free(rt, pool);
}

// Takes one node-sized block from the pool, creating the bin when there is none yet.
u32 allocate_node(Runtime &rt, AllegrexContext &ctx) {
    const u32 pool = call_full(rt, ctx, kPool, {}).v0;
    put(rt, ctx.gpr[29] + kSlotFirstSize, kNodeSize);
    u32 bin = word(rt, pool + 0x30u);
    if (bin != 0u && word(rt, bin + 0x10u) == kNodeSize) {
        if (word(rt, bin + 0xCu) != 0u) return pop_free(rt, bin);
        return refill_cached_bin(rt, ctx, bin);
    }
    const u32 position = call_full(rt, ctx, kLowerBound, {word(rt, pool + 0x24u), word(rt, pool + 0x28u),
                                                          ctx.gpr[29] + kSlotFirstSize, kCompare}).v0;
    const u32 end = word(rt, pool + 0x28u);
    bool found = false;
    if (position != end) {
        bin = word(rt, position);
        found = word(rt, bin + 0x10u) == word(rt, ctx.gpr[29] + kSlotFirstSize);
    }
    if (found) {
        put(rt, pool + 0x30u, bin);
    } else {
        const u32 header = new_bin_header(rt, ctx, pool);
        put(rt, ctx.gpr[29] + kSlotChunk, header);
        if (header == 0u) {
            return 0u;  // the original goes on to write through the null node
        }
        const u32 per_refill = word(rt, pool + 0x38u);
        const u32 size = word(rt, ctx.gpr[29] + kSlotFirstSize);
        put(rt, header + 0x20u, 0u);
        put(rt, header + 0x14u, per_refill);
        put(rt, header + 0x10u, size);
        for (u32 offset = 0u; offset <= 0xCu; offset += 4u) put(rt, header + offset, 0u);
        put(rt, header + 0x18u, 0u);
        put(rt, header + 0x1Cu, 0u);
        const u32 bins = pool + 0x24u;
        const u32 inserted = call_full(rt, ctx, kPoolInsertBin, {bins, position, ctx.gpr[29] + kSlotChunk}).v0;
        const u32 first_bin = word(rt, word(rt, bins));
        put(rt, pool + 0x34u, first_bin);
        bin = word(rt, inserted);
        put(rt, pool + 0x30u, bin);
    }
    if (word(rt, bin + 0xCu) != 0u) return pop_free(rt, bin);
    return refill_found_bin(rt, ctx, bin);
}

void func_08BB6D50(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, kFrameBytes);
    const u32 header = table + 4u;
    const u32 extra = table + 0x34u;
    const u32 current_slot = table + 0x28u;
    const u32 vector = table + 0x18u;

    {
        const u32 leftmost = word(rt, table + 0xCu);
        put(rt, frame.at(kSlotNode), leftmost);
        const u32 removed = call_full(rt, ctx, kTreeErase, {leftmost, header}).v0;
        release(rt, ctx, word(rt, removed + 0x10u), kSlotFirstSize);
        (void)call_full(rt, ctx, kNodeFree, {removed});
        put(rt, table + 0x14u, word(rt, table + 0x14u) - 1u);
    }

    {
        const u32 object = word(rt, source);
        put(rt, frame.at(kSlotResults), 0u);
        const u32 parent = word(rt, object);
        put(rt, frame.at(kSlotResults + 4u), 0u);
        put(rt, frame.at(kSlotResults + 8u), 0u);
        const u32 parent_key = parent != 0u ? word(rt, parent + 0xCu) : 0u;
        const u32 current_key = word(rt, word(rt, current_slot) + 0xCu);
        (void)call_full(rt, ctx, kCollect,
                        {word(rt, object + 0xCu), parent_key, current_key, extra, frame.at(kSlotResults)});
    }

    const u32 results_end = word(rt, frame.at(kSlotResults + 4u));
    for (u32 record = word(rt, frame.at(kSlotResults)); record != results_end; record += 4u) {
        const u32 object = word(rt, word(rt, source));
        const u32 box = word(rt, record);
        float score = float_at(rt, object + 4u);
        score += call_full(rt, ctx, kDistance, {word(rt, object + 0xCu), box, extra}).f0;

        // Look for a tree node with the same key.
        u32 iterator = header;
        u32 key_box = 0u;
        const u32 first = word(rt, table + 0xCu);
        key_box = word(rt, record);
        if (first != header) {
            for (u32 node = first;;) {
                iterator = node;
                const u32 value = word(rt, node + 0x10u);
                if (call_full(rt, ctx, kSameKey, {word(rt, value + 0xCu), key_box}).v0 != 0u) {
                    key_box = word(rt, record);
                    break;
                }
                node = call_full(rt, ctx, kTreeNext, {node}).v0;
                iterator = node;
                if (node == header) {
                    key_box = word(rt, record);
                    break;
                }
            }
        }

        bool drop = false;
        u32 position = 0u;
        if (iterator != header) drop = float_at(rt, word(rt, iterator + 0x10u) + 4u) <= score;
        if (!drop) {
            position = call_full(rt, ctx, kFindInVector, {word(rt, vector), word(rt, vector + 4u), key_box}).v0;
            if (word(rt, vector + 4u) != position && float_at(rt, word(rt, position) + 4u) <= score) {
                key_box = word(rt, record);
                drop = true;
            }
        }

        if (drop) {
            pool_free(rt, ctx, key_box, kBoxSize, kSlotFirstSize);
            put(rt, record, 0u);
            continue;
        }

        const u32 value_box = word(rt, record);
        const u32 node = allocate_node(rt, ctx);
        put(rt, node + 0x10u, 0u);
        put(rt, node + 0xCu, value_box);
        put(rt, node, 0u);
        put(rt, node + 4u, 0u);
        put(rt, node + 8u, 0u);
        put(rt, frame.at(kSlotNode), node);
        put(rt, node + 0x10u, word(rt, node + 0x10u) + 1u);
        put(rt, record, 0u);

        // node->next = *source.
        {
            const u32 incoming = word(rt, source);
            retain(rt, incoming);
            const u32 target = word(rt, frame.at(kSlotNode));
            const u32 old = word(rt, target);
            put(rt, target, incoming);
            release(rt, ctx, old, kSlotSize);
        }

        {
            const u32 placed = word(rt, frame.at(kSlotNode));
            put_float(rt, placed + 4u, score);
            const float extra_score =
                call_full(rt, ctx, kScore, {word(rt, placed + 0xCu), word(rt, word(rt, current_slot) + 0xCu), extra}).f0;
            put_float(rt, placed + 8u, score + extra_score);
        }

        // Replace the matching vector element by the last one and drop the last slot.
        if (word(rt, vector + 4u) != position) {
            const u32 last = word(rt, word(rt, vector + 4u) - 4u);
            retain(rt, last);
            const u32 old = word(rt, position);
            put(rt, position, last);
            release(rt, ctx, old, kSlotSize);
            const u32 end = word(rt, vector + 4u);
            put(rt, vector + 4u, end - 4u);
            release(rt, ctx, word(rt, end - 4u), kSlotSize);
        }

        // Remove the matched tree node.
        if (iterator != header) {
            const u32 value = word(rt, iterator + 0x10u);
            if (value != 0u && word(rt, value + 0x10u) == 0u) destroy(rt, ctx, value, kSlotSize);
            put(rt, frame.at(kSlotIterator), iterator);
            const u32 removed = call_full(rt, ctx, kTreeErase, {iterator, header}).v0;
            release(rt, ctx, word(rt, removed + 0x10u), kSlotSize);
            (void)call_full(rt, ctx, kNodeFree, {removed});
            put(rt, table + 0x14u, word(rt, table + 0x14u) - 1u);
        }

        (void)call_full(rt, ctx, kTreeInsert, {table, frame.at(kSlotNode)});
        release(rt, ctx, word(rt, frame.at(kSlotNode)), kSlotSize);
    }

    // vector.push_back(*source)
    const u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    if (end != capacity) {
        ctx.gpr[2] = capacity;
        ctx.gpr[3] = vector;
        u32 slot = end;
        if (slot != 0u) {
            const u32 object = word(rt, source);
            put(rt, slot, object);
            if (object != 0u) {
                retain(rt, object);
                ctx.gpr[2] = vector;
                ctx.gpr[3] = object;
            }
            slot = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, slot + 4u);
    } else {
        (void)call_full(rt, ctx, kVectorPush, {vector, end, source});
    }
    (void)call_full(rt, ctx, kDestroyRange,
                    {word(rt, frame.at(kSlotResults)), word(rt, frame.at(kSlotResults + 4u)), frame.at(0u)});
    const u32 results = word(rt, frame.at(kSlotResults));
    if (results != 0u) (void)call_full(rt, ctx, kNodeFree, {results});
}

}  // namespace
}  // namespace walls_e7
}  // namespace gt::game

GT_DECOMP(0x08BB6D50u, gt::game::walls_e7::func_08BB6D50, gt::ReturnKind::Word);
