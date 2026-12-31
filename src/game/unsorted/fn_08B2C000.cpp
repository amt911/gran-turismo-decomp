// Functions from 08B2C000 on, in address order.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/clock.hpp"
#include "gt/platform/dialogs.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/machine.hpp"
#include "gt/platform/network.hpp"
#include "gt/platform/threads.hpp"
#include "gt/render/lists.hpp"

namespace gt::game {

using namespace structured;

// remove_cached_entry_by_key(this, key): under the mutex at this, drops key's entry: its reference (bit 0) and size
// (+0x34 grows by refs + 12) accounted, the slot removed (remove_entry) and freed (insert_free_block).
GT_FUNCTION(0x08B2C124u, remove_cached_entry_by_key, Word, (Game &game, Ptr<Object_08B2B918> self, u32 key)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self);
        const u32 index = find_entry_index_for_refcounted_key(game, self, key);
        if (static_cast<s32>(index) >= 0) {
            const Ptr<Object_08B2BA34_1> slot = self->allocator.channel.id + (index << 3);
            const Ptr<Object_08B2BEE0_1> entry = slot->f4;
            u32 refs = entry->block_size;
            if ((refs & 1u) != 0u) {
                refs -= 1u;
                entry->block_size = refs;
                self->allocator.channel.handover_count = self->allocator.channel.handover_count - 1u;
            }
            self->allocator.channel.tail = self->allocator.channel.tail + refs + 12u;
            (void)remove_entry(game, self, slot);
            (void)insert_free_block(game, self, entry);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
}

// acquire_entry_by_key(this, key) -> &key's entry value (+0x4) after taking a reference (bit 0, and one more at
// +0x4C) under the mutex at this; 0 when absent.
GT_FUNCTION(0x08B2C1C0u, acquire_entry_by_key, Word, (Game &game, Ptr<Object_08B2B918> self, u32 key)) {
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, self);
    const u32 index = find_entry_index_for_refcounted_key(game, self, key);
    u32 result = 0u;
    if (static_cast<s32>(index) >= 0) {
        const Ptr<Object_08B2C1C0_entry> entry = word(game, self->allocator.channel.id + (index << 3) + 0x4u);
        const u32 refs = entry->reference_count;
        result = entry + 0x4u;
        if ((refs & 1u) == 0u) {
            entry->reference_count = refs | 1u;
            self->allocator.channel.handover_count = self->allocator.channel.handover_count + 1u;
        }
    }
    (void)gt_libc_page_heap_heap_unlock(game, self);
    return result;
}

// release_entry_by_key(this, key): under the mutex at this, drops one reference (bit 0 counted in steps of 2) of
// key's entry (find_entry_index_for_refcounted_key) and one from +0x4C.
GT_FUNCTION(0x08B2C248u, release_entry_by_key, Word, (Game &game, Ptr<Object_08B2B918> self, u32 key)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self);
        const u32 index = find_entry_index_for_refcounted_key(game, self, key);
        if (static_cast<s32>(index) >= 0) {
            const Ptr<Object_08B2C248_entry> entry = word(game, self->allocator.channel.id + (index << 3) + 0x4u);
            const u32 refs = entry->f0;
            if ((refs & 1u) != 0u) {
                entry->f0 = refs - 1u;
                self->allocator.channel.handover_count = self->allocator.channel.handover_count - 1u;
            }
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
}

GT_FUNCTION(0x08B2C2C0u, func_08B2C2C0, Void, (Game &game, u32 self)) {
    func_08B34DB8(game, self);
}

GT_FUNCTION(0x08B2C2C8u, func_08B2C2C8, Void, (Game &game, Ptr<Object_08B2C2C8> self)) {
    func_08B34DB8(game, self);
}

GT_FUNCTION(0x08B2C2D0u, func_08B2C2D0, Void, (Game &game)) {
    func_08B34DB0(game);
}

GT_FUNCTION(0x08B2C2D8u, func_08B2C2D8, Void, (Game &game)) {
    func_08B34DB0(game);
}

GT_FUNCTION(0x08B2C318u, func_08B2C318, Word, (Game &game, Ptr<Object_08B2C2E0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDA710;
        func_08B2C2C8(game, address_of(self->lock));
    }
    return clear_all_fields(game, self + 0x0u);
}

// init_manager_member(this): vtable 0x08CDA710, func_08B2C2C8(this + 0x58), then clear_all_fields(this) (tail call).
GT_FUNCTION(0x08B2C350u, init_manager_member, Void, (Game &game, Ptr<Object_08B2C2E0> self)) {
    self->method_table = methods_08CDA710;
    {
        GT_FRAME(0x10u);
        (void)func_08B2C2C8(game, address_of(self->lock));
    }
    clear_all_fields(game, self);
}

GT_FUNCTION(0x08B2C388u, func_08B2C388, Void, (Game &game, Ptr<Object_08B2C2E0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDA710;
        clear_all_fields(game, self);
    }
    func_08B2C2D8(game);
}

// func_XXXXXXXX (vtable_call_tail_offset): see vtable_call_tail_offset (vtable, callee, offset, target).
GT_FUNCTION(0x08B2C3BCu, Class_08CDA710_destroy, Void, (Game &game, Ptr<Object_08B2C2E0> self)) {
    self->method_table = methods_08CDA710;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08B2C2E0u, {self});
    }
    func_08B2C2D8(game);
}

