// Functions that share the helpers of this file.
#include "gt/types/0897.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct Range {
    u32 flag;
    u32 start;
    u32 end;
    u32 block;
    u32 count;
};

Range range_at(Game &game, u32 value) {
    return Range{u8_at(game, value), word(game, value + 4u), word(game, value + 8u), word(game, value + 0xCu),
                 word(game, value + 0x10u)};
}

u32 duplicate(Game &game, u32 source, u32 count) {
    if (signed_of(count) <= 0) return 0u;
    const u32 block = static_cast<u32>(operator_new_array(game, count));
    for (u32 i = 0; i < count; ++i) put8(game, block + i, u8_at(game, source + i));
    return block;
}

u32 make_node(Game &game, u32 flag, u32 start, u32 end, u32 source, u32 count, bool zero_count) {
    constexpr u32 kNodeBytes = 0x1Cu;
    constexpr u32 kFlag = 0x08u;
    constexpr u32 kStart = 0x0Cu;
    constexpr u32 kEnd = 0x10u;
    constexpr u32 kCount = 0x18u;
    constexpr u32 kBlock = 0x14u;
    const u32 node = static_cast<u32>(gt_libc_malloc(game, kNodeBytes));
    if (node + 8u == 0u) return node;  // the original's null check on the allocation
    put8(game, node + kFlag, static_cast<u8>(flag));
    put(game, node + kStart, start);
    put(game, node + kEnd, end);
    if (zero_count) put(game, node + kCount, 0u);
    put(game, node + kBlock, 0u);
    // The count is stored in the delay slot of the `blez` that skips the block copy, so it is written even when it is
    // not positive (08B3B978, 08B3BA4C, 08B3BCBC, ...): a node with an empty block still carries the count.
    put(game, node + kCount, count);
    if (signed_of(count) > 0) {
        const u32 block = static_cast<u32>(operator_new_array(game, count));
        put(game, node + kBlock, block);
        if (signed_of(word(game, node + kCount)) > 0) {
            for (u32 i = 0; i < word(game, node + kCount); ++i) {
                put8(game, block + i, u8_at(game, source + i));
            }
        }
    }
    return node;
}

u32 copy_node(Game &game, u32 value, bool zero_count) {
    const Range source = (Range{u8_at(game, value), word(game, value + 4u), word(game, value + 8u), word(game, value + 0xCu),
                 word(game, value + 0x10u)});
    return make_node(game, source.flag, source.start, source.end, source.block, source.count, zero_count);
}

