// Structured rewrites of functions from 08B2EA38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Phase/priority dispatch on the table at 0x08D690C4: with priority 0xFFFF, phase 1 goes to 0x08B28D34 and phase 0 to
// 0x08B28BE0. Returns 0xFFFF.
GT_FUNCTION(0x08B2EA38u, func_08B2EA38, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) func_08B28D34(game, 0x08D690C4u);
    } else if (phase == 0u && priority == 0xFFFFu) {
        func_08B28BE0(game);
    }
}

// Phase/priority dispatch on the table at 0x08D69138: with priority 0xFFFF, phase 1 goes to 0x08B1C548 and phase 0 to
// 0x08B1C7A8. Returns 0xFFFF.
GT_FUNCTION(0x08B2F120u, func_08B2F120, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) func_08B1C548(game, 0x08D69138u);
    } else if (phase == 0u && priority == 0xFFFFu) {
        func_08B1C7A8(game, 0x08D69138u);
    }
}

// When a2 >= 4 and the table at a1 holds 1..16 records, copies them into self+0x928 (stride 0x98) under the lock at
// self+0x8FC, taking self+0x12A8 from a record matching self+0xA0/+0xA4; goes to 0x08B2F690 if it stops being -1.
GT_FUNCTION(0x08B2FAD0u, func_08B2FAD0, Void, (Game &game, u32 self, u32 table, u32 a2)) {
    if (signed_of(a2) < 4) return;
    bool selected = false;
    {
        Frame frame(game, 0x20u);
        const s32 count = s32_at(game, table);
        if (static_cast<u32>(count) - 1u >= 0x10u) {
            return;
        }
        const u32 lock = self + 0x8FCu;
        const u32 previous = word(game, self + 0x12A8u);
        gt_libc_page_heap_heap_lock(game, lock);
        gt_libc_memset(game, self + 0x928u, 0u, 0x980u);
        u32 record = table + 4u;
        u32 slot = self;
        for (s32 i = 0; i < count; ++i) {
            const u32 first = word(game, record);
            const u32 second = word(game, record + 4u);
            const u32 third = word(game, record + 8u);
            put(game, slot + 0x928u, first);
            put(game, slot + 0x92Cu, second);
            put(game, slot + 0x930u, third);
            if (word(game, record) == word(game, self + 0xA0u) && word(game, record + 4u) == word(game, self + 0xA4u)) {
                put(game, self + 0x12A8u, word(game, record + 8u));
            }
            slot += 0x98u;
            record += 0x10u;
        }
        gt_libc_page_heap_heap_unlock(game, lock);
        if (previous == 0xFFFFFFFFu) {
            const u32 current = word(game, self + 0x12A8u);
            selected = signed_of(current) >= 0;
        }
    }
    if (selected) func_08B2F690(game, self);
}

// When the byte at self+5 is set: clears self+6, multiplies the 64-bit result of 0x08B2E05C() by 1000000, stores it at
// self+0x9638 and on the stack, and calls 0x08B308FC(self, stack, 8, 5, 1, 1).
GT_FUNCTION(0x08B30F84u, func_08B30F84, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 enabled = u8_at(game, self + 5u);
    if (enabled == 0u) return enabled;
    put8(game, self + 6u, 0u);
    const u64 time = func_08B2E05C(game);
    const u64 scaled = func_08B6F518(game, static_cast<u32>(time), static_cast<u32>(time >> 32), 1000000u, 0u);
    const u32 low = static_cast<u32>(scaled), high = static_cast<u32>(scaled >> 32);
    put(game, self + 0x9638u, low);
    put(game, self + 0x963Cu, high);
    put(game, frame.at(0u), low);
    put(game, frame.at(4u), high);
    return func_08B308FC(game, self, frame.at(0u), 8u, 5u, 1u, 1u);
}

// Copies the 6-byte key at a1 to the stack and, for each of the self+0x8F8 entries from 0x08B2F948(self, index) whose
// +4 is set and whose words at +8/+0xC equal the key, calls 0x08B31000(self, entry word 0, 0, 0).
GT_FUNCTION(0x08B31150u, func_08B31150, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 packed = unaligned_word(game, source);
    const u32 byte5 = u8_at(game, source + 5u);
    const u32 byte4 = u8_at(game, source + 4u);
    s32 count = s32_at(game, self + 0x8F8u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0u), packed);
    put8(game, frame.at(4u), byte4);
    put8(game, frame.at(5u), byte5);
    if (count <= 0) return;
    s32 index = 0;
    do {
        const u32 entry = func_08B2F948(game, self, static_cast<u32>(index));
        const u32 link = word(game, entry + 4u);
        ++index;
        if (link != 0u && word(game, entry + 8u) == word(game, frame.at(0u))) {
            const u32 key_high = word(game, frame.at(4u));
            if (word(game, entry + 0xCu) == key_high) {
                func_08B31000(game, self, word(game, entry), 0u, 0u);
                count = s32_at(game, self + 0x8F8u);
            }
        }
    } while (index < count);
}

// Constructor: calls 0x08B22C74(self, a1, 0x08C93B34), then sets the vtable 0x08CDA820 at self and returns it in v0.
GT_FUNCTION(0x08B32A98u, func_08B32A98, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B22C74(game, self, a1, 0x08C93B34u);
    put(game, self, 0x08CDA820u);
}

} // namespace gt::game
