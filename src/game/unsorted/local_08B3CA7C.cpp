// Functions that share the helpers of this file.
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

inline void copy_bytes(Game &game, u32 destination, u32 source, s32 count) {
    for (s32 i = 0; i < count; i++)
        put8(game, destination + static_cast<u32>(i), u8_at(game, source + static_cast<u32>(i)));
}

inline void push_node(Game &game, u32 list, u32 buffer, s32 length, u32 low, u32 high, u32 flag) {
    const u32 node = static_cast<u32>(gt_libc_malloc(game, 0x1Cu));
    if (node + 8u != 0u) {
        put(game, node + 0x0Cu, low);
        put(game, node + 0x10u, high);
        put8(game, node + 8u, flag);
        put(game, node + 0x14u, 0u);
        put(game, node + 0x18u, static_cast<u32>(length));
        if (length > 0) {
            const u32 copy = static_cast<u32>(operator_new_array(game, static_cast<u32>(length)));
            put(game, node + 0x14u, copy);
            copy_bytes(game, copy, buffer, length);
        }
    }
    ListNode_hook(game, node, list);
}

inline void push_copied_node(Game &game, u32 list, u32 buffer, s32 length, u32 low, u32 high, u32 flag) {
    u32 staged = 0u;
    if (length > 0) {
        staged = static_cast<u32>(operator_new_array(game, static_cast<u32>(length)));
        copy_bytes(game, staged, buffer, length);
    }
    const u32 node = static_cast<u32>(gt_libc_malloc(game, 0x1Cu));
    if (node + 8u != 0u) {
        put(game, node + 0x0Cu, low);
        put(game, node + 0x10u, high);
        put8(game, node + 8u, flag);
        put(game, node + 0x14u, 0u);
        put(game, node + 0x18u, static_cast<u32>(length));
        if (length > 0) {
            const u32 copy = static_cast<u32>(operator_new_array(game, static_cast<u32>(length)));
            put(game, node + 0x14u, copy);
            copy_bytes(game, copy, staged, length);
        }
    }
    ListNode_hook(game, node, list);
    if (staged != 0u) operator_delete_array(game, staged);
}

} // namespace

