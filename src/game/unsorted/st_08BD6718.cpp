// Structured rewrites of functions from 08BD6718 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BD6718 {

using namespace gt::game::structured;

namespace {

// Copies the 0x10-byte record at `source` to `record`: the halfword at +0, and the 4-byte elements between +4 and +8 into a
// new block (guest::malloc). 0x08BDEAD8 copies the elements; its result is the block end, stored at +8, and the block end is at +0xC.
static void copy_record_437(Runtime &rt, AllegrexContext &ctx, u32 record, u32 source, u32 scratch) {
    put16(rt, record, u16_at(rt, source));
    const u32 begin = word(rt, source + 4u);
    const s32 elements = signed_of(word(rt, source + 8u) - begin) >> 2;
    put(rt, record + 4u, 0u);
    put(rt, record + 8u, 0u);
    put(rt, record + 0xCu, 0u);
    u32 bytes = 0u;
    u32 block = 0u;
    if (elements != 0) {
        bytes = static_cast<u32>(elements) * 4u;
        block = call(rt, ctx, guest::malloc, {bytes});
    }
    put(rt, record + 8u, block);
    put(rt, record + 4u, block);
    put(rt, record + 0xCu, block + bytes);
    const u32 copied_end = call(rt, ctx, 0x08BDEAD8u, {word(rt, source + 4u), word(rt, source + 8u), block, scratch});
    put(rt, record + 8u, copied_end);
}

// Takes `node` out of its chain: the previous node's +8 (or, when there is none, the slot that points at node) takes the
// next node, and the next node's +4 takes the previous one.
static void unlink_437(Runtime &rt, u32 node) {
    const u32 previous = word(rt, node + 4u);
    if (previous != 0u) {
        put(rt, previous + 8u, word(rt, node + 8u));
    } else {
        put(rt, word(rt, node), word(rt, node + 8u));
    }
    const u32 next = word(rt, node + 8u);
    if (next != 0u) put(rt, next + 4u, word(rt, node + 4u));
}

} // namespace

} // namespace st_08BD6718
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BD6718;

// a0 = the object. Sets its vtable to 0x08CC55E0, releases the shared pointer at object+0x14, then tail-calls 0x08BAEF88(object).
GT_FUNCTION(0x08BD6718u, Class_08CC55E0_destroy, Word, (Game &game, Ptr<Object_08BD6718> owner)) {
    {
        GT_FRAME(0x10u);
        const u32 vtable = methods_08CC55E0;
        owner->method_table = vtable;
        release_block(game, owner->block);
    }
    return func_08BAEF88(game, pointer_cast<Object_08B8E338>(owner));
}