GT_FUNCTION(0x08B2C3F0u, Class_08CDA710_destroy_and_free, Void, (Game &game, Ptr<Object_08B2C2E0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDA710;
        clear_all_fields(game, self);
        func_08B2C2D8(game);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B2C42Cu, split_block_at_offset, Word, (Game &game, Ptr<Object_08B2C2E0> self, Ptr<Object_08B2C42C_1> prev, u32 offset)) {
    const Ptr<Object_08B2C42C_1> node = prev + offset;
    const Ptr<Object_08B2C42C_1> next = prev->next;
    if (next < self->f8) next->previous = node;
    node->next = next;
    node->previous = prev;
    prev->next = node;
    return node;
}

GT_FUNCTION(0x08B2C4DCu, clear_released_member_fields, Void, (Game &game, Ptr<Object_08B2C2E0> self)) {
    GT_FRAME(0x10u);
    clear_all_fields(game, self);
}

// 0x08B2C62C (a0 = tree, a1 = node, a2 = hint, alignment = alignment mask): the node's parent (+4) masked with -alignment gives the slot
// `target` = masked - hint. When that is not the node itself: below the tree's +0x54 limit the node is relinked into it
// (parent stored at target+4, the node's +0 the left child, the parent's +0 set when it is below the tree's +8), otherwise
// 0x08B2C42C/0x08B2C504 rebalance and give the target. Then a target whose +4 is within the limit of the mask is the answer,
// else 0x08B2C42C/0x08B2C504 rebalance again. v0 = the target.
GT_FUNCTION(0x08B2C62Cu, split_aligned_block_from_end, Word, (Game &game, Ptr<Object_08B2C2E0> self, Ptr<Object_08B2C42C_1> node, u32 hint, u32 alignment)) {
    const u32 mask = 0u - alignment;
    GT_FRAME(0x20u);
    const Ptr<Object_08B2C42C_1> parent = node->next;
    const u32 masked = parent & mask;
    Ptr<Object_08B2C42C_1> target = masked - hint;
    if (node != target) {
        if (target - node < self->min_block_size) {
            const Ptr<Object_08B2C42C_1> left = node->previous;
            target->next = parent;
            target->previous = left;
            if (left != 0u) left->next = target;
            else self->fC = target;
            if (parent < self->f8) parent->previous = target;
        } else {
            const Ptr<Object_08B2C42C_1> adjusted = split_block_at_offset(game, self, node, target - node);
            insert_free_block_by_size(game, self, node);
            target = adjusted;
        }
    }
    if (target->next - masked < self->min_block_size) {
        return target;
    }
    const Ptr<Object_08B2C42C_1> adjusted = split_block_at_offset(game, self, target, hint);
    insert_free_block_by_size(game, self, adjusted);
    return target;
}

// 0x08B2C780 (a0 = a descriptor, a1 = a candidate pointer, which must sit on a 16-byte boundary): v0 = 1 when the candidate is at or above the
// descriptor's first word and below its second, its own first word is below its second, and its words at +8 and +0xC are both -1.
GT_FUNCTION(0x08B2C780u, is_valid_block, Word, (Game &game, Ptr<Object_08B2C2E0> descriptor, Ptr<Object_08B2C42C_1> candidate)) {
    u32 answer = 0u;
    if ((candidate & 0xFu) == 0u && descriptor->first_free_block <= candidate && candidate < descriptor->f8
        && candidate->previous < candidate->next) {
        const Ptr<Object_08B2C42C_1> marker = candidate->previous_free;
        if (marker == 0xFFFFFFFFu && candidate->next_free == marker) answer = 1u;
    }
    return answer;
}

// 0x08B2C7E8 (a0 = object with a lock at +0x58 and a list between the words at +4 and +8, its first node at +0xC): under
// 0x08B34D40 / 0x08B34D80, the nodes from word +0xC while their address stays in [word +4, word +8) are counted when their
// word at +8 is not -1 and their word at +0xC is not -1, walking through the node's word at +4. v0 = the count.
GT_FUNCTION(0x08B2C7E8u, count_unmarked_blocks, Word, (Game &game, Ptr<Object_08B2C7E8> self)) {
    GT_FRAME(0x10u);
    enter_critical_section(game, address_of(self->critical_section));
    u32 count = 0u;
    const u32 begin = self->begin;
    const u32 end = self->end;
    Ptr<Object_08B2C7E8_node> node = self->head;
    if (node >= begin && node < end) {
        for (;;) {
            if (node->f8 != 0xFFFFFFFFu) count += node->fC != 0xFFFFFFFFu ? 1u : 0u;
            node = node->next;
            if (node < begin || node >= end) break;
        }
    }
    leave_critical_section(game, address_of(self->critical_section));
    return count;
}

// Class_08CDA710_construct(this, a, b): vtable 0x08CDA710, func_08B2C2C8(this + 0x58), then init_memory_pool(this, a, b) (tail call).
GT_FUNCTION(0x08B2C958u, Class_08CDA710_construct, Void, (Game &game, Ptr<Object_08B2C2E0> self, u32 start, u32 bytes)) {
    self->method_table = methods_08CDA710;
    {
        GT_FRAME(0x10u);
        (void)func_08B2C2C8(game, address_of(self->lock));
    }
    init_memory_pool(game, self, start, bytes);
}

GT_FUNCTION(0x08B2CABCu, exchange_value_under_lock, Word, (Game &game, Ptr<Object_08B2CABC> self, u32 value)) {
    GT_FRAME(0x20u);
    const u32 lock = self + 0x58u;
    enter_critical_section(game, lock);
    const u32 previous = self->f54;
    self->f54 = value;
    leave_critical_section(game, lock);
    return previous;
}

//REG HOT116(0x08ADE5A4u, update_active_entries_2, Word);
// allocate_aligned_block_3(heap, size, alignment): a first-fit allocation from size-class free lists. size 0 counts as 1, alignment below 0x10 as
// 0x10; the rounded size is fp and the request s2 = fp + 0x10. Under the lock heap + 0x58 (enter_critical_section / leave_critical_section),
// class = get_size_class_index(heap, s2); the 16 list heads at heap + 0x10 (4 bytes each, nodes linked through +0xC, size = node->+4 -
// node) are searched from `class` upwards for a node that holds s2 plus the padding that aligns node + 0x10: first only nodes
// on one side of the limit word heap->+0x50 (below it when s2 >= heap->+0x54, above it when smaller; none when +0x54 is -1),
// then every node. The node found is unlinked (unlink_free_block), cut (align_block_payload, then split_block_at_offset / insert_free_block_by_size when
// at least fp + 0x30 remain) when s2 < heap->+0x54, or placed by split_aligned_block_from_end otherwise; its words +8 / +0xC are set to -1. The
// result is the node + 0x10, or 0 when nothing fits.
GT_FUNCTION(0x08B2CB18u, allocate_aligned_block_3, Word, (Game &game, Ptr<Object_08B2C2E0> heap, u32 size, u32 alignment)) {
    GT_FRAME(0x30u);
    u32 mask = alignment - 1u;
    if (alignment < 0x10u) {
        alignment = 0x10u;
        mask = 0xFu;
    }
    if (size == 0u) size = 1u;
    const u32 inverse = ~mask;
    const u32 rounded = (size + mask) & inverse;
    const u32 request = rounded + 0x10u;
    const Ptr<Object_08B2C2C8> lock = address_of(heap->lock);
    const u32 first_class = get_size_class_index(game, heap, request);
    enter_critical_section(game, lock);
    const s32 start = signed_of(first_class);
    const u32 limit = heap->min_block_size;
    Ptr<Object_08B2C42C_1> found = 0u;
    const auto head = [&](s32 index) { return u32(heap->free_lists[index]); };
    const auto fits = [&](Ptr<Object_08B2C42C_1> node) {
        const u32 payload = node + 0x10u;
        const u32 padding = ((payload + mask) & inverse) - payload;
        return !((node->next - node) < request + padding);
    };
    // Pass 1: only the nodes on one side of the limit word at heap + 0x50.
    const auto search_side = [&](bool skip_below_boundary) {
        for (s32 index = start; index < 16; ++index) {
            Ptr<Object_08B2C42C_1> node = head(index);
            if (node != 0u) {
                const Ptr<Object_08B2C42C_1> boundary = heap->boundary_block;
                while (node != 0u) {
                    const bool skip = skip_below_boundary ? (node < boundary) : (boundary < node);
                    if (!skip && fits(node)) {
                        found = node;
                        break;
                    }
                    node = node->next_free;
                }
            }
            if (found != 0u) break;
        }
    };
    // Pass 2: every node.
    const auto search_all = [&]() {
        for (s32 index = start; index < 16; ++index) {
            Ptr<Object_08B2C42C_1> node = head(index);
            while (node != 0u) {
                if (fits(node)) {
                    found = node;
                    break;
                }
                node = node->next_free;
            }
            if (found != 0u) break;
        }
    };
    if (start < 16) {
        if (limit == 0xFFFFFFFFu) {
            search_all();
        } else {
            search_side(!(request < limit));
            if (found == 0u) search_all();
        }
    }
    if (found != 0u) {
        unlink_free_block(game, heap, found);
        Ptr<Object_08B2C42C_1> marker = 0xFFFFFFFFu;
        if (request < heap->min_block_size) {
            found = align_block_payload(game, heap, found, alignment);
            if (!((found->next - found) < rounded + 0x30u)) {
                const Ptr<Object_08B2C42C_1> split = split_block_at_offset(game, heap, found, request);
                insert_free_block_by_size(game, heap, split);
            }
        } else {
            found = split_aligned_block_from_end(game, heap, found, request, alignment);
        }
        found->next_free = marker;
        found->previous_free = marker;
    }
    leave_critical_section(game, lock);
    return found != 0u ? found + 0x10u : 0u;
}

// free_block_3(heap = a0, pointer = a1): the heap's free under its lock (this + 0x58, enter_critical_section / the tail jump leave_critical_section). A null pointer returns at once; is_valid_block(heap, block) with block = pointer - 0x10 answering 0 returns v0 = 0. Otherwise the block's previous neighbour p = block[0]: without one merge_into_first_block(heap, block); with one whose word +8 is not -1, unlink_free_block(heap, p) and absorb_next_block(heap, p, block) merge them (block = p). Then the next neighbour n = block[1]: when n < heap[2] and n's word +8 is not -1, unlink_free_block(heap, n) and absorb_next_block(heap, block, n) merge it; finally insert_free_block_by_size(heap, block).
// Branches the routes do not take (checked against the asm by hand): a null pointer, is_valid_block answering 0, and a block without a previous neighbour (merge_into_first_block).
GT_FUNCTION(0x08B2CE7Cu, free_block_3, Void, (Game &game, Ptr<Object_08B2C2E0> heap, u32 pointer)) {
    if (pointer == 0u) return;
    const Ptr<Object_08B2C2C8> lock = address_of(heap->lock);
    {
        GT_FRAME(0x20u);
        Ptr<Object_08B2C42C_1> block = pointer - 0x10u;
        if (is_valid_block(game, heap, block) == 0u) return;
        enter_critical_section(game, lock);
        const Ptr<Object_08B2C42C_1> previous = word(game, pointer - 0x10u);
        if (previous != 0u) {
            if (previous->previous_free != 0xFFFFFFFFu) {
                unlink_free_block(game, heap, previous);
                absorb_next_block(game, heap, previous, pointer_cast<Object_08B2C484_2>(block));
                block = previous;
            }
        } else {
            merge_into_first_block(game, heap, block);
        }
        const Ptr<Object_08B2C42C_1> next = block->next;
        if (next < heap->f8 && next->previous_free != 0xFFFFFFFFu) {
            unlink_free_block(game, heap, next);
            absorb_next_block(game, heap, block, pointer_cast<Object_08B2C484_2>(next));
        }
        insert_free_block_by_size(game, heap, block);
    }
    leave_critical_section(game, lock);
}

// Arguments: a0 = heap, a1 = ptr (a block payload; the header sits 0x10 below it), a2 = size, a3 = tag.
// Returns the payload pointer on success (or 0 when no block was found).
GT_FUNCTION(0x08B2CF88u, reallocate_aligned_block, Word, (Game &game, Ptr<Object_08B2C2E0> heap, Ptr<Object_08B2CF88_1> ptr, u32 size, u32 tag)) {
    if (ptr == 0u) {
        return allocate_aligned_block_3(game, heap, size, tag);
    }
    Ptr<Object_08B2CF88_1> result = 0u;
    {
        GT_FRAME(0x30u);
        const Ptr<Object_08B2C42C_1> block = ptr - 0x10u;
        if (is_valid_block(game, heap, block) != 0u) {
            enter_critical_section(game, address_of(heap->lock));
            const u32 rounded = (size + 0xFu) & ~0xFu;
            const u32 need = rounded + 0x10u;
            Ptr<Object_08B2CF88_1> new_payload = 0u;
            const Ptr<Object_08B2C42C_1> next = block->next;
            const u32 gap = next - block;
            if (gap < need) {
                if (next >= heap->f8) {
                    new_payload = 0u;
                } else if (next->previous_free == 0xFFFFFFFFu) {
                    new_payload = 0u;
                } else {
                    unlink_free_block(game, heap, next);
                    absorb_next_block(game, heap, block, pointer_cast<Object_08B2C484_2>(next));
                    const u32 after = block->next - block;
                    if (after < need) {
                        new_payload = 0u;
                    } else if (after < rounded + 0x30u) {
                        new_payload = ptr;
                    } else {
                        const Ptr<Object_08B2C42C_1> fresh = split_block_at_offset(game, heap, block, need);
                        insert_free_block_by_size(game, heap, fresh);
                        new_payload = ptr;
                    }
                }
            } else if (gap < rounded + 0x30u) {
                new_payload = ptr;
            } else {
                const Ptr<Object_08B2C42C_1> r = split_block_at_offset(game, heap, block, need);
                new_payload = pointer_cast<Object_08B2CF88_1>(r->next);
                if (new_payload < heap->f8 && new_payload->f8 != 0xFFFFFFFFu) {
                    unlink_free_block(game, heap, pointer_cast<Object_08B2C42C_1>(new_payload));
                    absorb_next_block(game, heap, r, pointer_cast<Object_08B2C484_2>(new_payload));
                }
                insert_free_block_by_size(game, heap, r);
                new_payload = ptr;
            }
            leave_critical_section(game, address_of(heap->lock));
            if (new_payload != 0u) {
                result = new_payload;
            } else {
                const Ptr<Object_08B2CF88_1> v = allocate_aligned_block_3(game, heap, need, tag);
                new_payload = v;
                if (v != 0u) {
                    gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(v), address_of(ptr->payload), block->next - block - 0x10u);
                }
                free_block_3(game, heap, ptr);
                result = new_payload;
            }
        }
    }
    return result;
}

