// Functions that share the helpers of this file.
#include "gt/types/08A4.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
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
        const u32 chunk_result = allocate_aligned_with_retry(game, 0x10u, chunk_units * 8u);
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
            insert_word_with_malloc_growth(game, heap, end, frame.at(chunk_slot));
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
    const u32 heap = get_heap_state(game);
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
            insert_word_into_pool_vector(game, bin, end, frame.at(kSlotBlock));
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
        const u32 heap = get_heap_state(game);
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
                insert_word_into_pool_vector(game, pool, end, frame.at(kSlotBlock));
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
    const u32 chunk = allocate_pool_block(game, bytes);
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
            insert_word_into_pool_vector(game, bin, end, frame.at(kSlotSize));
        }
        build_free_list(game, frame, bin, kSlotSize, bytes, stride);
    }
    return pop_free(game, bin);
}

void pool_free(Game &game, Frame &frame, u32 block, u32 size, u32 size_slot) {
    const u32 pool = get_size_class_pools(game);
    put(game, frame.at(size_slot), size);
    u32 bin = word(game, pool + 0x34u);
    if (bin == 0u || word(game, bin + 0x10u) != size) {
        const u32 found = find_upper_bound(game, word(game, pool + 0x24u), word(game, pool + 0x28u),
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
    release_node_chain(game, object);
    pool_free(game, frame, object, kNodeSize, size_slot);
}

u32 allocate_node(Game &game, Frame &frame) {
    const u32 pool = get_size_class_pools(game);
    put(game, frame.at(kSlotFirstSize), kNodeSize);
    u32 bin = word(game, pool + 0x30u);
    if (bin != 0u && word(game, bin + 0x10u) == kNodeSize) {
        if (word(game, bin + 0xCu) != 0u) return pop_free(game, bin);
        return refill_cached_bin(game, frame, bin);
    }
    const u32 position = find_upper_bound(game, word(game, pool + 0x24u), word(game, pool + 0x28u),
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
        const u32 inserted = insert_word_returning_slot(game, bins, position, frame.at(kSlotChunk));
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
GT_FUNCTION(0x08BB6D50u, expand_best_path_node, Void, (Game &game, Ptr<Object_08BB404C> table, u32 source)) {
    Frame frame(game, kFrameBytes);
    put(game, frame.at(0x54), source);
    const Ptr<Object_08B5F174> header = address_of(table->header);
    const Ptr<Object_088B5DA4> extra = address_of(table->f34);
    const Ptr<Object_08BB6D50_current_slot> current_slot = address_of(table->current_slot);
    const Ptr<Object_08BB6D50_vector> vector = table + 0x18u;

    {
        const Ptr<Object_08B5F174> leftmost = table->header.leftmost.leftmost;
        put(game, frame.at(kSlotNode), leftmost);
        const Ptr<Object_08BB6D50_removed> removed = unlink_tree_node_and_rebalance(game, leftmost, header);
        release(game, frame, removed->f10, kSlotFirstSize);
        free_heap_block_2(game, removed);
        table->header.entry.f0 -= 1u;
    }

    {
        const Ptr<Object_08BB6D50_object> object = word(game, word(game, frame.at(0x54)));
        put(game, frame.at(kSlotResults), 0u);
        const Ptr<Object_08BB6D50_parent> parent = object->f0;
        put(game, frame.at(kSlotResults + 4u), 0u);
        put(game, frame.at(kSlotResults + 8u), 0u);
        const u32 parent_key = parent != 0u ? u32(parent->fC) : 0u;
        const Ptr<Object_088B859C_2> current_key = current_slot->f0->fC;
        put(game, frame.at(0x4C), extra);
        collect_next_path_nodes(game, object->fC, parent_key, current_key, extra, frame.at(kSlotResults));
    }

    const u32 results_end = word(game, frame.at(kSlotResults + 4u));
    put(game, frame.at(0x30), results_end);
    put(game, frame.at(0x50), current_slot);
    put(game, frame.at(0x58), vector);
    for (Ptr<u32> record = word(game, frame.at(kSlotResults)); record != word(game, frame.at(0x30));
         ++record) {
        const Ptr<Object_08BB6D50_object_v2> object = word(game, word(game, frame.at(0x54)));
        const Ptr<Object_088B6E08_1> box = *record;
        float score = object->f4;
        score += compute_path_step_cost(game, object->fC, box, word(game, frame.at(0x4C)));

        Ptr<Object_08B5F174> iterator = header;
        u32 key_box = 0u;
        const Ptr<Object_08B5F174> first = table->header.leftmost.leftmost;
        key_box = *record;
        if (first != header) {
            for (Ptr<Object_08B5F174> node = first;;) {
                iterator = node;
                const Ptr<Object_08A4FC60> value = node->entry.f0;
                if (func_088B5D6C(game, value->fC, key_box) != 0u) {
                    key_box = *record;
                    break;
                }
                node = func_08B5F16C(game, node);
                iterator = node;
                if (node == header) {
                    key_box = *record;
                    break;
                }
            }
        }

        bool drop = false;
        Ptr<Object_08BB1D9C_result> position = 0u;
        if (iterator != header) drop = float_at(game, iterator->entry.f0 + 4u) <= score;
        if (!drop) {
            position = find_path_node_by_key(game, vector->begin, vector->f4, key_box);
            put(game, frame.at(0x48), vector + 4u);
            if (vector->f4 != position && position->item->f4 <= score) {
                key_box = *record;
                drop = true;
            }
        }

        if (drop) {
            pool_free(game, frame, key_box, kBoxSize, kSlotFirstSize);
            *record = 0u;
            continue;
        }

        put(game, frame.at(0x34), *record);
        const Ptr<Object_08BB6D50_node> node = allocate_node(game, frame);
        node->f10 = 0u;
        node->fC = word(game, frame.at(0x34));
        node->f0 = 0u;
        node->f4 = 0u;
        node->f8 = 0u;
        put(game, frame.at(kSlotNode), node);
        node->f10 += 1u;
        *record = 0u;

        {
            const Ptr<Object_08BB43C8_item> incoming = word(game, word(game, frame.at(0x54)));
            retain(game, incoming);
            const Ptr<Object_08BB6D50_target> target = word(game, frame.at(kSlotNode));
            const Ptr<Object_08BB43C8_item> old = target->item;
            target->item = incoming;
            release(game, frame, old, kSlotSize);
        }

        {
            const Ptr<Object_08BB6D50_placed> placed = word(game, frame.at(kSlotNode));
            const Ptr<Object_088B5DA4> extra_now = word(game, frame.at(0x4C));
            placed->score = score;
            const Ptr<Object_08BB6D50_slot_now> slot_now = word(game, frame.at(0x50));
            const float extra_score =
                compute_course_point_distance(game, placed->course_point, slot_now->f0->fC, extra_now);
            placed->total_score = score + extra_score;
        }

        const Ptr<Object_08BB6D50_end_slot> end_slot = word(game, frame.at(0x48));
        const u32 vector_end = end_slot->vector_end;
        if (vector_end != position) {
            const Ptr<Object_08BB43C8_item> last = word(game, vector_end - 4u);
            retain(game, last);
            const Ptr<Object_08BB43C8_item> old = position->item;
            position->item = last;
            release(game, frame, old, kSlotSize);
            const Ptr<Object_08BB6D50_end_slot_after> end_slot_after = word(game, frame.at(0x48));
            const u32 end = end_slot_after->end;
            end_slot_after->end = end - 4u;
            release(game, frame, word(game, end - 4u), kSlotSize);
        }

        if (iterator != header) {
            const Ptr<Object_08A4FC60> value = iterator->entry.f0;
            if (value != 0u && word(game, value + 0x10u) == 0u) destroy(game, frame, value, kSlotSize);
            put(game, frame.at(kSlotIterator), iterator);
            const Ptr<Object_08BB6D50_removed_v2> removed = unlink_tree_node_and_rebalance(game, iterator, header);
            release(game, frame, removed->f10, kSlotSize);
            free_heap_block_2(game, removed);
            table->header.entry.f0 -= 1u;
        }

        insert_by_float_key(game, table, frame.at(kSlotNode));
        release(game, frame, word(game, frame.at(kSlotNode)), kSlotSize);
    }

    const Ptr<Object_08BB43C8> vector_now = word(game, frame.at(0x58));
    const Ptr<Object_08BB24B0_1> end = vector_now->end;
    const u32 capacity = vector_now->capacity;
    if (end != capacity) {
        Ptr<Object_08BB24B0_1> slot = end;
        if (slot != 0u) {
            const Ptr<Object_08BB43C8_item> object = word(game, word(game, frame.at(0x54)));
            slot->item = object;
            if (object != 0u) retain(game, object);
            slot = vector_now->end;
        }
        vector_now->end = slot + 4u;
    } else {
        insert_counted_pointer(game, vector_now, end, word(game, frame.at(0x54)));
    }
    func_08BB1B10(game, word(game, frame.at(kSlotResults)), word(game, frame.at(kSlotResults + 4u)));
    const u32 results = word(game, frame.at(kSlotResults));
    if (results != 0u) free_heap_block_2(game, results);
}

} // namespace gt::game
