// Structured rewrites of functions from 088E4C28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E4C28 {

using namespace gt::game::structured;

// Clears bytes +0x12 and +0x2B7 of a0 and sets word +8 to 9; when +0x1C is null and the object at +0x2E4 exists,
// clears its byte +3 and sets its word +0x38 to 9.
void func_088E82AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 field_1c = word(rt, self + 0x1Cu);
    put8(rt, self + 0x12u, 0u);
    put8(rt, self + 0x2B7u, 0u);
    put(rt, self + 8u, 9u);
    if (field_1c != 0u) {
        give(ctx, field_1c);
        return;
    }
    const u32 mirror = word(rt, self + 0x2E4u);
    if (mirror == 0u) {
        give(ctx, 0u);
        return;
    }
    put8(rt, mirror + 3u, 0u);
    const u32 mirror_again = word(rt, self + 0x2E4u);
    put(rt, mirror_again + 0x38u, 9u);
    give(ctx, mirror_again);
}

// Whether the 64-bit stamp (+0x2D4 high, +0x2D0 low) of the object is older than (a3 high, a2 low), for an unmarked
// (+0x2B4), started (+0xC), unpaused (+0x11) object.
void func_088E88C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 low = argument(ctx, 2);
    const u32 high = argument(ctx, 3);
    const u32 marked = u8_at(rt, self + 0x2B4u);
    u32 result = marked ^ 1u;
    if (marked == 0u) {
        if (word(rt, self + 0xCu) == 0u) {
            result = 1u;
        } else if (u8_at(rt, self + 0x11u) != 0u) {
            result = 0u;
        } else {
            const u32 stamp_high = word(rt, self + 0x2D4u);
            if (signed_of(stamp_high) < signed_of(high)) {
                result = 1u;
            } else if (stamp_high != high) {
                result = 0u;
            } else if (word(rt, self + 0x2D0u) < low) {
                result = 1u;
            } else {
                result = 0u;
            }
        }
    }
    give(ctx, result);
}

} // namespace st_088E4C28
} // namespace gt::game

GT_DECOMP(0x088E82ACu, gt::game::st_088E4C28::func_088E82AC, gt::ReturnKind::Word);
GT_DECOMP(0x088E88C4u, gt::game::st_088E4C28::func_088E88C4, gt::ReturnKind::Word);