void split_pass(Game &game, u32 pending_old, u32 old_pieces, u32 new_pieces, u32 finished, u32 new_node) {
    const Range new_range = range_at(game, new_node + 8u);
    for (u32 piece = word(game, pending_old); piece != pending_old; piece = word(game, piece)) {
        const Range old_range = range_at(game, piece + 8u);
        if (signed_of(old_range.start) < signed_of(new_range.start)) {
            if (signed_of(old_range.end) < signed_of(new_range.start)) {
                // The old piece ends before the new range: both are kept as they are.
                {
                    u32 node = copy_node(game, new_node + 8u, true); ListNode_hook(game, node, new_pieces);
                }
                {
                    u32 node = copy_node(game, piece + 8u, true); ListNode_hook(game, node, old_pieces);
                }
                continue;
            }
            {
                u32 start_given = old_range.start;
                u32 end = new_range.start - 1u;
                const u32 block = duplicate(game, old_range.block, old_range.count);
                {
                    u32 node = make_node(game, 0u, start_given, end, block, old_range.count, false); ListNode_hook(game, node, old_pieces);
                }
                if (block != 0u) operator_delete_array(game, block);
            }
            if (signed_of(new_range.end) < signed_of(old_range.end)) {
                // The new range sits inside the old piece: old head, old tail, then the overlap.
                {
                    u32 start = new_range.end + 1u;
                    u32 end_given = old_range.end;
                    const u32 block = duplicate(game, old_range.block, old_range.count);
                    {
                        u32 node = make_node(game, 0u, start, end_given, block, old_range.count, false); ListNode_hook(game, node, old_pieces);
                    }
                    if (block != 0u) operator_delete_array(game, block);
                }
                {
                    u32 start_given = new_range.start;
                    u32 end_given = new_range.end;
                    const u32 scratch = duplicate(game, old_range.block, old_range.count);
                    u32 merged = 0u;
                    if (signed_of(old_range.count) > 0) {
                        for (u32 i = 0; i < old_range.count; ++i) {
                            const u32 byte = u8_at(game, scratch + i) | u8_at(game, new_range.block + i);
                            put8(game, scratch + i, static_cast<u8>(byte));
                        }
                        merged = duplicate(game, scratch, old_range.count);
                    }
                    {
                        u32 node = make_node(game, 0u, start_given, end_given, merged, old_range.count, false); ListNode_hook(game, node, finished);
                    }
                    if (merged != 0u) operator_delete_array(game, merged);
                    if (scratch != 0u) operator_delete_array(game, scratch);
                }
            } else {
                // The old piece starts first: old head, the overlap, then whatever of the new range runs past it.
                {
                    u32 start_given = new_range.start;
                    u32 end_given = old_range.end;
                    const u32 scratch = duplicate(game, old_range.block, old_range.count);
                    u32 merged = 0u;
                    if (signed_of(old_range.count) > 0) {
                        for (u32 i = 0; i < old_range.count; ++i) {
                            const u32 byte = u8_at(game, scratch + i) | u8_at(game, new_range.block + i);
                            put8(game, scratch + i, static_cast<u8>(byte));
                        }
                        merged = duplicate(game, scratch, old_range.count);
                    }
                    {
                        u32 node = make_node(game, 0u, start_given, end_given, merged, old_range.count, false); ListNode_hook(game, node, finished);
                    }
                    if (merged != 0u) operator_delete_array(game, merged);
                    if (scratch != 0u) operator_delete_array(game, scratch);
                }
                if (signed_of(old_range.end) < signed_of(new_range.end)) {
                    {
                        u32 start = old_range.end + 1u;
                        u32 end_given = new_range.end;
                        const u32 block = duplicate(game, new_range.block, new_range.count);
                        {
                            u32 node = make_node(game, 0u, start, end_given, block, new_range.count, false); ListNode_hook(game, node, new_pieces);
                        }
                        if (block != 0u) operator_delete_array(game, block);
                    }
                }
            }
            continue;
        }
        if (signed_of(new_range.end) < signed_of(old_range.start)) {
            // The new range ends before the old piece: both are kept as they are.
            {
                u32 node = copy_node(game, new_node + 8u, true); ListNode_hook(game, node, new_pieces);
            }
            {
                u32 node = copy_node(game, piece + 8u, true); ListNode_hook(game, node, old_pieces);
            }
            continue;
        }
        if (signed_of(new_range.end) < signed_of(old_range.end)) {
            // The new range starts first and ends inside the old piece: new head, the overlap, the old tail.
            if (signed_of(new_range.start) < signed_of(old_range.start)) {
                {
                    u32 start_given = new_range.start;
                    u32 end = old_range.start - 1u;
                    const u32 block = duplicate(game, new_range.block, new_range.count);
                    {
                        u32 node = make_node(game, 0u, start_given, end, block, new_range.count, false); ListNode_hook(game, node, new_pieces);
                    }
                    if (block != 0u) operator_delete_array(game, block);
                }
            }
            {
                u32 start_given = old_range.start;
                u32 end_given = new_range.end;
                const u32 scratch = duplicate(game, old_range.block, old_range.count);
                u32 merged = 0u;
                if (signed_of(old_range.count) > 0) {
                    for (u32 i = 0; i < old_range.count; ++i) {
                        const u32 byte = u8_at(game, scratch + i) | u8_at(game, new_range.block + i);
                        put8(game, scratch + i, static_cast<u8>(byte));
                    }
                    merged = duplicate(game, scratch, old_range.count);
                }
                {
                    u32 node = make_node(game, 0u, start_given, end_given, merged, old_range.count, false); ListNode_hook(game, node, finished);
                }
                if (merged != 0u) operator_delete_array(game, merged);
                if (scratch != 0u) operator_delete_array(game, scratch);
            }
            {
                u32 start = new_range.end + 1u;
                u32 end_given = old_range.end;
                const u32 block = duplicate(game, old_range.block, old_range.count);
                {
                    u32 node = make_node(game, 0u, start, end_given, block, old_range.count, false); ListNode_hook(game, node, old_pieces);
                }
                if (block != 0u) operator_delete_array(game, block);
            }
            continue;
        }
        // The old piece sits inside the new range: new head, new tail, then the overlap covering the whole old piece.
        if (signed_of(new_range.start) < signed_of(old_range.start)) {
            {
                u32 start_given = new_range.start;
                u32 end = old_range.start - 1u;
                const u32 block = duplicate(game, new_range.block, new_range.count);
                {
                    u32 node = make_node(game, 0u, start_given, end, block, new_range.count, false); ListNode_hook(game, node, new_pieces);
                }
                if (block != 0u) operator_delete_array(game, block);
            }
        }
        if (signed_of(old_range.end) < signed_of(new_range.end)) {
            {
                u32 start = old_range.end + 1u;
                u32 end_given = new_range.end;
                const u32 block = duplicate(game, new_range.block, new_range.count);
                {
                    u32 node = make_node(game, 0u, start, end_given, block, new_range.count, false); ListNode_hook(game, node, new_pieces);
                }
                if (block != 0u) operator_delete_array(game, block);
            }
        }
        {
            u32 start_given = old_range.start;
            u32 end_given = old_range.end;
            const u32 scratch = duplicate(game, old_range.block, old_range.count);
            u32 merged = 0u;
            if (signed_of(old_range.count) > 0) {
                for (u32 i = 0; i < old_range.count; ++i) {
                    const u32 byte = u8_at(game, scratch + i) | u8_at(game, new_range.block + i);
                    put8(game, scratch + i, static_cast<u8>(byte));
                }
                merged = duplicate(game, scratch, old_range.count);
            }
            {
                u32 node = make_node(game, 0u, start_given, end_given, merged, old_range.count, false); ListNode_hook(game, node, finished);
            }
            if (merged != 0u) operator_delete_array(game, merged);
            if (scratch != 0u) operator_delete_array(game, scratch);
        }
    }
}

} // namespace

