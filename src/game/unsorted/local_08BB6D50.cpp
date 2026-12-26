// Functions that share the helpers of this file.
#include "gt/functions/088B.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kFrameBytes = 0xB0u;
constexpr u32 kSlotNode = 0x04u;
constexpr u32 kSlotFirstSize = 0x08u;
constexpr u32 kSlotResults = 0x1Cu;
constexpr u32 kBoxSize = 4u;
constexpr u32 kSlotSize = 0x18u;
constexpr u32 kSlotIterator = 0x14u;
constexpr u32 kNodeSize = 0x14u;
constexpr u32 kSlotChunk = 0x0Cu;
constexpr u32 kSlotBlock = 0x10u;

u32 pop_free(Game &game, u32 bin) {
    const u32 block = word(game, bin + 0xCu);
    if (block != 0u) put(game, bin + 0xCu, word(game, block));
    const u32 used = word(game, bin + 0x1Cu) + 1u;
    const u32 peak = word(game, bin + 0x20u);
    put(game, bin + 0x1Cu, used);
    if (peak < used) put(game, bin + 0x20u, used);
    return block;
}

void build_free_list(Game &game, Frame &frame, u32 bin, u32 chunk_slot, u32 bytes, u32 stride) {
    const u32 per_refill = word(game, bin + 0x14u);
    const u32 total = word(game, bin + 0x18u);
    const u32 chunk = word(game, frame.at(chunk_slot));
    put(game, bin + 0xCu, chunk);
    put(game, bin + 0x18u, total + per_refill);
    put(game, bin + 0x14u, per_refill + (per_refill >> 1));
    const u32 count = stride == 0u ? 0xFFFFFFFFu : (bytes - stride) / stride;
    u32 node = word(game, frame.at(chunk_slot)) + stride * count;
    put(game, node, 0u);
    const u32 first = word(game, frame.at(chunk_slot));
    if (node == first) return;
    while (node - stride != first) {
        put(game, node - stride, node);
        node -= stride;
    }
    put(game, first, node);
}

