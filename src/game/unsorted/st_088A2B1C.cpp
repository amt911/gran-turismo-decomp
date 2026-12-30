// Structured rewrites of functions from 088A2B1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = self: resets the record at self[0x24]: +0xA8 = 1.0, +0x34 and +0x24 = float at self[8]+0x520, zero words at
// +0x28/+0x2C/+0x30, zero bytes at +0x95 and +0x3A. v0 ends as the record pointer.
GT_FUNCTION(0x088BCA5Cu, reset_record_state, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    const Ptr<Object_088BC000_result> table = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    const Ptr<Object_088BB57C> record = self->state;
    const float value = table->wheel_rate;
    record->curve_value = 1.0f;
    record->approach_target = value;
    record->follow_count = 0u;
    record->direction = value;
    record->level = 0.0f;
    record->f2C = 0.0f;
    record->f30 = 0.0f;
    record->f3A = 0u;
}

} // namespace gt::game