// get_largest_free_block_size(heap) -> the largest free block of the highest size class that has one (16 free lists
// from +0x4C down, a block's size = its +0x4 - itself, beyond the 16-byte header), 0 when none; under the
// lock +0x58.
GT_FUNCTION(0x08B2D1A8u, get_largest_free_block_size, Word, (Game &game, Ptr<Object_08B2C2E0> self)) {
    GT_FRAME(0x10u);
    (void)enter_critical_section(game, address_of(self->lock));
    u32 largest = 0u;
    for (u32 list = self + 76u, left = 16u; left != 0u; --left, list -= 4u) {
        u32 size = 16u;
        for (Ptr<Object_08B2D1A8_block> block = *Ptr<u32>{list}; block != 0u; block = block->next) {
            if (const u32 span = block->end - block; size < span) size = span;
        }
        if (size != 16u) {
            largest = size - 16u;
            break;
        }
    }
    (void)leave_critical_section(game, address_of(self->lock));
    return largest;
}

// 0x08B2D234: calls 0x08B34D40(a0+0x58), sums (end - node - 0x10) over the 16 list heads at a0+0x10+4k and each node chain,
// calls 0x08B34D80(a0+0x58), v0 = the sum.
GT_FUNCTION(0x08B2D234u, get_total_free_size, Word, (Game &game, Ptr<Object_08B2D234> self)) {
    GT_FRAME(0x10u);
    const u32 lock = self + 0x58u;
    enter_critical_section(game, lock);
    u32 sum = 0u;
    for (u32 k = 0; k < 16u; ++k) {
        Ptr<Object_08B2D234_node> node = self->list_heads[k];
        while (node != 0u) {
            sum = sum + (node->end - node) - 0x10u;
            node = node->next;
        }
    }
    leave_critical_section(game, lock);  // a1/a2 = the loop's final counter and bound
    return sum;
}

GT_FUNCTION(0x08B2D2B4u, func_08B2D2B4, Word, (Game &game)) {
    return g_usb_event_state->state;
}

GT_FUNCTION(0x08B2D2C0u, func_08B2D2C0, Word, (Game &game)) {
    return g_usb_send_state;
}