u32 heap_allocate(Game &game, Frame &frame, u32 heap, u32 units, u32 chunk_slot) {
    u32 previous = word(game, heap + 0x14u);
    u32 start = previous;
    u32 block = word(game, previous);
    for (;;) {
        const u32 size = word(game, block + 4u);
        if (size >= units) {
            u32 allocated;
            if (size == units) {
                put(game, previous, word(game, block));
                allocated = block;
            } else {
                const u32 remaining = size - units;
                put(game, block + 4u, remaining);
                allocated = block + remaining * 8u;
                put(game, allocated + 4u, units);
            }
            put(game, heap + 0x14u, previous);
            const u32 used = units + word(game, heap + 0x20u);
            if (word(game, heap + 0x24u) < used) {
                put(game, heap + 0x20u, used);
                put(game, heap + 0x24u, used);
            }
            return allocated + 8u;
        }
        if (block != start) {
            previous = block;
            block = word(game, block);
            continue;
        }
        const u32 max_units = word(game, heap + 0x18u);
        const u32 chunk_units = units < max_units ? units : max_units;
        if (chunk_slot == kSlotSize) put(game, frame.at(0x60), units);
        const u32 chunk_result = func_08B2B4D8(game, 0x10u, chunk_units * 8u);
        put(game, frame.at(chunk_slot), chunk_result);
        if (chunk_result == 0u) return 0u;
        if (chunk_slot == kSlotSize) units = word(game, frame.at(0x60));
        const u32 growth = word(game, heap + 0x18u);
        put(game, heap + 0x18u, growth + (growth >> 1u));
        const u32 end = word(game, heap + 4u);
        const u32 capacity = word(game, heap + 8u);
        if (end != capacity) {
            const u32 chunk = word(game, frame.at(chunk_slot));
            if (end != 0u) put(game, end, chunk);
            put(game, heap + 4u, end + 4u);
        } else {
            if (chunk_slot == kSlotSize) put(game, frame.at(0x60), units);
            func_08BB13D4(game, heap, end, frame.at(chunk_slot));
            if (chunk_slot == kSlotSize) units = word(game, frame.at(0x60));
        }
        const u32 chunk = word(game, frame.at(chunk_slot));
        put(game, heap + 0x1Cu, word(game, heap + 0x1Cu) + chunk_units);
        put(game, chunk + 4u, chunk_units);
        put(game, heap + 0x20u, word(game, heap + 0x20u) + chunk_units);
        if (chunk + 8u != 0u) {
            u32 cursor = word(game, heap + 0x14u);
            u32 predecessor = cursor;
            for (;;) {
                const u32 next = word(game, cursor);
                if (cursor < next) {
                    if (cursor < chunk && chunk < next) {
                        predecessor = cursor;
                        break;
                    }
                } else if (cursor < chunk || chunk < next) {
                    predecessor = cursor;
                    break;
                }
                cursor = next;
            }
            put(game, heap + 0x20u, word(game, heap + 0x20u) - chunk_units);
            const u32 next = word(game, predecessor);
            if (chunk + chunk_units * 8u == next) {
                put(game, chunk + 4u, chunk_units + word(game, next + 4u));
                put(game, chunk, word(game, next));
            } else {
                put(game, chunk, next);
            }
            const u32 pred_size = word(game, predecessor + 4u);
            if (predecessor + pred_size * 8u == chunk) {
                put(game, predecessor + 4u, pred_size + word(game, chunk + 4u));
                put(game, predecessor, word(game, chunk));
            } else {
                put(game, predecessor, chunk);
            }
            put(game, heap + 0x14u, predecessor);
        }
        const u32 cursor = word(game, heap + 0x14u);
        if (cursor == 0u) return 0u;
        previous = cursor;
        start = cursor;
        block = word(game, cursor);
    }
}

u32 refill_cached_bin(Game &game, Frame &frame, u32 bin) {
    const u32 bytes = word(game, bin + 0x14u) * kNodeSize;
    put(game, frame.at(0x44), bytes);
    const u32 heap = func_08BB1544(game);
    const u32 heap_bytes = word(game, frame.at(0x44));
    const u32 block = heap_allocate(game, frame, heap, ((heap_bytes + 7u) >> 3) + 1u, kSlotChunk);
    put(game, frame.at(kSlotBlock), block);
    if (block != 0u) {
        const u32 end = word(game, bin + 4u);
        if (end != word(game, bin + 8u)) {
            u32 slot = end;
            if (slot != 0u) {
                put(game, slot, block);
                slot = word(game, bin + 4u);
            }
            put(game, bin + 4u, slot + 4u);
        } else {
            func_08BB3B64(game, bin, end, frame.at(kSlotBlock));
        }
        build_free_list(game, frame, bin, kSlotBlock, word(game, frame.at(0x44)), kNodeSize);
    }
    return pop_free(game, bin);
}

u32 new_bin_header(Game &game, Frame &frame, u32 pool) {
    if (word(game, pool + 0xCu) == 0u) {
        const u32 stride = ((word(game, pool + 0x10u) - 1u) & ~3u) + 4u;
        const u32 bytes = stride * word(game, pool + 0x14u);
        put(game, frame.at(0x3C), stride);
        put(game, frame.at(0x38), bytes);
        const u32 heap = func_08BB1544(game);
        const u32 heap_bytes = word(game, frame.at(0x38));
        const u32 block = heap_allocate(game, frame, heap, ((heap_bytes + 7u) >> 3) + 1u, kSlotSize);
        put(game, frame.at(kSlotBlock), block);
        if (block != 0u) {
            const u32 end = word(game, pool + 4u);
            if (end != word(game, pool + 8u)) {
                u32 slot = end;
                if (slot != 0u) {
                    put(game, slot, block);
                    slot = word(game, pool + 4u);
                }
                put(game, pool + 4u, slot + 4u);
            } else {
                func_08BB3B64(game, pool, end, frame.at(kSlotBlock));
            }
            build_free_list(game, frame, pool, kSlotBlock, word(game, frame.at(0x38)),
                            word(game, frame.at(0x3C)));
        }
    }
    return pop_free(game, pool);
}

