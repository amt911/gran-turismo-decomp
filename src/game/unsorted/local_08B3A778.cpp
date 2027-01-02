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

u32 alloc_node(Game &game) {
    constexpr u32 kNodeSize = 0x1Cu; return static_cast<u32>(gt_libc_malloc(game, kNodeSize)); }

u32 alloc_buffer(Game &game, u32 size) {
    return static_cast<u32>(operator_new_array(game, size));
}

void copy_bytes(Game &game, u32 block, u32 source, s32 length) {
    for (s32 k = 0; k < length; k++) {
        const u32 at = static_cast<u32>(k);
        put8(game, block + at, u8_at(game, source + at));
    }
}

u32 copy_buffer(Game &game, u32 source, s32 length) {
    if (length <= 0) return 0u;
    const u32 block = alloc_buffer(game, static_cast<u32>(length));
    copy_bytes(game, block, source, length);
    return block;
}

void clear_bits(Game &game, u32 block, u32 mask, s32 length) {
    for (s32 k = 0; k < length; k++) {
        const u32 at = static_cast<u32>(k);
        const u8 value =
            static_cast<u8>(u8_at(game, block + at) & ~u8_at(game, mask + at));
        put8(game, block + at, value);
    }
}

u32 push_node_fields(Game &game, u32 header, u32 base) {
    const u32 node = alloc_node(game);
    if (node + 8u != 0u) {
        put(game, node + 0xCu, word(game, base + 4u));
        put(game, node + 0x10u, word(game, base + 8u));
        put8(game, node + 8u, u8_at(game, base));
        put(game, node + 0x14u, 0u);
        put(game, node + 0x18u, word(game, base + 0x10u));
        if (static_cast<s32>(word(game, node + 0x18u)) > 0) {
            put(game, node + 0x14u, alloc_buffer(game, word(game, node + 0x18u)));
            if (static_cast<s32>(word(game, node + 0x18u)) > 0)
                copy_bytes(game, word(game, node + 0x14u), word(game, base + 0xCu),
                           static_cast<s32>(word(game, node + 0x18u)));
        }
    }
    return ListNode_hook(game, node, header);
}

u32 push_node_copy(Game &game, u32 header, u32 lo, u32 hi, u32 length, u32 block) {
    const u32 node = alloc_node(game);
    if (node + 8u != 0u) {
        put(game, node + 0x10u, hi);
        put(game, node + 0xCu, lo);
        put8(game, node + 8u, 0u);
        put(game, node + 0x14u, 0u);
        put(game, node + 0x18u, length);
        if (static_cast<s32>(length) > 0) {
            put(game, node + 0x14u, alloc_buffer(game, length));
            if (static_cast<s32>(word(game, node + 0x18u)) > 0)
                copy_bytes(game, word(game, node + 0x14u), block, static_cast<s32>(word(game, node + 0x18u)));
        }
    }
    return ListNode_hook(game, node, header);
}

void push_piece(Game &game, u32 header, u32 source, u32 lo, u32 hi, u32 mask) {
    const u32 length = word(game, source + 0x18u);
    const s32 size = static_cast<s32>(length);
    const u32 first = copy_buffer(game, word(game, source + 0x14u), size);
    u32 second = first;
    if (mask != 0u && size > 0) {
        clear_bits(game, first, word(game, mask + 0x14u), size);
        second = copy_buffer(game, first, size);
    }
    push_node_copy(game, header, lo, hi, length, second);
    if (mask != 0u) {
        if (second != 0u) operator_delete_array(game, second);
        if (first != 0u) operator_delete_array(game, first);
    } else if (first != 0u) {
        operator_delete_array(game, first);
    }
}