// 0x08B2D2CC (stream_handle): platform::ioctl(stream_handle, 0x03416102, &out = 0, 4, 0, 0); a negative answer sets the word at 0x08D68CF8 to 7.
// v0 = the call's result.
GT_FUNCTION(0x08B2D2CCu, send_value_zero, Word, (Game &game, u32 stream_handle)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), 0u);
    const s32 result = platform::ioctl(game, stream_handle, 0x03416102u, frame.at(0u), 4, 0u, 0);
    if (result < 0) g_usb_send_state = 7u;
    return result;
}

// 0x08B2D4E0: a three-step open sequence. Each step records its number in 0x08D68CFC before the call; a negative answer
// unwinds through 0x08B2D45C (which reads that word, not its own arguments). v0 = the last status read (s0).
GT_FUNCTION(0x08B2D4E0u, start_usb_device, Word, (Game &game)) {
    GT_FRAME(0x10u);
    g_usb_device_state->state = 0u;
    u32 status = platform::usb_start(game, text_08CB541C, 0u, 0u);
    if (static_cast<s32>(status) >= 0) {
        g_usb_device_state->state = 1u;
        status = platform::usb_start(game, text_08CB5400, 0x40u, &g_usb_module_state);
        if (static_cast<s32>(status) >= 0) {
            g_usb_device_state->state = 2u;
            status = platform::usb_activate(game, 0x1CBu);
            if (static_cast<s32>(status) >= 0) {
                g_usb_device_state->state = 3u;
            } else {
                stop_usb_drivers(game);
            }
        } else {
            stop_usb_drivers(game);
        }
    }
    return status;
}

// 0x08B2D584: while the flag at 0x08D68D4C is set, func_08C7A988(0x64) runs; then func_08C7A820(0x08CB542C,
// 0x03415002, 0x08D68D48, 4, 0, 0), stop_usb_drivers() and, when 0x08D68D44 is set, unload_module_2 and operator_delete on it;
// finally a tail jump to func_08C7AA00(word(0x08D68D48)).
GT_FUNCTION(0x08B2D584u, shut_down_usb_transfer, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        while (g_usb_transfer_busy != 0u) platform::delay_thread(game, 0x64u);
        platform::devctl(game, text_08CB542C, 0x03415002u, &g_usb_transfer_thread, 4, 0u, 0);
        stop_usb_drivers(game);
        if (g_usb_transfer_module != 0u) {
            unload_module_2(game, g_usb_transfer_module);
            operator_delete(game, g_usb_transfer_module);
        }
    }
    platform::terminate_delete_thread(game, g_usb_transfer_thread);
}

GT_FUNCTION(0x08B2DBD8u, func_08B2DBD8, Void, (Game &game, u32 tick_type)) {
    platform::power_tick(game, tick_type);
}

GT_FUNCTION(0x08B2DBE0u, func_08B2DBE0, Void, (Game &game)) {
    func_08B2DBD8(game, 0u);
}

// 0x08B2DBF0 (a0 = a value): picks an (a0, a2) constant pair by the value's signed range — 0x14D/0xA6 from 0x14E up,
// 0x10A/0x85 in [0xDF, 0x10B), 0xDE/0x6F in [0xBF, 0xDF), 0xBE/0x5F below (with a1 = 1 when it is not positive) — calls
// platform::power_set_clock_frequency(first, value, second) and answers 1 when its result was 0 (`sltiu v0, v0, 1`).
GT_FUNCTION(0x08B2DBF0u, set_clock_frequency, Void, (Game &game, u32 value)) {
    GT_FRAME(0x10u);
    u32 first = 0x14Du;
    u32 second = 0xA6u;
    u32 argument_value;
    if (static_cast<s32>(value) < 0x14E) {
        argument_value = value;
        if (static_cast<s32>(value) > 0) {
            if (static_cast<s32>(value) < 0x10B) {
                if (static_cast<s32>(value) < 0xDF) {
                    if (static_cast<s32>(value) < 0xBF) {
                        first = 0xBEu;
                        second = 0x5Fu;
                    } else {
                        first = 0xDEu;
                        second = 0x6Fu;
                    }
                } else {
                    first = 0x10Au;
                    second = 0x85u;
                }
            }
        } else {
            first = 0xBEu;
            second = 0x5Fu;
            argument_value = 1u;
        }
    } else {
        argument_value = 0x14Du;
    }
    platform::power_set_clock_frequency(game, first, argument_value, second);
}

// Pure forwarders (tail calls; the registers the target reads are untouched): func_08B2DC70 (func_08C7AF78), func_088EF80C (compute_block_size with
// 1), func_08ACE760 (stop_worker_thread_3), func_08ACCD2C (start_self_tagged_worker), func_08B2ED6C (func_08C7B178).
GT_FUNCTION(0x08B2DC70u, func_08B2DC70, Word, (Game &game)) {
    return platform::power_get_cpu_clock_frequency_int(game);
}

// 0x08B2DD2C (no arguments): creates the object 0x08B2ECAC(0x08CB546C, 0x08B2DC98, 0) once, remembered at 0x08D68D64, and
// registers it with platform::power_register_callback(-1, object), keeping that answer at 0x08CE0C78.
GT_FUNCTION(0x08B2DD2Cu, register_power_callback_once, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 existing = g_08D68D64;
    if (static_cast<s32>(existing) > 0) return;
    const u32 created = create_callback_on_owner_thread(game, text_08CB546C, 0x08B2DC98u, 0u);
    g_08D68D64 = created;
    g_08CE0C78 = platform::power_register_callback(game, -1, created);
}

GT_FUNCTION(0x08B2DDE8u, func_08B2DDE8, Word, (Game &game)) {
    return g_08D68D60;
}

GT_FUNCTION(0x08B2DDF4u, func_08B2DDF4, Word, (Game &game)) {
    return g_power_event_mask;
}

// copy_constant_string(this, n) -> this: libc_strncpy(this, 0x08CB5474, n).
GT_FUNCTION(0x08B2DE38u, copy_constant_string, Word, (Game &game, Ptr<u8> self, u32 count)) {
    GT_FRAME(0x10u);
    (void)libc_strncpy(game, self, text_08CB5474, count);
    return self;
}

// 0x08B2DF58: platform::rtc_get_current_tick(frame) then platform::rtc_set_tick(frame + 8, frame); either failure answers v0 = v1 = -1, success runs
// 0x08B2DE94(frame + 8) and keeps its v0 / v1.
GT_FUNCTION(0x08B2DF58u, get_current_time_seconds, DoubleWord, (Game &game)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B2DE94, local_8, 8u);
    if (platform::rtc_get_current_tick(game, frame.at(0)) != 0) {
        return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    if (platform::rtc_set_tick(game, address_of(local_8), frame.at(0)) != 0) {
        return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    return get_record_total_seconds(game, &local_8);
}

// ---- 0x08B2E064: r = platform::get_thread_id(); r == 0x80020064 tails to 0x08B32A34(0x7D0), otherwise platform::delay_thread(). ----
GT_FUNCTION(0x08B2E064u, delay_briefly, Void, (Game &game)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = platform::get_thread_id(game);
    }
    // The `bne` delay slot sets a0 = 0x7D0 on both paths, so the else branch carries it too.
    if (result == 0x80020064u) {
        func_08B32A34(game);
    } else {
        platform::delay_thread(game, 0x7D0u);
    }
}

GT_FUNCTION(0x08B2E09Cu, func_08B2E09C, Word, (Game &game)) {
    return platform::get_thread_current_priority(game);
}

