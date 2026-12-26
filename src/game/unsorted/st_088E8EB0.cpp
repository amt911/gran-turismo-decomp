// Structured rewrites of functions from 088E8EB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Update the object (this, a, b, c, d): when shown (+0x2B4) with an object (+0xC) it remembers that in +0x2B5; with b
// set and the object enabled (+0x10) it calls the object's virtual +0x30(0), its virtual +0xD8 when 0x088E85E8 holds,
// then 0x088E8DE0(this, a, b, c, d); in display mode 1 the flags +0x17 / +0x16 follow the display's +0x35 / +0x34 (the
// object's virtuals +0x5C / +0x60, +0x68 / +0x6C when they change); finally 0x088E8D1C and +0x2B5 = +0x2B4.
GT_FUNCTION(0x088E8EB0u, func_088E8EB0, Void, (Game &game, u32 self, u32 a, u32 b, u32 c, u32 d)) {
    Frame frame(game, 0x20u);
    u32 live = u8_at(game, self + 0x2B4u) != 0u ? 1u : 0u;
    if (live != 0u && word(game, self + 0xCu) == 0u) live = 0u;
    put8(game, self + 0x2B5u, live);
    if (live == 0u) return;
    if (b == 0u) return;
    const u32 object = word(game, self + 0xCu);
    if (object == 0u || u8_at(game, self + 0x10u) == 0u) return;
    call_virtual(game, object, 0x30u, {object, 0u});
    if (func_088E85E8(game, self) != 0u) {
        const u32 again = word(game, self + 0xCu);
        call_virtual(game, again, 0xD8u, {again});
    }
    func_088E8DE0(game, self, a, b, c, d);
    u32 display = word(game, self + 0x2E4u);
    if (display != 0u && word(game, self + 0x1Cu) == 1u) {
        const s32 wanted = s8_at(game, display + 0x35u);
        if (signed_of(u8_at(game, self + 0x17u)) != wanted) {
            const bool on = wanted != 0;
            put8(game, self + 0x17u, on ? 1u : 0u);
            const u32 target = word(game, self + 0xCu);
            call_virtual(game, target, on ? 0x5Cu : 0x60u, {target});
            display = word(game, self + 0x2E4u);
        }
        const s32 wanted_second = s8_at(game, display + 0x34u);
        if (signed_of(u8_at(game, self + 0x16u)) != wanted_second) {
            const bool on = wanted_second != 0;
            put8(game, self + 0x16u, on ? 1u : 0u);
            const u32 target = word(game, self + 0xCu);
            call_virtual(game, target, on ? 0x68u : 0x6Cu, {target});
        }
    }
    func_088E8D1C(game, self);
    put8(game, self + 0x2B5u, u8_at(game, self + 0x2B4u));
}

// Forward to the listener at owner+0x134: (sender, index, index) to its virtual +0x88 when index is -1, its virtual
// +0x84 otherwise; v0 is -1 when owner or its listener is null, else the listener's vtable.
GT_FUNCTION(0x088E97B0u, func_088E97B0, Void, (Game &game, u32 sender, u32 index, u32 owner)) {
    if (owner == 0u) return;
    const u32 listener = word(game, owner + 0x134u);
    if (listener == 0u) {
        return;
    }
    const u32 table = word(game, listener);
    const u32 slot = index == 0xFFFFFFFFu ? 0x88u : 0x84u;
    call_address(game, word(game, table + slot), {listener, sender, index, index});
}

// Collect the keys: for each index below 0x088D9F80(self), the record at self+0xC0 of the halfword key at
// self+0x138[index] is kept when its +0xC is set, its +4 is 1, 0x088E85E8(record) holds and its bytes +0x55 and +0x56
// are clear; the key goes to the next halfword of self+0x13C and 0x088E8518(record, 0) runs. When any were kept,
// tail-call the listener's (self+0x134) virtual +0x6C with (listener, self+4, keys, count, 1, 1).
GT_FUNCTION(0x088EA900u, func_088EA900, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    u32 collected = 0u;
    for (u32 index = 0u;; ++index) {
        if (signed_of(index) >= signed_of(func_088D9F80(game, self))) break;
        const u32 key = u16_at(game, word(game, self + 0x138u) + index * 2u);
        const u32 record = word(game, self + 0xC0u) + key * 0x2F8u;
        if (word(game, record + 0xCu) == 0u || word(game, record + 4u) != 1u) continue;
        if (func_088E85E8(game, record) == 0u) continue;
        if (u8_at(game, record + 0x55u) != 0u || u8_at(game, record + 0x56u) != 0u) continue;
        put16(game, word(game, self + 0x13Cu) + collected * 2u, key);
        ++collected;
        func_088E8518(game, record, 0u);
    }
    if (collected == 0u) {
        return;
    }
    const u32 object = word(game, self + 0x134u);
    const u32 table = word(game, object);
    frame.close();
    call_address(game, word(game, table + 0x6Cu), {object, self + 4u, word(game, self + 0x13Cu), collected, 1u, 1u});
}

// Initialize the object (a0): 0x088EAFA8(self, 0), vtable 0x08CC3800 at +0, then the new object from 0x08B0979C handed
// to 0x08B0A458(created, 5), whose result goes to +0x538.
GT_FUNCTION(0x088EAA34u, func_088EAA34, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_088EAFA8(game, self, 0u);
    put(game, self, 0x08CC3800u);
    const u32 created = func_08B0979C(game);
    put(game, self + 0x538u, (result = func_08B0A458(game, created, 5u)));
    return result;
}

