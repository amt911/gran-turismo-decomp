// Structured rewrites of functions from 08B1D124 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1D124 {

using namespace gt::game::structured;

// Calls the 8-byte callback stored in the table's entry for (a1, a2, a3) under the lock at +4, then returns whether one was found.
void func_08B1D124(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 key_a = argument(ctx, 1);
    const u32 key_b = argument(ctx, 2);
    const u32 key_c = argument(ctx, 3);
    const u32 callback = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const u32 lock = table + 4u;
    call(rt, ctx, guest::heap_lock, {lock});
    const s32 index = static_cast<s32>(call(rt, ctx, 0x08B1D080u, {table, key_a, key_b, key_c}));
    u32 found = 0u;
    if (index >= 0) {
        const u32 entry = word(rt, table + 0x2Cu) + static_cast<u32>(index) * 16u;
        found = 1u;
        const u32 arg0 = word(rt, entry + 8u);
        const u32 arg1 = word(rt, entry + 0xCu);
        call(rt, ctx, callback, {arg0, arg1});
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, found);
}

// Inserts the 64-bit key (a2, a3) with value (t0, t1) into the sorted table under the lock at +4,
// shifting the 16-byte entries up; returns whether it was added.
void func_08B1D348(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 key_low = argument(ctx, 2);
    const u32 key_high = argument(ctx, 3);
    const u32 value_low = argument(ctx, 4);
    const u32 value_high = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    const u32 lock = table + 4u;
    call(rt, ctx, guest::heap_lock, {lock});
    const s32 found = static_cast<s32>(call(rt, ctx, 0x08B1D080u, {table, 0u, key_low, key_high}));
    u32 added = 0u;
    if (found < 0) {
        const u32 position = ~static_cast<u32>(found);
        const u32 count = word(rt, table + 0x34u);
        const u32 entry = word(rt, table + 0x2Cu) + position * 16u;
        added = 1u;
        if (position != count) call(rt, ctx, guest::memmove, {entry + 0x10u, entry, (count - position) * 16u});
        put(rt, entry + 8u, value_low);
        put(rt, entry + 0xCu, value_high);
        put(rt, entry, key_low);
        put(rt, entry + 4u, key_high);
        put(rt, table + 0x34u, word(rt, table + 0x34u) + 1u);
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, added);
}

// Looks up the value entry for key a0 and converts it to a word: float (kind 4), two-word integer
// (kind 5), or the word at +8; a missing entry returns a1.
void func_08B1D900(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 fallback = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = call(rt, ctx, 0x08B1DEB4u, {0x08D68A94u, key});
    u32 result = fallback;
    if (holder != 0u) {
        const u32 entry = word(rt, holder);
        if (entry != 0u) {
            const u32 kind = word(rt, entry);
            if (kind < 6u) {
                if (kind == 4u) {
                    const float value = float_at(rt, entry + 8u);
                    constexpr float kTwoTo31 = 2147483648.0f;  // 0x4F000000
                    result = static_cast<u32>(gt::trunc_word(value));
                    if (kTwoTo31 <= value) result = static_cast<u32>(gt::trunc_word(value - kTwoTo31)) | 0x80000000u;
                } else if (kind == 5u) {
                    result = call(rt, ctx, 0x08B6F110u, {word(rt, entry + 8u), word(rt, entry + 0xCu)});
                } else {
                    result = word(rt, entry + 8u);
                }
            }
        }
    }
    give(ctx, result);
}

// Looks up the 64-bit value entry for key a0 and returns its pair in v0/v1 (kinds 4 and 5 convert
// float or pair); on a miss returns (a2, a3).
void func_08B1D9C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 fallback_low = argument(ctx, 2);
    const u32 fallback_high = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = call(rt, ctx, 0x08B1DEB4u, {0x08D68A94u, key});
    u32 low = fallback_low;
    u32 high = fallback_high;
    if (holder != 0u) {
        const u32 entry = word(rt, holder);
        if (entry != 0u) {
            const u32 kind = word(rt, entry);
            if (kind < 6u) {
                switch (kind) {
                case 0u:
                    low = word(rt, entry + 8u);
                    high = static_cast<u32>(static_cast<s32>(low) >> 31);
                    break;
                case 1u:
                    low = word(rt, entry + 8u);
                    high = 0u;
                    break;
                case 4u: {
                    const float value = float_at(rt, entry + 8u);
                    call_full(rt, ctx, 0x08B6F4D0u, {}, {value});
                    low = given(ctx);
                    high = given_high(ctx);
                    break;
                }
                case 5u: {
                    const u32 pair_low = word(rt, entry + 8u);
                    const u32 pair_high = word(rt, entry + 0xCu);
                    call_full(rt, ctx, 0x08B6F300u, {pair_low, pair_high});
                    low = given(ctx);
                    high = given_high(ctx);
                    break;
                }
                default:
                    low = word(rt, entry + 8u);
                    high = word(rt, entry + 0xCu);
                    break;
                }
            }
        }
    }
    give_pair(ctx, low, high);
}

// Constructor: sets the vtable, links the object into the list at 0x08D773E8, stores key a1 and
// flag a2, and tail-calls 0x08B1E1C0.
void func_08B1E1E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    put(rt, object, 0x08CD9370u);
    const u32 node = object + 4u;
    put(rt, node + 4u, object);
    put(rt, object + 4u, word(rt, 0x08D773E8u));
    put(rt, 0x08D773E8u, node);
    put8(rt, object + 0x10u, flag);
    put(rt, object + 0xCu, key);
    tail_call(ctx, 0x08B1E1C0u, {object, key, flag, node, 0x08D70000u});
}

