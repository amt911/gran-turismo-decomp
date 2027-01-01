// Functions from 08C1C000 on, in address order.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C1C66Cu, func_08C1C66C, Word, (Game &)) {
    return data_08C8E840;
}

GT_FUNCTION(0x08C1C678u, func_08C1C678, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C1C744u, func_08C1C744, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C1C754u, Class_08CD1EB0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C1C854u, register_u32_member, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08C1C854_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8E860;
    const u32 static_lo = method_08C8E85C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return construct_u32_node(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

// 0x08C1C8F0 (a1 = destination, a2 = source, a3 = byte count; a0 unused): base64 of the count bytes at a2, written to a1 as four characters
// per three bytes through the table at word 0x08CE1298. One or two left bytes give a last group padded with '='. v0 = characters written.
GT_FUNCTION(0x08C1C8F0u, encode_base64, Word, (Game &game, u32, u32 out, Ptr<Object_08C1C8F0_2> in, u32 remaining)) {
    u32 written = 0u;
    while (remaining >= 3u) {
        const u32 table = g_base64_table;
        const u32 bits = (u32(in->high_byte) << 16) | (u32(in->f1) << 8) | u32(in->f2);
        put8(game, out, u8_at(game, table + (bits >> 18)));
        put8(game, out + 1u, u8_at(game, table + ((bits >> 12) & 0x3Fu)));
        put8(game, out + 2u, u8_at(game, table + ((bits >> 6) & 0x3Fu)));
        put8(game, out + 3u, u8_at(game, table + (bits & 0x3Fu)));
        remaining -= 3u;
        ++in;
        out += 4u;
        written += 4u;
    }
    if (remaining != 0u) {
        u32 bits = static_cast<u32>(s8(in->high_byte)) << 16;
        if (remaining == 2u) bits |= static_cast<u32>(static_cast<s32>(static_cast<s8>(in->f1))) << 8;
        const u32 table = g_base64_table;
        put8(game, out, u8_at(game, table + ((bits >> 18) & 0x3Fu)));
        put8(game, out + 1u, u8_at(game, table + ((bits >> 12) & 0x3Fu)));
        if (remaining == 2u) put8(game, out + 2u, u8_at(game, table + ((bits >> 6) & 0x3Fu)));
        else put8(game, out + 2u, '=');
        put8(game, out + 3u, '=');
        written += 4u;
    }
    return written;
}

// Base64 decode (output, text, length; argument 0 is not read), with '=' padding in the last quad. Returns the number of
// bytes written, or -1.
GT_FUNCTION(0x08C1CA2Cu, decode_base64, Word, (Game &game, u32, Ptr<Object_08C1CA2C_1> output, Ptr<Object_08C1CA2C_2> input, u32 remaining)) {
    u32 written = 0u;
    constexpr u32 failed = 0xFFFFFFFFu;
    while (remaining >= 5u) {
        const s32 first = s8_at(game, data_base64_decode_table + static_cast<u32>(input->first_char));
        if (first == -1) return failed;
        const s32 second = s8_at(game, data_base64_decode_table + static_cast<u32>(input->second_char));
        if (second == -1) return failed;
        const s32 third = s8_at(game, data_base64_decode_table + static_cast<u32>(input->third_char));
        if (third == -1) return failed;
        const s32 fourth = s8_at(game, data_base64_decode_table + static_cast<u32>(input->fourth_char));
        if (fourth == -1) return failed;
        const u32 bits = static_cast<u32>(first) << 18 | static_cast<u32>(second) << 12 | static_cast<u32>(third) << 6 |
                         static_cast<u32>(fourth);
        output->high_byte = bits >> 16;
        output->middle_byte = bits >> 8;
        output->low_byte = bits;
        remaining -= 4u;
        ++input;
        written += 3u;
        ++output;
    }
    if (remaining != 4u) return failed;
    const s32 first = s8_at(game, data_base64_decode_table + static_cast<u32>(input->first_char));
    if (first == -1) return failed;
    const s32 second = s8_at(game, data_base64_decode_table + static_cast<u32>(input->second_char));
    if (second == -1) return failed;
    u32 bits = static_cast<u32>(first) << 18 | static_cast<u32>(second) << 12;
    u32 count = 3u;
    const s32 third_char = input->third_char;
    if (third_char == '=') {
        if (input->fourth_char != '=') return failed;
        count = 1u;
    } else {
        const s32 third = s8_at(game, data_base64_decode_table + static_cast<u32>(third_char));
        if (third == -1) return failed;
        const s32 fourth_char = input->fourth_char;
        bits |= static_cast<u32>(third) << 6;
        if (fourth_char == '=') {
            count = 2u;
        } else {
            const s32 fourth = s8_at(game, data_base64_decode_table + static_cast<u32>(fourth_char));
            if (fourth == -1) return failed;
            bits |= static_cast<u32>(fourth);
        }
    }
    output->high_byte = bits >> 16;
    if (count != 1u) {
        output->middle_byte = bits >> 8;
        if (count != 2u) output->low_byte = bits;
    }
    return written + count;
}

GT_FUNCTION(0x08C1CC2Cu, free_subtree, Void, (Game &game, Ptr<Object_08C1CC2C> tree, Ptr<Object_08C1CC2C_1> node)) {
    if (node == 0u) return;
    GT_FRAME(0x10u);
    do {
        (void)free_subtree(game, tree, node->child);
        const Ptr<Object_08C1CC2C_1> next = node->f8;
        gt_libc_free(game, node);
        node = next;
    } while (node != 0u);
}

// Lower bound over the 32-bit entries from `first` up to `end`: returns the entry to insert before.
// The key is the 16-bit value at `key_pointer`, compared as a signed word with each entry.
GT_FUNCTION(0x08C1CC84u, find_lower_bound_by_halfword, Word, (Game &game, Ptr<u32> first, u32 end, Ptr<u16> key_pointer)) {
    Ptr<u32> begin = first;
    s32 count = static_cast<s32>(end - first) >> 2;
    if (count <= 0) {
        return begin;
    }
    const s32 key = static_cast<s32>(*key_pointer);
    while (count > 0) {
        const s32 half = count >> 1;
        const u32 middle = begin + static_cast<u32>(half) * 4u;
        const bool before = static_cast<s32>(word(game, middle)) < key;
        count = count - half - 1;
        if (before) begin = middle + 4u;
        else count = half;
    }
    return begin;
}

// contains_halfword(a, key, p): with node = find_lower_bound_by_halfword(a): 0 when key == node, 0 when the halfword *p (zero-extended) is
// below the word at the node, else 1.
// Branches the routes do not take (checked against the asm by hand, then corrected in review): key == node answers 0 —
// the 1 set in the beq's delay slot is overwritten at the branch target (0x08C1CD0C: move table_halfword_entries, zero).
GT_FUNCTION(0x08C1CCD0u, contains_halfword, Word, (Game &game, Ptr<u32> table_halfword_entries, u32 key, Ptr<u16> p)) {
    GT_FRAME(0x10u);
    const Ptr<u32> node = find_lower_bound_by_halfword(game, table_halfword_entries, key, p);
    if (key == node) {
        return 0u;
    }
    const bool below = static_cast<s32>(*p) < static_cast<s32>(*node);
    return below ? 0u : 1u;
}

// Lower bound over the 32-bit entries from `first` up to `end`: returns the entry to insert before.
// The key is the word at `key_pointer`, compared as a signed word with each entry.
GT_FUNCTION(0x08C1CD28u, find_lower_bound_by_word, Word, (Game &game, Ptr<u32> first, u32 end, Ptr<u32> key_pointer)) {
    Ptr<u32> begin = first;
    s32 count = static_cast<s32>(end - first) >> 2;
    if (count <= 0) {
        return begin;
    }
    const s32 key = static_cast<s32>(*key_pointer);
    while (count > 0) {
        const s32 half = count >> 1;
        const u32 middle = begin + static_cast<u32>(half) * 4u;
        const bool before = static_cast<s32>(word(game, middle)) < key;
        count = count - half - 1;
        if (before) begin = middle + 4u;
        else count = half;
    }
    return begin;
}

// contains_word(a, key, p) -> 0 when key is the end node find_lower_bound_by_word(a) answers; else whether the signed word *p is not below the word at the node
// (1 / 0). Branches the routes do not take (checked against the asm by hand, reading the branch targets): key == the end node (answers 0).
GT_FUNCTION(0x08C1CD74u, contains_word, Word, (Game &game, Ptr<u32> table_word_entries, u32 key, Ptr<u32> p)) {
    GT_FRAME(0x10u);
    const Ptr<u32> node = find_lower_bound_by_word(game, table_word_entries, key, p);
    if (key == node) {
        return 0u;
    }
    const bool below = static_cast<s32>(*p) < static_cast<s32>(*node);
    return below ? 0u : 1u;
}

// ---- 0x08C1CE44 ----
// Splices two intrusive list heads (a0 = the destination, a1 = the source): each is a head word at +8, a tail word at
// +0xC, an anchor at +4 and a flag at +0x10; both layouts end by swapping the words at +0x14. Which half is moved
// depends on which head is empty, and when both are full only the link words swap. v0 = the source's +0x14.
GT_FUNCTION(0x08C1CE44u, swap_trees, Void, (Game &game, Ptr<Object_08C1CC2C> destination, Ptr<Object_08C1CE44_1> source)) {
    const Ptr<Object_08B5F174> destination_anchor = address_of(destination->tree_header);
    const Ptr<Object_08B5F174> source_anchor = address_of(source->anchor);
    const Ptr<Object_08C1CE44_first> first = pointer_cast<Object_08C1CE44_first>(destination->tree_header.parent.root);
    if (first != 0u) {
        const Ptr<Object_08C1CE44_first> second = pointer_cast<Object_08C1CE44_first>(source->anchor.parent.root);
        if (second == 0u) {
            source->anchor.parent.root = pointer_cast<Object_08B5F2B8_1>(first);
            source->anchor.leftmost.leftmost = destination->tree_header.leftmost.leftmost;
            source->anchor.rightmost.f0 = destination->tree_header.rightmost.f0;
            first->f4 = source_anchor;
            destination->tree_header.rightmost.f0 = destination_anchor;
            destination->tree_header.parent.root = 0u;
            destination->tree_header.leftmost.leftmost = destination_anchor;
        } else {
            destination->tree_header.parent.root = pointer_cast<Object_08B5F2B8_1>(second);
            source->anchor.parent.root = pointer_cast<Object_08B5F2B8_1>(first);
            const Ptr<Object_08B5F174> destination_tail = destination->tree_header.leftmost.leftmost;
            const Ptr<Object_08B5F174> source_tail = source->anchor.leftmost.leftmost;
            destination->tree_header.leftmost.leftmost = source_tail;
            source->anchor.leftmost.leftmost = destination_tail;
            const Ptr<Object_08B5F174> source_end = source->anchor.rightmost.f0;
            const Ptr<Object_08B5F174> destination_end = destination->tree_header.rightmost.f0;
            destination->tree_header.rightmost.f0 = source_end;
            source->anchor.rightmost.f0 = destination_end;
            destination->tree_header.parent.root->parent = pointer_cast<Object_08B5F2B8_1>(destination_anchor);
            source->anchor.parent.root->parent = pointer_cast<Object_08B5F2B8_1>(source_anchor);
        }
    } else {
        const Ptr<Object_08C1CE44_first> second = pointer_cast<Object_08C1CE44_first>(source->anchor.parent.root);
        if (second != 0u) {
            destination->tree_header.parent.root = pointer_cast<Object_08B5F2B8_1>(second);
            destination->tree_header.leftmost.leftmost = source->anchor.leftmost.leftmost;
            destination->tree_header.rightmost.f0 = source->anchor.rightmost.f0;
            second->f4 = destination_anchor;
            source->anchor.rightmost.f0 = source_anchor;
            source->anchor.parent.root = 0u;
            source->anchor.leftmost.leftmost = source_anchor;
        }
    }
    const u32 destination_extra = destination->tree_header.entry.f0;
    const u32 source_extra = source->anchor.entry.f0;
    destination->tree_header.entry.f0 = source_extra;
    source->anchor.entry.f0 = destination_extra;
}

// insert_string_pointer_key(map, key): insert_unique for the string-keyed tree (header map + 4, root map[2], leftmost map[3], key at node[4]). The key's characters ([[key]]) walk down from the root with
// gt_libc_strcmp (a negative answer goes left, node[2], otherwise right, node[3]) to the last node s1. Going left from a node that is not the leftmost moves to its predecessor
// (get_previous_tree_node); when the node's key then compares below the key's (gt_libc_strcmp(node chars, key chars) < 0) or the tree is empty / the leftmost was reached,
// insert_string_pointer_node(map, 0, s1, key) inserts and the answer is {node, 1}; otherwise {node, 0}. The bool is a byte stored to the frame and read back as a word (v1 = that word, the three upper bytes
// being what the frame held before).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): going left from a node that is not the leftmost (the predecessor get_previous_tree_node and the comparison) and an equal key (the comparison not below 0: {node, 0}, no insertion); the compared cases insert after going right and at the leftmost node.
GT_FUNCTION(0x08C1CFD0u, insert_string_pointer_key, DoubleWord, (Game &game, Ptr<Object_08C1CF0C> map, Ptr<Object_08C1CF0C_3> key)) {
    GT_FRAME(0x30u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(map->tree_header.parent.root);
    Ptr<Object_08B5F174> parent = address_of(map->tree_header);
    bool went_left = true;  // the empty tree continues at the leftmost test with the header as the parent
    if (node != 0u) {
        const Ptr<u8> chars = key->f0->name;
        for (;;) {
            const Ptr<u8> node_chars = word(game, node->entry.f0);
            const u32 order = gt_libc_strcmp(game, chars, node_chars);
            went_left = (order >> 31) != 0u;
            const Ptr<Object_08B5F174> child = word(game, node + (went_left ? 8u : 0xCu));
            if (child == 0u) break;
            node = child;
        }
        parent = node;
    }
    bool insert = true;
    if (!went_left || parent != map->tree_header.leftmost.leftmost) {
        if (went_left) node = get_previous_tree_node(game, parent);
        const u32 order = gt_libc_strcmp(game, word(game, node->entry.f0), key->f0->name);
        insert = static_cast<s32>(order) < 0;
    }
    u32 flag = 0u;
    if (insert) {
        node = insert_string_pointer_node(game, map, 0u, parent, key);
        flag = 1u;
    }
    put8(game, frame.at(4u), static_cast<u8>(flag));
    return pair(node, word(game, frame.at(4u)));
}

GT_FUNCTION(0x08C1D0C8u, func_08C1D0C8, Word, (Game &)) {
    return data_08C8E98C;
}

GT_FUNCTION(0x08C1D0D4u, func_08C1D0D4, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C1D0DCu, stStructure_get_archive_byte_data, Word, (Game &game, Ptr<Object_08C1D0DC> self)) {
    return self->archive_byte_data;
}

GT_FUNCTION(0x08C1D0E4u, stStructure_set_archive_byte_data, Void, (Game &game, Ptr<Object_08C1D0E4> self, u32 value)) {
    self->archive_byte_data = value;
}

GT_FUNCTION(0x08C1D0ECu, func_08C1D0EC, Word, (Game &)) {
    return data_08C8E98C;
}

GT_FUNCTION(0x08C1D0F8u, func_08C1D0F8, Word, (Game &)) {
    return 44u;
}

// Whether the words at +0x10 and +0x14 differ.
GT_FUNCTION(0x08C1D198u, func_08C1D198, Word, (Game &game, Ptr<Object_08C1D198> self)) {
    const Ptr<Object_08B5F174> first = word(game, self + 0x10u);
    const Ptr<Object_08B5F174> second = word(game, self + 0x14u);
    return first != second ? 1u : 0u;
}

GT_FUNCTION(0x08C1D204u, Class_08CD1F30_destroy, Word, (Game &game, Ptr<Object_08C1D204> self)) {
    self->method_table = methods_08CD1F30;
    return gt_core_holder_destroy(game, address_of(self->core_holder));
}

GT_FUNCTION(0x08C1D218u, Class_08CD1F30_destroy_and_free, Void, (Game &game, Ptr<Object_08C1D204> self)) {
    self->method_table = methods_08CD1F30;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->core_holder));
    }
    operator_delete(game, self);
}

