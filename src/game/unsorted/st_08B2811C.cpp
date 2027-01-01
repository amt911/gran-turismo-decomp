// Structured rewrites of functions from 08B2811C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2811C {

using namespace gt::game::structured;

namespace {

// Sends the first `count` input bytes (at least one) through 0x08B272D4(compressor, byte).
static void copy_bytes_856(Runtime &rt, AllegrexContext &ctx, u32 compressor, u32 input, s32 count) {
    s32 index = 0;
    do {
        const u32 value = u8_at(rt, input + static_cast<u32>(index));
        ++index;
        call(rt, ctx, 0x08B272D4u, {compressor, value});
    } while (count != index);
}

// Emits `first` as a literal symbol and copies that byte. v0 = 1, or -1 when the push was refused.
static void emit_literal_856(Runtime &rt, AllegrexContext &ctx, u32 compressor, u32 input, u32 first) {
    if (call(rt, ctx, 0x08B273A0u, {compressor, first}) == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08B2740Cu, {compressor, u8_at(rt, input)});
    copy_bytes_856(rt, ctx, compressor, input, 1);
    give(ctx, 1u);
}

// True when the 64-bit value hi:lo is below the unsigned 64-bit entry at `offset` of the table at 0x08C93940.
static bool below_pair_856(Runtime &rt, u32 hi, u32 lo, u32 offset) {
    const u32 entry = data_08C93940 + offset;
    const u32 high = word(rt, entry + 4u);
    if (hi < high) return true;
    return high == hi && lo < word(rt, entry);
}

} // namespace

} // namespace st_08B2811C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B2811C;

// Class (0 to 0x12) of the unsigned 64-bit number a1:a0, found by comparing it with tables of thresholds.
GT_FUNCTION(0x08B29070u, get_decimal_magnitude, Word, (Game &game, u32 lo, u32 hi)) {
    u32 result;
    if (hi == 0u) {
        const Ptr<Object_08B29070_table> table = &g_decimal_magnitude_table;
        if (lo < table->f14) {
            if (lo < 100u) result = lo >= 10u ? 1u : 0u;
            else if (lo >= 10000u) result = 4u;
            else result = lo >= 1000u ? 3u : 2u;
        } else if (lo < table->f1C) {
            result = lo >= table->f18 ? 6u : 5u;
        } else if (lo >= table->threshold_9) {
            result = 9u;
        } else {
            result = lo >= table->f20 ? 8u : 7u;
        }
    } else if (below_pair_856(game, hi, lo, 0x70u)) {
        if (!below_pair_856(game, hi, lo, 0x60u)) result = below_pair_856(game, hi, lo, 0x68u) ? 0xCu : 0xDu;
        else if (!below_pair_856(game, hi, lo, 0x58u)) result = 0xBu;
        else result = below_pair_856(game, hi, lo, 0x50u) ? 9u : 0xAu;
    } else if (below_pair_856(game, hi, lo, 0x90u)) {
        if (below_pair_856(game, hi, lo, 0x80u)) result = below_pair_856(game, hi, lo, 0x78u) ? 0xEu : 0xFu;
        else result = below_pair_856(game, hi, lo, 0x88u) ? 0x10u : 0x11u;
    } else {
        result = 0x12u;
    }
    return result;
}

// CRC a0 updated over the length bytes at label, most significant byte first (table at 0x08CD9E88).
GT_FUNCTION(0x08B29E00u, update_crc_msb_first, Word, (Game &game, u32 crc, Ptr<u8> label, u32 length)) {
    const u32 end = label + length;
    for (u32 cursor = label; cursor != end; ++cursor) {
        crc = word(game, data_crc_msb_first_table + (u32(*Ptr<u8>{cursor}) ^ (crc >> 24)) * 4u) ^ (crc << 8);
    }
    return crc;
}

// Forwards its second and third arguments to the allocator core (memalign).
GT_FUNCTION(0x08B2B06Cu, func_08B2B06C, Word, (Game &game, Ptr<u32>, u32 align, u32 size)) {
    return static_cast<u32>(gt_libc_memalign(game, align, size));
}

// Sets the vtable of object a0 and pushes its link at +4 onto the list headed at 0x08D773F4.
GT_FUNCTION(0x08B2B3F8u, Class_08CDA6C0_construct_2, Void, (Game &game, Ptr<Object_08B2B080> object)) {
    object->method_table = methods_08CDA6C0;
    const Ptr<Object_08B2B3F8_link> link = address_of(object->link);
    const u32 head = g_hook_list_head;
    link->f4 = object;
    object->link.next = head;
    g_hook_list_head = link;
}

// Calls 0x08B2B434(1, 0xFFFF).
GT_FUNCTION(0x08B2B478u, func_08B2B478, Void, (Game &game)) {
    init_or_destroy_static_lock_2(game, 1u, 0xFFFFu);
}

// Calls 0x08B2B434(0, 0xFFFF).
GT_FUNCTION(0x08B2B484u, func_08B2B484, Void, (Game &game)) {
    init_or_destroy_static_lock_2(game, 0u, 0xFFFFu);
}