// a0 = the object. Sets its vtable to 0x08CC5628, releases the shared pointer at +0x2C and the object at +0x24 (its count at +8,
// then virtual +0xC), then sets the vtable to 0x08CC3000, which is the result.
GT_FUNCTION(0x08BD7388u, destroy_shared_pointer_members, Word, (Game &game, Ptr<Object_08BAEC24> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08873ADC_node> child = object->f2C;
    object->method_table = methods_08CC5628;
    release_block(game, child);
    const Ptr<Object_08BD7388_member> member = object->f24;
    if (member != 0u && count_down(game, member + 8u)) call_virtual(game, member, 0xCu, {member});
    object->method_table = methods_08CC3000;
    return methods_08CC3000;
}

// a0 = self. Calls 0x08909D98(self[+0xC]) and 0x08BBD3B4(self[+0x10], self[+0xC]), then tail-calls
// 0x08BBEA18(self[+0x10] + 0x98, self).
GT_FUNCTION(0x08BD96E0u, Class_08CC55E0_destroy_held_object, Void, (Game &game, Ptr<Object_08BD6718> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08909D98> item = self->held_object;
        release_resources_2(game, item);
        free_block_under_lock(game, self->owner, item);
    }
    prune_unused_entries(game, self->owner + 0x98u);
}

// Copies the 0x1C-byte records of [from, end) to the array at dest: the word at +0, and two vectors of 2-byte elements (+4 / +0x10)
// copied into new blocks, with their block ends at +8 and +0x14. Returns the dest cursor after the last record.
GT_FUNCTION(0x08BDE70Cu, copy_28byte_record_range, Void, (Game &game, Ptr<Object_08BDE70C> from, u32 end, Ptr<Object_08BDE70C_2> destination)) {
    GT_FRAME(0x40u);
    for (Ptr<Object_08BDE70C> source = from; source != end; ++source, ++destination) {
        if (destination != 0u) {
            destination->f0 = source->f0;
            const s32 first_span = signed_of(source->first_span_end - source->first_span_begin);
            const u32 first_count = static_cast<u32>(first_span >> 1);
            destination->f4 = 0u;
            destination->f8 = 0u;
            destination->fC = 0u;
            Ptr<Object_08BDD8D8_2> first_block = 0u;
            if (first_count != 0u) first_block = static_cast<u32>(gt_libc_malloc(game, first_count * 2u));
            destination->f8 = first_block;
            destination->f4 = first_block;
            destination->fC = first_block + first_count * 2u;
            const u32 first_end = copy_first_pair_vector(game, source->first_span_begin, source->first_span_end, first_block);
            destination->f8 = first_end;

            const s32 second_span = signed_of(source->f14 - source->second_span_begin);
            const u32 second_count = static_cast<u32>(second_span >> 1);
            destination->f10 = 0u;
            destination->f14 = 0u;
            destination->f18 = 0u;
            Ptr<Object_08BDD910_2> second_block = 0u;
            if (second_count != 0u) second_block = static_cast<u32>(gt_libc_malloc(game, second_count * 2u));
            destination->f14 = second_block;
            destination->f10 = second_block;
            destination->f18 = second_block + second_count * 2u;
            const u32 second_end = copy_second_pair_vector(game, source->second_span_begin, source->f14, second_block);
            destination->f14 = second_end;
        }
    }
}

// dest = a0, count = a1, source = a2: copies the 0x10-byte record at source into `count` consecutive records from dest
// (a zero dest skips its record). v0 is 0xB6DB0000 when a count is given and no record is copied, else the last copy's result.
GT_FUNCTION(0x08BDF14Cu, fill_records, Void, (Game &game, Ptr<Object_0892A58C> destination, u32 count, Ptr<Object_0892A68C> source)) {
    GT_FRAME(0x40u);
    if (count != 0u) {}  // the upper half of the divide constant the original left in v0
    for (u32 i = 0u; i < count; ++i) {
        if (destination != 0u) copy_record_437(game.rt, game.ctx, destination, source, frame.at(0u));
        ++destination;
    }
}

// first = a0, last = a1, dest = a2: copies each 0x10-byte record of [first, last) to the dest records, in order (a zero dest
// skips its record). Returns the dest cursor after the last record.
GT_FUNCTION(0x08BDF244u, copy_records_when_fewer_follow, Void, (Game &game, Ptr<Object_08BDD878_1> first, Ptr<Object_08BDD878_1> last, Ptr<Object_08BDD878_1> destination)) {
    GT_FRAME(0x30u);
    for (Ptr<Object_08BDD878_1> source = first; source != last; ++source) {
        if (destination != 0u) copy_record_437(game.rt, game.ctx, destination, source, frame.at(0u));
        ++destination;
    }
}

// dest = a0, count = a1, source = a2: the same fill as 08BDF14C: `count` records from dest all take the record at source.
GT_FUNCTION(0x08BDF33Cu, fill_records_2, Void, (Game &game, Ptr<Object_08BDD878_1> destination, u32 count, u32 source)) {
    GT_FRAME(0x40u);
    if (count != 0u) {}  // the upper half of the divide constant the original left in v0
    for (u32 i = 0u; i < count; ++i) {
        if (destination != 0u) copy_record_437(game.rt, game.ctx, destination, source, frame.at(0u));
        ++destination;
    }
}

// a0 = self. Retains the holder at self+0x2C, calls the entry of self+0x30 with this = base + (flags >> 1), a1 = flags and
// a2 = base (base = self+0x28, flags = self+0x34; bit 0 of flags picks the entry from this's vtable), then releases the holder.
// Returns the word at self+0x1C, read after the call.
GT_FUNCTION(0x08BE1430u, invoke_bound_method, Word, (Game &game, Ptr<Object_08BE1430> self)) {
    GT_FRAME(0x10u);
    const u32 holder = self->f2C;
    retain_block(game, holder);
    const u32 flags = self->f34;
    self->fE = 0u;
    self->f1C = 0u;
    const u32 base = self->base;
    const Ptr<Object_08BE1430_this_ptr> this_ptr = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 entry = self->entry;
    const u32 target = (flags & 1u) != 0u ? word(game, this_ptr->method_table + entry) : entry;
    call_address(game, target, {this_ptr, flags, base});
    const u32 result = self->f1C;
    release_block(game, holder);
    return result;
}

// a0 = self (the free list, its lock at self+0xC), alignment = alignment (a power of two). Under the lock, returns the largest size
// left in any chained block once its start is rounded up to the alignment and its size is rounded down; 0 when there is none.
GT_FUNCTION(0x08BE3B38u, get_largest_aligned_free_size, Word, (Game &game, Ptr<Object_08BE3B38> self, u32 alignment)) {
    const u32 low_bits = alignment - 1u;
    const u32 align_mask = ~low_bits;
    const u32 lock = self + 0xCu;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 best = 0u;
    Ptr<Object_08BE3B38_node> node = self->head;
    if (node != 0u) {
        do {
            const u32 start = node->start;
            const u32 size = node->size;
            node = node->next;
            const u32 gap = ((low_bits + start) & align_mask) - start;
            const u32 usable = (size - gap) & align_mask;
            if (best < usable) best = usable;
        } while (node != 0u);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return best;
}

// a0 = list, a1 = node. Takes node out of the chain whose head is at list+4 and merges it with its adjacent free blocks (+0xC after,
// +0x10 before), then puts what is left back at the head. v0 is the value loaded last: the head slot when node is already there.
GT_FUNCTION(0x08BE3DA8u, release_and_merge_block, Void, (Game &game, Ptr<Object_08BE3BD0> list, Ptr<Object_08BE3BD0_1> node)) {
    const Ptr<Object_08BE3BD0_head> head_slot = address_of(list->free_head);
    GT_FRAME(0x20u);
    unlink_437(game, node);
    Ptr<Object_08BE3BD0_1> after_block = node->after_block;
    node->head = 0u;
    Ptr<Object_08BE3BD0_1> before_block = node->before_block;
    if (after_block != 0u && after_block->head == head_slot) {
        const u32 sum = after_block->capacity + node->capacity;
        after_block->before_block = before_block;
        after_block->capacity = sum;
        if (before_block != 0u) before_block->after_block = after_block;
        operator_delete(game, node);
        node = after_block;
        after_block = after_block->after_block;
    }
    if (before_block != 0u && before_block->head == head_slot) {
        const u32 sum = before_block->capacity + node->capacity;
        const u32 start = node->start;
        before_block->after_block = after_block;
        before_block->start = start;
        before_block->capacity = sum;
        if (after_block != 0u) after_block->before_block = before_block;
        if (node->head == head_slot) {
            unlink_437(game, node);
            node->head = 0u;
        }
        operator_delete(game, node);
        node = before_block;
    }
    const Ptr<Object_08BE3BD0_head> loaded = node->head;
    if (loaded == head_slot) return;
    node->head = head_slot;
    node->previous = 0u;
    const Ptr<Object_08BE3BD0_1> head = head_slot->next;
    node->next = head;
    if (head != 0u) head->previous = node;
    head_slot->next = node;
}

// a0 = self, a1 = value, a2 = mode. Under the lock at self+0xC, finds a block with 0x08BE3C80(self, value, mode); returns the
// block's +0x14 word, or 0 when there is no block. (value and mode are passed on unchanged; their roles are not visible here.)
GT_FUNCTION(0x08BE40ACu, get_block_word_locked, Word, (Game &game, Ptr<Object_08BE3BD0> self, u32 value, u32 mode)) {
    const u32 lock = self + 0xCu;
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08BE3BD0_1> block = allocate_aligned_block(game, self, value, mode);
    gt_libc_page_heap_heap_unlock(game, lock);
    return block != 0u ? u32(block->start) : 0u;
}

// a0 = self, a1 = target. Does nothing when target is 0. Otherwise, under the lock at self+0xC, the node of self's list (self+8,
// key at +0x14) that holds target is removed with 0x08BE3DA8(self, node); then the lock is released (tail call).
GT_FUNCTION(0x08BE4120u, free_block_by_address, Void, (Game &game, Ptr<Object_08BE3BD0> self, u32 target)) {
    if (target == 0u) return;
    const u32 lock = self + 0xCu;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        Ptr<Object_08BE3BD0_1> node = self->allocated_head.next;
        if (node != 0u) {
            for (;;) {
                const u32 key = node->start;
                if (key == target) {
                    release_and_merge_block(game, self, node);
                    break;
                }
                node = node->next;
                if (node == 0u) break;
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