// destroy_structure_slot_holders(first, last): gt_core_holder_destroy(p) for each word p of [first, last).
GT_FUNCTION(0x08C1D3ACu, destroy_structure_slot_holders, Void, (Game &game, Ptr<u32> first, u32 last, u32)) {
    if (first == last) return;
    GT_FRAME(0x10u);
    u32 p = first;
    do {
        gt_core_holder_destroy(game, p);
        p += 4u;
    } while (last != p);
}

// fill_n_copies(dest, count, value): `count` times func_08A590CC(p, value) for a non-null p, p from dest advancing by 4 (as fill_construct_symbols_2 of batch 63).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count 0 (returns at once), a null p (the call is skipped, p still advances in the delay slot of the loop's bne; the routes always pass a set p).
GT_FUNCTION(0x08C1D3F0u, fill_n_copies, Void, (Game &game, u32 p, u32 count, u32 value)) {
    GT_FRAME(0x20u);
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (p != 0u) func_08A590CC(game, p, value);
        p += 4u;
    } while (count != done);
}

GT_FUNCTION(0x08C1D6E0u, func_08C1D6E0, DoubleWord, (Game &game, Ptr<Object_08C1D6E0> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C1D728u, destroy_structure_member_subtree, Void, (Game &game, u32 owner, Ptr<Object_08C1D728_1> node)) {
    if (node == 0u) return;
    GT_FRAME(0x20u);
    do {
        (void)destroy_structure_member_subtree(game, owner, node->fC);
        const Ptr<Object_08C1D728_1> left = node->f8;
        (void)gt_core_holder_destroy(game, node + 0x14u);
        (void)Symbol_release(game, address_of(node->symbol));
        free_memory(game, node);
        node = left;
    } while (node != 0u);
}

// define_member_by_symbol(a, _, c): define_member(a, value, c, -1, 0) with the value Symbol_copy makes, then destroyed.
GT_FUNCTION(0x08C1D7A4u, define_member_by_symbol, Void, (Game &game, Ptr<Object_0881B068> first, Ptr<u32> source, u32 third)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)Symbol_copy(game, &local_0, source);
    (void)define_member(game, first, &local_0, third, 0xFFFFFFFFu, 0u);
    Symbol_release(game, &local_0);
}

