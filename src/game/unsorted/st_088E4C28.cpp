// Structured rewrites of functions from 088E4C28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088E.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Clears bytes +0x12 and +0x2B7 of a0 and sets word +8 to 9; when +0x1C is null and the object at +0x2E4 exists,
// clears its byte +3 and sets its word +0x38 to 9.
GT_FUNCTION(0x088E82ACu, reset_to_mode_nine, Void, (Game &game, Ptr<Object_088E7E94> self)) {
    const u32 field_1c = self->is_player;
    self->f12 = 0u;
    self->effective_flag = 0u;
    self->mode = 9u;
    if (field_1c != 0u) {
        return;
    }
    const Ptr<Object_088E82AC_mirror> mirror = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
    if (mirror == 0u) {
        return;
    }
    mirror->f3 = 0u;
    const Ptr<Object_088E82AC_mirror> mirror_again = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
    mirror_again->mode = 9u;
}

// Whether the 64-bit stamp (+0x2D4 high, +0x2D0 low) of the object is older than (a3 high, a2 low), for an unmarked
// (+0x2B4), started (+0xC), unpaused (+0x11) object.
GT_FUNCTION(0x088E88C4u, is_stamp_older_than, Word, (Game &game, Ptr<Object_088E7E94> self, u32, u32 low, u32 high)) {
    const u32 marked = self->pending_flag;
    u32 result = marked ^ 1u;
    if (marked == 0u) {
        if (self->linked_object == 0u) {
            result = 1u;
        } else if (self->busy_flag != 0u) {
            result = 0u;
        } else {
            const u32 stamp_high = self->timestamp_high;
            if (signed_of(stamp_high) < signed_of(high)) {
                result = 1u;
            } else if (stamp_high != high) {
                result = 0u;
            } else if (self->timestamp_low < low) {
                result = 1u;
            } else {
                result = 0u;
            }
        }
    }
    return result;
}

} // namespace gt::game
