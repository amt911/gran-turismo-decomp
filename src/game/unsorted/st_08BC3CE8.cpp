// Structured rewrites of functions from 08BC3CE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC3CE8 {

using namespace gt::game::structured;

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
    tail_call(ctx, destroy, {old, vtable});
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
    tail_call(ctx, destroy, {old, vtable});
}

// Allocates 12 bytes (0x08AF1060). When that gives a block: word +0 = 0x08CC54C8, +4 = a0, +8 = the word at a1. Returns the block (0 if none).
void func_08BD2EB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08AF1060u, {0xCu});
    if (block != 0u) {
        const u32 value = word(rt, source);
        put(rt, block, 0x08CC54C8u);
        put(rt, block + 8u, value);
        put(rt, block + 4u, owner);
    }
}

// Allocates 12 bytes (0x08AF1060). When that gives a block: word +0 = 0x08CC5500, +4 = a0, halfword +8 = the halfword at a1.
// Returns the block (0 if none).
void func_08BD32A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08AF1060u, {0xCu});
    if (block != 0u) {
        const u32 value = u16_at(rt, source);
        put(rt, block, 0x08CC5500u);
        put16(rt, block + 8u, value);
        put(rt, block + 4u, owner);
    }
}

// Walks the list whose sentinel is the node at a0 + 0x98. Each node's string (word at +8, length at -0xC) is compared with the key
// string at *a1 over the shorter length; an equal string of equal length ends the walk. Returns the node reached (the sentinel if none).
void func_08BD5D54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key_holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 sentinel = self + 0x98u;
    u32 node = word(rt, self + 0x98u);
    if (node == sentinel) {
        give(ctx, node);
        return;
    }
    const u32 key = word(rt, key_holder);
    for (;;) {
        const u32 value = word(rt, node + 8u);
        const u32 value_length = word(rt, value - 0xCu);
        const u32 key_length = word(rt, key - 0xCu);
        put(rt, frame.at(0u), value_length);
        put(rt, frame.at(4u), key_length);
        const u32 shortest = key_length < value_length ? key_length : value_length;
        const u32 compared = call(rt, ctx, 0x08B36170u, {value, key, shortest});
        const u32 next = word(rt, node);
        if (compared != 0u || value_length != key_length) {
            node = next;
            if (node != sentinel) continue;
        }
        give(ctx, node);
        return;
    }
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
    put(rt, created + 0x10u, manager);
    put(rt, created + 0x14u, block);
    if (block != 0u) count_up(rt, ctx, block + 4u);
    put(rt, frame.at(4u), created);
    release_block(rt, ctx, block);
    if (word(rt, frame.at(4u)) == 0u) {
        (void)call(rt, ctx, 0x08909D98u, {handle});
        (void)call(rt, ctx, 0x08BBD3B4u, {manager, handle});
        (void)call(rt, ctx, 0x08BBEA18u, {manager + 0x98u, block});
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
        (void)call_virtual(rt, ctx, previous, 0xCu, {previous});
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

} // namespace st_08BC3CE8
} // namespace gt::game

GT_DECOMP(0x08BC3CE8u, gt::game::st_08BC3CE8::func_08BC3CE8, gt::ReturnKind::Word);
GT_DECOMP(0x08BC3F18u, gt::game::st_08BC3CE8::func_08BC3F18, gt::ReturnKind::Word);
GT_DECOMP(0x08BD2EB4u, gt::game::st_08BC3CE8::func_08BD2EB4, gt::ReturnKind::Word);
GT_DECOMP(0x08BD32A8u, gt::game::st_08BC3CE8::func_08BD32A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BD5D54u, gt::game::st_08BC3CE8::func_08BD5D54, gt::ReturnKind::Word);
GT_DECOMP(0x08BD837Cu, gt::game::st_08BC3CE8::func_08BD837C, gt::ReturnKind::Word);
