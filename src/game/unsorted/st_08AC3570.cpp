// Structured rewrites of functions from 08AC3570 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Takes the lock at +0x18C of `owner`; when the flag at +0x1B4 is set, calls 0x08AC2CDC(owner) and clears +0x1B5.
// Releases the lock through the tail call.
GT_FUNCTION(0x08AC37C8u, func_08AC37C8, Void, (Game &game, u32 owner)) {
    const u32 lock = owner + 0x18Cu;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (u8_at(game, owner + 0x1B4u) != 0u) {
            func_08AC2CDC(game, owner);
            put8(game, owner + 0x1B5u, 0u);
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Under the lock at self+0x18C: when the byte at +0x1B4 is set, either 0x08AC37C8 refreshes the state or the word at +0
// being negative selects 0x08AC36E0(self, self+0x1B6), whose result is returned; otherwise 1. 0 when +0x1B4 is clear.
GT_FUNCTION(0x08AC381Cu, func_08AC381C, Void, (Game &game, u32 self)) {
    const u32 lock = self + 0x18Cu;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    if (u8_at(game, self + 0x1B4u) != 0u) {
        if (u8_at(game, self + 0x1B5u) != 0u) {
            func_08AC37C8(game, self);
            func_08AC36E0(game, self, self + 0x1B6u);
        } else if (signed_of(word(game, self)) < 0) {
            func_08AC36E0(game, self, self + 0x1B6u);
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Appends to `output` (limit `limit`) the name 0x08AC39B0 reads from this+0x9DC into the stack (under the lock at
// this+0xB68), when it ends with 0x08CB46FC and fits with the text at this+0xC12; returns 1 when it did, 0 otherwise.
GT_FUNCTION(0x08AC3A98u, func_08AC3A98, Word, (Game &game, u32 self, u32 output, s32 limit)) {
    const u32 lock = self + 0xB68u;
    Frame frame(game, 0x120u);
    if (s32_at(game, self + 0xC98u) < 0) {
        if (func_08AC391C(game, self) == 0u) {
            return 0u;
        }
    }
    gt_libc_page_heap_heap_lock(game, lock);
    if (func_08AC39B0(game, self + 0x9DCu, word(game, self + 0xC98u), frame.at(0u), 0x100u) == 0u) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return 0u;
    }
    const u32 length = gt_libc_strlen(game, frame.at(0u));
    u32 result = 0u;
    if (signed_of(length) >= 5) {
        if (static_cast<u32>(func_08B7B8C4(game, frame.at(0u) + length - 4u, 0x08CB46FCu)) == 0u) {
            const u32 text = self + 0xC12u;
            const u32 total = length + gt_libc_strlen(game, text);
            if (signed_of(total) < limit) {
                func_08B7BB6C(game, output, text);
                func_08B7B9AC(game, output, frame.at(0u));
                result = 1u;
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// True when the signed byte `ch` is an ASCII letter or digit.
GT_FUNCTION(0x08AC447Cu, func_08AC447C, Word, (Game &, u32 a0)) {
    const u32 ch = static_cast<u32>(signed_of(a0));
    const bool digit = ((ch - 0x30u) & 0xFFu) < 0xAu;
    const bool letter = ((ch - 0x41u) & 0xFFu) < 0x1Au;
    return letter || digit ? 1u : 0u;
}

// Under the lock at self+8: when the float at +0x25AC is zero the byte at +0x25B2 is cleared; the pending object at
// +0x25B8 is taken and cleared, and after the unlock released through 0x08B1B99C when it was set.
GT_FUNCTION(0x08AC5014u, func_08AC5014, Void, (Game &game, u32 self)) {
    const u32 lock = self + 8u;
    u32 pending = 0u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (float_at(game, self + 0x25ACu) == 0.0f) put8(game, self + 0x25B2u, 0u);
        pending = word(game, self + 0x25B8u);
        put(game, self + 0x25B8u, 0u);
        gt_libc_page_heap_heap_unlock(game, lock);
    }
    if (pending != 0u) func_08B1B99C(game, pending);
}

// Resets `owner`: 0x08AC4ED4(owner), 0x08AC5014(owner), clears the words at +0 and +4, runs 0x08C3CC54(+0x25C0),
// 0x08AC64FC(+0x460) and 0x08B28BE0(+0x30), then tail-calls 0x08B28DC4(+8).
GT_FUNCTION(0x08AC653Cu, func_08AC653C, Void, (Game &game, u32 owner)) {
    {
        Frame frame(game, 0x10u);
        func_08AC4ED4(game, owner, 0.0f);
        func_08AC5014(game, owner);
        put(game, owner, 0u);
        put(game, owner + 4u, 0u);
        func_08C3CC54(game, owner + 0x25C0u);
        func_08AC64FC(game, owner + 0x460u);
        func_08B28BE0(game);
    }
    func_08B28DC4(game, owner + 8u);
}

// Resets the state block at `self`: initialises the sub-objects at +8, +0x30 and +0x460, clears the flags, timers
// and counters, sets the floats at +0x259C and +0x25A4 to 1.0f, builds the table at +0x5C (0x400 entries) and
// clears the pointer pair at +0 and +4.
GT_FUNCTION(0x08AC6658u, func_08AC6658, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B28DCC(game, self + 8u);
    func_08B28D34(game, self + 0x30u);
    func_08AC646C(game, self + 0x460u);
    put8(game, self + 0x25B1u, 0u);
    put8(game, self + 0x25B2u, 0u);
    put_float(game, self + 0x25A4u, 1.0f);
    put8(game, self + 0x25B3u, 0u);
    put_float(game, self + 0x259Cu, 1.0f);
    put(game, self + 0x2598u, 0u);
    put(game, self + 0x25A0u, 0u);
    put(game, self + 0x25A8u, 0u);
    put(game, self + 0x25ACu, 0u);
    put8(game, self + 0x25B0u, 0u);
    put8(game, self + 0x25B4u, 0u);
    put(game, self + 0x25B8u, 0u);
    put(game, self + 0x25BCu, 0u);
    func_08C3CC64(game, self + 0x25C0u, self + 0x6A00u, 2u);
    put(game, self + 0x25E0u, 0xFFFFFFFFu);
    put8(game, self + 0x25DCu, 0u);
    put(game, self + 0x25E4u, 0u);
    gt_libc_memset(game, self + 0x5Cu, 0u, 0x400u);
    put(game, self + 4u, 0u);
    put(game, self, 0u);
}

// Under the lock at self+8: sets the byte at +0x25B2, builds the frame block (0x2000, self, 0x08AC6414, 0) through
// 0x08B2E314(1, 0), feeds 0x08B2E134's answer into 0x08B1B92C(block+8, block, answer, 0) and stores the word at
// +0x25B8; unlocks.
GT_FUNCTION(0x08AC67B0u, func_08AC67B0, Void, (Game &game, u32 self)) {
    const u32 lock = self + 8u;
    Frame frame(game, 0x20u);
    gt_libc_page_heap_heap_lock(game, lock);
    put8(game, self + 0x25B2u, 1u);
    put(game, frame.at(4u), 0x2000u);
    put(game, frame.at(0xCu), self);
    put(game, frame.at(8u), 0x08AC6414u);
    put(game, frame.at(0u), 0u);
    const u32 created = func_08B2E314(game, 1u, 0u);
    const u32 inner = func_08B2E134(game, created);
    const u32 handle = func_08B1B92C(game, frame.at(8u), frame.at(0u), inner, 0u);
    put(game, self + 0x25B8u, handle);
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Releases the handle at +0x2C of `object` when it is valid (>= 0): locks, marks the field -1, calls 0x08C7AB38 on the
// handle and unlocks. Returns 1 either way.
GT_FUNCTION(0x08AC7140u, func_08AC7140, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    if (s32_at(game, object + 0x2Cu) >= 0) {
        gt_libc_page_heap_heap_lock(game, object);
        const u32 handle = word(game, object + 0x2Cu);
        put(game, object + 0x2Cu, 0xFFFFFFFFu);
        call_address(game, 0x08C7AB38u, {handle});
        gt_libc_page_heap_heap_unlock(game, object);
    }
}

} // namespace gt::game
