// Structured rewrites of functions from 0885D5B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Counts how many of the two flag bytes at object+0x40 are exactly 1.
GT_FUNCTION(0x0885D5B0u, func_0885D5B0, Word, (Game &game, u32 object)) {
    u32 set = 0u;
    for (u32 i = 0u; i < 2u; ++i) {
        if (u8_at(game, object + 0x40u + i) == 1u) ++set;
    }
    return set;
}

// For both entries of the object: a flagged entry (byte at +0x40+i) whose word at +0x44+4i is not -1 gets -1 and loses the flag.
// Then the two words at +0x118 become -1.
GT_FUNCTION(0x0885DA18u, func_0885DA18, Void, (Game &game, u32 object)) {
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 flag = object + 0x40u + i;
        const u32 slot = object + 0x44u + 4u * i;
        if (u8_at(game, flag) != 0u && word(game, slot) != 0xFFFFFFFFu) {
            put(game, slot, 0xFFFFFFFFu);
            put8(game, flag, 0u);
        }
    }
    for (u32 i = 0u; i < 2u; ++i) put(game, object + 0x118u + 4u * i, 0xFFFFFFFFu);
}

// Gets the entry for the key pair (a2, a3) among eight 0x18-byte entries at a0+0x3E90: the one holding it, else the one with
// the largest positive s16 at +0xA, else the last one not below the running minimum. Keys it, clears its fields, returns it.
GT_FUNCTION(0x0885DDD8u, func_0885DDD8, Word, (Game &game, u32 a0, u32, u32 key_low, u32 key_high)) {
    const u32 table = a0 + 0x3E90u;
    u32 target = 0u;
    u32 fallback = 0u;
    s32 highest = 0;
    s32 lowest = 0;
    bool reused = false;
    for (u32 offset = 0u; offset != 0xC0u; offset += 0x18u) {
        const u32 entry = table + offset;
        if (word(game, entry) == key_low && word(game, entry + 4u) == key_high) {
            target = entry;
            reused = false;
            break;
        }
        const s32 age = s16_at(game, entry + 0xAu);
        if (highest < age) {
            target = entry;
            highest = age;
            reused = true;
        } else if (age >= lowest) {
            fallback = entry;
            lowest = age;
        }
    }
    if (target == 0u) {
        target = fallback;
        reused = true;
    }
    put(game, target, key_low);
    put(game, target + 4u, key_high);
    put16(game, target + 0xAu, 0u);
    if (reused) {
        put16(game, target + 0x10u, 0u);
        put16(game, target + 0x12u, 0u);
        put(game, target + 0xCu, 0u);
    }
    return target;
}

// Sets the byte at a0+0x3E8C+a1 to 1.
GT_FUNCTION(0x0885DFE4u, func_0885DFE4, Void, (Game &game, u32 a0, u32 a1)) {
    put8(game, a0 + a1 + 0x3E8Cu, 1u);
}

// Forwards its second and third arguments to 0x08891124.
GT_FUNCTION(0x0885E144u, func_0885E144, Word, (Game &game, u32, u32 a1, u32)) {
    Frame frame(game, 0x10u);
    return func_08891124(game, a1);
}

// Tail call of 0x088912CC with the second and third arguments.
GT_FUNCTION(0x0885E164u, func_0885E164, Void, (Game &game, u32, u32 a1, u32)) {
    func_088912CC(game, a1);
}

// Tail call of 0x0885E360 with (1, 0xFFFF).
GT_FUNCTION(0x0885E3E4u, func_0885E3E4, Word, (Game &game)) {
    return func_0885E360(game, 1u, 0xFFFFu);
}

// Tail call of 0x0885E360 with (0, 0xFFFF).
GT_FUNCTION(0x0885E3F0u, func_0885E3F0, Word, (Game &game)) {
    return func_0885E360(game, 0u, 0xFFFFu);
}

// Address of byte 6 of record a1 (0x50 bytes each, from +0x4120 of the block a0 points to), or 0 when its byte +0x17 is 0.
GT_FUNCTION(0x0885E524u, func_0885E524, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 record = word(game, a0) + a1 * 0x50u + 0x4120u;
    return u8_at(game, record + 0x17u) != 0u ? record + 6u : 0u;
}

// Address of record a1 (0x50 bytes each, from +0x4120 of the block a0 points to), or 0 when its byte +0x17 is 0.
GT_FUNCTION(0x0885E54Cu, func_0885E54C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 record = word(game, a0) + a1 * 0x50u + 0x4120u;
    return u8_at(game, record + 0x17u) != 0u ? record : 0u;
}

// The word at +0x24 of record a1 (0x50 bytes each, from +0x4120 of the block a0 points to).
GT_FUNCTION(0x0885E5A0u, func_0885E5A0, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 record = word(game, a0) + a1 * 0x50u + 0x4120u;
    return word(game, record + 0x24u);
}

// Tail call of 0x08917848 on the member at +0x5CC of the block a0 points to, with 0.
GT_FUNCTION(0x0885E6D0u, func_0885E6D0, Word, (Game &game, u32 a0)) {
    return func_08917848(game, word(game, a0) + 0x5CCu, 0u);
}

} // namespace gt::game