// destroy_string_holder_range(first, last): destroys the 8-byte entries [first, last) (nothing when they are equal: v0 stays): the holder at +4 (gt_core_holder_destroy) and the string at +0, released
// unless it is the shared empty one (exchange_and_add(data - 4, -1) <= 0 frees it with String_free_block(rep, &frame)).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty range (v0 stays), the shared empty string, and a release that frees the string (exchange_and_add answering 0 or less: String_free_block(rep, &frame)).
GT_FUNCTION(0x08C1DA0Cu, destroy_string_holder_range, Void, (Game &game, u32 entry, u32 last, u32)) {
    constexpr u32 kStringEmpty = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    if (entry == last) return;
    do {
        gt_core_holder_destroy(game, entry + 4u);
        const u32 chars = word(game, entry);
        entry += 8u;
        const u32 rep = chars - 0xCu;
        if (rep != kStringEmpty) {
            const u32 count = exchange_and_add(game, chars - 4u, 0xFFFFFFFFu);
            if (!(static_cast<s32>(count) > 0)) (void)String_free_block(game, rep);
        }
    } while (last != entry);
}

// fill_n_string_holder_entries(first, count, source): count times (a null element only advances): String_copy(element, source), then
// func_08A52A98(element + 4, source + 4); element += 8. v0 = the last result of the second call (v0 as it came when nothing was called).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count == 0 (beqz to the epilogue, v0 untouched) and a null element (beqz lands on the loop's bne, the delay slot `move a1, source` is dead there; r17 was already incremented and the element still advances 8 in the bne's delay slot).
GT_FUNCTION(0x08C1DA98u, fill_n_string_holder_entries, Void, (Game &game, u32 element, u32 count, Ptr<u32> source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (element != 0u) {
            GT_FRAME(0x20u);
            (void)String_copy(game, element, source);
            func_08A52A98(game, element + 4u, source + 4u);
        }
        element += 8u;
    } while (count != done);
}

