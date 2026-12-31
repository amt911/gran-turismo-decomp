// Structured rewrites of functions from 08B2440C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Drains `length` bytes from the object into `buffer`: each round locks the mutex at +0x1C, takes up to `length` bytes with
// 0x08B24C1C (advancing the buffer by the taken count times the stride at +0x14), and unlocks; stops when the length is
// drained, the stop flag at +0x9C is set, or a round takes nothing. Returns the total bytes taken.
GT_FUNCTION(0x08B2440Cu, write_elements_blocking, Void, (Game &game, Ptr<Object_08B2440C> self, Ptr<u8> buffer, u32 remaining)) {
    u32 total = 0u;
    GT_FRAME(0x20u);
    if (u8_at(game, self + 0x9Cu) != 0u) {
        return;
    }
    const u32 lock = self + 0x1Cu;
    for (;;) {
        gt_libc_page_heap_heap_lock(game, lock);
        bool signal = false;
        if (u8_at(game, self + 0x9Cu) == 0u) {
            const u32 taken = write_elements(game, self, buffer, remaining);
            remaining -= taken;
            total += taken;
            if (remaining != 0u) {
                buffer += taken * self->element_size;
                gt_libc_page_heap_heap_unlock(game, lock);
                signal_waiter_locked(game, address_of(self->waiter));
                wait_for_signal_locked(game, self + 0x70u);
                if (u8_at(game, self + 0x9Cu) == 0u) continue;
                return;
            }
            signal = taken != 0u;
        }
        gt_libc_page_heap_heap_unlock(game, lock);
        if (signal) signal_waiter_locked(game, address_of(self->waiter));
        return;
    }
}

// From the triple at object+8 (start, length) and the position at +0x18, returns how much of the range is left: if the
// position is inside the range, length minus the part already passed.
GT_FUNCTION(0x08B24AE8u, get_clamped_range_offset, Word, (Game &game, Ptr<Object_08B245FC_1> self)) {
    u32 length = self->length;
    const u32 end = self->start + length;
    const u32 position = self->position;
    if (position < end) length -= end - position;
    return length;
}

// 0x08B26EB8 (a0 = pool of 16-byte nodes, a1 = order, a2 = size): takes the order's block, splits it down while the
// size needs it, then relinks the first `order` lists sorted by (log, rank) and writes each node's path bits.
// v0 = the last rank seen (-1 when nothing was built).
GT_FUNCTION(0x08B26EB8u, build_huffman_codes, Word, (Game &game, Ptr<Object_08B26C84> self, s32 order, u32 size)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = size;
    s32 block = static_cast<s32>(build_sorted_node_list(game, self, static_cast<u32>(order)));
    if (block < 0) {
        self->code_length = 1u;
        self->code = 0u;
        return 0xFFFFFFFFu;
    }
    for (;;) {
        Ptr<Object_08B26C84> list = self + (static_cast<u32>(block) << 4);
        s32 next = list->next;
        if (next >= 0) {
            Ptr<Object_08B26C84> node = self + (static_cast<u32>(order) << 4);
            s32 level = order;
            s32 following;
            do {
                init_tree_node(game, node, 0xFFFFFFFFu);
                const Ptr<Object_08B26C84> taken = self + (static_cast<u32>(next) << 4);
                const u32 offset = list->key;
                const u32 length = taken->key;
                const s32 link = taken->next;
                node->first_child = static_cast<u32>(next);
                const u32 old_level = static_cast<u32>(level);
                list->next = 0xFFFFu;
                following = level + 1;
                node->second_child = static_cast<u32>(block);
                level = following;
                node->key = offset + length;
                ++node;
                taken->next = 0xFFFFu;
                block = static_cast<s32>(insert_node_sorted(game, self, static_cast<u32>(link), old_level));
                list = self + (static_cast<u32>(block) << 4);
                next = list->next;
            } while (next >= 0);
            if (order != following) {
                const u32 needed = assign_node_depths(game, self, static_cast<u32>(block), 0u);
                if (local_0 < needed) {
                    block = static_cast<s32>(build_sorted_node_list(game, self, static_cast<u32>(order)));
                    if (block < 0) {
                        self[order].code_length = 1u;
                        break;
                    }
                    u32 sum = self[block].key;
                    s32 walk = block;
                    do {
                        const Ptr<Object_08B26C84> entry = self + (static_cast<u32>(walk) << 4);
                        const u32 value = entry->key;
                        walk = entry->next;
                        entry->key = (sum + value) >> 1;
                        sum = value;
                    } while (walk >= 0);
                    continue;
                }
                break;
            }
        }
        list->code_length = 1u;
        break;
    }
    if (order <= 0) {
        return 0xFFFFFFFFu;
    }
    Ptr<Object_08B26C84> leaf = self;
    s32 head = -1;
    s32 item = 0;
    do {
        const u32 weight = leaf->code_length;
        if (weight != 0u) {
            s32 previous = -1;
            s32 current = head;
            if (head >= 0) {
                const s32 rank = leaf->rank;
                while (current >= 0) {
                    const Ptr<Object_08B26C84> entry = self + (static_cast<u32>(current) << 4);
                    const u32 other = entry->code_length;
                    if (weight < other) break;
                    if (weight == other && rank < entry->rank) break;
                    previous = current;
                    current = entry->next;
                }
            }
            if (previous >= 0) {
                self[previous].next = static_cast<u32>(item);
            } else {
                head = item;
            }
            leaf->next = static_cast<u32>(current);
        }
        ++item;
        ++leaf;
    } while (order != item);
    if (head < 0) {
        return 0xFFFFFFFFu;
    }
    const Ptr<Object_08B26C84> root = self + (static_cast<u32>(head) << 4);
    const u32 root_length = root->code_length;
    s32 best = root->rank;
    s32 next = root->next;
    u32 bit = 1u << ((root_length - 1u) & 31u);
    if (best < -1) best = -1;
    root->code = 0u;
    u32 code = 0u;
    while (next >= 0) {
        while ((code & bit) != 0u) {
            code ^= bit;
            bit >>= 1;
        }
        code ^= bit;
        const Ptr<Object_08B26C84> entry = self + (static_cast<u32>(next) << 4);
        const u32 length = entry->code_length;
        const s32 rank = entry->rank;
        next = entry->next;
        bit = 1u << ((length - 1u) & 31u);
        if (best < rank) best = rank;
        entry->code = code;
    }
    return static_cast<u32>(best);
}

