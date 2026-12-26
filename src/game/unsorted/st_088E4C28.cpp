// Structured rewrites of functions from 088E4C28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088E.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Clears bytes +0x12 and +0x2B7 of a0 and sets word +8 to 9; when +0x1C is null and the object at +0x2E4 exists,
// clears its byte +3 and sets its word +0x38 to 9.
GT_FUNCTION(0x088E82ACu, func_088E82AC, Void, (Game &game, u32 self)) {
    const u32 field_1c = word(game, self + 0x1Cu);
    put8(game, self + 0x12u, 0u);
    put8(game, self + 0x2B7u, 0u);
    put(game, self + 8u, 9u);
    if (field_1c != 0u) {
        return;
    }
    const u32 mirror = word(game, self + 0x2E4u);
    if (mirror == 0u) {
        return;
    }
    put8(game, mirror + 3u, 0u);
    const u32 mirror_again = word(game, self + 0x2E4u);
    put(game, mirror_again + 0x38u, 9u);
}

// Whether the 64-bit stamp (+0x2D4 high, +0x2D0 low) of the object is older than (a3 high, a2 low), for an unmarked
// (+0x2B4), started (+0xC), unpaused (+0x11) object.
GT_FUNCTION(0x088E88C4u, func_088E88C4, Word, (Game &game, u32 self, u32, u32 low, u32 high)) {
    const u32 marked = u8_at(game, self + 0x2B4u);
    u32 result = marked ^ 1u;
    if (marked == 0u) {
        if (word(game, self + 0xCu) == 0u) {
            result = 1u;
        } else if (u8_at(game, self + 0x11u) != 0u) {
            result = 0u;
        } else {
            const u32 stamp_high = word(game, self + 0x2D4u);
            if (signed_of(stamp_high) < signed_of(high)) {
                result = 1u;
            } else if (stamp_high != high) {
                result = 0u;
            } else if (word(game, self + 0x2D0u) < low) {
                result = 1u;
            } else {
                result = 0u;
            }
        }
    }
    return result;
}

} // namespace gt::game
