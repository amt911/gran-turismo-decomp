// Structured rewrites of functions from 08BD6718 on, in address order (each was a register-style body before; same address, same behaviour).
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

// a0 = the object. Sets its vtable to 0x08CC55E0, releases the shared pointer at object+0x14, then tail-calls 0x08BAEF88(object).
void func_08BD6718(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 vtable = 0x08CC55E0u;
        give(ctx, vtable);
        put(rt, owner, vtable);
        release_block(rt, ctx, word(rt, owner + 0x14u));
    }
    tail_call(ctx, 0x08BAEF88u, {owner});
}

// a0 = the object. Sets its vtable to 0x08CC5628, releases the shared pointer at +0x2C and the object at +0x24 (its count at +8,
// then virtual +0xC), then sets the vtable to 0x08CC3000, which is the result.
void func_08BD7388(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 child = word(rt, object + 0x2Cu);
    put(rt, object, 0x08CC5628u);
    release_block(rt, ctx, child);
    const u32 member = word(rt, object + 0x24u);
    if (member != 0u && count_down(rt, ctx, member + 8u)) call_virtual(rt, ctx, member, 0xCu, {member});
    give(ctx, 0x08CC3000u);
    put(rt, object, 0x08CC3000u);
}

// a0 = self. Calls 0x08909D98(self[+0xC]) and 0x08BBD3B4(self[+0x10], self[+0xC]), then tail-calls
// 0x08BBEA18(self[+0x10] + 0x98, self).
void func_08BD96E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 item = word(rt, self + 0xCu);
        call(rt, ctx, 0x08909D98u, {item});
        call(rt, ctx, 0x08BBD3B4u, {word(rt, self + 0x10u), item});
    }
    tail_call(ctx, 0x08BBEA18u, {word(rt, self + 0x10u) + 0x98u, self});
}

// Copies the 0x1C-byte records of [from, end) to the array at dest: the word at +0, and two vectors of 2-byte elements (+4 / +0x10)
// copied into new blocks, with their block ends at +8 and +0x14. Returns the dest cursor after the last record.
void func_08BDE70C(Runtime &rt, AllegrexContext &ctx) {
    const u32 from = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    for (u32 source = from; source != end; source += 0x1Cu, destination += 0x1Cu) {
        if (destination != 0u) {
            put(rt, destination, word(rt, source));
            const s32 first_span = signed_of(word(rt, source + 8u) - word(rt, source + 4u));
            const u32 first_count = static_cast<u32>(first_span >> 1);
            put(rt, destination + 4u, 0u);
            put(rt, destination + 8u, 0u);
            put(rt, destination + 0xCu, 0u);
            u32 first_block = 0u;
            if (first_count != 0u) first_block = call(rt, ctx, guest::malloc, {first_count * 2u});
            put(rt, destination + 8u, first_block);
            put(rt, destination + 4u, first_block);
            put(rt, destination + 0xCu, first_block + first_count * 2u);
            const u32 first_end = call(rt, ctx, 0x08BDD8D8u,
                                       {word(rt, source + 4u), word(rt, source + 8u), first_block, frame.at(1u)});
            put(rt, destination + 8u, first_end);

            const s32 second_span = signed_of(word(rt, source + 0x14u) - word(rt, source + 0x10u));
            const u32 second_count = static_cast<u32>(second_span >> 1);
            put(rt, destination + 0x10u, 0u);
            put(rt, destination + 0x14u, 0u);
            put(rt, destination + 0x18u, 0u);
            u32 second_block = 0u;
            if (second_count != 0u) second_block = call(rt, ctx, guest::malloc, {second_count * 2u});
            put(rt, destination + 0x14u, second_block);
            put(rt, destination + 0x10u, second_block);
            put(rt, destination + 0x18u, second_block + second_count * 2u);
            const u32 second_end = call(rt, ctx, 0x08BDD910u,
                                        {word(rt, source + 0x10u), word(rt, source + 0x14u), second_block, frame.at(0u)});
            put(rt, destination + 0x14u, second_end);
        }
    }
    give(ctx, destination);
}

