// Structured rewrites of functions from 088E8920 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088E.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If the mirror (+0x2E4) of a0 exists: when word +0x1C is 1, copies the signed byte +0x3C of the mirror into word
// +0x2B8 of a0 and returns that byte; otherwise (or with no mirror) returns 1.
GT_FUNCTION(0x088E89A4u, sync_index_from_mirror, Void, (Game &game, Ptr<Object_088E7E94> self)) {
    const Ptr<Object_088DB990> mirror = self->attached_vector;
    if (mirror == 0u) {
        return;
    }
    if (self->is_player != 1u) {
        return;
    }
    const s32 value = mirror->index;
    self->mirrored_index = static_cast<u32>(value);
}

} // namespace gt::game
