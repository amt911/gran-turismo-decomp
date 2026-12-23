// Structured rewrites of functions from 08BC34DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC34DC {

using namespace gt::game::structured;

// Allocates 8 bytes (0x08B62344), stores the vtable 0x08CC4FE0 at +0 and a copy of the byte at self+4 at +4;
// returns the new object.
void func_08BC34DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {8u});
    put(rt, object, 0x08CC4FE0u);
    put8(rt, object + 4u, u8_at(rt, self + 4u));
}

// Allocates a 0x14-byte holder (vtable 0x08CC4D00) copying the three words and byte at source (a2), swaps it into *slot (a1),
// and destroys the old holder through vtable slot 4 (tail call); returns the new holder when there was none.
void func_08BC3CE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, object, 0x08CC4D00u);
    put(rt, object + 4u, word(rt, source));
    put(rt, object + 8u, word(rt, source + 4u));
    put(rt, object + 0xCu, word(rt, source + 8u));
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

// Allocates a 0x18-byte holder (vtable 0x08CC4970) copying the five words at source (a2), swaps it into *slot (a1),
// and destroys the old holder through vtable slot 4 (tail call); returns the new holder when there was none.
void func_08BC3D94(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, object, 0x08CC4970u);
    put(rt, object + 4u, word(rt, source));
    put(rt, object + 8u, word(rt, source + 4u));
    put(rt, object + 0xCu, word(rt, source + 8u));
    put(rt, object + 0x10u, word(rt, source + 0xCu));
    put(rt, object + 0x14u, word(rt, source + 0x10u));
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
    put(rt, object + 4u, word(rt, source));
    put(rt, object + 8u, word(rt, source + 4u));
    put(rt, object + 0xCu, word(rt, source + 8u));
    put(rt, object + 0x10u, word(rt, source + 0xCu));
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

// Allocates an 8-byte block (0x08B62344), zeroes the block and the object's words and byte +8, calls
// 0x08BC4F64(self, block, 0), sets the byte at +8 to 1 and returns self.
void func_08BC4FB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B62344u, {8u});
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put8(rt, self + 8u, 0u);
    call(rt, ctx, 0x08BC4F64u, {self, block, 0u});
    put8(rt, self + 8u, 1u);
    give(ctx, self);
}

// Looks up the entry named by the string at *key (a2) in the list at owner+0x98 (owner = *pair, a1; a0 = out; a3 = value;
// t0 = extra) under the lock owner+0x6C. Missing or value 0: *out = {0, 0}. Otherwise 0x08B2CB18 makes a handle, a
// 0x18-byte counted block (vtable 0x08CC52B8: handle, owner, pair block) wraps it, the entry's handle and block are
// replaced and *out = {handle, block}. 0x08BBCFA0(pair) closes every path; returns out.
void func_08BC728C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 pair = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), pair);
    if (word(rt, pair) == 0u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        give(ctx, out);
        return;
    }
    call(rt, ctx, 0x08B34888u, {word(rt, pair) + 0x6Cu});
    const u32 owner = word(rt, pair);
    const u32 head = owner + 0x98u;
    u32 node = head;
    const u32 first = word(rt, head);
    if (first != head) {
        const u32 name = word(rt, key);
        node = first;
        for (;;) {
            const u32 node_length = word(rt, word(rt, node + 8u) - 0xCu);
            const u32 key_length = word(rt, name - 0xCu);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            const u32 compared = call(rt, ctx, 0x08B36170u, {word(rt, node + 8u), name, shorter});
            if (compared == 0u && node_length == key_length) break;
            node = word(rt, node);
            if (node == head) break;
        }
    }
    if (node == head) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
    } else if (value == 0u) {
        call(rt, ctx, 0x08BBFE68u, {owner + 0x98u, node});
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
    } else {
        const u32 lock = owner + 0x6Cu;
        call(rt, ctx, 0x08B34888u, {lock});
        const u32 handle = call(rt, ctx, 0x08B2CB18u, {owner + 8u, value, extra});
        call(rt, ctx, 0x08B34B24u, {lock});
        const u32 target = word(rt, pair);
        const u32 counted = word(rt, pair + 4u);
        retain_block(rt, ctx, counted);
        put(rt, frame.at(8u), handle);
        retain_block(rt, ctx, counted);
        retain_block(rt, ctx, counted);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x18u});
        put(rt, block + 4u, 1u);
        put(rt, block, 0x08CC52B8u);
        put(rt, block + 8u, 1u);
        put(rt, block + 0xCu, handle);
        put(rt, block + 0x10u, target);
        put(rt, block + 0x14u, counted);
        retain_block(rt, ctx, counted);
        put(rt, frame.at(0xCu), block);
        release_block(rt, ctx, counted);
        const u32 made = word(rt, frame.at(0xCu));
        if (made == 0u) {
            const u32 target_lock = target + 0x6Cu;
            const u32 target_list = target + 8u;
            call(rt, ctx, 0x08B34888u, {target_lock});
            call(rt, ctx, 0x08B2CE7Cu, {target_list, handle});
            const u32 answer = call(rt, ctx, 0x08B2D1A8u, {target_list});
            if (answer == word(rt, target + 0x68u)) call(rt, ctx, 0x08B34CA0u, {target_lock});
            call(rt, ctx, 0x08B34B24u, {target_lock});
            call(rt, ctx, 0x08BBEA18u, {target + 0x98u, target_list});
        }
        release_block(rt, ctx, counted);
        call(rt, ctx, 0x08B8E380u, {frame.at(0xCu), handle, handle});
        release_block(rt, ctx, counted);
        put(rt, node + 0xCu, word(rt, frame.at(8u)));
        const u32 made_block = word(rt, frame.at(0xCu));
        const u32 slot = node + 0x10u;
        if (made_block != 0u) count_up(rt, ctx, made_block + 8u);
        const u32 old = word(rt, slot);
        if (old != 0u && count_down(rt, ctx, old + 8u)) call_virtual(rt, ctx, old, 0xCu, {old});
        put(rt, slot, made_block);
        put(rt, out, word(rt, frame.at(8u)));
        const u32 result_block = word(rt, frame.at(0xCu));
        put(rt, out + 4u, result_block);
        if (result_block != 0u) {
            count_up(rt, ctx, result_block + 4u);
            release_block(rt, ctx, word(rt, frame.at(0xCu)));
        }
    }
    call(rt, ctx, 0x08BBCFA0u, {word(rt, frame.at(0x10u))});
    give(ctx, out);
}