void merge_node(Game &game, u32 dest_node, u32 source, u32 h8, u32 h18, u32 h20) {
    const s32 lo_d = static_cast<s32>(word(game, dest_node + 0xCu));
    const s32 lo_s = static_cast<s32>(word(game, source + 0xCu));
    const s32 hi_s = static_cast<s32>(word(game, source + 0x10u));

    if (lo_d >= lo_s) {
        // --- 0x08B3B0AC: the accumulator starts left of the destination.
        if (hi_s < lo_d) {
            push_node_fields(game, h18, source + 8u);
            push_node_fields(game, h20, dest_node + 8u);
            return;
        }
        const s32 hi_d = static_cast<s32>(word(game, dest_node + 0x10u));
        if (hi_s < hi_d) {
            // --- 0x08B3B514: the destination runs past the accumulator's end.
            if (lo_s < lo_d)
                push_piece(game, h18, source, static_cast<u32>(lo_s), static_cast<u32>(lo_d - 1), 0u);
            push_piece(game, h8, dest_node, static_cast<u32>(lo_d), static_cast<u32>(hi_s), source);
            push_piece(game, h20, dest_node, static_cast<u32>(hi_s + 1), static_cast<u32>(hi_d), 0u);
        } else {
            // --- 0x08B3B1FC / 0x08B3B3D0: the destination ends inside the accumulator.
            if (lo_s < lo_d)
                push_piece(game, h18, source, static_cast<u32>(lo_s), static_cast<u32>(lo_d - 1), 0u);
            if (hi_d < hi_s)
                push_piece(game, h18, source, static_cast<u32>(hi_d + 1), static_cast<u32>(hi_s), 0u);
            push_piece(game, h8, dest_node, static_cast<u32>(lo_d), static_cast<u32>(hi_d), source);
        }
        return;
    }

    // --- 0x08B3A954: the destination starts left of the accumulator.
    const s32 hi_d = static_cast<s32>(word(game, dest_node + 0x10u));
    if (hi_d < lo_s) {
        push_node_fields(game, h18, source + 8u);
        push_node_fields(game, h20, dest_node + 8u);
        return;
    }
    if (hi_s < hi_d) {
        // --- 0x08B3ADC0: the accumulator ends inside the destination.
        push_piece(game, h20, dest_node, static_cast<u32>(lo_d), static_cast<u32>(lo_s - 1), 0u);
        push_piece(game, h20, dest_node, static_cast<u32>(hi_s + 1), static_cast<u32>(hi_d), 0u);
        push_piece(game, h8, dest_node, static_cast<u32>(lo_s), static_cast<u32>(hi_s), source);
    } else {
        // --- 0x08B3AAC0: the destination ends inside the accumulator.
        push_piece(game, h20, dest_node, static_cast<u32>(lo_d), static_cast<u32>(lo_s - 1), 0u);
        push_piece(game, h8, dest_node, static_cast<u32>(lo_s), static_cast<u32>(hi_d), source);
        if (hi_d < hi_s)
            push_piece(game, h18, source, static_cast<u32>(hi_d + 1), static_cast<u32>(hi_s), 0u);
    }
}

} // namespace

// 0x08B3A778 (a0 = destination list header, a1 = a node's +8 view): merges a1's range into a0's sorted list while
// coalescing overlaps, accumulating the split parts in the scratch list at the frame's +8 and merging that into a0 at the
// end.
GT_FUNCTION(0x08B3A778u, merge_range_into_list, Void, (Game &game, Ptr<Object_089613A8> destination, Ptr<Object_08B3A778_1> entry)) {
    GT_FRAME(0x90u);

    const u32 list_a = frame.at(0x00u);    // the accumulator: copies of the merged ranges (header is its own marker)
    const u32 result = frame.at(0x08u);    // the split parts of every destination node
    const u32 list_b = frame.at(0x10u);    // the copy of the current destination node
    const u32 temp_a = frame.at(0x18u);    // split parts to merge back into list_a
    const u32 temp_b = frame.at(0x20u);    // split parts to merge back into list_b
    const u32 cursor_slot = frame.at(0x30u);  // 0x30($sp): the accumulator node being compared
    const u32 dest_slot = frame.at(0x34u);    // 0x34($sp): the destination node being copied

    put(game, list_a, list_a);
    put(game, list_a + 4u, list_a);
    push_node_fields(game, list_a, entry);

    if (destination->next == destination) {  // 0x08B3A84C: an empty destination still releases the copy
        free_circular_list(game, list_a);
        return;
    }
    put(game, result, result);
    put(game, result + 4u, result);

    Ptr<Object_0897F6A4_first> dest_node = destination->next;
    put(game, dest_slot, dest_node);
    while (true) {
        // --- 0x08B3A864: copy the destination node into list_b.
        put(game, list_b, list_b);
        put(game, list_b + 4u, list_b);
        push_node_fields(game, list_b, dest_node + 8u);

        // --- 0x08B3A918: walk the accumulator (0x30) from its head.
        Ptr<Object_08B3A778_node> source = word(game, list_a);
        put(game, temp_a, temp_a);
        put(game, temp_a + 4u, temp_a);
        put(game, cursor_slot, source);
        while (source != list_a) {
            // --- 0x08B3A930: merge every node of list_b against this accumulator node.
            put(game, temp_b, temp_b);
            put(game, temp_b + 4u, temp_b);
            for (Ptr<Object_08B3A778_node> node = word(game, list_b); node != list_b; node = node->next)
                merge_node(game, node, source, result, temp_a, temp_b);

            // --- 0x08B3B83C: the accumulator advances (`lw v1,0x0(v1)` of the cursor, stored back at 0x30($sp)).
            assign_circular_range_list(game, list_b, temp_b);
            free_circular_list(game, temp_b);
            source = source->next;
            put(game, cursor_slot, source);
        }

        // --- 0x08B3B84C: the accumulator is exhausted; temp_a's nodes go back into it and list_b's into the result.
        assign_circular_range_list(game, list_a, temp_a);
        if (word(game, list_b) != list_b) {
                                            Ptr<Object_089613A8> first = word(game, list_b);
                                            splice_list_range(game, result, first, list_b);
                                        }
        free_circular_list(game, temp_a);
        free_circular_list(game, list_b);

        // --- 0x08B3B880: the next destination node (`lw v1,0x0(v1)` of 0x34($sp), compared with the header).
        dest_node = dest_node->list_node.next;
        put(game, dest_slot, dest_node);
        if (dest_node == destination) break;
    }

    // --- 0x08B3B894: hand the result back and release the scratch lists.
    assign_circular_range_list(game, destination, result);
    free_circular_list(game, result);
    free_circular_list(game, list_a);
}

} // namespace gt::game
