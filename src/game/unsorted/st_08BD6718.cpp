// Structured rewrites of functions from 08BD6718 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08BD6718u, func_08BD6718, Word, (Game &game, u32 owner)) {
    {
        Frame frame(game, 0x10u);
        const u32 vtable = 0x08CC55E0u;
        put(game, owner, vtable);
        release_block(game, word(game, owner + 0x14u));
    }
    return func_08BAEF88(game, owner);
}

// a0 = the object. Sets its vtable to 0x08CC5628, releases the shared pointer at +0x2C and the object at +0x24 (its count at +8,
// then virtual +0xC), then sets the vtable to 0x08CC3000, which is the result.
GT_FUNCTION(0x08BD7388u, func_08BD7388, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 child = word(game, object + 0x2Cu);
    put(game, object, 0x08CC5628u);
    release_block(game, child);
    const u32 member = word(game, object + 0x24u);
    if (member != 0u && count_down(game, member + 8u)) call_virtual(game, member, 0xCu, {member});
    put(game, object, 0x08CC3000u);
    return 0x08CC3000u;
}

// a0 = self. Calls 0x08909D98(self[+0xC]) and 0x08BBD3B4(self[+0x10], self[+0xC]), then tail-calls
// 0x08BBEA18(self[+0x10] + 0x98, self).
GT_FUNCTION(0x08BD96E0u, func_08BD96E0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 item = word(game, self + 0xCu);
        func_08909D98(game, item);
        func_08BBD3B4(game, word(game, self + 0x10u), item);
    }
    func_08BBEA18(game, word(game, self + 0x10u) + 0x98u);
}

// Copies the 0x1C-byte records of [from, end) to the array at dest: the word at +0, and two vectors of 2-byte elements (+4 / +0x10)
// copied into new blocks, with their block ends at +8 and +0x14. Returns the dest cursor after the last record.
GT_FUNCTION(0x08BDE70Cu, func_08BDE70C, Void, (Game &game, u32 from, u32 end, u32 destination)) {
    Frame frame(game, 0x40u);
    for (u32 source = from; source != end; source += 0x1Cu, destination += 0x1Cu) {
        if (destination != 0u) {
            put(game, destination, word(game, source));
            const s32 first_span = signed_of(word(game, source + 8u) - word(game, source + 4u));
            const u32 first_count = static_cast<u32>(first_span >> 1);
            put(game, destination + 4u, 0u);
            put(game, destination + 8u, 0u);
            put(game, destination + 0xCu, 0u);
            u32 first_block = 0u;
            if (first_count != 0u) first_block = static_cast<u32>(gt_libc_malloc(game, first_count * 2u));
            put(game, destination + 8u, first_block);
            put(game, destination + 4u, first_block);
            put(game, destination + 0xCu, first_block + first_count * 2u);
            const u32 first_end = func_08BDD8D8(game, word(game, source + 4u), word(game, source + 8u), first_block);
            put(game, destination + 8u, first_end);

            const s32 second_span = signed_of(word(game, source + 0x14u) - word(game, source + 0x10u));
            const u32 second_count = static_cast<u32>(second_span >> 1);
            put(game, destination + 0x10u, 0u);
            put(game, destination + 0x14u, 0u);
            put(game, destination + 0x18u, 0u);
            u32 second_block = 0u;
            if (second_count != 0u) second_block = static_cast<u32>(gt_libc_malloc(game, second_count * 2u));
            put(game, destination + 0x14u, second_block);
            put(game, destination + 0x10u, second_block);
            put(game, destination + 0x18u, second_block + second_count * 2u);
            const u32 second_end = func_08BDD910(game, word(game, source + 0x10u), word(game, source + 0x14u), second_block);
            put(game, destination + 0x14u, second_end);
        }
    }
}

// dest = a0, count = a1, source = a2: copies the 0x10-byte record at source into `count` consecutive records from dest
// (a zero dest skips its record). v0 is 0xB6DB0000 when a count is given and no record is copied, else the last copy's result.
GT_FUNCTION(0x08BDF14Cu, func_08BDF14C, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    Frame frame(game, 0x40u);
    if (count != 0u) {}  // the upper half of the divide constant the original left in v0
    for (u32 i = 0u; i < count; ++i) {
        if (destination != 0u) copy_record_437(game.rt, game.ctx, destination, source, frame.at(0u));
        destination += 0x10u;
    }
}

// first = a0, last = a1, dest = a2: copies each 0x10-byte record of [first, last) to the dest records, in order (a zero dest
// skips its record). Returns the dest cursor after the last record.
GT_FUNCTION(0x08BDF244u, func_08BDF244, Void, (Game &game, u32 first, u32 last, u32 destination)) {
    Frame frame(game, 0x30u);
    for (u32 source = first; source != last; source += 0x10u) {
        if (destination != 0u) copy_record_437(game.rt, game.ctx, destination, source, frame.at(0u));
        destination += 0x10u;
    }
}