// func_08B2E0A4(state): the import at platform::change_thread_priority (0, state); raise_thread_priority() -> the import at
// platform::get_thread_current_priority's result, after the platform::change_thread_priority import (0, 16).
GT_FUNCTION(0x08B2E0A4u, func_08B2E0A4, Word, (Game &game, u32 priority)) {
    return platform::change_thread_priority(game, 0, priority);
}

GT_FUNCTION(0x08B2E0B0u, raise_thread_priority, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = platform::get_thread_current_priority(game);
    platform::change_thread_priority(game, 0, 16);
    return result;
}

GT_FUNCTION(0x08B2E0E4u, func_08B2E0E4, Word, (Game &game, u32 thread_id, u32 priority)) {
    return platform::change_thread_priority(game, thread_id, priority);
}

// Import wrappers: func_08B2E0EC(x) -> func_08C7AA50(0, x); func_08B2E224(this) -> func_08C7A9D8(*this, 0); func_08B2E214(this) ->
// func_08C7A9D0(*this, 32, this).
GT_FUNCTION(0x08B2E0ECu, func_08B2E0EC, Void, (Game &game, u32 priority)) {
    platform::change_thread_priority(game, 0, priority);
}

// Runs both halves of an operation and returns the first result.
GT_FUNCTION(0x08B2E0F8u, run_two_calls, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    const u32 result = func_08B2E09C(game);
    func_08B2E0EC(game, self);
    return result;
}

GT_FUNCTION(0x08B2E134u, func_08B2E134, Word, (Game &, u32 self)) {
    return self + 0xFFFFFFC1u;
}

GT_FUNCTION(0x08B2E1ACu, free_thread_slot, Void, (Game &game, Ptr<Object_08B2E1AC> self)) {
    if (self == 0u) return;
    {
        GT_FRAME(0x10u);
        func_08B1B8F8(game);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B2E1ECu, func_08B2E1EC, Word, (Game &game, Ptr<u32> destination)) {
    *destination = 4294967295u;
    return 4294967295u;
}

// func_08B2E1F8(int *p): *p = -1.
GT_FUNCTION(0x08B2E1F8u, func_08B2E1F8, Word, (Game &game, Ptr<u32> destination)) {
    *destination = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B2E204u, func_08B2E204, Void, (Game &)) {
}

GT_FUNCTION(0x08B2E20Cu, func_08B2E20C, Void, (Game &)) {
}

GT_FUNCTION(0x08B2E214u, func_08B2E214, Word, (Game &game, Ptr<u32> thread_handle)) {
    return platform::start_thread(game, *thread_handle, 32, thread_handle);
}

// 0x08B2E224: thread_handle = *thread_handle; j platform::wait_thread_end; a1 = 0 — platform::wait_thread_end is a `.sceStub.text` entry (host HLE import).
GT_FUNCTION(0x08B2E224u, func_08B2E224, Void, (Game &game, Ptr<u32> thread_handle)) {
    platform::wait_thread_end(game, *thread_handle, 0u);
}

// Calls the first routine with (0, 1) and ends in the second.
GT_FUNCTION(0x08B2E230u, sleep_at_priority_one, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        platform::change_thread_priority(game, 0, 1);
    }
    return platform::sleep_thread_cb(game);
}

// 0x08B2E250: a two-word local {0x08B2E230, 0} handed to 0x08B1B96C(&local, 0, 1); its result is stored at 0x08D68D84 and
// returned.
GT_FUNCTION(0x08B2E250u, start_global_thread, Void, (Game &game)) {
    GT_FRAME(0x20u);
    const u32 local = frame.at(0u);
    put(game, local, 0x08B2E230u);
    put(game, local + 4u, 0u);
    const u32 handle = create_thread_record_with_empty_callback(game, local, 0u, 1u);
    g_global_thread_handle = handle;
}

// destroy_and_delete_thread(slot = self): free_thread_slot(slot, 0), then the tail jump to the import stub platform::delete_thread (sceKernelDeleteThread) with self = *slot (the thread id; the load sits in the delay slot of the jal). v0 / v1 are the import's.
GT_FUNCTION(0x08B2E28Cu, destroy_and_delete_thread, Word, (Game &game, Ptr<Object_08B2E1AC> self)) {
    u32 thread;
    {
        GT_FRAME(0x10u);
        thread = self->thread;
        free_thread_slot(game, self);
    }
    return platform::delete_thread(game, thread);
}

// 0x08A8DB8C: j 0x08A8DAB4; addiu a2, zero, 0x5
// 0x08ACC0EC: j 0x08ACBC10; lw delay, 0x0(delay)
// 0x08ACC6B4: j 0x08ACC640; lw delay, 0x0(delay)
// 0x08AD096C: j 0x08B2E9F8; nop
// 0x08B19FEC: j 0x08B19FB0; lw delay, 0x0(delay)
// 0x08B2E2B8: j platform::delay_thread; nop  (platform::delay_thread is a `.sceStub.text` entry: ThreadManForUser import
// 0xCEADEB47, `sceKernelDelayThread` in `recomp/generated/generated_registry.cpp`; the tail call hands the host HLE
// implementation the caller's delay unchanged, as the original does)
GT_FUNCTION(0x08B2E2B8u, sleep_microseconds, Word, (Game &game, u32 delay)) {
    return platform::delay_thread(game, delay);
}

// 0x08B2E2E4: s0 = *self, v0 = clamp_priority_level(priority_level), tail func_08C7AA50(s0, v0).
GT_FUNCTION(0x08B2E2E4u, set_thread_priority, Word, (Game &game, Ptr<Object_08B2E2E4> self, u32 priority_level)) {
    GT_FRAME(0x10u);
    const u32 inner = self->f0;
    const u32 result = clamp_priority_level(game, priority_level);
    frame.close();
    return platform::change_thread_priority(game, inner, result);
}