// Looks up the entry named by the string at *name (a2) in the list at owner+0x98 (owner = *pair, a1; a0 = out; t0 = alignment)
// under the lock owner+0x6C. When found, 0x08B2CB18(owner+8, 0x124, alignment) allocates a 0x124-byte object, its fields are
// zeroed, a 0x18-byte counted block (vtable 0x08CC5258) wraps it, 0x08B8E380 links it, the entry's handle and block are replaced
// and *out = {object, block}. Missing or failed allocation: *out = {0, 0}. 0x08BBCFA0(pair) closes every path; returns out.
void func_08BC7948(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 pair = argument(ctx, 1);
    const u32 name_pointer = argument(ctx, 2);
    const u32 alignment = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    if (word(rt, pair) == 0u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        give(ctx, out);
        return;
    }
    call(rt, ctx, 0x08B34888u, {word(rt, pair) + 0x6Cu});
    const u32 owner = word(rt, pair);
    const u32 head = owner + 0x98u;
    u32 node = head;
    const u32 first = word(rt, head);
    if (first != head) {
        const u32 name = word(rt, name_pointer);
        node = first;
        for (;;) {
            const u32 node_length = word(rt, word(rt, node + 8u) - 0xCu);
            const u32 name_length = word(rt, name - 0xCu);
            put(rt, frame.at(4u), node_length);
            put(rt, frame.at(8u), name_length);
            const u32 shorter = name_length < node_length ? frame.at(8u) : frame.at(4u);
            const u32 compared = call(rt, ctx, 0x08B36170u, {word(rt, node + 8u), name, word(rt, shorter)});
            if (compared == 0u && node_length == name_length) break;
            node = word(rt, node);
            if (node == head) break;
        }
    }
    if (node == head) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        call(rt, ctx, 0x08BBCFA0u, {pair});
        give(ctx, out);
        return;
    }
    const u32 lock = owner + 0x6Cu;
    call(rt, ctx, 0x08B34888u, {lock});
    const u32 object = call(rt, ctx, 0x08B2CB18u, {owner + 8u, 0x124u, alignment});
    call(rt, ctx, 0x08B34B24u, {lock});
    if (object == 0u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        call(rt, ctx, 0x08BBFF7Cu, {owner, node});
        call(rt, ctx, 0x08BBCFA0u, {pair});
        give(ctx, out);
        return;
    }
    put(rt, object + 0x48u, 0u);
    for (u32 offset : {0x58u, 0x68u, 0x78u, 0x88u, 0x98u, 0xA8u, 0xB8u}) put(rt, object + offset, 0u);
    for (u32 index = 0u; index < 5u; ++index) put(rt, object + 0xC8u + index * 0x10u, 0u);
    put(rt, object + 0x110u, 0u);
    put(rt, object + 0x114u, 0u);
    put(rt, object + 0x118u, 0u);
    put(rt, object + 0x11Cu, 0u);
    put(rt, object + 0x120u, 0u);
    const u32 counted = word(rt, pair + 4u);
    const u32 target = word(rt, pair);
    retain_block(rt, ctx, counted);
    put(rt, frame.at(0xCu), object);
    retain_block(rt, ctx, counted);
    retain_block(rt, ctx, counted);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, block + 4u, 1u);
    put(rt, block, 0x08CC5258u);
    put(rt, block + 8u, 1u);
    put(rt, block + 0xCu, object);
    put(rt, block + 0x10u, target);
    put(rt, block + 0x14u, counted);
    retain_block(rt, ctx, counted);
    put(rt, frame.at(0x10u), block);
    release_block(rt, ctx, counted);
    const u32 made = word(rt, frame.at(0x10u));
    if (made == 0u) {
        if (word(rt, object + 0x110u) != 0u) call(rt, ctx, 0x08905A94u, {object, 0u});
        call(rt, ctx, 0x08BC0750u, {word(rt, object + 0x118u), word(rt, object + 0x11Cu), frame.at(0u)});
        const u32 table = word(rt, object + 0x118u);
        if (table != 0u) call(rt, ctx, guest::free, {table});
        release_block(rt, ctx, word(rt, object + 0x114u));
        const u32 target_lock = target + 0x6Cu;
        const u32 target_list = target + 8u;
        call(rt, ctx, 0x08B34888u, {target_lock});
        call(rt, ctx, 0x08B2CE7Cu, {target_list, object});
        const u32 answer = call(rt, ctx, 0x08B2D1A8u, {target_list});
        if (answer == word(rt, target + 0x68u)) call(rt, ctx, 0x08B34CA0u, {target_lock});
        call(rt, ctx, 0x08B34B24u, {target_lock});
        call(rt, ctx, 0x08BBEA18u, {target + 0x98u, target_list});
    }
    release_block(rt, ctx, counted);
    call(rt, ctx, 0x08B8E380u, {frame.at(0x10u), object, object});
    release_block(rt, ctx, counted);
    put(rt, node + 0xCu, word(rt, frame.at(0xCu)));
    const u32 made_block = word(rt, frame.at(0x10u));
    const u32 slot = node + 0x10u;
    if (made_block != 0u) count_up(rt, ctx, made_block + 8u);
    const u32 old = word(rt, slot);
    if (old != 0u && count_down(rt, ctx, old + 8u)) call_virtual(rt, ctx, old, 0xCu, {old});
    put(rt, slot, made_block);
    put(rt, out, word(rt, frame.at(0xCu)));
    const u32 result_block = word(rt, frame.at(0x10u));
    put(rt, out + 4u, result_block);
    if (result_block != 0u) {
        count_up(rt, ctx, result_block + 4u);
        release_block(rt, ctx, word(rt, frame.at(0x10u)));
    }
    call(rt, ctx, 0x08BBCFA0u, {pair});
    give(ctx, out);
}

} // namespace st_08BC34DC
} // namespace gt::game

GT_DECOMP(0x08BC34DCu, gt::game::st_08BC34DC::func_08BC34DC, gt::ReturnKind::Word);
GT_DECOMP(0x08BC3CE8u, gt::game::st_08BC34DC::func_08BC3CE8, gt::ReturnKind::Word);
GT_DECOMP(0x08BC3D94u, gt::game::st_08BC34DC::func_08BC3D94, gt::ReturnKind::Word);
GT_DECOMP(0x08BC3F18u, gt::game::st_08BC34DC::func_08BC3F18, gt::ReturnKind::Word);
GT_DECOMP(0x08BC4FB8u, gt::game::st_08BC34DC::func_08BC4FB8, gt::ReturnKind::Word);
GT_DECOMP(0x08BC728Cu, gt::game::st_08BC34DC::func_08BC728C, gt::ReturnKind::Word);
GT_DECOMP(0x08BC7948u, gt::game::st_08BC34DC::func_08BC7948, gt::ReturnKind::Word);
