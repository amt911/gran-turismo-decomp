// Structured rewrites of functions from 08893DD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies the 0x24 bytes at src to the block word(object) points at (unaligned if either is), then returns src plus
// 0x08894020(word(dst+0x18), word(dst+0x1C), src+0x20, dst+0x20). object holds the destination block pointer.
GT_FUNCTION(0x08894264u, func_08894264, Void, (Game &game, u32 object, u32 src)) {
    Frame frame(game, 0x10u);
    const u32 dst = word(game, object);
    if (((src | dst) & 3u) != 0u) {
        for (u32 offset = 0u; offset < 0x20u; offset += 16u) {
            const u32 w0 = unaligned_word(game, src + offset);
            const u32 w1 = unaligned_word(game, src + offset + 4u);
            const u32 w2 = unaligned_word(game, src + offset + 8u);
            const u32 w3 = unaligned_word(game, src + offset + 12u);
            put(game, dst + offset, w0);
            put(game, dst + offset + 4u, w1);
            put(game, dst + offset + 8u, w2);
            put(game, dst + offset + 12u, w3);
        }
        put(game, dst + 0x20u, unaligned_word(game, src + 0x20u));
    } else {
        for (u32 offset = 0u; offset < 0x20u; offset += 16u) {
            const u32 w0 = word(game, src + offset);
            const u32 w1 = word(game, src + offset + 4u);
            const u32 w2 = word(game, src + offset + 8u);
            const u32 w3 = word(game, src + offset + 12u);
            put(game, dst + offset, w0);
            put(game, dst + offset + 4u, w1);
            put(game, dst + offset + 8u, w2);
            put(game, dst + offset + 12u, w3);
        }
        put(game, dst + 0x20u, word(game, src + 0x20u));
    }
    func_08894020(game);
}

// Initialises the object's stream state: +0xC = 0x20, +0x8 = 0, +0x14 = byte-swapped word 0x14 from 0x08894B60(*object), resets
// the sub-objects at +0x1C and +0x3C via 0x0892B440, and clears +0x40 of the +0x1C one, +0x18 and +0x24.
GT_FUNCTION(0x08894E24u, func_08894E24, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    put(game, object + 0xCu, 0x20u);
    put(game, object + 0x8u, 0u);
    const u32 first = func_08894B60(game, word(game, object));
    const u32 raw = word(game, first + 0x14u);
    const u32 swapped = (raw >> 24) | ((raw >> 8) & 0xFF00u) | ((raw << 8) & 0xFF0000u) | (raw << 24);
    put(game, object + 0x14u, swapped);
    const u32 sub = word(game, object + 0x1Cu);
    func_0892B440(game, sub);
    func_0892B440(game, sub + 0x20u);
    put(game, sub + 0x40u, 0u);
    put8(game, object + 0x18u, 0u);
    put(game, object + 0x24u, 0u);
}

// Reads the next 32-byte record of the object's stream into dst; returns 1 on success, 0 when the stream is ended (+0x18)
// or exhausted (then 0x08894E10 runs on the object). object is the stream, dst the destination buffer.
GT_FUNCTION(0x088950E0u, func_088950E0, Word, (Game &game, u32 object, u32 dst)) {
    Frame frame(game, 0x10u);
    u32 copied = 0u;
    if (u8_at(game, object + 0x18u) == 0u) {
        const u32 owner = word(game, object);
        const u32 answer = func_08894B60(game, owner);
        const u32 raw = word(game, answer + 0xCu);
        const u32 limit = (raw >> 24) | ((raw >> 8) & 0xFF00u) | ((raw << 8) & 0xFF0000u) | (raw << 24);
        const s32 count = s32_at(game, object + 8u);
        if (count < signed_of(limit)) {
            const u32 src = word(game, object + 0xCu) + owner;
            u8 bytes[32];
            for (u32 i = 0u; i < 32u; ++i) bytes[i] = static_cast<u8>(u8_at(game, src + i));
            for (u32 i = 0u; i < 32u; ++i) put8(game, dst + i, bytes[i]);
            const u32 offset = word(game, object + 0xCu);
            const u32 next_count = word(game, object + 8u);
            put(game, object + 8u, next_count + 1u);
            put(game, object + 0xCu, offset + 0x20u);
            copied = 1u;
        } else {
            func_08894E10(game, object);
            copied = 0u;
        }
    }
    return copied;
}

