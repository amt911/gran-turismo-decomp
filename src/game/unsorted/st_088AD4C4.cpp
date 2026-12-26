// Structured rewrites of functions from 088AD4C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Per-frame step of a timer-like state: object[0x24] (self) moves toward table+0x530 by table+0x4F4 when *(object+0x14) is zero,
// the state byte self+0x12 is 1..2 and self+0x96 is non-zero; the timer at self+0x38 counts down and bit 3 of the flags (self+2)
// sets self+0x30 to 1.0. Returns flags & 8.
GT_FUNCTION(0x088BCA94u, func_088BCA94, Word, (Game &game, u32 object)) {
    const u32 cursor = word(game, object + 0x14u);
    const u32 table = word(game, object + 8u);
    const u32 self = word(game, object + 0x24u);
    const float step = float_at(game, table + 0x4F4u);
    u32 flags;
    if (u8_at(game, cursor) != 0u) {
        flags = u16_at(game, self + 2u);
    } else {
        const u32 state = (u8_at(game, self + 0x12u) - 1u) & 0xFFu;
        const bool moving = state < 2u && s8_at(game, self + 0x96u) != 0;
        flags = u16_at(game, self + 2u);
        float level = float_at(game, self + 0x28u);
        if (moving) {
            const float cap = float_at(game, table + 0x530u);
            if (cap < level) {
                const float raised = step + cap;
                if (!(level < raised)) put_float(game, self + 0x28u, raised);
            } else if ((flags & 0x100u) == 0u) {
                const float lowered = cap + step * -2.0f;
                if (!(lowered < level)) put_float(game, self + 0x28u, lowered);
            }
        }
    }
    const s32 timer = s16_at(game, self + 0x38u);
    if (timer > 0) put16(game, self + 0x38u, static_cast<u32>(timer - 1));
    const u32 result = flags & 8u;
    if (result != 0u) put_float(game, self + 0x30u, 1.0f);
    return result;
}

} // namespace gt::game
