// Structured rewrites of functions from 08BAB48C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BAB48C {

using namespace gt::game::structured;

namespace {

// The head block of a small-object pool's free list for `block_size`-byte blocks: the cached one at +0x34 when it has that
// size, else the one 0x08BB1D0C finds or makes, which is then cached. `size_slot` is the stack word that carries the size.
static u32 pool_head_433(Runtime &rt, AllegrexContext &ctx, u32 pool, u32 block_size, u32 size_slot) {
    put(rt, size_slot, block_size);
    u32 head = word(rt, pool + 0x34u);
    if (head != 0u && word(rt, head + 0x10u) == block_size) return head;
    const u32 found = call(rt, ctx, 0x08BB1D0Cu, {word(rt, pool + 0x24u), word(rt, pool + 0x28u), size_slot, 0x08BB1B40u});
    head = word(rt, found);
    put(rt, pool + 0x34u, head);
    return head;
}

} // namespace

// Destructor of the object in a0: releases its three 0x50-byte records (ending at +0x100), then destroys the member at +0xC
// through its virtual function 0 (with the word at +8) and leaves the base vtable.
void func_08BAB48C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC1A10u);
    if (self + 0x10u != 0u) {
        u32 record = self + 0x100u;
        for (u32 remaining = 3u; remaining != 0u; --remaining) {
            record -= 0x50u;
            call(rt, ctx, 0x08BAA4E0u, {word(rt, record + 0x40u), word(rt, record + 0x44u), frame.at(0u)});
            const u32 buffer = word(rt, record + 0x40u);
            if (buffer != 0u) call(rt, ctx, guest::free, {buffer});
        }
    }
    const u32 member = word(rt, self + 0xCu);
    if (member != 0u) {
        call_virtual(rt, ctx, member, 0u, {member, word(rt, self + 8u)});
        put(rt, self + 0xCu, 0u);
        put(rt, self + 8u, 0u);
    }
    put(rt, self, 0x08CBF368u);
    give(ctx, 0x08CBF368u);
}

// Passes on to 0x08894CC8 with a0, the difference of the signed bytes a2 - a1, and the sign-extended a2.
void func_08BABCA0(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const s32 from = static_cast<s8>(argument(ctx, 1));
    const s32 to = static_cast<s8>(argument(ctx, 2));
    tail_call(ctx, 0x08894CC8u, {argument(ctx, 0), static_cast<u32>(to - from), static_cast<u32>(to)});
}

// Finds the string key at *a1 in the tree map in a0 (root at +8, end node at +4): the node whose key is equal, else the end
// node. Each string keeps its length 0xC bytes before its characters; node: +8 / +0xC children, +0x10 key.
void func_08BAED18(Runtime &rt, AllegrexContext &ctx) {
    const u32 end = argument(ctx, 0) + 4u;
    const u32 key_ref = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 found = end;
    u32 node = word(rt, argument(ctx, 0) + 8u);
    if (node != 0u) {
        const u32 key = word(rt, key_ref);
        do {
            const u32 data = word(rt, node + 0x10u);
            const u32 node_length = word(rt, data - 0xCu);
            put(rt, frame.at(4u), node_length);
            const u32 key_length = word(rt, key - 0xCu);
            put(rt, frame.at(0u), key_length);
            const u32 shorter = word(rt, key_length < node_length ? frame.at(0u) : frame.at(4u));
            s32 order = signed_of(node_length - key_length);
            const u32 compared = call(rt, ctx, guest::memcmp, {word(rt, node + 0x10u), key, shorter});
            if (compared != 0u) order = signed_of(compared);
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                const u32 next = word(rt, node + 8u);
                found = node;
                node = next;
            }
        } while (node != 0u);
    }
    u32 result = end;
    if (found != end) {
        const u32 key = word(rt, key_ref);
        const u32 key_length = word(rt, key - 0xCu);
        put(rt, frame.at(0u), key_length);
        const u32 data = word(rt, found + 0x10u);
        const u32 node_length = word(rt, data - 0xCu);
        put(rt, frame.at(4u), node_length);
        const u32 shorter = word(rt, node_length < key_length ? frame.at(4u) : frame.at(0u));
        s32 order = signed_of(key_length - node_length);
        const u32 compared = call(rt, ctx, guest::memcmp, {key, word(rt, found + 0x10u), shorter});
        if (compared != 0u) order = signed_of(compared);
        if (order >= 0) result = found;
    }
    give(ctx, result);
}

