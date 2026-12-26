// Structured rewrites of functions from 08AD7E28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Writes a float at +8 of entry a1 (self a0 + 4 + 16 * a1): the unsigned +8 word of its record (picked by the entry's s8
// at +5) times 1/4096, and, when the byte at self+0x44 is zero, also times a2 (integer) divided by the record's s16 at +0.
GT_FUNCTION(0x08AD7E28u, func_08AD7E28, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    const u32 entry = self + 0x4u + a1 * 16u;
    const u32 record = word(game, self + 0x24u) + static_cast<u32>(s8_at(game, entry + 5u)) * 16u;
    const u32 raw = word(game, record + 8u);
    const float numerator = static_cast<float>(signed_of(a2));
    float value;
    if (signed_of(raw) < 0) {
        const float halved = static_cast<float>(signed_of((raw >> 1) | (raw & 1u)));
        value = halved + halved;
    } else {
        value = static_cast<float>(signed_of(raw));
    }
    const s32 skip_ratio = s8_at(game, self + 0x44u);
    const float unit = float_of(0x39800000u);
    const float scaled = value * unit;
    if (skip_ratio != 0) {
        put_float(game, entry + 8u, scaled);
        return;
    }
    const float divisor = static_cast<float>(s16_at(game, record));
    const float result = scaled * (numerator / divisor);
    put_float(game, entry + 8u, result);
}

} // namespace gt::game