// Returns 1 when the object has a 0x6C field, its virtual +0x24 returns non-zero, and the 32 bytes of 0x0892BB10(field)
// pass 0x0892B538 and 0x0892B4B0 on object+0x100 with both signed halfwords +8 and +0xA of the buffer <= 0; else 0.
GT_FUNCTION(0x08896228u, func_08896228, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    u32 result = 0u;
    if (word(game, self + 0x6Cu) != 0u) {
        const u32 answer = call_virtual(game, self, 0x24u, {self}).v0;
        if (answer != 0u) {
            const u32 source = func_0892BB10(game, word(game, self + 0x6Cu));
            const u32 buffer = frame.at(0u);
            if ((source & 3u) != 0u) {
                for (u32 offset = 0u; offset < 0x20u; offset += 8u) {
                    const u32 h0 = u16_at(game, source + offset);
                    const u32 h1 = u16_at(game, source + offset + 2u);
                    const u32 h2 = u16_at(game, source + offset + 4u);
                    const u32 h3 = u16_at(game, source + offset + 6u);
                    put16(game, buffer + offset, h0);
                    put16(game, buffer + offset + 2u, h1);
                    put16(game, buffer + offset + 4u, h2);
                    put16(game, buffer + offset + 6u, h3);
                }
            } else {
                for (u32 offset = 0u; offset < 0x20u; offset += 16u) {
                    const u32 w0 = word(game, source + offset);
                    const u32 w1 = word(game, source + offset + 4u);
                    const u32 w2 = word(game, source + offset + 8u);
                    const u32 w3 = word(game, source + offset + 12u);
                    put(game, buffer + offset, w0);
                    put(game, buffer + offset + 4u, w1);
                    put(game, buffer + offset + 8u, w2);
                    put(game, buffer + offset + 12u, w3);
                }
            }
            const u32 next = self + 0x100u;
            const u32 found = func_0892B538(game, next, buffer);
            if (found != 0u) {
                func_0892B4B0(game, next, buffer);
                if (s16_at(game, buffer + 8u) <= 0 && s16_at(game, buffer + 0xAu) <= 0) result = 1u;
            } else {
                func_0892B4B0(game, next, buffer);
            }
        }
    }
    return result;
}

// Clears the object's +0xF0 byte; if +0xEC is set, tail-calls 0x08894E10(object+0xB4), else calls 0x08894EC4(object+0xB4)
// and tail-calls 0x08894E8C(object+0xB4, word(object+0xF4)).
GT_FUNCTION(0x088963F0u, func_088963F0, Void, (Game &game, u32 object)) {
    const u32 sub = object + 0xB4u;
    if (word(game, object + 0xECu) != 0u) {
        {
            Frame frame(game, 0x10u);
            put8(game, object + 0xF0u, 0u);
        }
        func_08894E10(game, sub);
        return;
    }
    u32 arg1 = 0u;
    {
        Frame frame(game, 0x10u);
        put8(game, object + 0xF0u, 0u);
        func_08894EC4(game, sub);
        arg1 = word(game, object + 0xF4u);
    }
    func_08894E8C(game, sub, arg1);
}

