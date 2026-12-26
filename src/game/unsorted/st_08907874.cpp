// Structured rewrites of functions from 08907874 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Adds the delta (a1) to the pointer and count fields of the object (a0) at +0x34..+0x58, +0x64, +0x68 and +0x70, and
// adds the delta to the word at +0x6C (which becomes the new delta). v0 / v1 end at the new +0x70 / +0x34 values.
GT_FUNCTION(0x08908098u, func_08908098, Void, (Game &game, u32 self, u32 delta)) {
    const u32 fields[] = {0x34u, 0x38u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x4Cu, 0x50u, 0x54u, 0x58u, 0x64u, 0x68u, 0x70u};
    u32 updated[13];
    for (u32 i = 0; i < 13u; ++i) updated[i] = word(game, self + fields[i]) + delta;
    const u32 next = delta + word(game, self + 0x6Cu);
    for (u32 i = 0; i < 13u; ++i) put(game, self + fields[i], updated[i]);
    put(game, self + 0x6Cu, next);
}

// Smallest squared distance from the point a1 (three floats) to the `count` points of 12 bytes each (count = halfword +2
// of a0, points pointer at a0+0xC). f0 and f6 = that distance, the largest float when there are none; v0 = the pointer
// past the last point.
GT_FUNCTION(0x08908DD0u, func_08908DD0, Float, (Game &game, u32 a0, u32 point)) {
    const u32 count = u16_at(game, a0 + 2u);
    const u32 points = word(game, a0 + 0xCu);
    float best = float_of(0x7F7FFFFFu);
    u32 cursor = points;
    if (static_cast<s32>(count) > 0) {
        const float x = float_at(game, point);
        const float y = float_at(game, point + 4u);
        const float z = float_at(game, point + 8u);
        u32 index = 0u;
        do {
            const float dx = x - float_at(game, cursor);
            const float dy = y - float_at(game, cursor + 4u);
            const float dz = z - float_at(game, cursor + 8u);
            const float distance = dx * dx + dy * dy + dz * dz;
            ++index;
            if (distance < best) best = distance;
            cursor += 0xCu;
        } while (index != count);
    }
    return best;
}

// Resets the record at a0: unless its key (word at a0) already equals a1, stores key = a1, zeroes +0x10 and puts the
// largest float (0x7F7FFFFF) at +4, +8 and +0xC. f0 = that float on every path; v0 = the old key.
GT_FUNCTION(0x089099B8u, func_089099B8, Word, (Game &game, u32 self, u32 a1)) {
    const u32 key = word(game, self);
    const float largest = float_of(0x7F7FFFFFu);
    if (key == a1) return key;
    put_float(game, self + 4u, largest);
    put(game, self, a1);
    put(game, self + 0x10u, 0u);
    put_float(game, self + 0xCu, largest);
    put_float(game, self + 8u, largest);
    return key;
}

// Looks up index a1 in the table at word(a0+0x10) (halfword count at +0, halfword entries from +2); returns the entry
// (0 when the table is null or the index is not below the count).
GT_FUNCTION(0x089099FCu, func_089099FC, Word, (Game &game, u32 a0, u32 index)) {
    const u32 table = word(game, a0 + 0x10u);
    u32 entry = 0u;
    if (table != 0u && index < u16_at(game, table)) entry = u16_at(game, table + index * 2u + 2u);
    return entry;
}

// Whether bit `bit` (a1) of the word at *a0 is set.
GT_FUNCTION(0x0890B014u, func_0890B014, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 mask = 1u << (a1 & 31u);
    const u32 word_address = word(game, a0);
    return (word(game, word_address) & mask) != 0u ? 1u : 0u;
}

// Sets (a2 low byte nonzero) or clears bit `bit` (a1) of the word at *a0; returns the new word in v0.
GT_FUNCTION(0x0890B030u, func_0890B030, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 mask = 1u << (a1 & 31u);
    const bool on = (a2 & 0xFFu) != 0u;
    const u32 target = word(game, a0);
    const u32 current = word(game, target);
    const u32 value = on ? current | mask : current & ~mask;
    put(game, target, value);
}

// Calls 0x0890B19C with 1 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x0890B20Cu, func_0890B20C, Void, (Game &game)) {
    func_0890B19C(game, 1u, 0xFFFFu);
}

} // namespace gt::game