// dest = a0, count = a1, source = a2: the same fill as 08BDF14C: `count` records from dest all take the record at source.
GT_FUNCTION(0x08BDF33Cu, func_08BDF33C, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    Frame frame(game, 0x40u);
    if (count != 0u) {}  // the upper half of the divide constant the original left in v0
    for (u32 i = 0u; i < count; ++i) {
        if (destination != 0u) copy_record_437(game.rt, game.ctx, destination, source, frame.at(0u));
        destination += 0x10u;
    }
}

// a0 = self. Retains the holder at self+0x2C, calls the entry of self+0x30 with this = base + (flags >> 1), a1 = flags and
// a2 = base (base = self+0x28, flags = self+0x34; bit 0 of flags picks the entry from this's vtable), then releases the holder.
// Returns the word at self+0x1C, read after the call.
GT_FUNCTION(0x08BE1430u, func_08BE1430, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 holder = word(game, self + 0x2Cu);
    retain_block(game, holder);
    const u32 flags = word(game, self + 0x34u);
    put8(game, self + 0xEu, 0u);
    put(game, self + 0x1Cu, 0u);
    const u32 base = word(game, self + 0x28u);
    const u32 this_ptr = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 entry = word(game, self + 0x30u);
    const u32 target = (flags & 1u) != 0u ? word(game, word(game, this_ptr) + entry) : entry;
    call_address(game, target, {this_ptr, flags, base});
    const u32 result = word(game, self + 0x1Cu);
    release_block(game, holder);
    return result;
}

// a0 = self (the free list, its lock at self+0xC), a1 = alignment (a power of two). Under the lock, returns the largest size
// left in any chained block once its start is rounded up to the alignment and its size is rounded down; 0 when there is none.
GT_FUNCTION(0x08BE3B38u, func_08BE3B38, Word, (Game &game, u32 self, u32 a1)) {
    const u32 low_bits = a1 - 1u;
    const u32 align_mask = ~low_bits;
    const u32 lock = self + 0xCu;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 best = 0u;
    u32 node = word(game, self + 4u);
    if (node != 0u) {
        do {
            const u32 start = word(game, node + 0x14u);
            const u32 size = word(game, node + 0x18u);
            node = word(game, node + 8u);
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
GT_FUNCTION(0x08BE3DA8u, func_08BE3DA8, Void, (Game &game, u32 list, u32 node)) {
    const u32 head_slot = list + 4u;
    Frame frame(game, 0x20u);
    unlink_437(game, node);
    u32 after_block = word(game, node + 0xCu);
    put(game, node, 0u);
    u32 before_block = word(game, node + 0x10u);
    if (after_block != 0u && word(game, after_block) == head_slot) {
        const u32 sum = word(game, after_block + 0x18u) + word(game, node + 0x18u);
        put(game, after_block + 0x10u, before_block);
        put(game, after_block + 0x18u, sum);
        if (before_block != 0u) put(game, before_block + 0xCu, after_block);
        func_08B64654(game, node);
        node = after_block;
        after_block = word(game, after_block + 0xCu);
    }
    if (before_block != 0u && word(game, before_block) == head_slot) {
        const u32 sum = word(game, before_block + 0x18u) + word(game, node + 0x18u);
        const u32 start = word(game, node + 0x14u);
        put(game, before_block + 0xCu, after_block);
        put(game, before_block + 0x14u, start);
        put(game, before_block + 0x18u, sum);
        if (after_block != 0u) put(game, after_block + 0x10u, before_block);
        if (word(game, node) == head_slot) {
            unlink_437(game, node);
            put(game, node, 0u);
        }
        func_08B64654(game, node);
        node = before_block;
    }
    const u32 loaded = word(game, node);
    if (loaded == head_slot) return;
    put(game, node, head_slot);
    put(game, node + 4u, 0u);
    const u32 head = word(game, head_slot);
    put(game, node + 8u, head);
    if (head != 0u) put(game, head + 4u, node);
    put(game, head_slot, node);
}

// a0 = self, a1 = value, a2 = mode. Under the lock at self+0xC, finds a block with 0x08BE3C80(self, value, mode); returns the
// block's +0x14 word, or 0 when there is no block. (value and mode are passed on unchanged; their roles are not visible here.)
GT_FUNCTION(0x08BE40ACu, func_08BE40AC, Word, (Game &game, u32 self, u32 value, u32 mode)) {
    const u32 lock = self + 0xCu;
    Frame frame(game, 0x20u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 block = func_08BE3C80(game, self, value, mode);
    gt_libc_page_heap_heap_unlock(game, lock);
    return block != 0u ? word(game, block + 0x14u) : 0u;
}

// a0 = self, a1 = target. Does nothing when target is 0. Otherwise, under the lock at self+0xC, the node of self's list (self+8,
// key at +0x14) that holds target is removed with 0x08BE3DA8(self, node); then the lock is released (tail call).
GT_FUNCTION(0x08BE4120u, func_08BE4120, Void, (Game &game, u32 self, u32 target)) {
    if (target == 0u) return;
    const u32 lock = self + 0xCu;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        u32 node = word(game, self + 8u);
        if (node != 0u) {
            for (;;) {
                const u32 key = word(game, node + 0x14u);
                if (key == target) {
                    func_08BE3DA8(game, self, node);
                    break;
                }
                node = word(game, node + 8u);
                if (node == 0u) break;
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
