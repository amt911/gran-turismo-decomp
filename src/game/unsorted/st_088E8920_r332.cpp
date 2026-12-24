// Structured rewrites of functions from 088E8920 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E8920_r332 {

using namespace gt::game::structured;

// Whether the object (a0) may act: marked (+0x2B4), state 1 (+4), then either (+0x1C is 1) no mirror (+0x2E4) or one
// with byte +3 set, or (otherwise) byte +0x10 set; finally force (a1) or byte +0x2B7 clear.
void func_088E8920(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 force = argument(ctx, 1) & 0xFFu;
    if (u8_at(rt, self + 0x2B4u) == 0u || word(rt, self + 4u) != 1u) {
        give(ctx, 0u);
        return;
    }
    if (word(rt, self + 0x1Cu) == 1u) {
        const u32 mirror = word(rt, self + 0x2E4u);
        if (mirror != 0u && u8_at(rt, mirror + 3u) == 0u) {
            give(ctx, 0u);
            return;
        }
    } else if (u8_at(rt, self + 0x10u) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (force != 0u || u8_at(rt, self + 0x2B7u) == 0u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 0u);
}

// Sets the mode (a1) at +8 of `self` (a0); when +0x1C is clear and the record at +0x2E4 exists with self +4 == 1, also
// the record's word at +0x38. Modes 4 and 5 set the byte at +0x2A2.
void func_088E8A44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const bool marks = mode - 4u < 2u;
    u32 result = mode - 4u;
    if (word(rt, self + 0x1Cu) == 0u) {
        const u32 record = word(rt, self + 0x2E4u);
        result = 1u;
        if (record != 0u && word(rt, self + 4u) == 1u) put(rt, record + 0x38u, mode);
    }
    put(rt, self + 8u, mode);
    if (marks) {
        result = 1u;
        put8(rt, self + 0x2A2u, 1u);
    }
    give(ctx, result);
}

// If word(self + 0xC) is nonzero, calls its virtual +0x30, then virtual +0x38 returning a float quad copied to the
// stack; calls 0x088D1858(self + 0x30, quad, a1, a2, a3, t0) and 0x088D05BC(self + 0x200, a3, t0).
void func_088E8DE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 member = word(rt, self + 0xCu);
    if (member == 0u) {
        give(ctx, member);
        return;
    }
    call_virtual(rt, ctx, member, 0x30u, {member, 0u});
    const u32 again = word(rt, self + 0xCu);
    const u32 quad = call_virtual(rt, ctx, again, 0x38u, {again});
    put_float(rt, frame.at(0u), float_at(rt, quad));
    put_float(rt, frame.at(4u), float_at(rt, quad + 4u));
    put_float(rt, frame.at(8u), float_at(rt, quad + 8u));
    put_float(rt, frame.at(0xCu), float_at(rt, quad + 0xCu));
    call(rt, ctx, 0x088D1858u, {self + 0x30u, frame.at(0u), arg1, arg2, arg3, arg4});
    call(rt, ctx, 0x088D05BCu, {self + 0x200u, arg3, arg4});
}

// Returns -1 when word(self + 0x548) is -1. Otherwise calls virtual +0x18 with the stack words (0, 1), records the 64-bit
// result at self + 0x4D8 when the flag at +0x4C8 is 0 (setting it to 3), then calls virtual +0xF4 of word(self + 0x538).
void func_088ED4BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 state = word(rt, self + 0x548u);
    if (state == 0xFFFFFFFFu) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    put(rt, frame.at(4u), 1u);
    put(rt, frame.at(0u), 0u);
    const u32 low = call_virtual(rt, ctx, self, 0x18u, {self, 0u});
    const u32 high = given_high(ctx);
    const u32 entry = self + 0x4C0u;
    if (word(rt, self + 0x4C8u) == 0u) {
        put(rt, entry + 0x18u, low);
        put(rt, entry + 0x1Cu, high);
        put(rt, entry + 4u, 0u);
        put(rt, self + 0x4C8u, 3u);
    }
    const u32 object = word(rt, self + 0x538u);
    call_virtual(rt, ctx, object, 0xF4u, {object, 2u, state, 6u, frame.at(0u), 8u});
}