// Pops the head of the free list of pool a0 (head +0x10, used count +0x14, free count +0x18) and returns it.
GT_FUNCTION(0x08B2B7D8u, pop_free_node, Word, (Game &game, Ptr<Object_08AD6334> list)) {
    const Ptr<Object_08B2B800_1> head = list->free_head;
    const u32 free_count = list->free_count;
    const u32 used_count = list->used_count;
    const Ptr<Object_08B2B800_1> next = head->next;
    list->used_count = used_count + 1u;
    list->free_head = next;
    list->free_count = free_count - 1u;
    return head;
}

// Clears the byte map a1 of pool a0 (+0x14 plus +0x18 entries), then sets the byte of each node in the list at +0x10,
// at the index the pool's virtual +0x10 gives for the node.
GT_FUNCTION(0x08B2B828u, mark_free_slots, Void, (Game &game, Ptr<Object_08B2B828> pool, u32 map)) {
    GT_FRAME(0x20u);
    const u32 total = pool->f18 + pool->f14;
    if (total != 0u) {
        u32 index = 0u;
        do {
            put8(game, map + index, 0u);
            ++index;
        } while (index < pool->f14 + pool->f18);
    }
    Ptr<Object_08B2B828_node> node = pool->f10;
    while (node != 0u) {
        const u32 slot = call_virtual(game, pool, 0x10u, {pool, node}).v0;
        put8(game, slot + map, 1u);
        node = node->next;
    }
}

// If the block that follows header a1 (at a1 + 4 + size, size = word(a1) without its low two bits) is following_block, a1 takes it
// in: the size grows and word +4 is taken from it. Returns a1 then, else 0.
GT_FUNCTION(0x08B2BEE0u, merge_adjacent_block, Word, (Game &game, Ptr<Object_08B2B918>, Ptr<Object_08B2BEE0_1> block, Ptr<Object_08B2BEE0_1> following_block)) {
    const u32 size = block->block_size;
    const Ptr<Object_08B2BEE0_next> next = block + 4u + (size & ~3u);
    if (next != following_block) {
        return 0u;
    }
    const u32 next_size = next->size;
    const Ptr<Object_08B2BEE0_1> next_link = next->next_link;
    block->block_size = size + next_size + 4u;
    block->next = next_link;
    return block;
}

// Inserts free block a1 into the address-ordered list of heap a0 (head +0x38, next at +4), then merges it with its
// neighbours through 0x08B2BEE0.
GT_FUNCTION(0x08B2BF20u, insert_free_block, Void, (Game &game, Ptr<Object_08B2B918> heap, Ptr<Object_08B2BEE0_1> block)) {
    u32 following;
    u32 merged;
    {
        GT_FRAME(0x10u);
        Ptr<Object_08B2BEE0_1> previous = 0u;
        following = heap->allocator.channel.first_node;
        if (following != 0u && block >= following) {
            Ptr<Object_08B2BEE0_1> next = Ptr<Object_08B2BEE0_1>(following)->next;
            while (next != 0u && block >= next) {
                following = next;
                next = next->next;
            }
            previous = following;
            following = next;
        }
        block->next = following;
        if (previous == 0u) {
            heap->allocator.channel.first_node = pointer_cast<Object_08B34748_answer>(block);
            merged = block;
        } else {
            previous->next = block;
            merged = merge_adjacent_block(game, heap, previous, block);
        }
        if (merged == 0u) return;
    }
    merge_adjacent_block(game, heap, merged, following);
}

// Allocates a1 bytes (rounded up to 4, plus 0xC of header) from heap a0 under its lock. Returns the address placed,
// or 0 when there is no room; +0x34 is the count of free bytes.
GT_FUNCTION(0x08B2BFDCu, allocate_block_with_id, Word, (Game &game, Ptr<Object_08B2B918> heap, u32 request)) {
    GT_FRAME(0x20u);
    u32 result = 0u;
    const u32 rounded = (request + 3u) & ~3u;
    gt_libc_page_heap_heap_lock(game, heap);
    const u32 need = rounded + 0xCu;
    const u32 free_bytes = heap->allocator.channel.tail;
    if (free_bytes >= need) {
        heap->allocator.channel.tail = free_bytes - need;
        if (signed_of(func_08B2BA24(game, heap)) < 8) {
            rebuild_free_list_if_set(game, heap);
            if (signed_of(func_08B2BA24(game, heap)) < 8) {
                heap->allocator.channel.tail = need + heap->allocator.channel.tail;
                gt_libc_page_heap_heap_unlock(game, heap);
                return 0u;
            }
        }
        Ptr<Object_08B2BA34_1> entry = insert_entry_with_new_id(game, heap);
        result = entry->id;
        Ptr<Object_08B2BEE0_1> placed = allocate_block_3(game, heap, rounded);
        if (placed == 0u) {
            rebuild_free_list_if_set(game, heap);
            const Ptr<Object_08B2B9BC_entries> table = heap->allocator.channel.id;
            const u32 index = find_entry_index_for_refcounted_key(game, heap, result);
            entry = address_of(table->entries[index]);
            placed = allocate_block_3(game, heap, rounded);
            if (placed == 0u) {
                remove_entry(game, heap, entry);
                heap->allocator.channel.tail = need + heap->allocator.channel.tail;
                gt_libc_page_heap_heap_unlock(game, heap);
                return 0u;
            }
        }
        entry->f4 = placed;
    }
    gt_libc_page_heap_heap_unlock(game, heap);
    return result;
}

} // namespace gt::game

