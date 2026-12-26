// Structured rewrites of functions from 0888FE78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Word at +0x10 (big-endian) of 32-byte entry a1 in the table (+0xDC) of the object 0x0888F550 returns for a0.
GT_FUNCTION(0x0888FE78u, func_0888FE78, Word, (Game &game, u32 a0, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 owner = func_0888F550(game, a0);
    const u32 table = __builtin_bswap32(word(game, owner + 0xDCu));
    return __builtin_bswap32(word(game, table + index * 32u + 0x10u));
}

// 1 when id a1 is in the table of the object 0x0888F550 returns (count +0xD8, 32-byte entries at +0xDC, big-endian), else 0.
// Entry number a1 is tried first, then the table is searched from the start.
GT_FUNCTION(0x0888FF7Cu, func_0888FF7C, Word, (Game &game, u32 a0, u32 wanted)) {
    Frame frame(game, 0x10u);
    const u32 owner = func_0888F550(game, a0);
    const s32 count = signed_of(__builtin_bswap32(word(game, owner + 0xD8u)));
    const u32 table = __builtin_bswap32(word(game, owner + 0xDCu));
    if (signed_of(wanted) < count && __builtin_bswap32(word(game, table + wanted * 32u)) == wanted) {
        return 1u;
    }
    for (s32 index = 0; index < count; ++index) {
        if (__builtin_bswap32(word(game, table + static_cast<u32>(index) * 32u)) == wanted) {
            return 1u;
        }
    }
    return 0u;
}

// Calls 0x08893E30 for id a1 with the big-endian value at +0xB4 of the object 0x0888F550 returns for a0.
GT_FUNCTION(0x08890418u, func_08890418, Void, (Game &game, u32 a0, u32 id)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        const u32 owner = func_0888F550(game, a0);
        value = __builtin_bswap32(word(game, owner + 0xB4u));
    }
    func_08893E30(game, id, value);
}

// Calls 0x08894264 for id a1 with the big-endian value at +0xAC of the object 0x0888F550 returns for a0.
GT_FUNCTION(0x08890448u, func_08890448, Void, (Game &game, u32 a0, u32 id)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        const u32 owner = func_0888F550(game, a0);
        value = __builtin_bswap32(word(game, owner + 0xACu));
    }
    func_08894264(game, id, value);
}

// Runs 0x08891424 and then 0x0889144C on the object a0.
GT_FUNCTION(0x08891460u, func_08891460, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08891424(game, object);
    }
    func_0889144C(game, object);
}

// a0 points to an object pointer: runs 0x08891460 on the object's +0x14 part, then 0x088DA7E8 on its word at +0x8C.
GT_FUNCTION(0x08891574u, func_08891574, Word, (Game &game, u32 holder)) {
    u32 field_8C;
    {
        Frame frame(game, 0x10u);
        func_08891460(game, word(game, holder) + 0x14u);
        const u32 object = word(game, holder);
        field_8C = word(game, object + 0x8Cu);
    }
    return func_088DA7E8(game, field_8C);
}

// Copies a2 bytes from a1 into the buffer of a0 (pointer +0, size +4) when they fit and 0x08891124 accepts them, then calls
// 0x0888F53C on it. Returns 1 when stored, else 0.
GT_FUNCTION(0x08891710u, func_08891710, Word, (Game &game, u32 self, u32 source, u32 count)) {
    Frame frame(game, 0x10u);
    if (word(game, self + 4u) < count || func_08891124(game, source) == 0u) {
        return 0u;
    }
    const u32 buffer = word(game, self);
    put(game, self + 4u, count);
    gt_libc_memcpy(game, buffer, source, count);
    const u32 size = word(game, self + 4u);
    func_0888F53C(game, self + 8u, word(game, self), size);
    return 1u;
}

