// Structured rewrites of functions from 08B30A6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Default message handler (self, selector, first record, second = length, third = payload): under the lock at self+0x8FC
// builds a message block on the stack, treats the id 11 short message and passes the block to the callback at self+0x14.
// Commands 12 and 13 instead clear the matching entry of the table at self+0x95B8 and skip the callback.
GT_FUNCTION(0x08B30A6Cu, func_08B30A6C, Word, (Game &game, u32 self, u32 selector, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x200u);
    const u32 lock = self + 0x8FCu;
    const u32 message = frame.at(0x20u);
    const u32 request = frame.at(0x38u);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 callback = word(game, self + 0x14u);
    if (callback == 0u) {
        return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
    }
    for (u32 at = 0u; at <= 0x14u; at += 4u) put(game, message + at, 0u);
    if (first != 0u) {
        put(game, message + 8u, unaligned_word(game, first));
        put8(game, message + 0xCu, u8_at(game, first + 4u));
        put8(game, message + 0xDu, u8_at(game, first + 5u));
    }
    const u32 id = func_08B2F774(game, self, selector);
    put(game, message, id);
    put(game, message + 0x10u, second);
    put(game, message + 0x14u, third);
    if (id == 11u && third != 0u && signed_of(second) > 0) {
        const u32 low = unaligned_word(game, third + 4u);
        const u32 high = unaligned_word(game, third + 8u);
        const u32 type = unaligned_word(game, third);
        const u32 data = third + 0xCu;
        const u32 size = second - 0xCu;
        put(game, frame.at(0x18u), low);
        put(game, frame.at(0x1Cu), high);
        put(game, message + 0x14u, data);
        put(game, frame.at(0x10u), type);
        put(game, message + 4u, type);
        put(game, message + 0x10u, size);
        if ((low | high) != 0u && u8_at(game, self + 5u) != 0u) {
            if (word(game, self + 0xA0u) != low || word(game, self + 0xA4u) != high) {
                if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
                    func_08B308FC(game, self, data, size, type, 1u, 1u);
                } else {
                    put(game, frame.at(0u), 1u);
                    put(game, frame.at(4u), 0u);
                    func_08B30660(game, self, data, low, high, data, size, type, 1u);
                }
            }
        }
        switch (word(game, message + 4u) - 3u) {
        case 0u: {
            const u32 record = word(game, message + 0x14u);
            put(game, request, word(game, record));
            put(game, request + 4u, word(game, record + 4u));
            const u32 field_C = word(game, record + 0xCu);
            const u32 field_8 = word(game, record + 8u);
            put(game, request + 0xA4u, field_C);
            put(game, request + 0xA0u, field_8);
            gt_libc_memcpy(game, frame.at(0xE0u), record + 0x10u, word(game, record + 4u));
            const u32 header_low = word(game, message + 8u);
            const u32 header_high = word(game, message + 0xCu);
            put(game, request + 8u, header_low);
            put(game, request + 0xCu, header_high);
            func_08B2F950(game, self, request);
            break;
        }
        case 1u:
            func_08B2FAD0(game, self, word(game, message + 0x14u), word(game, message + 0x10u));
            break;
        case 2u:
            if (u8_at(game, self + 5u) == 0u) {
                const u32 pair = word(game, message + 0x14u);
                const u32 pair_low = word(game, pair);
                const u32 pair_high = word(game, pair + 4u);
                put(game, self + 0x9638u, pair_low);
                put(game, self + 0x963Cu, pair_high);
            }
            break;
        case 9u:
        case 10u: {
            const u32 key_low = word(game, message + 8u);
            const u32 key_high = word(game, message + 0xCu);
            for (u32 index = 0u; index != 16u; ++index) {
                const u32 entry = self + 0x95B8u + index * 8u;
                if (word(game, entry) == key_low && word(game, entry + 4u) == key_high) {
                    put(game, entry, 0u);
                    put(game, entry + 4u, 0u);
                    break;
                }
            }
            return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
        }
        default:
            break;
        }
        callback = word(game, self + 0x14u);
    }
    call_address(game, callback, {message, word(game, self + 0x18u)});
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Clears the hash table (a0: bucket array at +4, count at +8): every chained node gets the tag 0x08CDA8F8, drops its
// owner (+4, virtual +4 at zero) and is freed; then the bucket array is freed and +4/+8/+0xC are zeroed.
GT_FUNCTION(0x08B379E0u, func_08B379E0, Void, (Game &game, u32 table)) {
    Frame frame(game, 0x20u);
    s32 count = s32_at(game, table + 8u);
    u32 buckets = word(game, table + 4u);
    if (count > 0) {
        s32 index = 0;
        do {
            u32 node = word(game, buckets + static_cast<u32>(index) * 8u);
            if (node != 0u) {
                do {
                    const u32 owner = word(game, node + 4u);
                    put(game, node, 0x08CDA8F8u);
                    const u32 next = word(game, node + 0xCu);
                    if (owner != 0u) {
                        const u32 uses = word(game, owner + 4u) - 1u;
                        put(game, owner + 4u, uses);
                        if (uses == 0u) call_virtual(game, owner, 4u, {owner});
                    }
                    func_08B64654(game, node);
                    node = next;
                } while (node != 0u);
                count = s32_at(game, table + 8u);
                buckets = word(game, table + 4u);
            }
            ++index;
        } while (index < count);
    }
    if (buckets != 0u) func_08B61FC0(game, buckets);
    put(game, table + 0xCu, 0u);
    put(game, table + 4u, 0u);
    put(game, table + 8u, 0u);
}

// Empties the entry array (a0: array at +4, count at +0x10): every chained node gets the tag 0x08CDA8F8, drops its
// owner (+4, virtual +4 at zero) and is freed; then the array is freed and +0x10/+4 are zeroed.
GT_FUNCTION(0x08B3846Cu, func_08B3846C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    s32 count = s32_at(game, self + 0x10u);
    u32 entries = word(game, self + 4u);
    if (count > 0) {
        s32 index = 0;
        do {
            u32 node = word(game, entries + static_cast<u32>(index) * 4u);
            if (node != 0u) {
                do {
                    const u32 owner = word(game, node + 4u);
                    put(game, node, 0x08CDA8F8u);
                    const u32 next = word(game, node + 0xCu);
                    if (owner != 0u) {
                        const u32 uses = word(game, owner + 4u) - 1u;
                        put(game, owner + 4u, uses);
                        if (uses == 0u) call_virtual(game, owner, 4u, {owner});
                    }
                    func_08B64654(game, node);
                    node = next;
                } while (node != 0u);
                count = s32_at(game, self + 0x10u);
                entries = word(game, self + 4u);
            }
            ++index;
        } while (index < count);
    }
    if (entries != 0u) func_08B61FC0(game, entries);
    put(game, self + 0x10u, 0u);
    put(game, self + 4u, 0u);
}

} // namespace gt::game