GT_FUNCTION(0x08C1DB0Cu, Class_08CD1F48_destroy, Word, (Game &game, Ptr<Object_08C1D0C8> self)) {
    self->method_table = methods_08CD1F48;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->core_holder));
    }
    return func_08A5BB5C(game, address_of(self->method_table));
}

// Class_08CD1F48_destroy_and_free(this): vtable 0x08CD1F48, gt_core_holder_destroy(this + 12), func_08A5BB5C(this), the free of 24 bytes.
GT_FUNCTION(0x08C1DB44u, Class_08CD1F48_destroy_and_free, Void, (Game &game, Ptr<Object_08C1D0C8> self)) {
    self->method_table = methods_08CD1F48;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->core_holder));
        (void)func_08A5BB5C(game, address_of(self->method_table));
    }
    free_memory(game, self);
}

// func_XXXXXXXX (two-holder destructor): see two_holder_destructor.
GT_FUNCTION(0x08C1DD4Cu, Class_08CD1F18_destroy_and_free, Void, (Game &game, Ptr<Object_08C1D198> self)) {
    self->method_table = methods_08CD1F18;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, self + 8u);
        self->method_table = methods_08CD1F30;
        gt_core_holder_destroy(game, address_of(self->holder));
    }
    operator_delete(game, self);
}