// Constructor (same as 08B1E1E0): sets the vtable, links the object into the list at 0x08D773E8,
// stores key a1 and flag a2, and tail-calls 0x08B1E1C0.
void func_08B1E334(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    put(rt, object, 0x08CD9370u);
    const u32 node = object + 4u;
    put(rt, node + 4u, object);
    put(rt, object + 4u, word(rt, 0x08D773E8u));
    put(rt, 0x08D773E8u, node);
    put8(rt, object + 0x10u, flag);
    put(rt, object + 0xCu, key);
    tail_call(ctx, 0x08B1E1C0u, {object, key, flag, node, 0x08D70000u});
}

// Releases the inner object at +8 if nonzero, then tail-calls the vtable slot 4 of the object at +0 (v0 = its vtable); a null object gives v0 = 0.
void func_08B1E998(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 inner = word(rt, self + 8u);
        if (inner != 0u) call(rt, ctx, 0x08B61FC0u, {inner});
        object = word(rt, self);
    }
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + 4u);
    give(ctx, vtable);
    tail_call(ctx, target, {object});
}

// Under the lock at +8, swaps the pair (a1, a3) at +0/+4 to (a2, t0) if it matches; returns whether it swapped.
void func_08B1F5DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 expected_first = argument(ctx, 1);
    const u32 desired_first = argument(ctx, 2);
    const u32 expected_second = argument(ctx, 3);
    const u32 desired_second = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const u32 lock = self + 8u;
    call(rt, ctx, 0x08B34D40u, {lock});
    u32 swapped = 0u;
    if (word(rt, self) == expected_first && word(rt, self + 4u) == expected_second) {
        put(rt, self, desired_first);
        swapped = 1u;
        put(rt, self + 4u, desired_second);
    }
    call(rt, ctx, 0x08B34D80u, {lock});
    give(ctx, swapped);
}

// Gets the singleton record from 0x08B200F0 and tail-calls its vtable slot 8 with the record as a0.
void func_08B20168(Runtime &rt, AllegrexContext &ctx) {
    GuestResult got;
    {
        GuestFrame frame(ctx, 0x10u);
        got = call_full(rt, ctx, 0x08B200F0u, {});
    }
    const u32 record = got.v0;
    const u32 table = word(rt, record);
    const u32 target = word(rt, table + 8u);
    tail_call(ctx, target, {record, got.a1});
}

// Initializes the object at a0: copies two 0x100-byte tables and a 0x20-byte table, zeroes the last, sets fields; returns 5.
void func_08B201E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0xFFFFFFFFu);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    for (u32 i = 0u; i < 0x100u; i += 4u) put(rt, self + 0x10u + i, word(rt, 0x08C9366Cu + i));
    put(rt, self + 0x110u, 0u);
    for (u32 i = 0u; i < 0x100u; i += 4u) put(rt, self + 0x114u + i, word(rt, 0x08C9356Cu + i));
    for (u32 i = 0u; i < 0x20u; i += 4u) put(rt, self + 0x214u + i, word(rt, 0x08C9354Cu + i));
    call(rt, ctx, guest::memset, {self + 0x214u, 0u, 0x20u});
    put(rt, self + 0x234u, 0x14u);
    put(rt, self + 0x238u, 5u);
    put(rt, self + 0x24Cu, 0u);
    put(rt, self + 0x23Cu, 0u);
    put(rt, self + 0x240u, 0u);
    put(rt, self + 0x244u, 0u);
    put(rt, self + 0x248u, 0u);
    give(ctx, 5u);
}

// Initializes the object at a0: copies two 0x100-byte tables and a 0x20-byte table, zeroes the last, sets fields; returns 5.
void func_08B20330(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0xFFFFFFFFu);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    for (u32 i = 0u; i < 0x100u; i += 4u) put(rt, self + 0x10u + i, word(rt, 0x08C9366Cu + i));
    put(rt, self + 0x110u, 0u);
    for (u32 i = 0u; i < 0x100u; i += 4u) put(rt, self + 0x114u + i, word(rt, 0x08C9356Cu + i));
    for (u32 i = 0u; i < 0x20u; i += 4u) put(rt, self + 0x214u + i, word(rt, 0x08C9354Cu + i));
    call(rt, ctx, guest::memset, {self + 0x214u, 0u, 0x20u});
    put(rt, self + 0x234u, 0x14u);
    put(rt, self + 0x238u, 5u);
    put(rt, self + 0x24Cu, 0u);
    put(rt, self + 0x23Cu, 0u);
    put(rt, self + 0x240u, 0u);
    put(rt, self + 0x244u, 0u);
    put(rt, self + 0x248u, 0u);
    give(ctx, 5u);
}

} // namespace st_08B1D124
} // namespace gt::game

GT_DECOMP(0x08B1D124u, gt::game::st_08B1D124::func_08B1D124, gt::ReturnKind::Word);
GT_DECOMP(0x08B1D348u, gt::game::st_08B1D124::func_08B1D348, gt::ReturnKind::Word);
GT_DECOMP(0x08B1D900u, gt::game::st_08B1D124::func_08B1D900, gt::ReturnKind::Word);
GT_DECOMP(0x08B1D9C8u, gt::game::st_08B1D124::func_08B1D9C8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B1E1E0u, gt::game::st_08B1D124::func_08B1E1E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E334u, gt::game::st_08B1D124::func_08B1E334, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E998u, gt::game::st_08B1D124::func_08B1E998, gt::ReturnKind::Word);
GT_DECOMP(0x08B1F5DCu, gt::game::st_08B1D124::func_08B1F5DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B20168u, gt::game::st_08B1D124::func_08B20168, gt::ReturnKind::Word);
GT_DECOMP(0x08B201E0u, gt::game::st_08B1D124::func_08B201E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B20330u, gt::game::st_08B1D124::func_08B20330, gt::ReturnKind::Word);
