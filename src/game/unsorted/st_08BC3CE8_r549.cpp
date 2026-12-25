// Structured rewrites of functions from 08BC3CE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC3CE8_r549 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the vector of 2-byte elements {begin, end, capacity end} at `vector` from the one at `source`; `copy`
// (0x08BDD8D8 or 0x08BDD910) moves the elements and returns the new end, `scratch` is the callee's 1-byte scratch.
static void copy_vector_r549(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 copy, u32 scratch) {
    const u32 source_end = word(rt, source + 4u);
    const u32 source_begin = word(rt, source);
    put(rt, vector + 4u, 0u);
    const s32 count = signed_of(source_end - source_begin) >> 1;
    put(rt, vector, 0u);
    put(rt, vector + 8u, 0u);
    u32 bytes = 0u;
    u32 buffer = 0u;
    if (count != 0) {
        bytes = static_cast<u32>(count) * 2u;
        buffer = call(rt, ctx, guest::malloc, {bytes});
    }
    put(rt, vector + 4u, buffer);
    put(rt, vector, buffer);
    const u32 from = word(rt, source);
    const u32 to = word(rt, source + 4u);
    put(rt, vector + 8u, buffer + bytes);
    const u32 end = call(rt, ctx, copy, {from, to, buffer, scratch});
    put(rt, vector + 4u, end);
}

} // namespace

// Allocates a 0x14-byte holder (vtable 0x08CC4D00) copying the three words and byte at source (a2), swaps it into *slot (a1),
// and destroys the old holder through vtable slot 4 (tail call); returns the new holder when there was none.
void func_08BC3CE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, object, 0x08CC4D00u);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 4u);
    const u32 third = word(rt, source + 8u);
    put(rt, object + 4u, first);
    put(rt, object + 8u, second);
    put(rt, object + 0xCu, third);
    put8(rt, object + 0x10u, u8_at(rt, source + 0xCu));
    const u32 old = word(rt, slot);
    put(rt, slot, object);
    if (old == 0u) {
        give(ctx, object);
        return;
    }
    const u32 vtable = word(rt, old);
    give(ctx, vtable);
    const u32 destroy = word(rt, vtable + 4u);
    tail_call(ctx, destroy, {old, third});
}

// Allocates a 0x14-byte holder (vtable 0x08CC4458) copying the four words at source (a2), swaps it into *slot (a1),
// and destroys the old holder through vtable slot 4 (tail call); returns the new holder when there was none.
void func_08BC3F18(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, object, 0x08CC4458u);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 4u);
    const u32 third = word(rt, source + 8u);
    const u32 fourth = word(rt, source + 0xCu);
    put(rt, object + 4u, first);
    put(rt, object + 8u, second);
    put(rt, object + 0xCu, third);
    put(rt, object + 0x10u, fourth);
    const u32 old = word(rt, slot);
    put(rt, slot, object);
    if (old == 0u) {
        give(ctx, object);
        return;
    }
    const u32 vtable = word(rt, old);
    give(ctx, vtable);
    const u32 destroy = word(rt, vtable + 4u);
    tail_call(ctx, destroy, {old, third, fourth});
}

// Looks up the node for `key` in the manager held by `pair`, creates a 0x10-byte handle and a counted block (0x08CC55E0)
// copying the pair's block, attaches them to the node and returns {handle, block} in *out; {0, 0} when no manager or the
// node is the manager's sentinel, releasing the lock 0x08BBCFA0(pair) on every exit past the null manager.
void func_08BD837C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), pair = argument(ctx, 1), key = argument(ctx, 2), pool_argument = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    if (word(rt, pair) == 0u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        give(ctx, out);
        return;
    }
    (void)call(rt, ctx, 0x08B34888u, {word(rt, pair) + 0x6Cu});
    const u32 node = call(rt, ctx, 0x08BD5D54u, {word(rt, pair), key});
    const u32 manager = word(rt, pair);
    const u32 lock = manager + 0x6Cu;
    if (node == manager + 0x98u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        (void)call(rt, ctx, 0x08BBCFA0u, {pair});
        give(ctx, out);
        return;
    }
    (void)call(rt, ctx, 0x08B34888u, {lock});
    const u32 handle = call(rt, ctx, 0x08B2CB18u, {manager + 8u, 0x10u, pool_argument});
    (void)call(rt, ctx, 0x08B34B24u, {lock});
    if (handle == 0u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        (void)call(rt, ctx, 0x08BBFF7Cu, {manager, node});
        (void)call(rt, ctx, 0x08BBCFA0u, {pair});
        give(ctx, out);
        return;
    }
    put(rt, handle, 0u);
    put(rt, handle + 4u, 0u);
    put(rt, handle + 8u, 0u);
    put(rt, handle + 0xCu, 0u);
    const u32 block = word(rt, pair + 4u);
    const u32 owner = word(rt, pair);  // the manager, read again after the allocation
    if (block != 0u) count_up(rt, ctx, block + 4u);
    put(rt, frame.at(0u), handle);
    if (block != 0u) {
        count_up(rt, ctx, block + 4u);
        count_up(rt, ctx, block + 4u);
    }
    const u32 created = call(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, created + 4u, 1u);
    put(rt, created, 0x08CC55E0u);
    put(rt, created + 8u, 1u);
    put(rt, created + 0xCu, handle);
    put(rt, created + 0x10u, owner);
    put(rt, created + 0x14u, block);
    if (block != 0u) count_up(rt, ctx, block + 4u);
    put(rt, frame.at(4u), created);
    release_block(rt, ctx, block);
    if (word(rt, frame.at(4u)) == 0u) {
        (void)call(rt, ctx, 0x08909D98u, {handle});
        (void)call(rt, ctx, 0x08BBD3B4u, {owner, handle});
        (void)call(rt, ctx, 0x08BBEA18u, {owner + 0x98u, block});
    }
    release_block(rt, ctx, block);
    (void)call(rt, ctx, 0x08B8E380u, {frame.at(4u), handle, handle});
    release_block(rt, ctx, block);
    put(rt, node + 0xCu, word(rt, frame.at(0u)));
    const u32 fresh = word(rt, frame.at(4u));
    const u32 slot = node + 0x10u;
    if (fresh != 0u) count_up(rt, ctx, fresh + 8u);
    const u32 previous = word(rt, slot);
    if (previous != 0u && count_down(rt, ctx, previous + 8u)) {
        (void)call_virtual(rt, ctx, previous, 0xCu, {previous, 1u});
    }
    put(rt, slot, fresh);
    const u32 result_block = word(rt, frame.at(4u));
    put(rt, out, word(rt, frame.at(0u)));
    put(rt, out + 4u, result_block);
    if (result_block != 0u) {
        count_up(rt, ctx, result_block + 4u);
        release_block(rt, ctx, word(rt, frame.at(4u)));
    }
    (void)call(rt, ctx, 0x08BBCFA0u, {pair});
    give(ctx, out);
}

