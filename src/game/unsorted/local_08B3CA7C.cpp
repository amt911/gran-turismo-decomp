// Functions that share the helpers of this file.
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
            const u32 copy = static_cast<u32>(func_08B6461C(game, static_cast<u32>(length)));
            put(game, node + 0x14u, copy);
            copy_bytes(game, copy, buffer, length);
        }
    }
    func_08B5C078(game, node, list);
}

inline void push_copied_node(Game &game, u32 list, u32 buffer, s32 length, u32 low, u32 high, u32 flag) {
    u32 staged = 0u;
    if (length > 0) {
        staged = static_cast<u32>(func_08B6461C(game, static_cast<u32>(length)));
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
            const u32 copy = static_cast<u32>(func_08B6461C(game, static_cast<u32>(length)));
            put(game, node + 0x14u, copy);
            copy_bytes(game, copy, staged, length);
        }
    }
    func_08B5C078(game, node, list);
    if (staged != 0u) func_08B61FC0(game, staged);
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
GT_FUNCTION(0x08B3CA7Cu, func_08B3CA7C, Void, (Game &game, u32 object, u32 output, u32 mask_holder)) {
    Frame frame(game, 0xA0u);

    // One bit per gathered id, sized from the global bit count at 0x08D694E4: (count / 8, signed, rounded toward zero)
    // plus one byte, which is also every node's buffer length.
    const s32 bit_count = static_cast<s32>(word(game, 0x08D694E4u));
    const s32 byte_count = ((bit_count < 0 ? bit_count + 7 : bit_count) >> 3) + 1;
    const u32 buffer_size = static_cast<u32>(byte_count);
    u32 bits = 0u;
    if (byte_count > 0) {
        bits = static_cast<u32>(func_08B6461C(game, buffer_size));
        for (s32 k = 0; k < byte_count; k++) put8(game, bits + static_cast<u32>(k), 0u);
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
        if (!(i < static_cast<s32>(word(game, object + 0x10u)))) break;
        const u32 masks = word(game, mask_holder);
        const u32 byte_index = static_cast<u32>((i < 0 ? i + 7 : i) >> 3);
        if (((u8_at(game, masks + byte_index) >> (static_cast<u32>(i) & 7u)) & 1u) == 0u) continue;
        for (u32 entry = word(game, word(game, object + 4u) + static_cast<u32>(i) * 4u); entry != 0u;
             entry = word(game, entry + 0xCu)) {
            const u32 owner = word(game, entry + 4u);
            const u32 shared = word(game, 0x08D694D4u + 4u);
            if (owner == shared) continue;
            // The asm reads the owner's vtable in a delay slot, before the null test, and re-reads the owner (and its
            // vtable) after the calls — a virtual may replace the entry's owner.
            u32 vtable = word(game, owner);
            u32 final_owner = owner;
            if (owner != 0u && shared != 0u) {
                const u32 left = call_pointer(game, word(game, vtable + 0x08u), {owner}).v0;
                const u32 other = word(game, 0x08D694D4u + 4u);
                const u32 right = call_pointer(game, word(game, word(game, other) + 0x08u), {other}).v0;
                const u32 refreshed = word(game, entry + 4u);
                if (left != right) {
                    vtable = word(game, refreshed);
                    final_owner = refreshed;
                } else {
                    const u32 verdict = call_pointer(game, word(game, word(game, refreshed) + 0x0Cu),
                                                     {refreshed, word(game, 0x08D694D4u + 4u)}).v0;
                    if (verdict != 0u) continue;
                    final_owner = word(game, entry + 4u);
                    vtable = word(game, final_owner);
                }
            }
            if (call_pointer(game, word(game, vtable + 0x18u), {final_owner}).v0 != 0u) continue;

            // The survivor's own id (read before the vtable call, as the delay slot does) and, after it, the bit
            // index and mask (signed / 8 and signed % 8, then sign-extended to a byte).
            const u32 id = word(game, entry + 8u);
            const u32 list_c = frame.at(0x1Cu);
            put(game, list_c, list_c);
            put(game, list_c + 4u, list_c);
            const u32 gathered = frame.at(0x24u);
            put(game, gathered + 0u, 0u);
            put(game, gathered + 4u, 0u);
            put(game, gathered + 8u, 0u);
            {
                const u32 owner_now = word(game, entry + 4u);
                call_virtual(game, owner_now, 0x14u, {owner_now, frame.at(1u), gathered});
            }
            const s32 id_signed = static_cast<s32>(id);
            const s32 id_byte = (id_signed < 0 ? id_signed + 7 : id_signed) >> 3;
            const u32 shifted = 1u << (static_cast<u32>(id_signed % 8) & 31u);
            const u32 id_mask =
                static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(static_cast<std::uint8_t>(shifted))));

            // Each gathered pair becomes a node with its own buffer; the scratch buffer carries only the survivor's bit.
            for (u32 k = 0;; k++) {
                const u32 begin = word(game, gathered + 0u);
                const u32 end = word(game, gathered + 4u);
                const s32 elements = static_cast<s32>(end - begin) >> 3;
                if (!(k < static_cast<u32>(elements))) break;
                const u32 element = begin + k * 8u;
                const u32 low = word(game, element);
                const u32 high = word(game, element + 4u);
                const u32 flag = u8_at(game, frame.at(1u));
                const s32 element_bits = static_cast<s32>(word(game, 0x08D694E4u));
                const u32 element_size = static_cast<u32>(((element_bits < 0 ? element_bits + 7 : element_bits) >> 3) + 1);
                u32 scratch = 0u;
                if (static_cast<s32>(element_size) > 0) {
                    scratch = static_cast<u32>(func_08B6461C(game, element_size));
                    for (u32 z = 0; z < element_size; z++) put8(game, scratch + z, 0u);
                }
                const u32 at = scratch + static_cast<u32>(id_byte);
                put8(game, at, u8_at(game, at) | id_mask);
                push_node(game, list_c, scratch, static_cast<s32>(element_size), low, high, flag);
                if (scratch != 0u) func_08B61FC0(game, scratch);
            }

            // The walk 0x08C4F124 does (a no-op beyond advancing a0 to a1) then the temporary vector is released.
            func_08C4F124(game, word(game, gathered), word(game, gathered + 4u));
            if (word(game, gathered) != 0u) gt_libc_free(game, word(game, gathered));

            // Only list C has nodes: its first node's range is the result so far (the asm copies its buffer into a
            // temporary and releases it again).
            if (word(game, list_a) == list_a && word(game, list_b) == list_b && word(game, list_c) != list_c) {
                const u32 node = word(game, list_c);
                const s32 size = static_cast<s32>(word(game, node + 0x18u));
                u32 copy = 0u;
                if (size > 0) {
                    copy = static_cast<u32>(func_08B6461C(game, static_cast<u32>(size)));
                    copy_bytes(game, copy, word(game, node + 0x14u), size);
                }
                bounds_low = static_cast<s32>(word(game, node + 0x0Cu));
                bounds_high = static_cast<s32>(word(game, node + 0x10u));
                if (copy != 0u) func_08B61FC0(game, copy);
            }

            // List C's nodes: grow the range with each, and sort each range node into A (flag 0) or B.
            for (u32 node = word(game, list_c); node != list_c; node = word(game, node)) {
                const s32 low = static_cast<s32>(word(game, node + 0x0Cu));
                const s32 high = static_cast<s32>(word(game, node + 0x10u));
                const u32 flag = u8_at(game, node + 8u);
                bounds_low = low < bounds_low ? low : bounds_low;
                bounds_high = high > bounds_high ? high : bounds_high;
                push_node(game, flag != 0u ? list_b : list_a, word(game, node + 0x14u),
                          static_cast<s32>(word(game, node + 0x18u)), static_cast<u32>(low), static_cast<u32>(high), flag);
            }
            func_08C52288(game, list_c);
        }
    }

    // List B's nodes: the parts below / above the accumulated range become new flag-0 nodes on list A, and their bit
    // buffers are OR-ed into the running one.
    if (word(game, list_b) != list_b) {
        const s32 low_bound = bounds_low;
        for (u32 node = word(game, list_b); node != list_b; node = word(game, node)) {
            const s32 node_low = static_cast<s32>(word(game, node + 0x0Cu));
            if (low_bound < node_low) {
                push_copied_node(game, list_a, word(game, node + 0x14u), static_cast<s32>(word(game, node + 0x18u)),
                                 static_cast<u32>(low_bound), static_cast<u32>(node_low - 1), 0u);
            }
            const s32 node_high = static_cast<s32>(word(game, node + 0x10u));
            const s32 high_bound = bounds_high;
            if (node_high < high_bound) {
                push_copied_node(game, list_a, word(game, node + 0x14u), static_cast<s32>(word(game, node + 0x18u)),
                                 static_cast<u32>(node_high + 1), static_cast<u32>(high_bound), 0u);
            }
            // bits = bits | node buffer, through a copy the asm allocates, frees, re-allocates and copies again.
            u32 merged = 0u;
            if (static_cast<s32>(buffer_size) > 0) {
                merged = static_cast<u32>(func_08B6461C(game, buffer_size));
                copy_bytes(game, merged, bits, byte_count);
                const u32 node_buffer = word(game, node + 0x14u);
                for (u32 z = 0; z < buffer_size; z++)
                    put8(game, merged + z, u8_at(game, merged + z) | u8_at(game, node_buffer + z));
            }
            if (bits != 0u) func_08B61FC0(game, bits);
            bits = 0u;
            if (static_cast<s32>(buffer_size) > 0) {
                bits = static_cast<u32>(func_08B6461C(game, buffer_size));
                copy_bytes(game, bits, merged, byte_count);
            }
            if (merged != 0u) func_08B61FC0(game, merged);
        }
    }

    // List A first (0x08B3B900), then list B (0x08B3A778), then the combined range node.
    for (u32 node = word(game, list_a); node != list_a; node = word(game, node))
        func_08B3B900(game, output, node + 8u);
    for (u32 node = word(game, list_b); node != list_b; node = word(game, node))
        func_08B3A778(game, output, node + 8u);
    const u32 combined = static_cast<u32>(gt_libc_malloc(game, 0x1Cu));
    if (combined + 8u != 0u) {
        put(game, combined + 0x0Cu, static_cast<u32>(bounds_low));
        put(game, combined + 0x10u, static_cast<u32>(bounds_high));
        put8(game, combined + 8u, combined_flag);
        put(game, combined + 0x14u, 0u);
        // The length store sits in the delay slot of the `blez`: it happens even when no buffer is allocated.
        put(game, combined + 0x18u, buffer_size);
        if (static_cast<s32>(buffer_size) > 0) {
            const u32 copy = static_cast<u32>(func_08B6461C(game, buffer_size));
            put(game, combined + 0x14u, copy);
            copy_bytes(game, copy, bits, byte_count);
        }
    }
    func_08B5C078(game, combined, output);
    if (bits != 0u) func_08B61FC0(game, bits);
    func_08C52288(game, list_b);
    func_08C52288(game, list_a);
}

} // namespace gt::game