// Class_08CD1F18_rebuild_positioned_symbol_node(this): a string-like object t at sp + 0x10 is made by ArrayObject_make(t, 2); with the owner o = this[0x14] and the parts p = this[8] and q = o[0x14] (a null one calls gt_core_null_object_check with its own message, then the original reads through it) the position s6 = p[0x1C] + q[0x10] (or p[0x18][0xC] + q[0x10] when
// p[0x1C] is zero) is computed; a new counted node n (allocate_memory(0x18, 4), SlotObject_construct, n[0] = D_08CB6B88, Symbol_copy(n + 0x14, o + 0x10)) is stored through Holder_copy into the slot s2 = t[0x14] with gt_core_holder_reset (when s2 differs from the temporary at sp + 0xC), the temporary is destroyed, construct_st_record(sp + 4, o[0x14] + 0xC, this[8] + 0x18, s6)
// and build_held_value_from_object(sp + 8, [sp + 4]) follow and s2 = t[0x14] + 4 takes sp[8]; the temporaries are destroyed; this + 4 takes t unless they are the same cell; this[0x14] = func_08B5F16C(this[0x14]); t is destroyed. v0 = the result of the last gt_core_holder_destroy.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (value == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {message});`; `if (slot != temp_a) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temp_a)});`; `if (second_slot != temp_c) (void)call_set(rt, ctx, 0x08A5BAD8u, {second_slot, word(rt, temp_c)});`; `if (self + 4u != text) (void)call_set(rt, ctx, 0x08A5BAD8u, {self + 4u, word(rt, text)});`
GT_FUNCTION(0x08C1DD98u, Class_08CD1F18_rebuild_positioned_symbol_node, Word, (Game &game, Ptr<Object_08C1D198> self)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, text, 0x10u);
    ArrayObject_make(game, &text, 2u);
    const Ptr<Object_08B5F174> owner = word(game, self + 0x14u);
    Ptr<Object_08C1DD98_head> part = self->part;  // s1
    const Ptr<Object_089F09EC_1> owner_field = owner + 0x14u;  // s5
    const auto check = [&](u32 value, u32 message) {
        if (value == 0u) (void)gt_core_null_object_check(game);
    };
    check(part, text_08CAF5E0);
    u32 inner = owner->entry.key;  // s0
    check(inner, text_08CAF594);
    inner = word(game, inner + 0x10u);
    u32 base = part->f1C;  // v0
    u32 position = base + inner;        // s6
    if (base == 0u) {
        part = part->f18;
        check(part, text_08CAF540);
        base = part->base;
        position = base + inner;
    }
    const Ptr<Object_08B5F174> slot_owner = word(game, self + 0x14u);  // s1
    const u32 slot = word(game, text + 0x14u);  // s2, the delay slot of the jal
    const Ptr<hSymbol> block = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(block));
    block->method_table = pointer_cast<u8>(methods_of_hSymbol);  // the delay slot of the next jal
    Symbol_copy(game, address_of(block->symbol_value), slot_owner + 0x10u);
    GT_LOCAL(u32, temp_a, 0xCu);
    local_0 = block;  // the delay slot of the jal
    Holder_copy(game, &temp_a, address_of(local_0));
    if (slot != address_of(temp_a)) (void)gt_core_holder_reset(game, slot, temp_a);
    gt_core_holder_destroy(game, &temp_a);
    const Ptr<Object_08C1DD98_current> current = text;  // v0
    const Ptr<Object_08A7A0D8_object> sink_owner = pointer_cast<Object_08A7A0D8_object>(owner_field->string_data);  // s1
    const u32 second_slot = current->slots + 4u;  // s2
    check(sink_owner, text_08CAF594);
    const Ptr<Object_08C1DD98_head> head = self->part;  // s0
    check(head, text_08CAF5E0);
    GT_LOCAL(u32, temp_b, 4u);
    GT_LOCAL(u32, temp_c, 8u);
    construct_st_record(game, address_of(temp_b), address_of(sink_owner->fC), address_of(head->f18), position);
    const Ptr<Object_08A54104_1> result = temp_b;
    check(result, text_08CAF5E0);
    build_held_value_from_object(game, pointer_cast<stArray>(&temp_c), result);
    if (second_slot != address_of(temp_c)) (void)gt_core_holder_reset(game, second_slot, temp_c);
    gt_core_holder_destroy(game, &temp_c);
    gt_core_holder_destroy(game, &temp_b);
    if (self + 4u != address_of(text)) (void)gt_core_holder_reset(game, self + 4u, text);
    const Ptr<Object_08B5F174> renewed = func_08B5F16C(game, word(game, self + 0x14u));
    put(game, self + 0x14u, renewed);
    return gt_core_holder_destroy(game, &text);
}

GT_FUNCTION(0x08C1DFA0u, func_08C1DFA0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C1DFB0u, Class_08CD1F68_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C1DFECu, hShort_empty_text, Word, (Game &)) {
    return data_empty_text_26;
}

GT_FUNCTION(0x08C1DFF8u, hShort_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C1E000u, hShort_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1E008u, hShort_number_rank, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C1E010u, func_08C1E010, Word, (Game &game)) {
    return g_named_entry_kind_13;
}