// Constructs `count` (a1) records of 0x1C bytes at `records` (a0) as copies of the record at `source` (a2): the word at +0,
// then the two vectors of 2-byte elements at +4 (copied with 0x08BDD8D8) and +0x10 (0x08BDD910). A null record is skipped.
void func_08BDE2F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), count);
    if (count == 0u) return;
    u32 record = records;
    u32 index = 0u;
    do {
        ++index;
        if (record != 0u) {
            put(rt, record, word(rt, source));
            copy_vector_r549(rt, ctx, record + 4u, source + 4u, 0x08BDD8D8u, frame.at(1u));
            copy_vector_r549(rt, ctx, record + 0x10u, source + 0x10u, 0x08BDD910u, frame.at(0u));
        }
        record += 0x1Cu;
    } while (word(rt, frame.at(0x10u)) != index);  // the count lives on the stack
    give(ctx, index);
}

// Builds the default element on the frame (vtable 0x08CCFF88, eight 1.0 floats, -1 at +0x30 and +0x50) and inserts it at index into
// the vector at self+0xA8 (0x60-byte records): 0x08BE6244 below the record count (bytes / 0x60), else 0x08BE7DCC past the end.
// Then 0x089D6684 destroys the temporary, and its result is returned.
void func_08BE81A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 container = self + 0xA8u;
    const u32 vtable = 0x08CCFF88u;
    GuestFrame frame(ctx, 0x70u);
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x089D76A8u, {temporary, index});
    const u32 begin = word(rt, container);
    const u32 end = word(rt, container + 4u);
    const u32 limit = static_cast<u32>(signed_of(end - begin) >> 5) * 0xAAAAAAABu;  // exact division by 3 (inverse), not / 3
    put(rt, temporary, vtable);
    for (u32 offset = 0x20u; offset <= 0x2Cu; offset += 4u) put_float(rt, frame.at(offset), 1.0f);
    for (u32 offset = 0x40u; offset <= 0x4Cu; offset += 4u) put_float(rt, frame.at(offset), 1.0f);
    put(rt, frame.at(0x30u), 0xFFFFFFFFu);
    put(rt, frame.at(0x50u), 0xFFFFFFFFu);
    if (index < limit) {
        call(rt, ctx, 0x08BE6244u, {container, begin + index * 0x60u, end, temporary});
    } else {
        call(rt, ctx, 0x08BE7DCCu, {container, end, index - limit, temporary});
    }
    give(ctx, vtable);
    put(rt, temporary, vtable);
    call(rt, ctx, 0x089D6684u, {temporary});
}

// Calls 0x08969B98 with the second argument (a1) as its first argument and self (a0), self+4 and two zeros after it, then returns self.
void func_08BE9218(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08969B98u, {value, self, self + 4u, 0u, 0u});
    give(ctx, self);
}

} // namespace st_08BC3CE8_r549
} // namespace gt::game

GT_DECOMP(0x08BC3CE8u, gt::game::st_08BC3CE8_r549::func_08BC3CE8, gt::ReturnKind::Word);
GT_DECOMP(0x08BC3F18u, gt::game::st_08BC3CE8_r549::func_08BC3F18, gt::ReturnKind::Word);
GT_DECOMP(0x08BD837Cu, gt::game::st_08BC3CE8_r549::func_08BD837C, gt::ReturnKind::Word);
GT_DECOMP(0x08BDE2F0u, gt::game::st_08BC3CE8_r549::func_08BDE2F0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE81A0u, gt::game::st_08BC3CE8_r549::func_08BE81A0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9218u, gt::game::st_08BC3CE8_r549::func_08BE9218, gt::ReturnKind::Word);