// Steps the countdown at self+0x518: when the new count is below 4 (signed), 0x088ECF3C and 0x088ECFB0 get it modulo 4; an
// odd count tail-calls 0x088EDEB4. At zero it runs the pending callbacks and resets the count to 0x3C.
void func_088EE010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 left = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 counter = word(rt, self + 0x518u);
        if (counter == 0u) {
            const u32 mutex = self + 0x1C8u;
            const u32 pending = word(rt, self + 0x548u);
            if (pending != 0xFFFFFFFFu && pending == word(rt, self + 0x54Cu)) {
                const u32 selector = word(rt, self + 0x124u);
                if (selector != 0u) {
                    call_virtual(rt, ctx, self, 0x64u, {self, word(rt, self + 0x120u), selector});
                }
            }
            call(rt, ctx, 0x08B344E0u, {mutex});
            if (u8_at(rt, self + 0x528u) != 0u) {
                call_virtual(rt, ctx, self, 0x74u, {self, 0xFFFFFFFFu});
                put8(rt, self + 0x528u, 0u);
            }
            if (u8_at(rt, self + 0x529u) != 0u) {
                const u32 handler = word(rt, self + 0x1F0u);
                if (handler != 0u) {
                    call_pointer(rt, ctx, handler,
                                 {static_cast<u32>(s16_at(rt, self + 0x178u)), word(rt, self + 0x1F4u)});
                }
                put8(rt, self + 0x529u, 0u);
            }
            call(rt, ctx, 0x08B3457Cu, {mutex});
            put(rt, self + 0x518u, 0x3Cu);
            give(ctx, 0x3Cu);
            return;
        }
        left = counter - 1u;
        put(rt, self + 0x518u, left);
        if (signed_of(left) < 4) {
            call(rt, ctx, 0x088ECF3Cu, {self, static_cast<u32>(signed_of(left) % 4)});
            call(rt, ctx, 0x088ECFB0u, {self, static_cast<u32>(s32_at(rt, self + 0x518u) % 4)});
        }
        const u32 odd = word(rt, self + 0x518u) & 1u;
        give(ctx, odd);
        if (odd == 0u) return;
    }
    if (signed_of(left) < 4) {
        tail_call(ctx, 0x088EDEB4u, {self});
    } else {
        tail_call(ctx, 0x088EDEB4u, {self, left});
    }
}

// Appends the 16-bit value a1 to the ring at word(self + 0x11C), under the lock at self + 0xC4, unless the ring is
// closed (byte +0x1A) or the next write index (+0x19, modulo 4) equals the byte +0x18; then tail-calls the unlock.
void func_088EE154(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 lock = self + 0xC4u;
    u32 ring = 0u;
    u32 limit = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 present = word(rt, self + 0x11Cu);
        if (present == 0u) {
            give(ctx, present);
            return;
        }
        call(rt, ctx, guest::heap_lock, {lock});
        ring = word(rt, self + 0x11Cu);
        const u32 closed = u8_at(rt, ring + 0x1Au);
        if (closed != 0u) {
            give(ctx, closed);
        } else {
            const u32 index = u8_at(rt, ring + 0x19u);
            limit = u8_at(rt, ring + 0x18u);
            const u32 next = (index + 1u) & 3u;
            if (next != limit) {
                put16(rt, ring + index * 2u + 0x10u, value);
                put8(rt, ring + 0x19u, next);
            }
            give(ctx, next);
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock, limit, ring});
}

} // namespace st_088E8920_r332
} // namespace gt::game

GT_DECOMP(0x088E8920u, gt::game::st_088E8920_r332::func_088E8920, gt::ReturnKind::Word);
GT_DECOMP(0x088E8A44u, gt::game::st_088E8920_r332::func_088E8A44, gt::ReturnKind::Word);
GT_DECOMP(0x088E8DE0u, gt::game::st_088E8920_r332::func_088E8DE0, gt::ReturnKind::Word);
GT_DECOMP(0x088ED4BCu, gt::game::st_088E8920_r332::func_088ED4BC, gt::ReturnKind::Word);
GT_DECOMP(0x088EE010u, gt::game::st_088E8920_r332::func_088EE010, gt::ReturnKind::Word);
GT_DECOMP(0x088EE154u, gt::game::st_088E8920_r332::func_088EE154, gt::ReturnKind::Word);