u32 refill_found_bin(Game &game, Frame &frame, u32 bin) {
    const u32 stride = ((word(game, bin + 0x10u) - 1u) & ~3u) + 4u;
    const u32 bytes = stride * word(game, bin + 0x14u);
    const u32 chunk = func_08BB6964(game, bytes);
    put(game, frame.at(kSlotSize), chunk);
    if (chunk != 0u) {
        const u32 end = word(game, bin + 4u);
        if (end != word(game, bin + 8u)) {
            u32 slot = end;
            if (slot != 0u) {
                put(game, slot, chunk);
                slot = word(game, bin + 4u);
            }
            put(game, bin + 4u, slot + 4u);
        } else {
            func_08BB3B64(game, bin, end, frame.at(kSlotSize));
        }
        build_free_list(game, frame, bin, kSlotSize, bytes, stride);
    }
    return pop_free(game, bin);
}

void pool_free(Game &game, Frame &frame, u32 block, u32 size, u32 size_slot) {
    const u32 pool = func_08BB1F48(game);
    put(game, frame.at(size_slot), size);
    u32 bin = word(game, pool + 0x34u);
    if (bin == 0u || word(game, bin + 0x10u) != size) {
        const u32 found = func_08BB1D0C(game, word(game, pool + 0x24u), word(game, pool + 0x28u),
                                        frame.at(size_slot), 0x08BB1B40u);
        bin = word(game, found);
        put(game, pool + 0x34u, bin);
    }
    if (block != 0u) {
        const u32 used = word(game, bin + 0x1Cu) - 1u;
        const u32 head = word(game, bin + 0xCu);
        put(game, bin + 0x1Cu, used);
        put(game, block, head);
        put(game, bin + 0xCu, block);
    }
}

void retain(Game &game, u32 object) {
    if (object != 0u) put(game, object + 0x10u, word(game, object + 0x10u) + 1u);
}

void destroy(Game &game, Frame &frame, u32 object, u32 size_slot) {
    const u32 box = word(game, object + 0xCu);
    pool_free(game, frame, box, kBoxSize, size_slot);
    put(game, object + 0xCu, 0u);
    func_08BB1FF0(game, object);
    pool_free(game, frame, object, kNodeSize, size_slot);
}

u32 allocate_node(Game &game, Frame &frame) {
    const u32 pool = func_08BB1F48(game);
    put(game, frame.at(kSlotFirstSize), kNodeSize);
    u32 bin = word(game, pool + 0x30u);
    if (bin != 0u && word(game, bin + 0x10u) == kNodeSize) {
        if (word(game, bin + 0xCu) != 0u) return pop_free(game, bin);
        return refill_cached_bin(game, frame, bin);
    }
    const u32 position = func_08BB1D0C(game, word(game, pool + 0x24u), word(game, pool + 0x28u),
                                        frame.at(kSlotFirstSize), 0x08BB1B40u);
    const u32 end = word(game, pool + 0x28u);
    bool found = false;
    if (position != end) {
        bin = word(game, position);
        found = word(game, bin + 0x10u) == word(game, frame.at(kSlotFirstSize));
    }
    if (found) {
        put(game, pool + 0x30u, bin);
    } else {
        const u32 header = new_bin_header(game, frame, pool);
        put(game, frame.at(kSlotChunk), header);
        if (header == 0u) return 0u;
        const u32 per_refill = word(game, pool + 0x38u);
        const u32 size = word(game, frame.at(kSlotFirstSize));
        put(game, header + 0x20u, 0u);
        put(game, header + 0x14u, per_refill);
        put(game, header + 0x10u, size);
        for (u32 offset = 0u; offset <= 0xCu; offset += 4u) put(game, header + offset, 0u);
        put(game, header + 0x18u, 0u);
        put(game, header + 0x1Cu, 0u);
        const u32 bins = pool + 0x24u;
        const u32 inserted = func_08BB3AE4(game, bins, position, frame.at(kSlotChunk));
        const u32 first_bin = word(game, word(game, bins));
        put(game, pool + 0x34u, first_bin);
        bin = word(game, inserted);
        put(game, pool + 0x30u, bin);
    }
    if (word(game, bin + 0xCu) != 0u) return pop_free(game, bin);
    return refill_found_bin(game, frame, bin);
}

