// Structured rewrites of functions from 08B1D124 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1D124 {

using namespace gt::game::structured;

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

} // namespace st_08B1D124
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B1D124;

// Calls the 8-byte callback stored in the table's entry for (a1, a2, a3) under the lock at +4, then returns whether one was found.
GT_FUNCTION(0x08B1D124u, func_08B1D124, Word, (Game &game, u32 table, u32 key_a, u32 key_b, u32 key_c, u32 callback)) {
    Frame frame(game, 0x20u);
    const u32 lock = table + 4u;
    gt_libc_page_heap_heap_lock(game, lock);
    const s32 index = static_cast<s32>(func_08B1D080(game, table, key_a, key_b, key_c));
    u32 found = 0u;
    if (index >= 0) {
        const u32 entry = word(game, table + 0x2Cu) + static_cast<u32>(index) * 16u;
        found = 1u;
        const u32 arg0 = word(game, entry + 8u);
        const u32 arg1 = word(game, entry + 0xCu);
        call_address(game, callback, {arg0, arg1});
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return found;
}

// Inserts the 64-bit key (a2, a3) with value (t0, t1) into the sorted table under the lock at +4,
// shifting the 16-byte entries up; returns whether it was added.
GT_FUNCTION(0x08B1D348u, func_08B1D348, Void, (Game &game, u32 table, u32, u32 key_low, u32 key_high, u32 value_low, u32 value_high)) {
    Frame frame(game, 0x30u);
    const u32 lock = table + 4u;
    gt_libc_page_heap_heap_lock(game, lock);
    const s32 found = static_cast<s32>(func_08B1D080(game, table, 0u, key_low, key_high));
    if (found < 0) {
        const u32 position = ~static_cast<u32>(found);
        const u32 count = word(game, table + 0x34u);
        const u32 entry = word(game, table + 0x2Cu) + position * 16u;
        if (position != count) gt_libc_memmove(game, entry + 0x10u, entry, (count - position) * 16u);
        put(game, entry + 8u, value_low);
        put(game, entry + 0xCu, value_high);
        put(game, entry, key_low);
        put(game, entry + 4u, key_high);
        put(game, table + 0x34u, word(game, table + 0x34u) + 1u);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Looks up the value entry for key a0 and converts it to a word: float (kind 4), two-word integer
// (kind 5), or the word at +8; a missing entry returns a1.
GT_FUNCTION(0x08B1D900u, func_08B1D900, Word, (Game &game, u32 key, u32 fallback)) {
    Frame frame(game, 0x10u);
    const u32 holder = static_cast<u32>(func_08B1DEB4(game, 0x08D68A94u, key));
    u32 result = fallback;
    if (holder != 0u) {
        const u32 entry = word(game, holder);
        if (entry != 0u) {
            const u32 kind = word(game, entry);
            if (kind < 6u) {
                if (kind == 4u) {
                    const float value = float_at(game, entry + 8u);
                    constexpr float kTwoTo31 = 2147483648.0f;  // 0x4F000000
                    result = static_cast<u32>(gt::trunc_word(value));
                    if (kTwoTo31 <= value) result = static_cast<u32>(gt::trunc_word(value - kTwoTo31)) | 0x80000000u;
                } else if (kind == 5u) {
                    result = func_08B6F110(game, word(game, entry + 8u), word(game, entry + 0xCu));
                } else {
                    result = word(game, entry + 8u);
                }
            }
        }
    }
    return result;
}

// Constructor: sets the vtable, links the object into the list at 0x08D773E8, stores key a1 and
// flag a2, and tail-calls 0x08B1E1C0.
GT_FUNCTION(0x08B1E1E0u, func_08B1E1E0, Word, (Game &game, u32 object, u32 key, u32 flag)) {
    put(game, object, 0x08CD9370u);
    const u32 node = object + 4u;
    put(game, node + 4u, object);
    put(game, object + 4u, word(game, 0x08D773E8u));
    put(game, 0x08D773E8u, node);
    put8(game, object + 0x10u, flag);
    put(game, object + 0xCu, key);
    return func_08B1E1C0(game, object);
}

// Constructor (same as 08B1E1E0): sets the vtable, links the object into the list at 0x08D773E8,
// stores key a1 and flag a2, and tail-calls 0x08B1E1C0.
GT_FUNCTION(0x08B1E334u, func_08B1E334, Void, (Game &game, u32 object, u32 key, u32 flag)) {
    put(game, object, 0x08CD9370u);
    const u32 node = object + 4u;
    put(game, node + 4u, object);
    put(game, object + 4u, word(game, 0x08D773E8u));
    put(game, 0x08D773E8u, node);
    put8(game, object + 0x10u, flag);
    put(game, object + 0xCu, key);
    func_08B1E1C0(game, object);
}

// Releases the inner object at +8 if nonzero, then tail-calls the vtable slot 4 of the object at +0 (v0 = its vtable); a null object gives v0 = 0.
GT_FUNCTION(0x08B1E998u, func_08B1E998, Word, (Game &game, u32 self)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        const u32 inner = word(game, self + 8u);
        if (inner != 0u) func_08B61FC0(game, inner);
        object = word(game, self);
    }
    if (object == 0u) {
        return 0u;
    }
    const u32 vtable = word(game, object);
    const u32 target = word(game, vtable + 4u);
    low_word_before(game, vtable);
    return call_address(game, target, {object}).v0;
}

// Under the lock at +8, swaps the pair (a1, a3) at +0/+4 to (a2, t0) if it matches; returns whether it swapped.
GT_FUNCTION(0x08B1F5DCu, func_08B1F5DC, Word,
            (Game &game, u32 self, u32 expected_first, u32 desired_first, u32 expected_second, u32 desired_second)) {
    Frame frame(game, 0x20u);
    const u32 lock = self + 8u;
    func_08B34D40(game, lock);
    u32 swapped = 0u;
    if (word(game, self) == expected_first && word(game, self + 4u) == expected_second) {
        put(game, self, desired_first);
        swapped = 1u;
        put(game, self + 4u, desired_second);
    }
    func_08B34D80(game, lock);
    return swapped;
}

// Initializes the object at a0: copies two 0x100-byte tables and a 0x20-byte table, zeroes the last, sets fields; returns 5.
GT_FUNCTION(0x08B201E0u, func_08B201E0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0xFFFFFFFFu);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    for (u32 i = 0u; i < 0x100u; i += 4u) put(game, self + 0x10u + i, word(game, 0x08C9366Cu + i));
    put(game, self + 0x110u, 0u);
    for (u32 i = 0u; i < 0x100u; i += 4u) put(game, self + 0x114u + i, word(game, 0x08C9356Cu + i));
    for (u32 i = 0u; i < 0x20u; i += 4u) put(game, self + 0x214u + i, word(game, 0x08C9354Cu + i));
    gt_libc_memset(game, self + 0x214u, 0u, 0x20u);
    put(game, self + 0x234u, 0x14u);
    put(game, self + 0x238u, 5u);
    put(game, self + 0x24Cu, 0u);
    put(game, self + 0x23Cu, 0u);
    put(game, self + 0x240u, 0u);
    put(game, self + 0x244u, 0u);
    put(game, self + 0x248u, 0u);
    return 5u;
}

// Initializes the object at a0: copies two 0x100-byte tables and a 0x20-byte table, zeroes the last, sets fields; returns 5.
GT_FUNCTION(0x08B20330u, func_08B20330, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0xFFFFFFFFu);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    for (u32 i = 0u; i < 0x100u; i += 4u) put(game, self + 0x10u + i, word(game, 0x08C9366Cu + i));
    put(game, self + 0x110u, 0u);
    for (u32 i = 0u; i < 0x100u; i += 4u) put(game, self + 0x114u + i, word(game, 0x08C9356Cu + i));
    for (u32 i = 0u; i < 0x20u; i += 4u) put(game, self + 0x214u + i, word(game, 0x08C9354Cu + i));
    gt_libc_memset(game, self + 0x214u, 0u, 0x20u);
    put(game, self + 0x234u, 0x14u);
    put(game, self + 0x238u, 5u);
    put(game, self + 0x24Cu, 0u);
    put(game, self + 0x23Cu, 0u);
    put(game, self + 0x240u, 0u);
    put(game, self + 0x244u, 0u);
    put(game, self + 0x248u, 0u);
    return 5u;
}

} // namespace gt::game

GT_DECOMP(0x08B1D9C8u, gt::game::st_08B1D124::func_08B1D9C8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B20168u, gt::game::st_08B1D124::func_08B20168, gt::ReturnKind::Word);
