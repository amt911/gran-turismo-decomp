// Structured rewrites of functions from 08B2E434 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a 0x6C-byte record on the stack (header 0x6C at sp+0, handle from 0x08C7A9E8, filled by 0x08C7AA80),
// inserts it as a 12-byte row {handle, sp+0x30, sp+0x34 + sp+0x30} at the position ~0x08B2E13C(sp+0x30) in the
// table at 0x08D68DC0 (count at 0x08D68D88), shifting the later rows up, and notifies 0x08C7A8A8(s1).
GT_FUNCTION(0x08B2E434u, func_08B2E434, Void, (Game &game)) {
    Frame frame(game, 0x80u);
    const u32 record = frame.at(0u);
    const u32 first_key = frame.at(0x30u);
    const u32 second_key = frame.at(0x34u);
    gt_libc_memset(game, record, 0u, 0x6Cu);
    put(game, record, 0x6Cu);
    const u32 handle = call_address(game, 0x08C7A9E8u, {}).v0;
    call_address(game, 0x08C7AA80u, {handle, record});
    const u32 other = call_address(game, 0x08C7A888u, {}).v0;
    const u32 position = ~func_08B2E13C(game, word(game, first_key));
    const u32 count = word(game, 0x08D68D88u);
    if (signed_of(position) < signed_of(count)) {
        for (u32 i = count; signed_of(position) < signed_of(i); --i) {
            const u32 from = 0x08D68DC0u + (i - 1u) * 12u;
            put(game, from + 12u, word(game, from));
            put(game, from + 16u, word(game, from + 4u));
            put(game, from + 20u, word(game, from + 8u));
        }
    }
    const u32 row = 0x08D68DC0u + position * 12u;
    const u32 second = word(game, first_key);
    const u32 third = word(game, second_key);
    put(game, row + 8u, third + second);
    put(game, 0x08D68D88u, count + 1u);
    put(game, row, handle);
    put(game, row + 4u, second);
    call_address(game, 0x08C7A8A8u, {other});
}

// When a0 == 1 and a1 == 0xFFFF, calls 0x08B2EE10 three times with (string, 2, slot) for 0x08D69124/0x100,
// 0x08D69110/0x101 and tail-calls it for 0x08D690FC/0x102; otherwise returns immediately.
GT_FUNCTION(0x08B2ECF0u, func_08B2ECF0, Word, (Game &game, u32 mode, u32 priority)) {
    if (mode != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    {
        Frame frame(game, 0x10u);
        func_08B2EE10(game, 0x08D69124u, 2u, 0x100u);
        func_08B2EE10(game, 0x08D69110u, 2u, 0x101u);
    }
    return func_08B2EE10(game, 0x08D690FCu, 2u, 0x102u);
}

// Under the lock at self+0x8FC, builds a 0x18-byte descriptor on the stack (0xE, 0, 0, 0, 4, self+0x12A8) and
// calls the callback at self+0x14 with it and self+0x18 when that pointer is set, then unlocks.
GT_FUNCTION(0x08B2F690u, func_08B2F690, Void, (Game &game, u32 self)) {
    const u32 lock = self + 0x8FCu;
    Frame frame(game, 0x30u);
    const u32 descriptor = frame.at(0u);
    put(game, frame.at(0x14u), self + 0x12A8u);
    put(game, descriptor, 0xEu);
    put(game, frame.at(0x10u), 4u);
    put(game, descriptor + 4u, 0u);
    put(game, descriptor + 8u, 0u);
    put(game, descriptor + 0xCu, 0u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 callback = word(game, self + 0x14u);
    if (callback != 0u) call_pointer(game, callback, {descriptor, word(game, self + 0x18u)});
    gt_libc_page_heap_heap_unlock(game, lock);
}

// When the byte at self+5 is set, calls 0x08B2F44C(self) and sets the byte at self+6; v0 is 1 on the call path.
GT_FUNCTION(0x08B2FE7Cu, func_08B2FE7C, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 flag = u8_at(game, self + 5u);
    result = flag;
    if (flag != 0u) {
        func_08B2F44C(game, self);
        result = 1u;
        put8(game, self + 6u, 1u);
    }
    return result;
}

} // namespace gt::game