// The gather pass of the visibility/target selection (output is the caller's list, mask_holder points at the mask word).
// For each of the object's (object+0x10) slots whose bit is set in *mask_holder, follow the slot array's +0xC chain and
// drop an entry whose +0x4 owner is the shared object at 0x08D694D8, whose owner answers its vtable +8 like the shared
// object does and is then rejected by its vtable +0xC, or whose vtable +0x18 answers non-zero. A survivor's vtable +0x14
// fills a flag byte and a vector of 8-byte (lo, hi) pairs; those pairs become nodes on a temporary list, one bit buffer
// each. The nodes' ranges are merged with the running range, the peeled left/right neighbours become further nodes
// (flag 0), each surviving node's bit buffer is OR-ed into the running one, and the results are appended to output: the
// flag-0 nodes through 0x08B3B900, the others through 0x08B3A778, and one combined node at the end.
//
// A node is 0x1C bytes: next +0, prev +4, flag byte +8, lo +0xC, hi +0x10, bit buffer +0x14, buffer length +0x18.
// 0x08B35DA0(0x1C) allocates it, 0x08B6461C(n) a buffer, 0x08B5C078(node, header) links it at the end of a list and
// 0x08C52288(header) destroys one ({next at +0, prev at +4}, the header is its own marker).
GT_FUNCTION(0x08B3CA7Cu, gather_masked_slot_ranges, Void, (Game &game, Ptr<Object_08B37B34> object, Ptr<Object_089613A8> output, Ptr<Object_08B3CA7C_2> mask_holder)) {
    GT_FRAME(0xA0u);

    // One bit per gathered id, sized from the global bit count at 0x08D694E4: (count / 8, signed, rounded toward zero)
    // plus one byte, which is also every node's buffer length.
    const s32 bit_count = static_cast<s32>(g_element_bit_count);
    const s32 byte_count = ((bit_count < 0 ? bit_count + 7 : bit_count) >> 3) + 1;
    const Ptr<Object_088AFB3C_next> buffer_size = static_cast<u32>(byte_count);
    Ptr<u8> bits = 0u;
    if (byte_count > 0) {
        bits = static_cast<u32>(operator_new_array(game, buffer_size));
        for (s32 k = 0; k < byte_count; k++) bits[k] = 0u;
    }

    const u32 list_a = frame.at(0x0Cu);
    const u32 list_b = frame.at(0x14u);
    put(game, list_a, list_a);
    put(game, list_a + 4u, list_a);
    put(game, list_b, list_b);
    put(game, list_b + 4u, list_b);
    s32 bounds_low = 0;
    s32 bounds_high = 0;
    const u32 combined_flag = 1u;

    // The slot loop. The count and the mask word are re-read every iteration, as the asm does.
    for (s32 i = 0;; i++) {
        if (!(i < static_cast<s32>(object->count))) break;
        const Ptr<u8> masks = mask_holder->masks;
        const u32 byte_index = static_cast<u32>((i < 0 ? i + 7 : i) >> 3);
        if (((u32(masks[byte_index]) >> (static_cast<u32>(i) & 7u)) & 1u) == 0u) continue;
        for (Ptr<Object_08B3CA7C_entry> entry = pointer_cast<Object_08B3CA7C_entry>(object->entries[i].head); entry != 0u;
             entry = entry->fC) {
            const Ptr<Object_08B3CA7C_final_owner> owner = entry->owner;
            const u32 shared = g_08D694D8;
            if (owner == shared) continue;
            // The asm reads the owner's vtable in a delay slot, before the null test, and re-reads the owner (and its
            // vtable) after the calls — a virtual may replace the entry's owner.
            Ptr<Object_08B3CA7C_vtable> vtable = owner->vtable;
            Ptr<Object_08B3CA7C_final_owner> final_owner = owner;
            if (owner != 0u && shared != 0u) {
                const u32 left = call_pointer(game, vtable->left_getter, {owner}).v0;
                const Ptr<Object_08B3CA7C_other> other = g_08D694D8;
                const u32 right = call_pointer(game, other->f0->f8, {other}).v0;
                const Ptr<Object_08B3CA7C_final_owner> refreshed = entry->owner;
                if (left != right) {
                    vtable = refreshed->vtable;
                    final_owner = refreshed;
                } else {
                    const u32 verdict = call_pointer(game, refreshed->vtable->fC, {refreshed, g_08D694D8}).v0;
                    if (verdict != 0u) continue;
                    final_owner = entry->owner;
                    vtable = final_owner->vtable;
                }
            }
            if (call_pointer(game, vtable->f18, {final_owner}).v0 != 0u) continue;

            // The survivor's own id (read before the vtable call, as the delay slot does) and, after it, the bit
            // index and mask (signed / 8 and signed % 8, then sign-extended to a byte).
            const u32 id = entry->id;
            const u32 list_c = frame.at(0x1Cu);
            put(game, list_c, list_c);
            put(game, list_c + 4u, list_c);
            const u32 gathered = frame.at(0x24u);
            put(game, gathered + 0u, 0u);
            put(game, gathered + 4u, 0u);
            put(game, gathered + 8u, 0u);
            {
                const Ptr<Object_08B3CA7C_final_owner> owner_now = entry->owner;
                call_virtual(game, owner_now, 0x14u, {owner_now, frame.at(1u), gathered});
            }
            const s32 id_signed = static_cast<s32>(id);
            const s32 id_byte = (id_signed < 0 ? id_signed + 7 : id_signed) >> 3;
            const u32 shifted = 1u << (static_cast<u32>(id_signed % 8) & 31u);
            const u32 id_mask =
                static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(static_cast<std::uint8_t>(shifted))));

            // Each gathered pair becomes a node with its own buffer; the scratch buffer carries only the survivor's bit.
            for (u32 k = 0;; k++) {
                const Ptr<Object_08B3CA7C_begin> begin = word(game, gathered + 0u);
                const u32 end = word(game, gathered + 4u);
                const s32 elements = static_cast<s32>(end - begin) >> 3;
                if (!(k < static_cast<u32>(elements))) break;
                const Ptr<Object_08B3CA7C_begin> element = begin + k * 8u;
                const Ptr<Object_08B5F174> low = element->low;
                const Ptr<Object_08838DA8_1> high = element->high;
                const u32 flag = u8_at(game, frame.at(1u));
                const s32 element_bits = static_cast<s32>(g_element_bit_count);
                const u32 element_size = static_cast<u32>(((element_bits < 0 ? element_bits + 7 : element_bits) >> 3) + 1);
                Ptr<u8> scratch = 0u;
                if (static_cast<s32>(element_size) > 0) {
                    scratch = static_cast<u32>(operator_new_array(game, element_size));
                    for (u32 z = 0; z < element_size; z++) scratch[z] = 0u;
                }
                const Ptr<u8> at = address_of(scratch[id_byte]);
                *at |= id_mask;
                push_node(game, list_c, scratch, static_cast<s32>(element_size), low, high, flag);
                if (scratch != 0u) operator_delete_array(game, scratch);
            }

            // The walk 0x08C4F124 does (a no-op beyond advancing a0 to a1) then the temporary vector is released.
            func_08C4F124(game, word(game, gathered), word(game, gathered + 4u));
            if (word(game, gathered) != 0u) gt_libc_free(game, word(game, gathered));

            // Only list C has nodes: its first node's range is the result so far (the asm copies its buffer into a
            // temporary and releases it again).
            if (word(game, list_a) == list_a && word(game, list_b) == list_b && word(game, list_c) != list_c) {
                const Ptr<Object_08B3CA7C_node> node = word(game, list_c);
                const s32 size = static_cast<s32>(node->f18);
                Ptr<u8> copy = 0u;
                if (size > 0) {
                    copy = static_cast<u32>(operator_new_array(game, static_cast<u32>(size)));
                    copy_bytes(game, copy, node->f14, size);
                }
                bounds_low = static_cast<s32>(node->fC);
                bounds_high = static_cast<s32>(node->f10);
                if (copy != 0u) operator_delete_array(game, copy);
            }

            // List C's nodes: grow the range with each, and sort each range node into A (flag 0) or B.
            for (Ptr<Object_08B3CA7C_node_v2> node = word(game, list_c); node != list_c; node = node->f0) {
                const s32 low = static_cast<s32>(node->fC);
                const s32 high = static_cast<s32>(node->f10);
                const u32 flag = node->f8;
                bounds_low = low < bounds_low ? low : bounds_low;
                bounds_high = high > bounds_high ? high : bounds_high;
                push_node(game, flag != 0u ? list_b : list_a, node->f14, static_cast<s32>(node->f18), static_cast<u32>(low), static_cast<u32>(high), flag);
            }
            free_circular_list(game, list_c);
        }
    }

    // List B's nodes: the parts below / above the accumulated range become new flag-0 nodes on list A, and their bit
    // buffers are OR-ed into the running one.
    if (word(game, list_b) != list_b) {
        const s32 low_bound = bounds_low;
        for (Ptr<Object_08B3CA7C_node_v3> node = word(game, list_b); node != list_b; node = node->f0) {
            const s32 node_low = static_cast<s32>(node->fC);
            if (low_bound < node_low) {
                push_copied_node(game, list_a, node->f14, static_cast<s32>(node->f18), static_cast<u32>(low_bound), static_cast<u32>(node_low - 1), 0u);
            }
            const s32 node_high = static_cast<s32>(node->f10);
            const s32 high_bound = bounds_high;
            if (node_high < high_bound) {
                push_copied_node(game, list_a, node->f14, static_cast<s32>(node->f18), static_cast<u32>(node_high + 1), static_cast<u32>(high_bound), 0u);
            }
            // bits = bits | node buffer, through a copy the asm allocates, frees, re-allocates and copies again.
            Ptr<u8> merged = 0u;
            if (static_cast<s32>(buffer_size) > 0) {
                merged = static_cast<u32>(operator_new_array(game, buffer_size));
                copy_bytes(game, merged, bits, byte_count);
                const Ptr<u8> node_buffer = node->f14;
                for (u32 z = 0; z < buffer_size; z++)
                    merged[z] |= node_buffer[z];
            }
            if (bits != 0u) operator_delete_array(game, bits);
            bits = 0u;
            if (static_cast<s32>(buffer_size) > 0) {
                bits = static_cast<u32>(operator_new_array(game, buffer_size));
                copy_bytes(game, bits, merged, byte_count);
            }
            if (merged != 0u) operator_delete_array(game, merged);
        }
    }

    // List A first (0x08B3B900), then list B (0x08B3A778), then the combined range node.
    for (Ptr<Object_08B3CA7C_node_v4> node = word(game, list_a); node != list_a; node = node->f0)
        insert_range_into_list(game, output, address_of(node->f8));
    for (Ptr<Object_08B3CA7C_node_v5> node = word(game, list_b); node != list_b; node = node->f0)
        merge_range_into_list(game, output, address_of(node->f8));
    const Ptr<Object_08B5F174> combined = static_cast<u32>(gt_libc_malloc(game, 0x1Cu));
    if (combined + 8u != 0u) {
        combined->rightmost.f0 = static_cast<u32>(bounds_low);
        combined->entry.f0 = static_cast<u32>(bounds_high);
        put8(game, combined + 8u, combined_flag);
        combined->entry.key = 0u;
        // The length store sits in the delay slot of the `blez`: it happens even when no buffer is allocated.
        combined->entry.f8 = buffer_size;
        if (static_cast<s32>(buffer_size) > 0) {
            const Ptr<u8> copy = static_cast<u32>(operator_new_array(game, buffer_size));
            combined->entry.key = copy;
            copy_bytes(game, copy, bits, byte_count);
        }
    }
    ListNode_hook(game, pointer_cast<Object_089613A8>(combined), output);
    if (bits != 0u) operator_delete_array(game, bits);
    free_circular_list(game, list_b);
    free_circular_list(game, list_a);
}

} // namespace gt::game
