// Structured rewrites of functions from 08B30A6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B30A6C {

using namespace gt::game::structured;

// Default message handler (self, selector, first record, second = length, third = payload): under the lock at self+0x8FC
// builds a message block on the stack, treats the id 11 short message and passes the block to the callback at self+0x14.
// Commands 12 and 13 instead clear the matching entry of the table at self+0x95B8 and skip the callback.
void func_08B30A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 selector = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0x200u);
    const u32 lock = self + 0x8FCu;
    const u32 message = frame.at(0x20u);
    const u32 request = frame.at(0x38u);
    call(rt, ctx, 0x08B344E0u, {lock});
    u32 callback = word(rt, self + 0x14u);
    if (callback == 0u) {
        call(rt, ctx, 0x08B3457Cu, {lock});
        return;
    }
    for (u32 at = 0u; at <= 0x14u; at += 4u) put(rt, message + at, 0u);
    if (first != 0u) {
        put(rt, message + 8u, unaligned_word(rt, first));
        put8(rt, message + 0xCu, u8_at(rt, first + 4u));
        put8(rt, message + 0xDu, u8_at(rt, first + 5u));
    }
    const u32 id = call(rt, ctx, 0x08B2F774u, {self, selector});
    put(rt, message, id);
    put(rt, message + 0x10u, second);
    put(rt, message + 0x14u, third);
    if (id == 11u && third != 0u && signed_of(second) > 0) {
        const u32 low = unaligned_word(rt, third + 4u);
        const u32 high = unaligned_word(rt, third + 8u);
        const u32 type = unaligned_word(rt, third);
        const u32 data = third + 0xCu;
        const u32 size = second - 0xCu;
        put(rt, frame.at(0x18u), low);
        put(rt, frame.at(0x1Cu), high);
        put(rt, message + 0x14u, data);
        put(rt, frame.at(0x10u), type);
        put(rt, message + 4u, type);
        put(rt, message + 0x10u, size);
        if ((low | high) != 0u && u8_at(rt, self + 5u) != 0u) {
            if (word(rt, self + 0xA0u) != low || word(rt, self + 0xA4u) != high) {
                if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
                    call(rt, ctx, 0x08B308FCu, {self, data, size, type, 1u, 1u});
                } else {
                    put(rt, frame.at(0u), 1u);
                    put(rt, frame.at(4u), 0u);
                    call(rt, ctx, 0x08B30660u, {self, data, low, high, data, size, type, 1u});
                }
            }
        }
        switch (word(rt, message + 4u) - 3u) {
        case 0u: {
            const u32 record = word(rt, message + 0x14u);
            put(rt, request, word(rt, record));
            put(rt, request + 4u, word(rt, record + 4u));
            const u32 field_C = word(rt, record + 0xCu);
            const u32 field_8 = word(rt, record + 8u);
            put(rt, request + 0xA4u, field_C);
            put(rt, request + 0xA0u, field_8);
            call(rt, ctx, 0x08B79A88u, {frame.at(0xE0u), record + 0x10u, word(rt, record + 4u), record});
            const u32 header_low = word(rt, message + 8u);
            const u32 header_high = word(rt, message + 0xCu);
            put(rt, request + 8u, header_low);
            put(rt, request + 0xCu, header_high);
            call(rt, ctx, 0x08B2F950u, {self, request});
            break;
        }
        case 1u:
            call(rt, ctx, 0x08B2FAD0u, {self, word(rt, message + 0x14u), word(rt, message + 0x10u)});
            break;
        case 2u:
            if (u8_at(rt, self + 5u) == 0u) {
                const u32 pair = word(rt, message + 0x14u);
                const u32 pair_low = word(rt, pair);
                const u32 pair_high = word(rt, pair + 4u);
                put(rt, self + 0x9638u, pair_low);
                put(rt, self + 0x963Cu, pair_high);
            }
            break;
        case 9u:
        case 10u: {
            const u32 key_low = word(rt, message + 8u);
            const u32 key_high = word(rt, message + 0xCu);
            for (u32 index = 0u; index != 16u; ++index) {
                const u32 entry = self + 0x95B8u + index * 8u;
                if (word(rt, entry) == key_low && word(rt, entry + 4u) == key_high) {
                    put(rt, entry, 0u);
                    put(rt, entry + 4u, 0u);
                    break;
                }
            }
            call(rt, ctx, 0x08B3457Cu, {lock});
            return;
        }
        default:
            break;
        }
        callback = word(rt, self + 0x14u);
    }
    call(rt, ctx, callback, {message, word(rt, self + 0x18u)});
    call(rt, ctx, 0x08B3457Cu, {lock});
}

