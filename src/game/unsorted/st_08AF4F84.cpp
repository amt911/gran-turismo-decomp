// Structured rewrites of functions from 08AF4F84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x08AF4F34 with (0, 0xFFFF) as its first two arguments.
GT_FUNCTION(0x08AF4F84u, func_08AF4F84, Word, (Game &game)) {
    return func_08AF4F34(game, 0u, 0xFFFFu);
}

// Returns 1 when the word at +0 is the tag "3SXT" or "3SXt" (0x54585333 / 0x74585333), else 0.
GT_FUNCTION(0x08AF6CE8u, func_08AF6CE8, Word, (Game &game, u32 a0)) {
    const u32 tag = word(game, a0);
    return ((tag + 0xABA7ACCDu) == 0u ? 1u : 0u) | ((tag + 0x8BA7ACCDu) == 0u ? 1u : 0u);
}

// Sets up the record at +0: the half at +0xE is 1 when the half at +4 is at least 2, bytes +0x16/+0x17 are 1, the half at +0xC
// and the word at +0x10 are 0, and the half at +0x14 is 1 when the float at the word +8 is negative (NaN gives 0).
// Returns that flag in v0 (the high word of the pair is not part of the result).
GT_FUNCTION(0x08AF6FE0u, func_08AF6FE0, Void, (Game &game, u32 record)) {
    const u32 source = word(game, record + 8u);
    const u32 kind = u16_at(game, record + 4u);
    put16(game, record + 0xEu, kind >= 2u ? 1u : 0u);
    put8(game, record + 0x17u, 1u);
    put16(game, record + 0xCu, 0u);
    put(game, record + 0x10u, 0u);
    put8(game, record + 0x16u, 1u);
    const bool negative = float_at(game, source) < 0.0f;
    const u32 flag = negative ? 1u : 0u;
    put16(game, record + 0x14u, flag);
}

// Returns 0 when the float argument is above the threshold at 0x08CE0A14, 1 when above half of it, 2 when above a quarter, else 3.
GT_FUNCTION(0x08AF826Cu, func_08AF826C, Word, (Game &game, float value)) {
    const float threshold = float_at(game, 0x08CE0A14u);
    if (threshold < value) {
        return 0u;
    }
    const float half = threshold * 0.5f;
    if (half < value) {
        return 1u;
    }
    const float quarter = threshold * 0.25f;
    return quarter < value ? 2u : 3u;
}

// Gives the 12-byte slot base + index*12 a new key and refreshes it (0x08AF6CE0(key)), unless it already has that key.
GT_FUNCTION(0x08AF8858u, func_08AF8858, Word, (Game &game, u32 base, u32 index, u32 key)) {
    const u32 slot = base + index * 12u;
    const u32 current = word(game, slot);
    if (current == key) return current;
    put(game, slot + 4u, 0u);
    put(game, slot, key);
    return func_08AF6CE0(game, key);
}

// Tail call to 0x08AF961C with (1, 0xFFFF) as its first two arguments.
GT_FUNCTION(0x08AF96B4u, func_08AF96B4, Word, (Game &game)) {
    return func_08AF961C(game, 1u, 0xFFFFu);
}

// Calls 0x08B58960 with the floats at +0x20/+0x24 of self, then 0x08B52A08 on self+0x2C; returns 1 when that returns non-zero.
GT_FUNCTION(0x08AFAC20u, func_08AFAC20, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B58960(game, float_at(game, self + 0x20u), float_at(game, self + 0x24u));
    const u32 found = func_08B52A08(game, self + 0x2Cu);
    return found != 0u ? 1u : 0u;
}

// Initialises the object at a0: vtable 0x08CD7798 at +0, zeros at +4..+0x20, 1.0f at +0x24 (f0 = 1.0f).
GT_FUNCTION(0x08AFB324u, func_08AFB324, Word, (Game &game, u32 object)) {
    put(game, object, 0x08CD7798u);
    put_float(game, object + 0x24u, 1.0f);
    for (u32 offset = 4u; offset < 0x24u; offset += 4u) put(game, object + offset, 0u);
    return 0x08CD7798u;
}

} // namespace gt::game
