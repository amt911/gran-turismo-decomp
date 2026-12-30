// Structured rewrites of functions from 088AD4C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Per-frame step of a timer-like state: object[0x24] (self) moves toward table+0x530 by table+0x4F4 when *(object+0x14) is zero,
// the state byte self+0x12 is 1..2 and self+0x96 is non-zero; the timer at self+0x38 counts down and bit 3 of the flags (self+2)
// sets self+0x30 to 1.0. Returns flags & 8.
GT_FUNCTION(0x088BCA94u, update_level_and_timer, Word, (Game &game, Ptr<Object_088BBA00_1> object)) {
    const Ptr<Object_088BB4B8_1> cursor = object->settings;
    const Ptr<Object_088BC000_result> table = pointer_cast<Object_088BC000_result>(object->f4.scale_object);
    const Ptr<Object_088BB57C> self = object->state;
    const float step = table->step;
    u32 flags;
    if (cursor->f0 != 0u) {
        flags = self->state_flags;
    } else {
        const u32 state = (self->action - 1u) & 0xFFu;
        const bool moving = state < 2u && self->state_kind != 0;
        flags = self->state_flags;
        float level = self->level;
        if (moving) {
            const float cap = table->cap;
            if (cap < level) {
                const float raised = step + cap;
                if (!(level < raised)) self->level = raised;
            } else if ((flags & 0x100u) == 0u) {
                const float lowered = cap + step * -2.0f;
                if (!(lowered < level)) self->level = lowered;
            }
        }
    }
    const s32 timer = self->timer;
    if (timer > 0) self->timer = static_cast<u32>(timer - 1);
    const u32 result = flags & 8u;
    if (result != 0u) self->f30 = 1.0f;
    return result;
}

} // namespace gt::game