// Delivers the object's pending events through notify(user, kind, object, a, b, &value): kind 0 for the +0xB0 value (then
// cleared) unless suspended (+0xA9 set, counts +0xAC), kind 1 when state +0xEC is 1 and +0xF1 is set (then cleared).
GT_FUNCTION(0x08896454u, func_08896454, Void, (Game &game, u32 self, u32 a, u32 b, u32 notify, u32 user)) {
    Frame frame(game, 0x30u);
    if (u8_at(game, self + 0xA9u) != 0u) {
        put(game, self + 0xACu, word(game, self + 0xACu) + 1u);
    } else {
        const u32 value = word(game, self + 0xB0u);
        if (value != 0u) {
            put(game, frame.at(0u), value);
            call_address(game, notify, {user, 0u, self, a, b, frame.at(0u)});
            put(game, self + 0xB0u, 0u);
        }
    }
    if (word(game, self + 0xECu) == 1u && u8_at(game, self + 0xF1u) == 1u) {
        put(game, frame.at(4u), 0u);
        call_address(game, notify, {user, 1u, self, a, b, frame.at(4u)});
        put8(game, self + 0xF1u, 0u);
    }
}

// Constructor of the object: base constructor 0x08898EE8, vtable 0x08CC1F60, the a1/a2 words at +0x58/+0x5C, two embedded
// members at +0x70 and +0xB4 built by 0x08895D88, flags cleared; returns 1.
GT_FUNCTION(0x08896970u, func_08896970, Word, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    func_08898EE8(game, self);
    put(game, self, 0x08CC1F60u);
    put(game, self + 0x68u, 0xFFFFFFFFu);
    put(game, self + 0x58u, first);
    put(game, self + 0x5Cu, second);
    put(game, self + 0x60u, 0u);
    put(game, self + 0x6Cu, 0u);
    func_08895D88(game, self + 0x70u);
    put8(game, self + 0xA8u, 0u);
    put8(game, self + 0xA9u, 0u);
    put(game, self + 0xACu, 0u);
    put(game, self + 0xB0u, 0u);
    func_08895D88(game, self + 0xB4u);
    put8(game, self + 0xF8u, 1u);
    put(game, self + 0xFCu, 0u);
    put(game, self + 0xECu, 0u);
    put8(game, self + 0xF0u, 0u);
    put(game, self + 0xF4u, 0u);
    return 1u;
}

// Factory: kind = guest::type(key); if -1 returns 0; else calls table[kind] (table at self+4) with (word(self), key, a, b,
// flag & 0xFF), and when that returns an object calls 0x08897470(object+0x20, key) and returns the object.
GT_FUNCTION(0x08896CD8u, func_08896CD8, Word, (Game &game, u32 self, u32 key, u32 a, u32 b, u32 a4)) {
    const u32 flag = a4 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 kind = CarDriverParameter_type(game, key);
    if (kind == 0xFFFFFFFFu) {
        return 0u;
    }
    const u32 object = call_pointer(game, word(game, self + 4u + kind * 4u), {word(game, self), key, a, b, flag}).v0;
    if (object != 0u) func_08897470(game, object + 0x20u, key);
    return object;
}

// Returns 0 unless self+0x40 (object) and self+0x34 are set; else tail-calls object's virtual +0x34 with (object,
// 0x0894D934(self+0x34), 0x0894CF58(self+0x34, a1)) and f12 passed on.
GT_FUNCTION(0x0889868Cu, func_0889868C, Word, (Game &game, u32 self, u32 second, float value)) {
    if (word(game, self + 0x40u) == 0u || word(game, self + 0x34u) == 0u) {
        return 0u;
    }
    u32 first = 0u;
    u32 last = 0u;
    u32 object = 0u;
    u32 function = 0u;
    {
        Frame frame(game, 0x30u);
        first = func_0894D934(game, word(game, self + 0x34u), second);
        object = word(game, self + 0x40u);
        function = word(game, word(game, object) + 0x34u);
        last = func_0894CF58(game, word(game, self + 0x34u), second);
    }
    return call_address(game, function, {object, first, last}, {value}).v0;
}

} // namespace gt::game