// Recomputes the fields at object+0x24 and +0x2C from the words at +0x20 and +0x28: +0x24 = +0x20 + 2 * +0x28.
GT_FUNCTION(0x08B27384u, reset_symbol_buffer, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    const Ptr<Object_08B28090_1> base = self->symbol_buffer;
    const u32 value = base + (self->symbol_capacity << 1);
    self->symbol_buffer_end = value;
    self->symbol_cursor = base;
}

// Reads the byte at self+0x84 and, when it is not zero, calls 0x08B278A0(self, 0, 8 - byte) and returns its result;
// otherwise returns 1.
GT_FUNCTION(0x08B2797Cu, pad_to_byte_boundary, Word, (Game &game, Ptr<Object_08B272A0> self)) {
    GT_FRAME(0x10u);
    const u32 value = self->bit_position;
    const u32 missing = static_cast<u32>(static_cast<s32>(static_cast<s8>(8u - value)));
    u32 result = 1u;
    if (value != 0u) result = write_bits_2(game, self, 0u, missing);
    return result;
}

// a0 = self, a1 = a source, a2 = a count. n = 0x08B28068(self, count, count) gives v0 and n = (v0 * 4 + 2) / 3.
// base = source + 4 * min(count, 0x8000). The records at self: +0x10 = base + 2n, +0x18 = source, +0x20 = base,
// +0x28 = n. v0 = n.
GT_FUNCTION(0x08B28090u, set_up_work_buffers, Void, (Game &game, Ptr<Object_08B272A0> self, Ptr<Object_08B28090_1> source, u32 count)) {
    GT_FRAME(0x10u);
    const u32 result = clamp_to_size_limit(game, self, count);
    const u32 capped = count > 0x8000u ? 0x8000u : count;
    const Ptr<Object_08B28090_1> base = source + (capped << 2);
    const u32 n = static_cast<u32>((static_cast<u64>((result << 2) + 2u) * 0xAAAAAAABu) >> 33) + 1u;
    const u32 end = base + (n << 1);
    self->window_ring = end;
    self->node_table = source;
    self->symbol_buffer = base;
    self->symbol_capacity = n;
}

} // namespace gt::game
