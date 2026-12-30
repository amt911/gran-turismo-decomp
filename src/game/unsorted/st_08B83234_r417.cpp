// Structured rewrites of functions from 08B83234 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Releases the object at holder+0x14 (checking it is there with 0x08A5BB7C(0x08C97B80)) by tail-calling its vtable +0x18.
GT_FUNCTION(0x08B853DCu, hAny_release_held_object, Word, (Game &game, Ptr<hAny> self)) {
    const Ptr<Object_08B853DC_object> object = self->held_object;
    u32 target;
    {
        GT_FRAME(0x10u);
        if (object == 0u) gt_core_null_object_check(game);
        target = object->f0->f18;
    }
    return call_pointer(game, target, {object}).v0;
}

} // namespace gt::game