// Clears the hash table (a0: bucket array at +4, count at +8): every chained node gets the tag 0x08CDA8F8, drops its
// owner (+4, virtual +4 at zero) and is freed; then the bucket array is freed and +4/+8/+0xC are zeroed.
void func_08B379E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    s32 count = s32_at(rt, table + 8u);
    u32 buckets = word(rt, table + 4u);
    if (count > 0) {
        s32 index = 0;
        do {
            u32 node = word(rt, buckets + static_cast<u32>(index) * 8u);
            if (node != 0u) {
                do {
                    const u32 owner = word(rt, node + 4u);
                    put(rt, node, 0x08CDA8F8u);
                    const u32 next = word(rt, node + 0xCu);
                    if (owner != 0u) {
                        const u32 uses = word(rt, owner + 4u) - 1u;
                        put(rt, owner + 4u, uses);
                        if (uses == 0u) call_virtual(rt, ctx, owner, 4u, {owner});
                    }
                    call(rt, ctx, 0x08B64654u, {node});
                    node = next;
                } while (node != 0u);
                count = s32_at(rt, table + 8u);
                buckets = word(rt, table + 4u);
            }
            ++index;
        } while (index < count);
        give(ctx, static_cast<u32>(index) * 8u);
    }
    if (buckets != 0u) call(rt, ctx, 0x08B61FC0u, {buckets});
    put(rt, table + 0xCu, 0u);
    put(rt, table + 4u, 0u);
    put(rt, table + 8u, 0u);
}

// Empties the entry array (a0: array at +4, count at +0x10): every chained node gets the tag 0x08CDA8F8, drops its
// owner (+4, virtual +4 at zero) and is freed; then the array is freed and +0x10/+4 are zeroed.
void func_08B3846C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    s32 count = s32_at(rt, self + 0x10u);
    u32 entries = word(rt, self + 4u);
    if (count > 0) {
        s32 index = 0;
        do {
            u32 node = word(rt, entries + static_cast<u32>(index) * 4u);
            if (node != 0u) {
                do {
                    const u32 owner = word(rt, node + 4u);
                    put(rt, node, 0x08CDA8F8u);
                    const u32 next = word(rt, node + 0xCu);
                    if (owner != 0u) {
                        const u32 uses = word(rt, owner + 4u) - 1u;
                        put(rt, owner + 4u, uses);
                        if (uses == 0u) call_virtual(rt, ctx, owner, 4u, {owner});
                    }
                    call(rt, ctx, 0x08B64654u, {node});
                    node = next;
                } while (node != 0u);
                count = s32_at(rt, self + 0x10u);
                entries = word(rt, self + 4u);
            }
            ++index;
        } while (index < count);
        give(ctx, static_cast<u32>(index) * 4u);
    }
    if (entries != 0u) call(rt, ctx, 0x08B61FC0u, {entries});
    put(rt, self + 0x10u, 0u);
    put(rt, self + 4u, 0u);
}

} // namespace st_08B30A6C
} // namespace gt::game

GT_DECOMP(0x08B30A6Cu, gt::game::st_08B30A6C::func_08B30A6C, gt::ReturnKind::Word);
GT_DECOMP(0x08B379E0u, gt::game::st_08B30A6C::func_08B379E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B3846Cu, gt::game::st_08B30A6C::func_08B3846C, gt::ReturnKind::Word);