// dest = a0, count = a1, source = a2: copies the 0x10-byte record at source into `count` consecutive records from dest
// (a zero dest skips its record). v0 is 0xB6DB0000 when a count is given and no record is copied, else the last copy's result.
void func_08BDF14C(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (count != 0u) give(ctx, 0xB6DB0000u);  // the upper half of the divide constant the original left in v0
    for (u32 i = 0u; i < count; ++i) {
        if (destination != 0u) copy_record_437(rt, ctx, destination, source, frame.at(0u));
        destination += 0x10u;
    }
}

// first = a0, last = a1, dest = a2: copies each 0x10-byte record of [first, last) to the dest records, in order (a zero dest
// skips its record). Returns the dest cursor after the last record.
void func_08BDF244(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    for (u32 source = first; source != last; source += 0x10u) {
        if (destination != 0u) copy_record_437(rt, ctx, destination, source, frame.at(0u));
        destination += 0x10u;
    }
    give(ctx, destination);
}

// dest = a0, count = a1, source = a2: the same fill as 08BDF14C: `count` records from dest all take the record at source.
void func_08BDF33C(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (count != 0u) give(ctx, 0xB6DB0000u);  // the upper half of the divide constant the original left in v0
    for (u32 i = 0u; i < count; ++i) {
        if (destination != 0u) copy_record_437(rt, ctx, destination, source, frame.at(0u));
        destination += 0x10u;
    }
}

// a0 = self. Retains the holder at self+0x2C, calls the entry of self+0x30 with this = base + (flags >> 1), a1 = flags and
// a2 = base (base = self+0x28, flags = self+0x34; bit 0 of flags picks the entry from this's vtable), then releases the holder.
// Returns the word at self+0x1C, read after the call.
void func_08BE1430(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = word(rt, self + 0x2Cu);
    retain_block(rt, ctx, holder);
    const u32 flags = word(rt, self + 0x34u);
    put8(rt, self + 0xEu, 0u);
    put(rt, self + 0x1Cu, 0u);
    const u32 base = word(rt, self + 0x28u);
    const u32 this_ptr = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 entry = word(rt, self + 0x30u);
    const u32 target = (flags & 1u) != 0u ? word(rt, word(rt, this_ptr) + entry) : entry;
    call(rt, ctx, target, {this_ptr, flags, base});
    const u32 result = word(rt, self + 0x1Cu);
    release_block(rt, ctx, holder);
    give(ctx, result);
}

// a0 = self (the free list, its lock at self+0xC), a1 = alignment (a power of two). Under the lock, returns the largest size
// left in any chained block once its start is rounded up to the alignment and its size is rounded down; 0 when there is none.
void func_08BE3B38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 low_bits = argument(ctx, 1) - 1u;
    const u32 align_mask = ~low_bits;
    const u32 lock = self + 0xCu;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {lock});
    u32 best = 0u;
    u32 node = word(rt, self + 4u);
    if (node != 0u) {
        do {
            const u32 start = word(rt, node + 0x14u);
            const u32 size = word(rt, node + 0x18u);
            node = word(rt, node + 8u);
            const u32 gap = ((low_bits + start) & align_mask) - start;
            const u32 usable = (size - gap) & align_mask;
            if (best < usable) best = usable;
        } while (node != 0u);
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, best);
}

