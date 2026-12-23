// Structured rewrites of functions from 08BD4118 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BD4118 {

using namespace gt::game::structured;

// Destroys a counted object (a0 = this): installs vtables 0x08CC5530 / 0x08CC5550 releasing the counted members at +0x84 and +0x2C,
// drops the weak reference on the object at +0x24 (virtual +0xC on last), installs 0x08CC3000 and tail-calls 0x08B64654(this).
void func_08BD4118(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC5530u);
    release_block(rt, ctx, word(rt, self + 0x84u));
    put(rt, self, 0x08CC5550u);
    release_block(rt, ctx, word(rt, self + 0x2Cu));
    const u32 third = word(rt, self + 0x24u);
    if (third != 0u && count_down(rt, ctx, third + 8u)) {
        (void)call_virtual(rt, ctx, third, 0xCu, {third});
    }
    put(rt, self, 0x08CC3000u);
    tail_call(ctx, 0x08B64654u, {self});
}

// Destroys a counted object (a0 = this): installs the vtable 0x08CC55E0, releases the shared pointer at +0x14,
// then calls 0x08BAEF88(this) and tail-calls 0x08B64654(this).
void func_08BD67B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC55E0u);
    release_block(rt, ctx, word(rt, self + 0x14u));
    (void)call(rt, ctx, 0x08BAEF88u, {self});
    tail_call(ctx, 0x08B64654u, {self});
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
        (void)call(rt, ctx, 0x08BBCFA0u, {pair});
        put(rt, out + 4u, 0u);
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

// Sorts 8-byte records [begin, middle) and [middle, end) (a0, a1, a2, a3 = byte flag): sifts the left part down with 0x08BDA87C,
// insertion-inserts each right record comparing keys with 0x08B35FD8, then calls 0x08BDA9C8(begin, middle, cursor).
void func_08BDAA80(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0), middle = argument(ctx, 1), end = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 span = middle - begin;
    const s32 count = signed_of(span) >> 3;
    put8(rt, frame.at(0x10u), argument(ctx, 3));
    if (signed_of(span) >= 16) {
        const s32 half = (count - 2) / 2;
        u32 record = begin + static_cast<u32>(half) * 8u;
        for (u32 index = 0u;; ++index) {
            const u32 low = word(rt, record);
            const u32 high = word(rt, record + 4u);
            put(rt, frame.at(8u), low);
            put(rt, frame.at(0xCu), high);
            record -= 8u;
            (void)call(rt, ctx, 0x08BDA87Cu,
                       {begin, static_cast<u32>(half) - index, static_cast<u32>(count), frame.at(8u), record + 8u});
            if (static_cast<u32>(half) == index) break;
        }
    }
    u32 cursor = given(ctx);
    if (middle < end) {
        cursor = middle;
        u32 probe = word(rt, cursor);
        for (;;) {
            const u32 head = word(rt, begin);
            const s32 order = signed_of(call(rt, ctx, 0x08B35FD8u, {probe, head}));
            if (order < 0) {
                const u32 head_high = word(rt, begin + 4u);
                const u32 probe_high = word(rt, cursor + 4u);
                put(rt, cursor, head);
                put(rt, cursor + 4u, head_high);
                put(rt, frame.at(4u), probe_high);
                put(rt, frame.at(0u), probe);
                (void)call(rt, ctx, 0x08BDA87Cu, {begin, 0u, static_cast<u32>(count), frame.at(0u), cursor});
            }
            cursor += 8u;
            if (cursor >= end) break;
            probe = word(rt, cursor);
        }
    }
    (void)call(rt, ctx, 0x08BDA9C8u, {begin, middle, cursor});
}

// Sifts a heap push (a0 = base of 8-byte (low, signed high) entries, a1 = hole, a2 = top, t0/t1 = value): entries smaller than the
// value move down while the hole stays above the top, the value is stored in the hole and its address returned in v0.
void func_08BDB598(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    u32 hole = argument(ctx, 1);
    const s32 top = signed_of(argument(ctx, 2));
    const u32 low = argument(ctx, 4);
    const s32 high = signed_of(argument(ctx, 5));
    const auto parent_of = [](u32 index) {
        const s32 distance = signed_of(index - 1u);
        return static_cast<u32>((distance + static_cast<s32>(static_cast<u32>(distance) >> 31)) >> 1);
    };
    const auto smaller = [&](u32 entry_low, s32 entry_high) {
        return entry_high < high || (entry_high == high && entry_low < low);
    };
    if (top < signed_of(hole)) {
        u32 candidate = parent_of(hole);
        u32 entry_low = word(rt, base + candidate * 8u);
        s32 entry_high = signed_of(word(rt, base + candidate * 8u + 4u));
        while (smaller(entry_low, entry_high)) {
            put(rt, base + hole * 8u, entry_low);
            put(rt, base + hole * 8u + 4u, static_cast<u32>(entry_high));
            hole = candidate;
            candidate = parent_of(candidate);
            if (!(top < signed_of(hole))) break;
            entry_low = word(rt, base + candidate * 8u);
            entry_high = signed_of(word(rt, base + candidate * 8u + 4u));
        }
    }
    put(rt, base + hole * 8u, low);
    put(rt, base + hole * 8u + 4u, static_cast<u32>(high));
    give(ctx, base + hole * 8u);
}

// Destroys an object (a0 = this): installs the vtable 0x08CC5EE0, calls the first virtual of three runs of three 0x2C-byte
// entries at this + 0x1A0, +0x11C and +0x98 (downward), then tail-calls 0x08925F98(this).
void func_08BDD028(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC5EE0u);
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = self + 0x1A0u - index * 0x2Cu;
        (void)call_virtual(rt, ctx, entry, 0u, {entry});
    }
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = self + 0x11Cu - index * 0x2Cu;
        (void)call_virtual(rt, ctx, entry, 0u, {entry});
    }
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = self + 0x98u - index * 0x2Cu;
        (void)call_virtual(rt, ctx, entry, 0u, {entry});
    }
    tail_call(ctx, 0x08925F98u, {self});
}

} // namespace st_08BD4118
} // namespace gt::game

GT_DECOMP(0x08BD4118u, gt::game::st_08BD4118::func_08BD4118, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x08BD67B8u, gt::game::st_08BD4118::func_08BD67B8, gt::ReturnKind::Word);
GT_DECOMP(0x08BD837Cu, gt::game::st_08BD4118::func_08BD837C, gt::ReturnKind::Word);
GT_DECOMP(0x08BDAA80u, gt::game::st_08BD4118::func_08BDAA80, gt::ReturnKind::Word);
GT_DECOMP(0x08BDB598u, gt::game::st_08BD4118::func_08BDB598, gt::ReturnKind::Word);
GT_DECOMP(0x08BDD028u, gt::game::st_08BD4118::func_08BDD028, gt::ReturnKind::Word);
