// Functions from 08B40000 on, in address order.
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B40140u, func_08B40140, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 2444u, value);
}

// Allocates a 0x4000-byte buffer, then creates and starts the object that uses it.
GT_FUNCTION(0x08B40158u, func_08B40158, Word, (Game &game, u32 argument_value)) {
    const Frame frame(game, 0x20u);
    const u32 buffer = func_08B2B4D8(game, 0x10u, 0x4000u);
    put(game, 0x08D694FCu, buffer);
    put(game, frame.at(0x0u), buffer);
    put(game, frame.at(0x8u), 0x08B40860u);
    put(game, frame.at(0xCu), argument_value);
    put(game, frame.at(0x4u), 0x4000u);
    const u32 first = func_08B2E314(game, 0x5u, 0x1u);
    const u32 second = func_08B2E134(game, first);
    const u32 object = func_08B2E7DC(game, frame.at(0x8u), frame.at(0x0u), second);
    put(game, 0x08D69500u, object);
    return func_08B2E214(game, object);
}

// Clears the state word at 0x08D6CE00-based global (0x0900 bank: -0x3000 / -0x3004 slots) and releases each non-null
// object through func_08B1B99C and func_08B35254.
GT_FUNCTION(0x08B401DCu, func_08B401DC, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 first = word(game, 0x08D69500u);
    put(game, 0x08D69500u, 0u);
    if (first != 0u) func_08B1B99C(game, first);
    const u32 second = word(game, 0x08D694FCu);
    if (second != 0u) {
        gt_libc_free(game, second);
        put(game, 0x08D694FCu, 0u);
    }
}

GT_FUNCTION(0x08B40230u, func_08B40230, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B402D4u, func_08B402D4, Word, (Game &game, u32 a0)) {
    return gt_libc_page_heap_heap_lock(game, a0 + 0x12Cu);
}

GT_FUNCTION(0x08B402DCu, func_08B402DC, Word, (Game &game, u32 a0)) {
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, a0 + 0x12Cu));
}

GT_FUNCTION(0x08B404A8u, func_08B404A8, Word, (Game &game, u32 self)) {
    return word(game, self + 2368u);
}

GT_FUNCTION(0x08B404B0u, func_08B404B0, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 182u);
}

GT_FUNCTION(0x08B404B8u, func_08B404B8, Word, (Game &game, u32 self)) {
    return word(game, self + 188u);
}

GT_FUNCTION(0x08B404C0u, func_08B404C0, Word, (Game &)) {
    return 0u;
}

// Releases the member at +0xCC when its +4 word is set, then clears +0xC8 when that is set; answers the old +0xC8.
GT_FUNCTION(0x08B404C8u, func_08B404C8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        if (word(game, self + 0xD0u) != 0u) func_08B2C4DC(game, self + 0xCCu);
        const u32 value = word(game, self + 0xC8u);
        if (value != 0u) put(game, self + 0xC8u, 0u);
    }
}

GT_FUNCTION(0x08B4050Cu, func_08B4050C, Void, (Game &)) {
}

// --- 0x08B40514: reload a 0x230-byte parameter block into this ------------------------------------------------------------
// a0 = this, a1 = the block. The virtual at +0x9C of *this gates the whole thing; then, when the byte at block + 4 is set, the
// virtual at +0x54 of the object at this + 0xB0 is asked for (0x4E9B, 0, 1) and a negative answer aborts. The 0x348 bytes at
// this + 0x990 are cleared, the words at block + 5 (0x20 bytes) go to this + 0x998 and the 0x200 bytes at block + 0x25 to
// this + 0x9B8; the halfword at block + 0x22C becomes this + 0xBCE and 1 this + 0xBD0. Then this + 0x12C is locked, 0x08B402E4
// runs on (this, this + 0xBB8, -1, 1, 0), unlocked again, and the bytes at this + 0xB6, +0xB7, +0xBA become 1 with this + 0x93C = 0.
GT_FUNCTION(0x08B40514u, func_08B40514, Word, (Game &game, u32 self, u32 block)) {
    Frame frame(game, 0x10u);
    if (call_pointer(game, word(game, word(game, self) + 0x9Cu), {self}).v0 == 0u) {
        return 0u;
    }
    put(game, self + 0x944u, word(game, block));
    const bool reload = u8_at(game, block + 4u) != 0u;
    if (reload) {
        const u32 owner = word(game, self + 0xB0u);
        if (static_cast<s32>(call_pointer(game, word(game, word(game, owner) + 0x54u), {owner, 0x4E9Bu, 0u, 1u}).v0) < 0) {
            return 0u;
        }
        gt_libc_memset(game, self + 0x990u, 0u, 0x348u);
        func_08B7C830(game, self + 0x998u, block + 5u, 0x20u);
        u32 source_address = block + 0x25u;
        for (u32 destination_address = self + 0x9B8u; source_address != block + 0x225u;
             source_address += 0x10u, destination_address += 0x10u) {
            // the source is at an odd offset of the block: the original copies it with lwl / lwr
            put(game, destination_address, unaligned_word(game, source_address));
            put(game, destination_address + 4u, unaligned_word(game, source_address + 4u));
            put(game, destination_address + 8u, unaligned_word(game, source_address + 8u));
            put(game, destination_address + 0xCu, unaligned_word(game, source_address + 0xCu));
        }
        const u32 halfword = u16_at(game, block + 0x22Cu);
        put16(game, self + 0xBD0u, 1u);
        put16(game, self + 0xBCEu, halfword);
    }
    const u32 lock = self + 0x12Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    func_08B402E4(game, self, self + 0xBB8u, 0xFFFFFFFFu, 1u, 0u);
    gt_libc_page_heap_heap_unlock(game, lock);
    put8(game, self + 0xBAu, 1u);
    put8(game, self + 0xB6u, 1u);
    put(game, self + 0x93Cu, 0u);
    put8(game, self + 0xB7u, 1u);
    return 1u;
}