// a0 = list, a1 = node. Takes node out of the chain whose head is at list+4 and merges it with its adjacent free blocks (+0xC after,
// +0x10 before), then puts what is left back at the head. v0 is the value loaded last: the head slot when node is already there.
void func_08BE3DA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    u32 node = argument(ctx, 1);
    const u32 head_slot = list + 4u;
    GuestFrame frame(ctx, 0x20u);
    unlink_437(rt, node);
    u32 after_block = word(rt, node + 0xCu);
    put(rt, node, 0u);
    u32 before_block = word(rt, node + 0x10u);
    if (after_block != 0u && word(rt, after_block) == head_slot) {
        const u32 sum = word(rt, after_block + 0x18u) + word(rt, node + 0x18u);
        put(rt, after_block + 0x10u, before_block);
        put(rt, after_block + 0x18u, sum);
        if (before_block != 0u) put(rt, before_block + 0xCu, after_block);
        call(rt, ctx, 0x08B64654u, {node});
        node = after_block;
        after_block = word(rt, after_block + 0xCu);
    }
    if (before_block != 0u && word(rt, before_block) == head_slot) {
        const u32 sum = word(rt, before_block + 0x18u) + word(rt, node + 0x18u);
        const u32 start = word(rt, node + 0x14u);
        put(rt, before_block + 0xCu, after_block);
        put(rt, before_block + 0x14u, start);
        put(rt, before_block + 0x18u, sum);
        if (after_block != 0u) put(rt, after_block + 0x10u, before_block);
        if (word(rt, node) == head_slot) {
            unlink_437(rt, node);
            put(rt, node, 0u);
        }
        call(rt, ctx, 0x08B64654u, {node});
        node = before_block;
    }
    const u32 loaded = word(rt, node);
    give(ctx, loaded);
    if (loaded == head_slot) return;
    put(rt, node, head_slot);
    put(rt, node + 4u, 0u);
    const u32 head = word(rt, head_slot);
    put(rt, node + 8u, head);
    give(ctx, head);
    if (head != 0u) put(rt, head + 4u, node);
    put(rt, head_slot, node);
}

// a0 = self, a1 = value, a2 = mode. Under the lock at self+0xC, finds a block with 0x08BE3C80(self, value, mode); returns the
// block's +0x14 word, or 0 when there is no block. (value and mode are passed on unchanged; their roles are not visible here.)
void func_08BE40AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 lock = self + 0xCu;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 block = call(rt, ctx, 0x08BE3C80u, {self, value, mode});
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, block != 0u ? word(rt, block + 0x14u) : 0u);
}

// a0 = self, a1 = target. Does nothing when target is 0. Otherwise, under the lock at self+0xC, the node of self's list (self+8,
// key at +0x14) that holds target is removed with 0x08BE3DA8(self, node); then the lock is released (tail call).
void func_08BE4120(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    if (target == 0u) return;
    const u32 lock = self + 0xCu;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        u32 node = word(rt, self + 8u);
        if (node != 0u) {
            for (;;) {
                const u32 key = word(rt, node + 0x14u);
                give(ctx, key);
                if (key == target) {
                    call(rt, ctx, 0x08BE3DA8u, {self, node});
                    break;
                }
                node = word(rt, node + 8u);
                if (node == 0u) break;
            }
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

} // namespace st_08BD6718
} // namespace gt::game

GT_DECOMP(0x08BD6718u, gt::game::st_08BD6718::func_08BD6718, gt::ReturnKind::Word);
GT_DECOMP(0x08BD7388u, gt::game::st_08BD6718::func_08BD7388, gt::ReturnKind::Word);
GT_DECOMP(0x08BD96E0u, gt::game::st_08BD6718::func_08BD96E0, gt::ReturnKind::Word);
GT_DECOMP(0x08BDE70Cu, gt::game::st_08BD6718::func_08BDE70C, gt::ReturnKind::Word);
GT_DECOMP(0x08BDF14Cu, gt::game::st_08BD6718::func_08BDF14C, gt::ReturnKind::Word);
GT_DECOMP(0x08BDF244u, gt::game::st_08BD6718::func_08BDF244, gt::ReturnKind::Word);
GT_DECOMP(0x08BDF33Cu, gt::game::st_08BD6718::func_08BDF33C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE1430u, gt::game::st_08BD6718::func_08BE1430, gt::ReturnKind::Word);
GT_DECOMP(0x08BE3B38u, gt::game::st_08BD6718::func_08BE3B38, gt::ReturnKind::Word);
GT_DECOMP(0x08BE3DA8u, gt::game::st_08BD6718::func_08BE3DA8, gt::ReturnKind::Word);
GT_DECOMP(0x08BE40ACu, gt::game::st_08BD6718::func_08BE40AC, gt::ReturnKind::Word);
GT_DECOMP(0x08BE4120u, gt::game::st_08BD6718::func_08BE4120, gt::ReturnKind::Word);
