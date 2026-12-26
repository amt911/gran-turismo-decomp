// Structured rewrites of functions from 088CA2BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, destination): size = 0x088D4808(self); when size is above 0x60 the destination is zeroed over size bytes; then the 0x60
// bytes at *(self) are copied there, 16 at a time, at any alignment. v0 = destination + size.
GT_FUNCTION(0x088D5028u, func_088D5028, Void, (Game &game, u32 self, u32 destination)) {
    Frame frame(game, 0x10u);
    const u32 size = func_088D4808(game);
    if (signed_of(size - 0x60u) > 0) gt_libc_memset(game, destination, 0u, size);
    const u32 source = word(game, self);
    const bool unaligned = ((source | destination) & 3u) != 0u;
    for (u32 offset = 0u; offset < 0x60u; offset += 0x10u) {
        u32 block[4];
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 from = source + offset + i * 4u;
            block[i] = unaligned ? unaligned_word(game, from) : word(game, from);
        }
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 to = destination + offset + i * 4u;
            if (unaligned) {
                put_unaligned(game, to, block[i]);
            } else {
                put(game, to, block[i]);
            }
        }
    }
}

// Returns the byte-swapped halfword at +0x66 of the table behind object a0, at entry a1, sign-extended.
GT_FUNCTION(0x088D61C4u, func_088D61C4, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 table = word(game, a0);
    const u32 entry = table + a1 * 2u;
    const u32 halfword = u16_at(game, entry + 0x66u);
    const u32 swapped = ((halfword & 0xFFu) << 8) | (halfword >> 8);
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(swapped)));
}

// Scans the indices below the count 0x088D9F80(self) returns (asked again before each check) for the first one
// 0x088DB2C8(self, index) accepts; returns that index, or -1 when the count runs out first.
GT_FUNCTION(0x088DB2E4u, func_088DB2E4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    for (s32 index = 0;; ++index) {
        const s32 count = signed_of(func_088D9F80(game, self));
        if (index >= count) break;
        if (func_088DB2C8(game, self, static_cast<u32>(index)) != 0u) {
            return static_cast<u32>(index);
        }
    }
    return 0xFFFFFFFFu;
}

// Returns 1 when the object's slot at +0x640 is already set. Otherwise the slot is refilled from +0x63C under the heap lock;
// when it is then set, 0x088E58DC(slot) decides: 0 releases the slot (result 0), else it is finished and set up (result 1).
GT_FUNCTION(0x088DC1F0u, func_088DC1F0, Word, (Game &game, u32 object)) {
    const u32 pending = object + 0xC8u;
    u32 result = 1u;
    Frame frame(game, 0x10u);
    if (word(game, object + 0x640u) == 0u) {
        put8(game, object + 0x5BCu, 1u);
        put(game, object + 0x5B0u, 0u);
        func_088E412C(game, 1u);
        gt_libc_page_heap_heap_lock(game, pending);
        const u32 loaded = word(game, object + 0x63Cu);
        put(game, object + 0x640u, loaded);
        gt_libc_page_heap_heap_unlock(game, pending);
        func_088E4160(game);
        const u32 slot = word(game, object + 0x640u);
        result = 0u;
        if (slot != 0u) {
            if (func_088E58DC(game, slot) == 0u) {
                const u32 owner = word(game, object + 0x148u);
                const u32 released = word(game, object + 0x640u);
                const u32 value = call_virtual(game, owner, 0x70u, {owner}).v0;
                func_088E49D0(game, released, value);
                put(game, object + 0x640u, 0u);
            } else {
                func_088E4B08(game, word(game, object + 0x640u), 0x088DE6F8u, 0x088DB990u, 0x088E15BCu, object, word(game, object + 0x124u));
                func_088E4B34(game, word(game, object + 0x640u), 0x088DC128u, object);
                const u32 owner = word(game, object + 0x148u);
                const u32 finished = word(game, object + 0x640u);
                const u32 value = call_virtual(game, owner, 0x70u, {owner}).v0;
                func_088E49C8(game, finished, value);
                func_088E5148(game, word(game, object + 0x640u), 0u, 0u);
                func_088E4718(game, word(game, object + 0x640u), 0x088DCBD4u, object);
                result = 1u;
            }
        }
    }
    return result;
}

} // namespace gt::game