// get_ranged_priority(index = a0, x = a1): clamps x plus a per-index offset into a per-index range (the original stores the three candidates in a stack array and picks with movz; signed compares): index 0 answers 0x10; 1, 4 and every index >= 7: x + 0x40 into [0x30, 0x4F]; 2: x + 0x60 into [0x50, 0x6F]; 3: x + 0x18 into [0x11, 0x1F]; 5: x + 0x28 into [0x20, 0x2F]; 6: x + 0x19 into [0x11, 0x1F].
// The jump table is at 0x08C93A58 (7 entries). Only v0 is the result; a0 / a1 / v1 hold the intermediate values as the original leaves them (the callers do not read them).
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (index < 7u) {`; `case 2u: offset = 0x60; low = 0x50; high = 0x6F; break;`; `default: break;`; `ctx.gpr[2] = static_cast<u32>(raised < high + 1 ? raised : high);`.
GT_FUNCTION(0x08B2E314u, get_ranged_priority, Word, (Game &game, u32 index, u32 x)) {
    GT_FRAME(0x10u);
    s32 offset = 0x40;
    s32 low = 0x30;
    s32 high = 0x4F;
    if (index < 7u) {
        switch (index) {
        case 0u:
            return 0x10u;
        case 2u: offset = 0x60; low = 0x50; high = 0x6F; break;
        case 3u: offset = 0x18; low = 0x11; high = 0x1F; break;
        case 5u: offset = 0x28; low = 0x20; high = 0x2F; break;
        case 6u: offset = 0x19; low = 0x11; high = 0x1F; break;
        default: break;
        }
    }
    const s32 shifted = signed_of(x) + offset;
    const s32 raised = shifted < low ? low : shifted;
    return static_cast<u32>(raised < high + 1 ? raised : high);
}

// get_current_thread_id_2() -> the thread record of the current thread (the word of the table at 0x08D68DC0, 12-byte entries indexed by find_range_index(&_)),
// read with interrupts suspended (func_08C7A888 / func_08C7A8A8); func_08C7A9E8 (the thread id import; tail call) without one.
GT_FUNCTION(0x08B2E6DCu, get_current_thread_id_2, Word, (Game &game)) {
    u32 record;
    {
        GT_SHARED_FRAME(0x10u);
        const u32 flags = platform::cpu_suspend_intr(game);
        const u32 index = find_range_index(game, frame.at(0u));
        record = static_cast<s32>(index) < 0 ? 0u : word(game, &g_thread_stack_range_table + index * 12u);
        platform::cpu_resume_intr(game, flags);
    }
    const u32 result = record;
    if (record != 0u) return result;
    return platform::get_thread_id(game);
}

GT_FUNCTION(0x08B2E750u, func_08B2E750, Word, (Game &game)) {
    return get_current_thread_id_2(game);
}

// Releases every entry of the list except the current one.
GT_FUNCTION(0x08B2E758u, terminate_other_threads, Void, (Game &game)) {
    GT_FRAME(0x20u);
    const u32 current = get_current_thread_id_2(game);
    const s32 count = static_cast<s32>(g_thread_stack_range_count->count);
    if (count <= 0) return;
    Ptr<Object_08B2E758_entry> entry = pointer_cast<Object_08B2E758_entry>(&g_thread_stack_range_table);
    s32 index = 0;
    do {
        const u32 item = entry->f0;
        ++index;
        ++entry;
        if (current != item) platform::terminate_delete_thread(game, item);
    } while (index < static_cast<s32>(g_thread_stack_range_count->count));
}

// create_thread_record(info, params, prio) -> a new 24-byte thread record: a thread (name from gt_libc_sprintf(.., "%s", counter 0x08D773FC + 1)) is created
// with entry 0x08B2E620, priority clamp_priority_level(prio) and a stack of 5120 or (params +0x4 rounded up to 16) + 1024 bytes (func_08C7AA18, retried with
// delay_briefly while it fails with -1), then started/queried (func_08C7AA80 on a 108-byte block) and the record filled from the info.
GT_FUNCTION(0x08B2E7DCu, create_thread_record, Word, (Game &game, Ptr<Object_08B2E7DC> info, Ptr<Object_08B2E7DC_1> params, u32 priority_level)) {
    GT_FRAME(0xB0u);
    const u32 priority = clamp_priority_level(game, priority_level);
    u32 stack = 5120u;
    const u32 requested = params->requested;
    if (requested != 0u) stack = ((requested + 15u) & ~15u) + 1024u;
    const u32 flags = platform::cpu_suspend_intr(game);
    const u32 counter = g_thread_record_counter + 1u;
    g_thread_record_counter = counter;
    platform::cpu_resume_intr(game, flags);
    (void)gt_libc_sprintf(game, frame.at(0u), text_08CB547C, counter);
    u32 thread;
    for (;;) {
        thread = platform::create_thread(game, frame.at(0u), 0x08B2E620u, priority, stack, 0u, 0u);
        if (thread != 0xFFFFFFFFu) break;
        (void)delay_briefly(game);
    }
    (void)gt_libc_memset(game, frame.at(32u), 0u, 108u);
    put(game, frame.at(32u), 108u);
    platform::refer_thread_status(game, thread, frame.at(32u));
    const u32 low = word(game, frame.at(80u));
    const u32 high = word(game, frame.at(84u));
    const Ptr<Object_08B1BA0C> record = static_cast<u32>(operator_new(game, 24u));
    (void)initialize_thread_record(game, record, 0u);
    record->high = high;
    record->entry_point = info->f0;
    record->f8 = info->f4;
    record->low = low;
    record->thread = thread;
    record->fD = 0u;
    return record;
}

// Fixed-argument tail calls: func_08B2E924 -> func_08C7A9B0(0, 0x4000); func_08AD354C ->
// get_dynres_string_member_value(the object at 0x08D404AC); func_08AF98D0(a, b) -> clamp_element_step_by_limits(b, a);
// func_08AF76E8(a, b) -> func_08C4063C(b, a + 4); func_08ACF184(this, flag) -> set_flag_and_run_subobjects(this + 0xFC,
// flag); func_089099F4(this): clears *this, then reset_record_for_new_key(this).
GT_FUNCTION(0x08B2E924u, func_08B2E924, Void, (Game &game)) {
    platform::change_current_thread_attr(game, 0u, 0x4000u);
}

// Calls with the three fields and keeps the result in the first word.
GT_FUNCTION(0x08B2E930u, create_callback_2, Word, (Game &game, Ptr<Object_08B2E930> self)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const u32 second = self->f8;
    const u32 third = self->fC;
    self->callback_result = (result = static_cast<u32>(platform::create_callback(game, self->f4, second, third)));
    return result;
}

// --- 0x08B2E98C: creates a singleton once (`0x08D690F8` keeps the handle) -----------------------------------------------------
GT_FUNCTION(0x08B2E98Cu, create_singleton_thread_once, Void, (Game &game)) {
    GT_FRAME(0x20u);
    const u32 existing = g_singleton_thread;
    if (existing != 0u) return;
    g_callback_pending_flag = 1u;
    put(game, frame.at(0u), 0x08B2EAC8u);
    put(game, frame.at(4u), 0u);
    const u32 first = get_ranged_priority(game, 3u, 0u);
    const u32 second = func_08B2E134(game, first);
    const u32 created = create_thread_record_with_empty_callback(game, frame.at(0u), second, 0u);
    g_singleton_thread = created;
}

// ---- 0x08B2E9F8: releases the global at 0x08D690F8 (flag 0x08D690F4 cleared first) and clears the pointer. ----
GT_FUNCTION(0x08B2E9F8u, release_global_object_clear_flag, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 object = g_singleton_thread;
    if (object == 0u) {
        return;
    }
    g_callback_pending_flag = 0u;
    destroy_and_delete_global_thread(game, object);
    g_singleton_thread = 0u;
}

// Runs the three shutdown steps of a global object.
GT_FUNCTION(0x08B2EA94u, pulse_global_waiter, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, &g_global_waiter_lock);
        pulse_first_waiter(game, &g_global_waiter_lock);
    }
    return static_cast<u32>(RecursiveLock_release(game, &g_global_waiter_lock));
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B2EAC8: drain the global callback list.
//
// The interrupts are suspended (08C7A9E8, the state kept at 0x08D690F0) and an alarm is set
// (08C7AA48(0x1046A, 0x08B2E964, 0), the handle tail-called later). While the byte at 0x08D690F4 is set, the
// 0x08D690C4 lock is taken (08B34888, and 08B34B2C when 0x08D690C0 is clear), the list at 0x08D690C0 is detached
// and every node runs its callback at +0x30 with word(node + 0x34), then is released through 08B28C74(node + 4);
// 08C7A9F0 (sceKernelCheckCallback) closes the section. 08C7AA60 takes over at the end with the alarm handle.
// ---------------------------------------------------------------------------------------------------------------
GT_FUNCTION(0x08B2EAC8u, drain_callback_list, Word, (Game &game)) {
    GT_FRAME(0x30u);
    const u32 answer = platform::get_thread_id(game);
    g_suspend_state = answer;  // the suspend state, in the second call's delay slot
    const u32 alarm = platform::set_alarm(game, 0x1046Au, 0x08B2E964u, 0u);
    u32 pending = g_callback_pending_flag;
    while (pending != 0u) {
        RecursiveLock_acquire(game, &g_global_waiter_lock);
        if (g_callback_list_head == 0u) wait_releasing_lock(game, &g_global_waiter_lock);
        RecursiveLock_release(game, &g_global_waiter_lock);
        RecursiveLock_acquire(game, &g_global_waiter_lock);
        Ptr<Object_08B2EAC8_next> node = g_callback_list_head;
        g_callback_list_head = 0u;  // detached in the last unlock's delay slot
        RecursiveLock_release(game, &g_global_waiter_lock);
        while (node != 0u) {
            const u32 callback = node->f4.node.f0;
            const Ptr<Object_08B2EAC8_next> next = node->next;
            if (callback != 0u) (void)call_pointer(game, callback, {node->f4.node.f4});
            signal_waiter_locked(game, address_of(node->f4));
            node = next;
        }
        platform::check_callback(game);
        pending = g_callback_pending_flag;
    }
    frame.close();
    return platform::cancel_alarm(game, alarm);
}

// 0x200 (0x08B2EBE4, a0 = a function, a1 = its argument): when platform::get_thread_id() answers the word at 0x08D690F0 the function
// runs directly with the argument (a zero function answers nothing). Otherwise the frame keeps the two at sp+0x30 /
// sp+0x34 and sp itself at 0x08D690C0 between 0x08B28D34() and the 0x08D690C4 dispatches 0x08B34888, 0x08B34B24,
// 0x08B34888, 0x08B34C1C and 0x08B34B24, then 0x08B28C44(sp + 4) and 0x08B28BE0(sp + 4) run. v0 = the last result.
GT_FUNCTION(0x08B2EBE4u, run_on_owner_thread, Void, (Game &game, u32 function, u32 argument_value)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 current = platform::get_thread_id(game);
    if (current == g_suspend_state) {
        if (function != 0u) call_address(game, function, {argument_value});
        return;
    }
    RecursiveLock_reset(game, frame.at(4u));
    put(game, frame.at(0x30u), function);
    put(game, frame.at(0x34u), argument_value);
    RecursiveLock_acquire(game, &g_global_waiter_lock);
    const u32 saved = g_callback_list_head;
    g_callback_list_head = address_of(local_0);
    local_0 = saved;
    RecursiveLock_release(game, &g_global_waiter_lock);
    RecursiveLock_acquire(game, &g_global_waiter_lock);
    pulse_first_waiter(game, &g_global_waiter_lock);
    RecursiveLock_release(game, &g_global_waiter_lock);
    wait_for_signal_locked(game, frame.at(4u));
    func_08B28BE0(game);
}

// A 0x20-byte block on the stack (the three arguments at +4, +8 and +0xC) goes to 0x08B2E930 through the exception-frame thunk
// 0x08B2EBE4; the word the callee leaves at the block's start is returned.
GT_FUNCTION(0x08B2ECACu, create_callback_on_owner_thread, Word, (Game &game, u32 name, u32 function, u32 third)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), name);
    put(game, frame.at(0x8u), function);
    put(game, frame.at(0xCu), third);
    run_on_owner_thread(game, 0x08B2E930u, frame.at(0u));
    return word(game, frame.at(0u));
}

// func_08B2ECE0(): nothing.
GT_FUNCTION(0x08B2ECE0u, func_08B2ECE0, Void, (Game &)) {
}

GT_FUNCTION(0x08B2ECE8u, func_08B2ECE8, Void, (Game &)) {
}

GT_FUNCTION(0x08B2ED6Cu, func_08B2ED6C, Word, (Game &game, u32 param, u32 buffer, u32 size)) {
    return platform::utility_get_system_param_string(game, param, buffer, size);
}

GT_FUNCTION(0x08B2ED74u, func_08B2ED74, Word, (Game &game, u32 parameter_id, u32 destination)) {
    return platform::utility_get_system_param_int(game, parameter_id, destination);
}

// Clears the object, with -1 in two fields.
GT_FUNCTION(0x08B2ED7Cu, clear_record, Word, (Game &game, Ptr<Object_08B2ED7C> self)) {
    self->f10 = 0xFFFFFFFFu;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

// Initialises the record: -1 at +0x10 and +0xC, zeroed +0, byte +4 and +8.
GT_FUNCTION(0x08B2ED98u, clear_record_2, Word, (Game &game, Ptr<Object_08B2ED98> self)) {
    self->f10 = 0xFFFFFFFFu;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

// init_module_from_path with other constants:
GT_FUNCTION(0x08B2EDB4u, init_type_one_record, Word, (Game &game, Ptr<Object_08B2EDB4> self, u32 value)) {
    self->f10 = 0xFFFFFFFFu;
    self->type = 1u;
    self->f8 = value;
    self->f4 = 0u;
    self->fC = 0xFFFFFFFFu;
    return 1u;
}

GT_FUNCTION(0x08B2EDD4u, init_module_from_path, Word, (Game &game, Ptr<Object_08B2EDD4> self, Ptr<u8> value)) {
    self->handle = 0xFFFFFFFFu;
    self->state = 1u;
    self->name = value;
    self->active = 0u;
    self->module_id = 0xFFFFFFFFu;
    return 1u;
}

// init_module_entry with other constants:
GT_FUNCTION(0x08B2EDF4u, init_record_with_type, Word, (Game &game, Ptr<Object_08B2EDF4> self, u32 value, u32 a2)) {
    self->f10 = 0xFFFFFFFFu;
    self->type = value;
    self->fC = a2;
    self->f4 = 0u;
    self->f8 = 0u;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B2EE10u, init_module_entry, Word, (Game &game, Ptr<Object_08B2EDD4> self, u32 value, u32 a2)) {
    self->handle = 0xFFFFFFFFu;
    self->state = value;
    self->module_id = a2;
    self->active = 0u;
    self->name = 0u;
    return 0xFFFFFFFFu;
}

// 0x08B2EFDC (a0, a1): tail call wait_for_counter_value(0x08D69138, a1, a0, a1).
GT_FUNCTION(0x08B2EFDCu, func_08B2EFDC, Void, (Game &game, u32 a0, u32 a1)) {
    wait_for_counter_value(game, pointer_cast<Object_08B1C590>(&g_pump_counter), a1, a0, a1);
}

// 0x088057A0: j 0x08A4D37C; nop
// 0x0885C0D4: j 0x08864A74; lw a0, 0x4(a0)
// 0x0885F428: j 0x0885F3FC; lw a0, 0x0(a0)
// 0x08891560: j 0x088910E4; lw a0, 0x0(a0)
// 0x088A3710: j 0x088A5E5C; addiu a0, a0, 0x8
// 0x089F0AF4: j 0x08B0B8CC; addiu a0, a0, 0xC
// 0x08A8DB8C: j 0x08A8DAB4; addiu a2, zero, 0x5
// 0x08ACC0EC: j 0x08ACBC10; lw a0, 0x0(a0)
// 0x08ACC6B4: j 0x08ACC640; lw a0, 0x0(a0)
// 0x08AD096C: j 0x08B2E9F8; nop
// 0x08B19FEC: j 0x08B19FB0; lw a0, 0x0(a0)
// 0x08B2E2B8: j platform::delay_thread; nop  (platform::delay_thread is a `.sceStub.text` entry: ThreadManForUser import
// 0xCEADEB47, `sceKernelDelayThread` in `recomp/generated/generated_registry.cpp`; the tail call hands the host HLE
// implementation the caller's a0 unchanged, as the original does)
// 0x08B2EFF0: j 0x08B599E0; addiu a0, zero, 0x1
GT_FUNCTION(0x08B2EFF0u, func_08B2EFF0, Word, (Game &game)) {
    return render::wait_vblanks(game, 0x1u);
}

// 0x08B2F060: one-time setup behind the byte at 0x08D6915C. The byte gates the body: a nonzero byte returns it in
// v0; zero stores 1 there and runs 0x08B2E314(0, 0), 0x08B2E134(answer) and 0x08B1B92C(&block + 8, &block, answer, 0),
// keeping the last answer at 0x08D69158. The block is zero, 0x1000, 0x08B2EFF8 and zero.
GT_FUNCTION(0x08B2F060u, create_global_thread_once, Void, (Game &game)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 state = g_global_thread_busy;
    if (state != 0u) return;
    g_global_thread_busy = 1u;
    local_0[1] = 0x1000u;
    put(game, frame.at(8u), 0x08B2EFF8u);
    put(game, frame.at(0xCu), 0u);
    local_0[0] = 0u;
    const u32 first = get_ranged_priority(game, 0u, 0u);
    const u32 second = func_08B2E134(game, first);
    const u32 result = create_tagged_thread_record(game, frame.at(8u), address_of(local_0[0]), second, 0u);
    g_global_thread = result;
}

// ---- 0x08B2F0D4: when the byte at 0x08D6915C is set, clear it and release the word at 0x08D69158. ----
GT_FUNCTION(0x08B2F0D4u, release_global_thread, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 flag = g_global_thread_busy;
    if (flag == 0u) {
        return;
    }
    const u32 object = g_global_thread;
    g_global_thread_busy = 0u;
    destroy_and_delete_global_thread(game, object);
    g_global_thread = 0u;
}

GT_FUNCTION(0x08B2F114u, func_08B2F114, Void, (Game &game, u32 value)) {
    methods_08CE0C7C[0u] = value;
}

// 0x08B2F1EC (a0 = this): constructor of a large object: fields +4..+0x18, 0x08B28DCC(this + 0x8FC), fields up to +0x964C (-1 in
// +0xC / +0x12A8 / +0x9638 / +0x963C, 0x08B2F17C(0x4C00, 0) at +0x964C), memsets of +0x1C (0x80), +0xB0 (0x848), +0x928 (0x980),
// +0x12B8 (0x8300) and +0x95B8 (0x80); the global at 0x08D69160 = this. v0 = the last memset's result.
GT_FUNCTION(0x08B2F1ECu, Class_08CDA720_construct, Word, (Game &game, Ptr<Object_08B2F1EC> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDA720;
    self->fA0 = 0u;
    self->fA8 = 0u;
    self->fA4 = 0u;
    self->fAC = 0u;
    self->f6 = 1u;
    self->fC = 0xFFFFFFFFu;
    self->f4 = 0u;
    self->f5 = 0u;
    self->f7 = 0u;
    self->f8 = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f8F8 = 0u;
    LightMutex_create(game, address_of(self->mutex));
    self->f12B0 = 0u;
    self->f12B4 = 0u;
    const u32 high = self + 0x10000u;
    put(game, high - 0x69C0u, 0u);
    put(game, high - 0x69BCu, 0u);
    put(game, high - 0x69C4u, 0xFFFFFFFFu);
    self->f12A8 = 0xFFFFFFFFu;
    put(game, high - 0x69C8u, 0xFFFFFFFFu);
    put8(game, high - 0x69B8u, 0u);
    const u32 table = allocate_memory_block(game, 0x4C00u, 0u);
    put(game, high - 0x69B4u, table);
    gt_libc_memset(game, address_of(self->f1C), 0u, 0x80u);
    gt_libc_memset(game, address_of(self->fB0), 0u, 0x848u);
    gt_libc_memset(game, self + 0x928u, 0u, 0x980u);
    gt_libc_memset(game, address_of(self->f12B8), 0u, 0x8300u);
    const u32 result = gt_libc_memset(game, address_of(self->f95B8), 0u, 0x80u);
    g_event_matcher = self;
    return result;
}

GT_FUNCTION(0x08B2F548u, func_08B2F548, Void, (Game &game, Ptr<Object_08B2F44C> self)) {
    self->entry_count = 0u;
}

// True when the signed argument is in [0, word(self+0x8F8)); the bound is signed.
// Index range check: returns 1 when a1 (signed) is in [0, word(self + 0x8F8)), else 0. The count is read only for a
// non-negative index. v0 and v1 both carry the result.
GT_FUNCTION(0x08B2F5ACu, is_index_in_range, Word, (Game &game, Ptr<Object_08B2F44C> self, s32 index)) {
    u32 result = 0u;
    if (index >= 0) {
        const s32 count = static_cast<s32>(self->entry_count);
        if (index < count) result = 1u;
    }
    return result;
}

GT_FUNCTION(0x08B2F704u, func_08B2F704, Word, (Game &)) {
    return 0u;
}

// 0x08B2F70C (a0 = an object, a1 = a word): builds the six-word record at sp (a1 then zeros) and passes it, with the member at a0 + 0x8FC, to
// 0x08B344E0; then gives the record (a0 = sp) and *(a0 + 0x18) (a1) to the callback at *(a0 + 0x14) when there is one, and calls 0x08B3457C.
GT_FUNCTION(0x08B2F70Cu, notify_event, Word, (Game &game, Ptr<Object_08B2F44C> object, u32 value)) {
    GT_FRAME(0x30u);
    const u32 member = object + 0x8FCu;
    const u32 record = frame.at(0u);
    put(game, record, value);
    put(game, record + 0x4u, 0u);
    put(game, record + 0x8u, 0u);
    put(game, record + 0xCu, 0u);
    put(game, record + 0x10u, 0u);
    put(game, record + 0x14u, 0u);
    gt_libc_page_heap_heap_lock(game, member);
    const u32 callback = object->callback;
    if (callback != 0u) call_pointer(game, callback, {record, object->callback_arg});
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, member));
}

GT_FUNCTION(0x08B2F774u, sanitize_selector, Word, (Game &, Ptr<Object_08B2F44C>, u32 selector)) {
    return selector < 0xEu ? selector : 0u;
}

GT_FUNCTION(0x08B2F948u, func_08B2F948, Word, (Game &game, Ptr<Object_08B2F44C> table, u32 index)) {
    return get_entry_by_index_2(game, table, index);
}

// A signed word at +0xC of `self` below zero returns 0 at once. Otherwise, with `option_length` above zero and `option` set,
// platform::net_adhoc_matching_cancel_target_with_opt runs; without them platform::net_adhoc_matching_cancel_target does.
// A result that is not negative returns 1, a negative one 0.
GT_FUNCTION(0x08B2FBECu, cancel_matching_target, Word, (Game &game, Ptr<Object_08B2F44C> self, Ptr<Object_08B2F5D0_1> target, u32 option_length, u32 option)) {
    GT_FRAME(0x10u);
    const s32 matching_id = static_cast<s32>(self->matching_id);
    if (matching_id < 0) {
        return 0u;
    }
    s32 result;
    if (static_cast<s32>(option_length) > 0 && option != 0u) {
        result = platform::net_adhoc_matching_cancel_target_with_opt(game, matching_id, target, option_length, option);
    } else {
        result = platform::net_adhoc_matching_cancel_target(game, matching_id, target);
    }
    return result >= 0 ? 1u : 0u;
}

} // namespace gt::game
