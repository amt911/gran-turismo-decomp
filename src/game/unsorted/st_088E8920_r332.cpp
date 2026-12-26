// Structured rewrites of functions from 088E8920 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Whether the object (a0) may act: marked (+0x2B4), state 1 (+4), then either (+0x1C is 1) no mirror (+0x2E4) or one
// with byte +3 set, or (otherwise) byte +0x10 set; finally force (a1) or byte +0x2B7 clear.
GT_FUNCTION(0x088E8920u, func_088E8920, Word, (Game &game, u32 self, u32 a1)) {
    const u32 force = a1 & 0xFFu;
    if (u8_at(game, self + 0x2B4u) == 0u || word(game, self + 4u) != 1u) {
        return 0u;
    }
    if (word(game, self + 0x1Cu) == 1u) {
        const u32 mirror = word(game, self + 0x2E4u);
        if (mirror != 0u && u8_at(game, mirror + 3u) == 0u) {
            return 0u;
        }
    } else if (u8_at(game, self + 0x10u) == 0u) {
        return 0u;
    }
    if (force != 0u || u8_at(game, self + 0x2B7u) == 0u) {
        return 1u;
    }
    return 0u;
}

// Sets the mode (a1) at +8 of `self` (a0); when +0x1C is clear and the record at +0x2E4 exists with self +4 == 1, also
// the record's word at +0x38. Modes 4 and 5 set the byte at +0x2A2.
GT_FUNCTION(0x088E8A44u, func_088E8A44, Void, (Game &game, u32 self, u32 mode)) {
    const bool marks = mode - 4u < 2u;
    if (word(game, self + 0x1Cu) == 0u) {
        const u32 record = word(game, self + 0x2E4u);
        if (record != 0u && word(game, self + 4u) == 1u) put(game, record + 0x38u, mode);
    }
    put(game, self + 8u, mode);
    if (marks) {
        put8(game, self + 0x2A2u, 1u);
    }
}

// If word(self + 0xC) is nonzero, calls its virtual +0x30, then virtual +0x38 returning a float quad copied to the
// stack; calls 0x088D1858(self + 0x30, quad, a1, a2, a3, t0) and 0x088D05BC(self + 0x200, a3, t0).
GT_FUNCTION(0x088E8DE0u, func_088E8DE0, Void, (Game &game, u32 self, u32 arg1, u32 arg2, u32 arg3, u32 arg4)) {
    Frame frame(game, 0x30u);
    const u32 member = word(game, self + 0xCu);
    if (member == 0u) {
        return;
    }
    call_virtual(game, member, 0x30u, {member, 0u});
    const u32 again = word(game, self + 0xCu);
    const u32 quad = call_virtual(game, again, 0x38u, {again}).v0;
    put_float(game, frame.at(0u), float_at(game, quad));
    put_float(game, frame.at(4u), float_at(game, quad + 4u));
    put_float(game, frame.at(8u), float_at(game, quad + 8u));
    put_float(game, frame.at(0xCu), float_at(game, quad + 0xCu));
    func_088D1858(game, self + 0x30u, frame.at(0u), arg1, arg2, arg3, arg4);
    func_088D05BC(game, self + 0x200u, arg3, arg4);
}

// Returns -1 when word(self + 0x548) is -1. Otherwise calls virtual +0x18 with the stack words (0, 1), records the 64-bit
// result at self + 0x4D8 when the flag at +0x4C8 is 0 (setting it to 3), then calls virtual +0xF4 of word(self + 0x538).
GT_FUNCTION(0x088ED4BCu, func_088ED4BC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 state = word(game, self + 0x548u);
    if (state == 0xFFFFFFFFu) {
        return 0xFFFFFFFFu;
    }
    put(game, frame.at(4u), 1u);
    put(game, frame.at(0u), 0u);
    const GuestResult both = call_virtual(game, self, 0x18u, {self, 0u});
    const u32 low = both.v0;
    const u32 high = both.v1;
    const u32 entry = self + 0x4C0u;
    if (word(game, self + 0x4C8u) == 0u) {
        put(game, entry + 0x18u, low);
        put(game, entry + 0x1Cu, high);
        put(game, entry + 4u, 0u);
        put(game, self + 0x4C8u, 3u);
    }
    const u32 object = word(game, self + 0x538u);
    return call_virtual(game, object, 0xF4u, {object, 2u, state, 6u, frame.at(0u), 8u}).v0;
}

// Steps the countdown at self+0x518: when the new count is below 4 (signed), 0x088ECF3C and 0x088ECFB0 get it modulo 4; an
// odd count tail-calls 0x088EDEB4. At zero it runs the pending callbacks and resets the count to 0x3C.
GT_FUNCTION(0x088EE010u, func_088EE010, Word, (Game &game, u32 self)) {
    u32 left = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 counter = word(game, self + 0x518u);
        if (counter == 0u) {
            const u32 mutex = self + 0x1C8u;
            const u32 pending = word(game, self + 0x548u);
            if (pending != 0xFFFFFFFFu && pending == word(game, self + 0x54Cu)) {
                const u32 selector = word(game, self + 0x124u);
                if (selector != 0u) {
                    call_virtual(game, self, 0x64u, {self, word(game, self + 0x120u), selector});
                }
            }
            gt_libc_page_heap_heap_lock(game, mutex);
            if (u8_at(game, self + 0x528u) != 0u) {
                call_virtual(game, self, 0x74u, {self, 0xFFFFFFFFu});
                put8(game, self + 0x528u, 0u);
            }
            if (u8_at(game, self + 0x529u) != 0u) {
                const u32 handler = word(game, self + 0x1F0u);
                if (handler != 0u) {
                    call_pointer(game, handler, {static_cast<u32>(s16_at(game, self + 0x178u)), word(game, self + 0x1F4u)});
                }
                put8(game, self + 0x529u, 0u);
            }
            gt_libc_page_heap_heap_unlock(game, mutex);
            put(game, self + 0x518u, 0x3Cu);
            return 0x3Cu;
        }
        left = counter - 1u;
        put(game, self + 0x518u, left);
        if (signed_of(left) < 4) {
            func_088ECF3C(game, self, static_cast<u32>(signed_of(left) % 4));
            func_088ECFB0(game, self, static_cast<u32>(s32_at(game, self + 0x518u) % 4));
        }
        const u32 odd = word(game, self + 0x518u) & 1u;
        if (odd == 0u) return odd;
    }
    if (signed_of(left) < 4) {
        return func_088EDEB4(game, self);
    } else {
        return func_088EDEB4(game, self);
    }
}

// Appends the 16-bit value a1 to the ring at word(self + 0x11C), under the lock at self + 0xC4, unless the ring is
// closed (byte +0x1A) or the next write index (+0x19, modulo 4) equals the byte +0x18; then tail-calls the unlock.
GT_FUNCTION(0x088EE154u, func_088EE154, Word, (Game &game, u32 self, u32 value)) {
    const u32 lock = self + 0xC4u;
    u32 ring = 0u;
    u32 limit = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 present = word(game, self + 0x11Cu);
        if (present == 0u) {
            return present;
        }
        gt_libc_page_heap_heap_lock(game, lock);
        ring = word(game, self + 0x11Cu);
        const u32 closed = u8_at(game, ring + 0x1Au);
        if (closed != 0u) {
        } else {
            const u32 index = u8_at(game, ring + 0x19u);
            limit = u8_at(game, ring + 0x18u);
            const u32 next = (index + 1u) & 3u;
            if (next != limit) {
                put16(game, ring + index * 2u + 0x10u, value);
                put8(game, ring + 0x19u, next);
            }
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

} // namespace gt::game