// Under the lock at +0x6C of the owner (a0 +0x10), runs 0x08B2CE7C on the owner's table (+8) with the key at a0 +0xC; calls
// 0x08B34CA0 on the lock when the table's count then equals the owner's word +0x68, and ends in 0x08B34B24 on the lock.
void func_08BAEEBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 lock;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 owner = word(rt, object + 0x10u);
        const u32 key = word(rt, object + 0xCu);
        lock = owner + 0x6Cu;
        const u32 table = owner + 8u;
        call(rt, ctx, 0x08B34888u, {lock});
        call(rt, ctx, 0x08B2CE7Cu, {table, key});
        const u32 count = call(rt, ctx, 0x08B2D1A8u, {table});
        if (count == word(rt, owner + 0x68u)) call(rt, ctx, 0x08B34CA0u, {lock});
    }
    tail_call(ctx, 0x08B34B24u, {lock});
}

// Shared-pointer assignment: a0 = the pointer, a1 = the source. Retains the new block, releases the old one, stores the new
// one and returns a0.
void func_08BAEF98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 incoming = word(rt, argument(ctx, 1));
    if (incoming != word(rt, self)) {
        retain_block(rt, ctx, incoming);
        release_block(rt, ctx, word(rt, self));
        put(rt, self, incoming);
    }
    give(ctx, self);
}

// Destructor of the object in a0: lets go of the string at +0x58, the shared pointers at +0x54, +0x4C, +0x3C and +0x2C and
// the weak pointer at +0x24, stepping down through its three vtables.
void func_08BB0608(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = word(rt, self + 0x58u);
    put(rt, self, 0x08CC2FC0u);
    if (text - 0xCu != 0x08D75298u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B93554u, {text - 0xCu, frame.at(0u)});
    }
    release_block(rt, ctx, word(rt, self + 0x54u));
    release_block(rt, ctx, word(rt, self + 0x4Cu));
    release_block(rt, ctx, word(rt, self + 0x3Cu));
    const u32 block = word(rt, self + 0x2Cu);
    put(rt, self, 0x08CC2FE0u);
    release_block(rt, ctx, block);
    const u32 weak = word(rt, self + 0x24u);
    if (weak != 0u && count_down(rt, ctx, weak + 8u)) call_virtual(rt, ctx, weak, 0xCu, {weak});
    put(rt, self, 0x08CC3000u);
    give(ctx, 0x08CC3000u);
}

// One-time setup of the static block at 0x08D75F5C, guarded by the flag byte at 0x08D75F50; registers 0x088B276C with
// 0x08B77B1C. Returns the block.
void func_08BB1544(Runtime &rt, AllegrexContext &ctx) {
    const u32 guard = 0x08D75F50u;
    const u32 block = 0x08D75F5Cu;
    const u32 name = 0x08D75F68u;
    GuestFrame frame(ctx, 0x10u);
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, block + 0x18u, 0x1001u);
        put(rt, block + 0xCu, name);
        put(rt, block + 0x10u, 0u);
        put(rt, block + 4u, 0u);
        put(rt, block + 8u, 0u);
        put(rt, block + 0x14u, name);
        put(rt, block + 0x1Cu, 0u);
        put(rt, block + 0x20u, 0u);
        put(rt, block + 0x24u, 0u);
        put(rt, block, 0u);
        call(rt, ctx, 0x08B64494u, {guard, name});
        call(rt, ctx, 0x08B77B1Cu, {0x088B276Cu});
    }
    give(ctx, block);
}

// Fills the bytes of [a0, a1) with the byte at a2.
void func_08BB16EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 end = argument(ctx, 1);
    const u32 value = word(rt, argument(ctx, 2));
    for (u32 cursor = argument(ctx, 0); cursor != end; ++cursor) put8(rt, cursor, value);
}