void release(Game &game, Frame &frame, u32 object, u32 size_slot) {
    if (object == 0u) return;
    const u32 count = word(game, object + 0x10u) - 1u;
    put(game, object + 0x10u, count);
    if (count == 0u) destroy(game, frame, object, size_slot);
}

} // namespace

// Collects and scores candidate boxes for the table's source object, updating the tree and result vector.
GT_FUNCTION(0x08BB6D50u, func_08BB6D50, Void, (Game &game, u32 table, u32 source)) {
    Frame frame(game, kFrameBytes);
    put(game, frame.at(0x54), source);
    const u32 header = table + 4u;
    const u32 extra = table + 0x34u;
    const u32 current_slot = table + 0x28u;
    const u32 vector = table + 0x18u;

    {
        const u32 leftmost = word(game, table + 0xCu);
        put(game, frame.at(kSlotNode), leftmost);
        const u32 removed = func_08B5F444(game, leftmost, header);
        release(game, frame, word(game, removed + 0x10u), kSlotFirstSize);
        func_08BB6BFC(game, removed);
        put(game, table + 0x14u, word(game, table + 0x14u) - 1u);
    }

    {
        const u32 object = word(game, word(game, frame.at(0x54)));
        put(game, frame.at(kSlotResults), 0u);
        const u32 parent = word(game, object);
        put(game, frame.at(kSlotResults + 4u), 0u);
        put(game, frame.at(kSlotResults + 8u), 0u);
        const u32 parent_key = parent != 0u ? word(game, parent + 0xCu) : 0u;
        const u32 current_key = word(game, word(game, current_slot) + 0xCu);
        put(game, frame.at(0x4C), extra);
        func_088B859C(game, word(game, object + 0xCu), parent_key, current_key, extra,
                       frame.at(kSlotResults));
    }

    const u32 results_end = word(game, frame.at(kSlotResults + 4u));
    put(game, frame.at(0x30), results_end);
    put(game, frame.at(0x50), current_slot);
    put(game, frame.at(0x58), vector);
    for (u32 record = word(game, frame.at(kSlotResults)); record != word(game, frame.at(0x30));
         record += 4u) {
        const u32 object = word(game, word(game, frame.at(0x54)));
        const u32 box = word(game, record);
        float score = float_at(game, object + 4u);
        score += func_088B6E08(game, word(game, object + 0xCu), box, word(game, frame.at(0x4C)));

        u32 iterator = header;
        u32 key_box = 0u;
        const u32 first = word(game, table + 0xCu);
        key_box = word(game, record);
        if (first != header) {
            for (u32 node = first;;) {
                iterator = node;
                const u32 value = word(game, node + 0x10u);
                if (func_088B5D6C(game, word(game, value + 0xCu), key_box) != 0u) {
                    key_box = word(game, record);
                    break;
                }
                node = func_08B5F16C(game, node);
                iterator = node;
                if (node == header) {
                    key_box = word(game, record);
                    break;
                }
            }
        }

        bool drop = false;
        u32 position = 0u;
        if (iterator != header) drop = float_at(game, word(game, iterator + 0x10u) + 4u) <= score;
        if (!drop) {
            position = func_08BB1D9C(game, word(game, vector), word(game, vector + 4u), key_box);
            put(game, frame.at(0x48), vector + 4u);
            if (word(game, vector + 4u) != position && float_at(game, word(game, position) + 4u) <= score) {
                key_box = word(game, record);
                drop = true;
            }
        }

        if (drop) {
            pool_free(game, frame, key_box, kBoxSize, kSlotFirstSize);
            put(game, record, 0u);
            continue;
        }

        put(game, frame.at(0x34), word(game, record));
        const u32 node = allocate_node(game, frame);
        put(game, node + 0x10u, 0u);
        put(game, node + 0xCu, word(game, frame.at(0x34)));
        put(game, node, 0u);
        put(game, node + 4u, 0u);
        put(game, node + 8u, 0u);
        put(game, frame.at(kSlotNode), node);
        put(game, node + 0x10u, word(game, node + 0x10u) + 1u);
        put(game, record, 0u);

        {
            const u32 incoming = word(game, word(game, frame.at(0x54)));
            retain(game, incoming);
            const u32 target = word(game, frame.at(kSlotNode));
            const u32 old = word(game, target);
            put(game, target, incoming);
            release(game, frame, old, kSlotSize);
        }

        {
            const u32 placed = word(game, frame.at(kSlotNode));
            const u32 extra_now = word(game, frame.at(0x4C));
            put_float(game, placed + 4u, score);
            const u32 slot_now = word(game, frame.at(0x50));
            const float extra_score =
                func_088B6B48(game, word(game, placed + 0xCu), word(game, word(game, slot_now) + 0xCu), extra_now);
            put_float(game, placed + 8u, score + extra_score);
        }

        const u32 end_slot = word(game, frame.at(0x48));
        const u32 vector_end = word(game, end_slot);
        if (vector_end != position) {
            const u32 last = word(game, vector_end - 4u);
            retain(game, last);
            const u32 old = word(game, position);
            put(game, position, last);
            release(game, frame, old, kSlotSize);
            const u32 end_slot_after = word(game, frame.at(0x48));
            const u32 end = word(game, end_slot_after);
            put(game, end_slot_after, end - 4u);
            release(game, frame, word(game, end - 4u), kSlotSize);
        }

        if (iterator != header) {
            const u32 value = word(game, iterator + 0x10u);
            if (value != 0u && word(game, value + 0x10u) == 0u) destroy(game, frame, value, kSlotSize);
            put(game, frame.at(kSlotIterator), iterator);
            const u32 removed = func_08B5F444(game, iterator, header);
            release(game, frame, word(game, removed + 0x10u), kSlotSize);
            func_08BB6BFC(game, removed);
            put(game, table + 0x14u, word(game, table + 0x14u) - 1u);
        }

        func_08BB4368(game, table, frame.at(kSlotNode));
        release(game, frame, word(game, frame.at(kSlotNode)), kSlotSize);
    }

    const u32 vector_now = word(game, frame.at(0x58));
    const u32 end = word(game, vector_now + 4u);
    const u32 capacity = word(game, vector_now + 8u);
    if (end != capacity) {
        u32 slot = end;
        if (slot != 0u) {
            const u32 object = word(game, word(game, frame.at(0x54)));
            put(game, slot, object);
            if (object != 0u) retain(game, object);
            slot = word(game, vector_now + 4u);
        }
        put(game, vector_now + 4u, slot + 4u);
    } else {
        func_08BB43C8(game, vector_now, end, word(game, frame.at(0x54)));
    }
    func_08BB1B10(game, word(game, frame.at(kSlotResults)), word(game, frame.at(kSlotResults + 4u)));
    const u32 results = word(game, frame.at(kSlotResults));
    if (results != 0u) func_08BB6BFC(game, results);
}

} // namespace gt::game