// 0x08B3B900 (list = a0, value = a1): inserts one range into `list`, a list of ranges {flag, start, end, block, count}.
// Every old range the new one touches is cut at the other one's bounds; the piece both cover has the two blocks OR-ed
// byte-wise and the flag cleared, and the cut-off pieces go on to meet the next range on the other side:
//   pending_new (sp+0x00) — a copy of `value`, then the pieces of it no old range has met yet;
//   finished    (sp+0x08) — the answers, in the order they were decided;
//   pending_old (sp+0x10) — a copy of the old range this pass splits, then the pieces of it no new piece has met yet;
//   new_pieces  (sp+0x18) — the pieces of the new range decided during this old range;
//   old_pieces  (sp+0x20) — the pieces of the old range this new piece cuts it into.
// A finished old range's pieces are appended to `finished` when its pass ends, a new range's pieces replace the pending
// ones, and the leftovers of the whole walk are appended last (so `list` ends up with the old ranges and, after them,
// what is left of the new one).
GT_FUNCTION(0x08B3B900u, insert_range_into_list, Void, (Game &game, Ptr<Object_089613A8> list, Ptr<Object_08B3B900_1> value)) {
    GT_FRAME(0x80u);
    const u32 pending_new = frame.at(0x00u);
    const u32 finished = frame.at(0x08u);
    GT_LOCAL(u32[2], pending_old, 0x10u);
    const u32 new_pieces = frame.at(0x18u);
    const u32 old_pieces = frame.at(0x20u);

    put(game, pending_new, pending_new);
    put(game, pending_new + 4u, pending_new);
    {
        u32 node = copy_node(game, value, false); ListNode_hook(game, node, pending_new);
    }
    if (list->next == list) {  // no old range at all: the answer is the new range alone
        {
            if (word(game, pending_new) != pending_new) {
                splice_list_range(game, list, word(game, pending_new), pending_new);
            }
            free_circular_list(game, pending_new);
        }
        return;
    }
    put(game, finished, finished);
    put(game, finished + 4u, finished);
    Ptr<Object_08B3B900_next_old> old_node = pointer_cast<Object_08B3B900_next_old>(list->next);
    for (;;) {
        pending_old[0] = address_of(pending_old[0]);
        pending_old[1] = address_of(pending_old[0]);
        {
            u32 node = copy_node(game, old_node + 8u, true); ListNode_hook(game, node, pointer_cast<Object_089613A8>(&pending_old[0]));
        }
        put(game, new_pieces, new_pieces);
        put(game, new_pieces + 4u, new_pieces);
        for (Ptr<Object_08B3B900_new_node> new_node = word(game, pending_new); new_node != pending_new; new_node = new_node->next) {
            put(game, old_pieces, old_pieces);
            put(game, old_pieces + 4u, old_pieces);
            split_pass(game, address_of(pending_old[0]), old_pieces, new_pieces, finished, new_node);
            assign_circular_range_list(game, pointer_cast<Object_089613A8>(&pending_old[0]), old_pieces);  // pending_old = old_pieces
            free_circular_list(game, old_pieces);
        }
        assign_circular_range_list(game, pending_new, new_pieces);  // pending_new = new_pieces
        if (pending_old[0] != address_of(pending_old[0])) {
            splice_list_range(game, finished, pending_old[0], pointer_cast<Object_089613A8>(&pending_old[0]));  // finished += pending_old
        }
        free_circular_list(game, new_pieces);
        free_circular_list(game, pointer_cast<Object_08C52288>(&pending_old[0]));
        const Ptr<Object_08B3B900_next_old> next_old = old_node->f0;
        if (next_old == list) break;
        old_node = next_old;
    }
    assign_circular_range_list(game, list, finished);  // the old ranges take the finished pieces
    free_circular_list(game, finished);
    {
        if (word(game, pending_new) != pending_new) {
            splice_list_range(game, list, word(game, pending_new), pending_new);
        }
        free_circular_list(game, pending_new);
    }
}

} // namespace gt::game