GT_FUNCTION(0x08C1E01Cu, hShort_set_hshort_holder_value, Word, (Game &game, Ptr<hShort> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C1E0A0u, hShort_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1E0A8u, hShort_byte_count, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C1E0B0u, hShort_get_class, Word, (Game &game, Ptr<hShort> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hShort_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1E0CCu, func_08C1E0CC, Word, (Game &)) {
    return data_08C8E9D8;
}

GT_FUNCTION(0x08C1E0D8u, func_08C1E0D8, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C1E0E0u, func_08C1E0E0, Word, (Game &)) {
    return data_08C8E9DC;
}

GT_FUNCTION(0x08C1E0ECu, func_08C1E0EC, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C1E0F4u, func_08C1E0F4, Word, (Game &)) {
    return data_08C8E9DC;
}

GT_FUNCTION(0x08C1E100u, func_08C1E100, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C1E108u, func_08C1E108, DoubleWord, (Game &game, Ptr<Object_08C1E108> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C1E21Cu, func_08C1E21C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C1E22Cu, Class_08CD2120_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C1E370u, register_st_record_callback, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C1E370_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8EA0C;
    const u32 static_lo = method_08C8EA08[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return func_08C1E268(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C1E3B8u, Class_08CD2188_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD2188;
    return methods_08CD2188;
}

GT_FUNCTION(0x08C1E3C8u, Class_08CD2188_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD2188;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1E3D8u, func_08C1E3D8, Void, (Game &game, Ptr<Object_08A58910> self)) {
    self->method_table = pointer_cast<Object_08A58928_table>(methods_08CD2188);
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1E3E8u, func_08C1E3E8, Word, (Game &game, Ptr<Object_08A58910> self)) {
    self->method_table = pointer_cast<Object_08A58928_table>(methods_08CD2188);
    return methods_08CD2188;
}

GT_FUNCTION(0x08C1E3F8u, hByte_empty_text, Word, (Game &)) {
    return data_empty_text_27;
}

GT_FUNCTION(0x08C1E404u, hByte_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C1E40Cu, hByte_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1E414u, hByte_number_rank, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C1E41Cu, func_08C1E41C, Word, (Game &game)) {
    return g_named_entry_kind_14;
}

GT_FUNCTION(0x08C1E428u, hByte_set_hbyte_holder_value, Word, (Game &game, Ptr<hByte> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C1E4ACu, hByte_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1E4B4u, hByte_byte_count, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1E4BCu, hByte_get_class, Word, (Game &game, Ptr<hByte> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hByte_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1E4D8u, stArray_get_archive_byte_data, Word, (Game &game, Ptr<stArray> self)) {
    return self->archive_byte_data;
}

GT_FUNCTION(0x08C1E4E0u, stArray_set_archive_byte_data, Void, (Game &game, Ptr<stArray> self, u32 value)) {
    self->archive_byte_data = value;
}

GT_FUNCTION(0x08C1E4E8u, func_08C1E4E8, Word, (Game &)) {
    return data_08C8EA38;
}

GT_FUNCTION(0x08C1E4F4u, func_08C1E4F4, Word, (Game &)) {
    return 44u;
}

// Whether the index at +0x10 is below the size the virtual of the object at +8 returns.
GT_FUNCTION(0x08C1E594u, Class_08CD22B8_is_index_in_range, Word, (Game &game, Ptr<Object_08C1E594> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C1E594_object> object = self->f8;
    const u32 index = word(game, self + 0x10u);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08C1E594_table> table = object->table;
    const u32 size = call_pointer(game, table->size_method, {object}).v0;
    return index < size ? 1u : 0u;
}

GT_FUNCTION(0x08C1E5ECu, func_08C1E5EC, DoubleWord, (Game &game, Ptr<Object_08C1E5EC> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C1EB60u, Class_08CD22B8_destroy_and_free, Void, (Game &game, Ptr<Object_08C1E594> self)) {
    self->method_table = methods_08CD22B8;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, self + 8u);
        self->method_table = methods_08CD1F30;
        gt_core_holder_destroy(game, address_of(self->element));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1EBACu, func_08C1EBAC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C1EBBCu, Class_08CD22D0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C1EBF8u, hStringStream_empty_text, Word, (Game &)) {
    return table_08C8EA6C;
}

GT_FUNCTION(0x08C1EC04u, hStringStream_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C1EC0Cu, hStringStream_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1EC14u, hStringStream_get_class, Word, (Game &game, Ptr<hStringStream> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hStringStream_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1EC30u, hThreadGroup_empty_text, Word, (Game &)) {
    return table_08C8EA6C;
}

GT_FUNCTION(0x08C1EC3Cu, hThreadGroup_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C1EC44u, hThreadGroup_get_class, Word, (Game &game, Ptr<hThreadGroup> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hThreadGroup_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1F09Cu, func_08C1F09C, Word, (Game &)) {
    return data_08C8EA74;
}

GT_FUNCTION(0x08C1F0A8u, func_08C1F0A8, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C1F0B0u, func_08C1F0B0, Word, (Game &)) {
    return data_08C8EA78;
}

GT_FUNCTION(0x08C1F0BCu, func_08C1F0BC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C1F188u, func_08C1F188, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C1F198u, Class_08CD25B8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C1F298u, func_08C1F298, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08C1F298_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8EA90;
    const u32 static_lo = method_08C8EA8C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C1F1D4(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C1F2E0u, func_08C1F2E0, Word, (Game &)) {
    return data_08C8EBCC;
}

GT_FUNCTION(0x08C1F2ECu, func_08C1F2EC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C1F3B8u, func_08C1F3B8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C1F3C8u, Class_08CD2600_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C1F4C8u, func_08C1F4C8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08C1F4C8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8EBE4;
    const u32 static_lo = method_08C8EBE0[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C1F404(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C1F570u, hLocalVariable_empty_text, Word, (Game &)) {
    return data_empty_text_17;
}

GT_FUNCTION(0x08C1F57Cu, hLocalVariable_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C1F584u, func_08C1F584, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1F58Cu, hLocalVariable_get_class, Word, (Game &game, Ptr<hLocalVariable> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hLocalVariable_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1F5A8u, hModuleVariable_empty_text, Word, (Game &)) {
    return data_empty_text_17;
}

GT_FUNCTION(0x08C1F5B4u, hModuleVariable_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C1F5BCu, func_08C1F5BC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1F5C4u, func_08C1F5C4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1F5CCu, hModuleVariable_get_class, Word, (Game &game, Ptr<hModuleVariable> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hModuleVariable_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1F5F8u, func_08C1F5F8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C1F600u, Class_08CD3638_destroy, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08C1F610u, Class_08CD3638_destroy_and_free, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// Replaces the upper 24 bits of the word at +4.
GT_FUNCTION(0x08C1F624u, func_08C1F624, Word, (Game &game, Ptr<Object_08C1F624> self, u32 upper_bits)) {
    const u32 value = (self->low_byte & 0xFFu) | (upper_bits << 8);
    self->low_byte = value;
    return value;
}

GT_FUNCTION(0x08C1F634u, release_if_not_null, Void, (Game &game, Ptr<Object_08C1F634> object)) {
    if (object == 0u) return;
    {
        const Ptr<Object_08C1F634_table> table = object->table;
        const u32 method = table->method;
        call_address(game, method, {object});
    }
}

GT_FUNCTION(0x08C1F654u, func_08C1F654, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C1F65Cu, func_08C1F65C, Word, (Game &)) {
    return 1u;
}

// Copies the word at self+4 to object+0x30.
GT_FUNCTION(0x08C1F664u, func_08C1F664, Word, (Game &game, Ptr<Object_08C1F65C> self, Ptr<Object_08C1F664_1> object)) {
    const u32 value = self->f4;
    object->f30 = value;
    return value;
}

GT_FUNCTION(0x08C1F670u, func_08C1F670, Word, (Game &)) {
    return 2u;
}

// Copies the word at +8 into the object object refers to.
GT_FUNCTION(0x08C1F678u, func_08C1F678, Word, (Game &game, Ptr<Object_08C1F670> self, Ptr<Object_08C1F678_1> object)) {
    const Ptr<Object_08C1F678_target> target = object->target;
    const u32 value = self->f8;
    target->f1C = value;
    return value;
}

GT_FUNCTION(0x08C1F688u, func_08C1F688, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F690u, func_08C1F690, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F698u, func_08C1F698, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F6A0u, func_08C1F6A0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F6A8u, func_08C1F6A8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F6B0u, func_08C1F6B0, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F6B8u, func_08C1F6B8, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C1F6C0u, func_08C1F6C0, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F6C8u, func_08C1F6C8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F6D0u, func_08C1F6D0, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F6D8u, func_08C1F6D8, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C1F6E0u, func_08C1F6E0, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F6E8u, func_08C1F6E8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F6F0u, func_08C1F6F0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F6F8u, func_08C1F6F8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F700u, func_08C1F700, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F708u, func_08C1F708, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C1F710u, func_08C1F710, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F718u, func_08C1F718, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F720u, func_08C1F720, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F728u, func_08C1F728, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F730u, func_08C1F730, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F738u, func_08C1F738, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F740u, func_08C1F740, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F748u, func_08C1F748, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F750u, func_08C1F750, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F758u, func_08C1F758, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F760u, func_08C1F760, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F768u, func_08C1F768, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F770u, func_08C1F770, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F778u, func_08C1F778, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C1F780u, func_08C1F780, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F788u, func_08C1F788, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F790u, func_08C1F790, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F798u, func_08C1F798, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F7A0u, func_08C1F7A0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F7A8u, func_08C1F7A8, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F7B0u, func_08C1F7B0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F7B8u, func_08C1F7B8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F7C0u, func_08C1F7C0, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F7C8u, func_08C1F7C8, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F7D0u, func_08C1F7D0, Word, (Game &)) {
    return 12u;
}

// Forwards a1 with the word at +8.
GT_FUNCTION(0x08C1F7D8u, func_08C1F7D8, Void, (Game &game, Ptr<Object_08A61714> self, Ptr<Object_08A61584> a1)) {
    const u32 value = self->f8;
    func_08A615D4(game, a1, value);
}

GT_FUNCTION(0x08C1F7E8u, func_08C1F7E8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F7F0u, func_08C1F7F0, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F7F8u, func_08C1F7F8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F800u, func_08C1F800, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F808u, func_08C1F808, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F810u, func_08C1F810, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F818u, func_08C1F818, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F820u, func_08C1F820, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F828u, func_08C1F828, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C1F860u, func_08C1F860, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C1F868u, func_08C1F868, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C1F870u, func_08C1F870, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C1F878u, func_08C1F878, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F880u, func_08C1F880, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F888u, func_08C1F888, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F890u, func_08C1F890, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F898u, func_08C1F898, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F8A0u, func_08C1F8A0, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F8A8u, func_08C1F8A8, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F8B0u, func_08C1F8B0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F8B8u, func_08C1F8B8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F8C0u, func_08C1F8C0, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F8C8u, func_08C1F8C8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F8D0u, func_08C1F8D0, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F8D8u, func_08C1F8D8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F8E0u, func_08C1F8E0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F8E8u, func_08C1F8E8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F8F0u, func_08C1F8F0, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F8F8u, func_08C1F8F8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F900u, func_08C1F900, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F908u, func_08C1F908, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F910u, func_08C1F910, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F918u, func_08C1F918, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F920u, func_08C1F920, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F928u, func_08C1F928, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F930u, func_08C1F930, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F938u, func_08C1F938, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F940u, func_08C1F940, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F948u, func_08C1F948, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F950u, func_08C1F950, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F958u, func_08C1F958, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F960u, func_08C1F960, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F968u, func_08C1F968, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F970u, hVoid_empty_text, Word, (Game &)) {
    return data_empty_text_17;
}

GT_FUNCTION(0x08C1F97Cu, hVoid_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C1F984u, hVoid_get_class, Word, (Game &game, Ptr<hVoid> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hVoid_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1F9A0u, func_08C1F9A0, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1F9A8u, func_08C1F9A8, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F9B0u, func_08C1F9B0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1F9B8u, func_08C1F9B8, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1F9C0u, func_08C1F9C0, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F9C8u, func_08C1F9C8, Word, (Game &)) {
    return 16u;
}

GT_FUNCTION(0x08C1F9D0u, hDouble_empty_text, Word, (Game &)) {
    return data_empty_text_17;
}

GT_FUNCTION(0x08C1F9DCu, hDouble_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C1F9E4u, hDouble_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1F9ECu, hDouble_number_rank, Word, (Game &)) {
    return 10u;
}

GT_FUNCTION(0x08C1F9F4u, func_08C1F9F4, Word, (Game &game)) {
    return g_08CDF7D8;
}

GT_FUNCTION(0x08C1FA00u, hDouble_assign_from_value, Word, (Game &game, Ptr<hDouble> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C1FA30u, hDouble_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1FA38u, hDouble_byte_count, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1FA40u, hDouble_get_class, Word, (Game &game, Ptr<hDouble> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hDouble_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1FA5Cu, func_08C1FA5C, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1FA64u, func_08C1FA64, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FA6Cu, func_08C1FA6C, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FA74u, hElementVariable_empty_text, Word, (Game &)) {
    return data_empty_text_17;
}

GT_FUNCTION(0x08C1FA80u, hElementVariable_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C1FA88u, func_08C1FA88, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C1FA90u, hElementVariable_get_class, Word, (Game &game, Ptr<hElementVariable> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hElementVariable_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1FAACu, func_08C1FAAC, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1FAB4u, func_08C1FAB4, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FABCu, func_08C1FABC, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FAC4u, func_08C1FAC4, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1FACCu, func_08C1FACC, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FAD4u, func_08C1FAD4, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1FADCu, func_08C1FADC, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FAE4u, func_08C1FAE4, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08C1FAECu, func_08C1FAEC, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C1FAF4u, func_08C1FAF4, Void, (Game &)) {
}

GT_FUNCTION(0x08C1FAFCu, func_08C1FAFC, Void, (Game &)) {
}

// func_08C1F664 with other constants:
GT_FUNCTION(0x08C1FB04u, func_08C1FB04, Word, (Game &game, Ptr<Object_08A61800> self, Ptr<Object_08C1FB04_1> object)) {
    const u32 value = self->string;
    object->f14 = value;
    return value;
}

GT_FUNCTION(0x08C1FBC4u, func_08C1FBC4, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C1FC00u, func_08C1FC00, Void, (Game &, u32 cursor, Ptr<Object_08C1FC00_1> last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C1FC40u, func_08C1FC40, Void, (Game &, Ptr<Object_08C1FC40> cursor, Ptr<Object_08C1FC40> last)) {
    while (cursor != last) ++cursor;
}

// Copies the 12-byte records from a0 up to a1 to the destination a2 (skipped when it is null), both advancing; v0 is the destination's end.
GT_FUNCTION(0x08C1FC50u, copy_twelve_byte_records, Word, (Game &game, Ptr<Object_08C1FC40> source, Ptr<Object_08C1FC40> end, Ptr<Object_08C1FC40> destination)) {
    if (source != end) {
        do {
            const Ptr<Object_08C1FC40> next = source + 0xCu;
            if (destination != 0u) {
                const u32 word_at_8 = source->records[0u].f8;
                const u32 word_at_0 = source->records[0u].f0;
                const u32 word_at_4 = source->records[0u].f4;
                destination->records[0u].f8 = word_at_8;
                destination->records[0u].f0 = word_at_0;
                destination->records[0u].f4 = word_at_4;
            }
            source = next;
            ++destination;
        } while (source != end);
    }
    return destination;
}

// Class_08CD3570_call_object_method_for_result(this, handle): s = func_08A6158C(handle); o = *func_08A6158C(handle) (null: the assert gt_core_null_object_check); the frame gets a holder from o's slot
// 0x70 (frame, o, s), which is handed to func_08A61584(handle, &holder) and released. v0 / v1 / f0 are the release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the null object (the assert, then the code goes on with a
// null object).
GT_FUNCTION(0x08C1FE90u, Class_08CD3570_call_object_method_for_result, Word, (Game &game, u32, Ptr<Object_08A61584> handle)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    const u32 first = func_08A6158C(game, handle);
    const Ptr<Object_08C1FE90_second> second = func_08A6158C(game, handle);
    const Ptr<Object_08C1FE90_object> object = second->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 function = object->method_table->f70;
    call_pointer(game, function, {address_of(local_0), object, first});
    func_08A61584(game, handle, &local_0);
    return gt_core_holder_destroy(game, &local_0.holder);
}

// Class_08CD30D8_call_method_with_two_words(this, key): holder = func_08A6159C(key, 2); object = the word at func_08A61594(key) (gt_core_null_object_check(0x08CB0284) first when null);
// then vtable[40](object, holder, holder + 4) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null object (the gt_core_null_object_check call, and the
// tail call goes on with the null object).
GT_FUNCTION(0x08C1FF70u, Class_08CD30D8_call_method_with_two_words, Word, (Game &game, u32, Ptr<Object_08A61584> key)) {
    u32 holder;
    u32 object;
    {
        GT_FRAME(0x10u);
        holder = func_08A6159C(game, key, 2u);
        object = Ptr<Object_08C1FF70_given>(func_08A61594(game, key))->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
    }
    return call_slot(game, object, 160u, {object, holder, holder + 4u}).v0;
}

GT_FUNCTION(0x08C1FFDCu, Class_08CD2FE8_pass_value_to_object, Word, (Game &game, u32, Ptr<Object_08A61584> handle)) {
    // Passes the converted value to the target object's virtual +0xE8, then tail-calls on the two.
    GT_FRAME(0x20);
    const Ptr<Object_08C1FFDC_holder> holder = func_08A6158C(game, handle);
    const u32 value = func_08A6158C(game, handle);
    const Ptr<Object_08C1FFDC_object> object = holder->f0;
    if (object == 0) gt_core_null_object_check(game);
    const Ptr<Object_08C1FFDC_table> table = object->table;
    call_pointer(game, table->method, {object, value});
    frame.close();
    return func_08A61584(game, handle, pointer_cast<Object_08A61584_1>(holder));
}

} // namespace gt::game