// Releases every object pointer in [a0, a1) (reference count at +0x10); a dead one gives its +0xC block back to the 4-byte
// pool, runs 0x08BB1FF0 and goes back to the 0x14-byte pool.
void func_08BB2340(Runtime &rt, AllegrexContext &ctx) {
    const u32 end = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    for (u32 cursor = argument(ctx, 0); cursor != end; cursor += 4u) {
        const u32 object = word(rt, cursor);
        if (object == 0u) continue;
        const u32 references = word(rt, object + 0x10u) - 1u;
        put(rt, object + 0x10u, references);
        give(ctx, references);
        if (references != 0u) continue;
        const u32 payload = word(rt, object + 0xCu);
        const u32 payload_pool = call(rt, ctx, 0x08BB1F48u);
        const u32 payload_head = pool_head_433(rt, ctx, payload_pool, 4u, frame.at(0u));
        if (payload != 0u) {
            const u32 used = word(rt, payload_head + 0x1Cu) - 1u;
            const u32 next_free = word(rt, payload_head + 0xCu);
            put(rt, payload_head + 0x1Cu, used);
            put(rt, payload, next_free);
            put(rt, payload_head + 0xCu, payload);
            give(ctx, used);
        }
        put(rt, object + 0xCu, 0u);
        call(rt, ctx, 0x08BB1FF0u, {object});
        const u32 object_pool = call(rt, ctx, 0x08BB1F48u);
        const u32 object_head = pool_head_433(rt, ctx, object_pool, 0x14u, frame.at(0u));
        const u32 used = word(rt, object_head + 0x1Cu) - 1u;
        const u32 next_free = word(rt, object_head + 0xCu);
        put(rt, object_head + 0x1Cu, used);
        put(rt, object, next_free);
        put(rt, object_head + 0xCu, object);
        give(ctx, used);
    }
}

// Frees the two buffers (+8 and +0) of the object in a1 through 0x08B61FC0, clears its four words and ends in 0x08B64654 on
// it. A null object does nothing.
void func_08BB8C5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) return;
        const u32 upper = word(rt, object + 8u);
        give(ctx, upper);
        if (upper != 0u) call(rt, ctx, 0x08B61FC0u, {upper});
        put(rt, object + 0xCu, 0u);
        const u32 lower = word(rt, object);
        put(rt, object + 8u, 0u);
        give(ctx, lower);
        if (lower != 0u) call(rt, ctx, 0x08B61FC0u, {lower});
        put(rt, object, 0u);
        put(rt, object + 4u, 0u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Destructor of the object in a0: destroys the member at +0xC through its virtual function 0 (with the word at +8), leaves
// the base vtable and ends in 0x08B64654 on the object.
void func_08BB922C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC3BF8u);
        const u32 member = word(rt, self + 0xCu);
        if (member != 0u) {
            call_virtual(rt, ctx, member, 0u, {member, word(rt, self + 8u)});
            put(rt, self + 0xCu, 0u);
            put(rt, self + 8u, 0u);
        }
        put(rt, self, 0x08CBF518u);
        give(ctx, 0x08CBF518u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Constructor of the object in a0: allocates and prepares a 0x14-byte item, hands both to 0x08BB9718 (with a3 and t0-t3 as
// they stand) and marks the object ready at +8. Returns the object.
void func_08BBA134(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 item = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, 0x08BBA094u, {item});
    put(rt, item + 0x10u, 0u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put8(rt, object + 8u, 0u);
    call(rt, ctx, 0x08BB9718u,
         {object, item, 0u, argument(ctx, 3), argument(ctx, 4), argument(ctx, 5), argument(ctx, 6), argument(ctx, 7)});
    put8(rt, object + 8u, 1u);
    give(ctx, object);
}

} // namespace st_08BAB48C
} // namespace gt::game

GT_DECOMP(0x08BAB48Cu, gt::game::st_08BAB48C::func_08BAB48C, gt::ReturnKind::Word);
GT_DECOMP(0x08BABCA0u, gt::game::st_08BAB48C::func_08BABCA0, gt::ReturnKind::Word);
GT_DECOMP(0x08BAED18u, gt::game::st_08BAB48C::func_08BAED18, gt::ReturnKind::Word);
GT_DECOMP(0x08BAEEBCu, gt::game::st_08BAB48C::func_08BAEEBC, gt::ReturnKind::Word);
GT_DECOMP(0x08BAEF98u, gt::game::st_08BAB48C::func_08BAEF98, gt::ReturnKind::Word);
GT_DECOMP(0x08BB0608u, gt::game::st_08BAB48C::func_08BB0608, gt::ReturnKind::Word);
GT_DECOMP(0x08BB1544u, gt::game::st_08BAB48C::func_08BB1544, gt::ReturnKind::Word);
GT_DECOMP(0x08BB16ECu, gt::game::st_08BAB48C::func_08BB16EC, gt::ReturnKind::Word);
GT_DECOMP(0x08BB2340u, gt::game::st_08BAB48C::func_08BB2340, gt::ReturnKind::Word);
GT_DECOMP(0x08BB8C5Cu, gt::game::st_08BAB48C::func_08BB8C5C, gt::ReturnKind::Word);
GT_DECOMP(0x08BB922Cu, gt::game::st_08BAB48C::func_08BB922C, gt::ReturnKind::Word);
GT_DECOMP(0x08BBA134u, gt::game::st_08BAB48C::func_08BBA134, gt::ReturnKind::Word);