// a0 = self. When the owner (+4) has a list at +0x628 and the value 0x088CEF70 gives for it reaches the limit of the current
// slot (+0x74), the two slot indices (+0x70, +0x74) swap and 0x088DF160 fills the other slot (+0x5C, +0x50). Returns 0.
GT_FUNCTION(0x088918F8u, func_088918F8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 list = word(game, word(game, self + 4u) + 0x628u);
    if (list != 0u) {
        const u32 value = func_088CEF70(game, list);
        const u32 index = word(game, self + 0x74u);
        if (signed_of(value) >= s32_at(game, self + index * 4u + 0x5Cu)) {
            const u32 previous = word(game, self + 0x70u);
            const u32 field_18 = word(game, self + 0x18u);
            const u32 owner = word(game, self + 4u);
            const u32 slot = self + previous * 4u;
            put(game, self + 0x70u, index);
            put(game, self + 0x74u, previous);
            put(game, slot + 0x5Cu, value);
            const u32 handle = func_088DF160(game, owner, field_18);
            put(game, slot + 0x50u, handle);
        }
    }
}

// a0 = self, a1 = buffer (may be 0), a2 = its size. Splits the buffer into three parts of a third of the size rounded down to
// 16 (pointers +0x2C, sizes +0x38), calls 0x0888F53C on each, then resets the state and calls 0x08891460. Returns 0.
GT_FUNCTION(0x08891A74u, func_08891A74, Word, (Game &game, u32 self, u32 buffer, u32 a2)) {
    Frame frame(game, 0x20u);
    if (buffer != 0u) {
        const u32 part = (a2 / 3u) & ~0xFu;
        put(game, self + 0x2Cu, buffer);
        const u32 second = buffer + part;
        put(game, self + 0x34u, part + second);
        put(game, self + 0x40u, part);
        put(game, self + 0x3Cu, part);
        put(game, self + 0x38u, part);
        put(game, self + 0x30u, second);
        for (u32 i = 0u; i < 3u; ++i) {
            const u32 target = word(game, self + 0x44u + i * 4u);
            const u32 start = word(game, self + 0x2Cu + i * 4u);
            const u32 size = word(game, self + 0x38u + i * 4u);
            func_0888F53C(game, target, start, size);
        }
    }
    put(game, self + 0x74u, 1u);
    put(game, self + 0x70u, 0u);
    put8(game, self + 0x6Bu, 0u);
    put8(game, self + 0x6Cu, 0u);
    func_08891460(game, self);
    return 0u;  // left by the delay loop that follows the call
}

// a0 = self. Gets a handle from 0x088DF160 (0x481907FF = none) and, if the info of 0x088DA788 is free (+0x199) and the handle
// is not above the current slot's (+0x50), swaps slots and registers it (0x08891488). Returns 1 once registered, else 0.
GT_FUNCTION(0x08891C5Cu, func_08891C5C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 handle = func_088DF160(game, word(game, self + 4u), word(game, self + 0x18u));
    if (handle == 0x481907FFu) {
        return;
    }
    const u32 field_18 = word(game, self + 0x18u);
    const u32 info = func_088DA788(game, word(game, self + 4u), field_18);
    if (u8_at(game, info + 0x199u) != 0u) {
        return;
    }
    const u32 index = word(game, self + 0x74u);
    if (word(game, self + index * 4u + 0x50u) < handle) {
        return;
    }
    const u32 pending = word(game, self + 0x70u);
    put(game, self + 0x70u, index);
    put(game, self + 0x74u, pending);
    put(game, self + pending * 4u + 0x50u, handle);
    if (func_08891488(game, self) != 0u && word(game, self + 0x58u) >= handle) {
        func_0889144C(game, self);
    }
}

// a0 = self, a1 = a byte flag. If the byte at +0xA0 and the word at +0 are set: clears the byte, runs 0x08891D60 on +0x14 and the
// virtual +0x20 of the object at +0x94, then 0x08890E8C(self + 8, word +0x8C, flag).
GT_FUNCTION(0x08891E78u, func_08891E78, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    u32 field_8C;
    {
        Frame frame(game, 0x10u);
        if (u8_at(game, self + 0xA0u) == 0u || word(game, self) == 0u) {
            return;
        }
        put8(game, self + 0xA0u, 0u);
        func_08891D60(game, self + 0x14u, 0u);
        const u32 object = word(game, self + 0x94u);
        call_virtual(game, object, 0x20u, {object});
        field_8C = word(game, self + 0x8Cu);
    }
    func_08890E8C(game, self + 8u, field_8C, flag);
}

} // namespace gt::game