// Run the object's (a0) virtual +0x34: a zero answer clears +0x574, +0x560, +0x564, +0x568 and +0x570; a nonzero
// answer leaves them, but a zero word at +0x530 becomes 3. Answers 1.
GT_FUNCTION(0x088EAB20u, func_088EAB20, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 answer = call_virtual(game, self, 0x34u, {self}).v0;
    if (answer == 0u) {
        put(game, self + 0x574u, 0u);
        put(game, self + 0x560u, 0u);
        put(game, self + 0x564u, 0u);
        put(game, self + 0x568u, 0u);
        put(game, self + 0x570u, 0u);
    } else if (word(game, self + 0x530u) == 0u) {
        put(game, self + 0x530u, 3u);
    }
    return 1u;
}

// Query the member at self+0x538: its virtual +0xA0(self, byte), else its virtual +0x38(self, word(self+0xA8), byte).
// When either answers nonzero, word +0x560 is cleared and the result is 2; otherwise 0.
GT_FUNCTION(0x088EABC8u, func_088EABC8, Word, (Game &game, u32 self, u32 a1)) {
    const u32 byte = a1 & 0xFFu;
    Frame frame(game, 0x10u);
    const u32 member = word(game, self + 0x538u);
    if (call_virtual(game, member, 0xA0u, {member, a1}).v0 != 0u) {
        put(game, self + 0x560u, 0u);
        return 2u;
    }
    const u32 other = word(game, self + 0x538u);
    if (call_virtual(game, other, 0x38u, {other, word(game, self + 0xA8u), byte}).v0 != 0u) {
        put(game, self + 0x560u, 0u);
        return 2u;
    }
    return 0u;
}

// Forward (byte a1) to the member at self+0x538's virtual +0x8C.
GT_FUNCTION(0x088EB1BCu, func_088EB1BC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x538u);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x8Cu);
    return call_pointer(game, target, {object, a1 & 0xFFu}).v0;
}

// Run the component's (self+0x538) virtual +0xBC: answers 1 when that is nonzero, word(self+0x558) is not -1 and
// word(self+0x530) is 6; 0 otherwise.
GT_FUNCTION(0x088EB3B0u, func_088EB3B0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 component = word(game, self + 0x538u);
    if (call_virtual(game, component, 0xBCu, {component}).v0 == 0u) {
        return 0u;
    }
    if (word(game, self + 0x558u) == 0xFFFFFFFFu) {
        return 0u;
    }
    return word(game, self + 0x530u) == 6u ? 1u : 0u;
}

// Forward to the member at self+0x538's virtual +0xE8.
GT_FUNCTION(0x088EB714u, func_088EB714, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x538u);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0xE8u);
    return call_pointer(game, target, {object}).v0;
}

// Read word(self+0x5A8 + 4*index) (self, index): index -1 first asks the component at self+0x538 through its virtual
// +0x90; the result is 0 when the index (given or answered) is -1.
GT_FUNCTION(0x088EB754u, func_088EB754, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x10u);
    if (index == 0xFFFFFFFFu) {
        const u32 component = word(game, self + 0x538u);
        index = call_virtual(game, component, 0x90u, {component}).v0;
    }
    if (index == 0xFFFFFFFFu) {
        return 0u;
    }
    return word(game, self + 0x5A8u + index * 4u);
}

// Run self's virtual +0xA4(self, a1), then the member's (self+0x538) virtual +0x44(self, a1): when that is nonzero,
// word +0x56C is cleared and the answer is 5; otherwise self's virtual +0x10 runs again and the answer is 0.
GT_FUNCTION(0x088EC13Cu, func_088EC13C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    call_virtual(game, self, 0xA4u, {self});
    const u32 member = word(game, self + 0x538u);
    if (call_virtual(game, member, 0x44u, {member}).v0 != 0u) {
        put(game, self + 0x56Cu, 0u);
        return 5u;
    }
    call_virtual(game, self, 0x10u, {self});
    return 0u;
}

// Advance one animation step (object, argument): 0x08B0979C(object, argument) gives the id and 0x08B099A4(id, 1) a
// scale, whose span (scale * 0x3C) is compared with the counter +0x56C. When the component's (object+0x538) virtual
// +0xBC holds, it runs the component's +0xA0, the object's +0xA8 (only when that answered) and its +0xAC, and answers
// 6; when span < counter it runs the object's virtual +0x10 and 0x08B0A998(0x1E), answering 0; otherwise it answers 5.
// The counter is bumped either way.
GT_FUNCTION(0x088EC1A8u, func_088EC1A8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 id = func_08B0979C(game);
    const u32 scale = func_08B099A4(game, id, 1u);
    const u32 span = scale * 0x3Cu;
    const u32 child = word(game, object + 0x538u);
    u32 answer = 0u;
    if (call_virtual(game, child, 0xBCu, {child}).v0 != 0u) {
        const u32 other_child = word(game, object + 0x538u);
        if (call_virtual(game, other_child, 0xA0u, {other_child}).v0 != 0u) {
            call_virtual(game, object, 0xA8u, {object});
        }
        call_virtual(game, object, 0xACu, {object});
        answer = 6u;
    } else if (span < word(game, object + 0x56Cu)) {
        call_virtual(game, object, 0x10u, {object});
        func_08B0A998(game, 0x1Eu);
        answer = 0u;
    } else {
        answer = 5u;
    }
    put(game, object + 0x56Cu, word(game, object + 0x56Cu) + 1u);
    return answer;
}

} // namespace gt::game