// True when the s16 entry `index` (< 0x20) matches what virtual +0x90 reports.
GT_FUNCTION(0x08B4080Cu, func_08B4080C, Word, (Game &game, u32 self, u32 a1)) {
    const s32 index = static_cast<s16>(a1);
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (index < 0x20) {
        const u32 table = word(game, self);
        const s32 stored = static_cast<s16>(u16_at(game, self + static_cast<u32>(index) * 2u + 0x948u));
        const u32 reported = call_pointer(game, word(game, table + 0x90u), {self, 1u}).v0;
        result = static_cast<u32>(stored) == reported ? 1u : 0u;
    }
    return result;
}

GT_FUNCTION(0x08B40DD0u, func_08B40DD0, Void, (Game &)) {
}

GT_FUNCTION(0x08B41560u, func_08B41560, Word, (Game &game, u32 a0, u32 key)) {
    // Finds the used slot with this key and returns the value behind its object.
    const u32 table = a0 + 0x454;
    const u32 count = word(game, table + 0x480);
    u32 result = 0;
    for (u32 index = 0; index != count; ++index) {
        if (u8_at(game, table + index + 0x400) == 0) continue;
        if (word(game, table + (index << 2) + 0x200) != key) continue;
        if (static_cast<s32>(index) >= 0) {
            const u32 object = word(game, (index << 2) + table);
            if (object != 0) {
                const u32 inner = word(game, object);
                if (inner != 0) result = word(game, inner + 0x4);
            }
        }
        break;
    }
    return result;
}

// Calls func_08B41954 with its two arguments swapped.
GT_FUNCTION(0x08B41AD0u, func_08B41AD0, Word, (Game &game, u32 first, u32 second, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    const Frame frame(game, 0x10u);
    return func_08B41954(game, second, first, a2, a3, a4, a5, a6, a7);
}

// 0x08B41FAC (a0 = object with a table at +0x8DC, a1 = a key): 0x08B3F3C8(+0x8DC) answers the first node; each node's word
// at +0 is a record whose field at +0x12 is tested with 0x08B3F9E0(record, key) and 0x08B3F980(record), and the walk
// continues through the node's word at +8. The first hit tail-calls 0x08B41F70(a0, the record's halfword at +0); an
// exhausted walk answers 0.
GT_FUNCTION(0x08B41FACu, func_08B41FAC, Void, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x20u);
    u32 current = func_08B3F3C8(game, self + 0x8DCu);
    if (current == 0u) {
        return;
    }
    u32 record = 0u;
    for (;;) {
        record = word(game, current);
        const u32 field = record + 0x12u;
        if (func_08B3F9E0(game, field, key) != 0u) break;
        if (func_08B3F980(game, field, key) != 0u) break;
        current = word(game, current + 8u);
        if (current == 0u) {
            return;
        }
    }
    frame.close();
    func_08B41F70(game, self, u16_at(game, record));
}

// func_08B4211C (232 bytes): teardown of the object at a0: two sub-objects, the 0xB0 owner (two virtual
// calls, then a release), a pending slot at 0x930, then a tail call to func_08B3457C with a0 = self + 0x12C.
GT_FUNCTION(0x08B4211Cu, func_08B4211C, Word, (Game &game, u32 self)) {
    const u32 part = self + 0x12Cu;
    {
        // The frame lives until the asm's `addiu $sp, $sp, 0x10` in the delay slot of the final `j`.
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, part);
        func_08B3EAE4(game, self + 0x154u);
        if (call_pointer(game, word(game, word(game, self) + 0xA4u), {self}).v0 != 0u) {
            call_pointer(game, word(game, word(game, self) + 0x40u), {self});
        }
        const u32 owner = word(game, self + 0xB0u);
        if (owner != 0u) {
            call_pointer(game, word(game, word(game, owner) + 0xCu), {owner});
            const u32 owner2 = word(game, self + 0xB0u);
            call_pointer(game, word(game, word(game, owner2)), {owner2});
            const u32 owner3 = word(game, self + 0xB0u);
            func_08B2CE7C(game, self + 0xCCu, owner3);
            put(game, self + 0xB0u, 0u);
        }
        func_08B41AF4(game, self, 0xFFFFFFFFu);
        func_08B3EBFC(game, self + 0x8DCu);
        const u32 pending = word(game, self + 0x930u);
        if (pending != 0u) {
            func_08B2CE7C(game, self + 0xCCu, pending);
            put(game, self + 0x930u, 0u);
        }
        func_08B404C8(game, self);
        func_08B3FF98(game, self);
    }
    // Tail jump: a0 = part, sp already restored, ra left as the caller's.
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, part));
}

// 0x08B426A8 (a0 = an object, a1 = a key, a2 = a word, a3 = a byte): looks the key up in the table at a0 + 0x8DC through 0x08B3EE18 and, only
// when it is found, passes the entry with the object, a2 and the byte to 0x08B42618 and returns its answer; otherwise v0 = 0.
GT_FUNCTION(0x08B426A8u, func_08B426A8, Void, (Game &game, u32 object, u32 key, u32 argument_value, u32 a3)) {
    const u32 flags = a3 & 0xFFu;
    Frame frame(game, 0x10u);
    const u32 found = func_08B3EE18(game, object + 0x8DCu, key);
    u32 answer = 0u;
    if (found != 0u) answer = func_08B42618(game, object, found, argument_value, flags);
}

} // namespace gt::game
