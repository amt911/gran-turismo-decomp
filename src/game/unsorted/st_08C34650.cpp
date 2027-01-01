// Structured rewrites of functions from 08C34650 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C34650 {

using namespace gt::game::structured;

namespace {

// Copies a 0x54-byte element in the original's order (four words read, then written; then the last word) and returns that
// last word.
static u32 copy_element_r15(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x50u; offset += 0x10u) {
        const u32 first = word(game, from + offset);
        const u32 second = word(game, from + offset + 4u);
        const u32 third = word(game, from + offset + 8u);
        const u32 fourth = word(game, from + offset + 12u);
        put(game, to + offset, first);
        put(game, to + offset + 4u, second);
        put(game, to + offset + 8u, third);
        put(game, to + offset + 12u, fourth);
    }
    const u32 last = word(game, from + 0x50u);
    put(game, to + 0x50u, last);
    return last;
}

} // namespace

} // namespace st_08C34650
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C34650;

// Erases the nodes [first, end) of `list`: the whole list through 0x08C345A8 when `first` is the first node and `end` the sentinel,
// otherwise unlinks each node, releases its record and frees it while counting the list's +0x14 down.
GT_FUNCTION(0x08C34650u, erase_tree_range_3, Void, (Game &game, Ptr<Object_08C345A8> list, Ptr<Object_08B5F174> first, Ptr<Object_08B5F174> end)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08B5F174> sentinel = address_of(list->header);
    if (list->header.leftmost.leftmost == first && end == sentinel) {
        destroy_string_nodes(game, list, pointer_cast<Object_08B5F174>(list->header.parent.root));
        list->header.rightmost.f0 = sentinel;
        list->header.entry.f0 = 0u;
        list->header.leftmost.leftmost = sentinel;
        list->header.parent.root = 0u;
        return;
    }
    if (first == end) return;
    constexpr u32 kRecordSentinel = &g_empty_string_sentinel;
    Ptr<Object_08B5F174> node = first;
    u32 remaining;
    do {
        const Ptr<Object_08B5F174> next = tree_increment(game, pointer_cast<Object_08B5F100>(node));
        const Ptr<Object_08C34650_removed> removed = unlink_tree_node_and_rebalance(game, node, sentinel);
        const u32 record = removed->record;
        const u32 block = record - 0xCu;
        if (block != kRecordSentinel) {
            if (signed_of(exchange_and_add(game, record - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, block);
            }
        }
        free_memory(game, removed);
        remaining = list->header.entry.f0 - 1u;
        list->header.entry.f0 = remaining;
        node = next;
    } while (end != node);
}

// Inserts the 0x54-byte element *value before `position` in the vector {begin, end, capacity end}, doubling the storage
// when it is full.
GT_FUNCTION(0x08C47924u, insert_84_byte_element, Void, (Game &game, Ptr<Object_089AFA10_2> vector, Ptr<Object_08C46F94_1> position, u32 value)) {
    GT_FRAME(0x80u);
    // Exact divisions by 0x54: a shift, then the inverse of 21.
    constexpr u32 kInverse21 = 0x3CF3CF3Du;
    Ptr<Object_08C46F94_1> end = vector->end;
    if (end != vector->capacity) {
        if (end != 0u) {
            copy_element_r15(game, end, end - 0x54u);
            end = vector->end;
        }
        const u32 kept = frame.at(4u);
        vector->end = end + 0x54u;
        copy_element_r15(game, kept, value);
        u32 to = end - 0x54u;
        const s32 moves = signed_of(static_cast<u32>(signed_of(to - position) >> 2) * kInverse21);
        u32 from = to;
        for (s32 i = 0; i < moves; ++i) {
            from -= 0x54u;
            copy_element_r15(game, to, from);
            to -= 0x54u;
        }
        (void)(copy_element_r15(game, position, kept));
        return;
    }
    const Ptr<Object_08B014BC_1> begin = vector->begin;
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2) * kInverse21;
    if (size == 0x030C30C3u) throw_length_error(game, text_08CB4AD4);
    u32 bytes = 0x54u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFFCu : doubled * 0x54u;
    }
    Ptr<Object_08B014BC_1> block = 0u;
    Ptr<Object_08B014BC_1> old_begin = begin;
    if (bytes != 0u) {
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
        old_begin = vector->begin;
    }
    const Ptr<Object_08C47924_slot> slot = copy_large_records(game, pointer_cast<Object_08C46F94_1>(old_begin), position, block);
    if (slot != 0u) copy_element_r15(game, slot, value);
    const Ptr<Object_08C46F94_1> new_end = copy_large_records(game, position, vector->end, address_of(slot->f54));
    func_08C47024(game, vector->begin, vector->end);
    const Ptr<Object_08B014BC_1> stale = vector->begin;
    if (stale != 0u) {
        gt_libc_free(game, stale);
    }
    vector->capacity = block + bytes;
    vector->end = new_end;
    vector->begin = block;
}

// Takes a slot index from source[+8] (0x08C46D74), counts pool[+4] down, links the node source[+0xC] to it (or records
// the index in the pool's halfwords), and fills out = {source byte, source[+4], slot address or 0, node}. Returns out.
GT_FUNCTION(0x08C48004u, allocate_pool_slot, Void, (Game &game, Ptr<Object_08C48004> out, Ptr<Object_08C48004_1> pool, Ptr<Object_08C48004_2> source)) {
    GT_FRAME(0x20u);
    const u32 links = pool + 0xCu;
    const Ptr<Object_08C46DA4> node = source->node;
    const u32 found = forward_variadic_call(game, source->callback, links);
    const s32 index = static_cast<s16>(found);
    pool->free_count -= 1u;
    if (node != 0u) {
        forward_with_short_argument(game, node, static_cast<u32>(index), links, links);
        if (index == -1) {
            const u32 first_node = pool->base->f0;
            // Exact division by 240: a shift, then the inverse of 15.
            pool->f2 = static_cast<u32>(signed_of(node - first_node) >> 4) * 0xEEEEEEEFu;
        }
    } else {
        pool->f0 = static_cast<u32>(index);
        if (index == -1) pool->f2 = static_cast<u32>(index);
    }
    u32 slot = 0u;
    if (index >= 0) slot = pool->base->f0 + static_cast<u32>(index) * 240u;
    const u32 kind = source->kind;
    const u32 next = source->next;
    out->slot = slot;
    out->f0 = kind;
    out->next = next;
    out->node = node;
}

} // namespace gt::game
