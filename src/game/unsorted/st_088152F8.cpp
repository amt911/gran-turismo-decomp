// Structured rewrites of functions from 088152F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a holder on the stack from argument 1 (0x0880F0C0), hands arguments 2 and 3 to the object's member at +0xE8
// (0x08813284), then destroys the holder. A null object only runs the class-name check. Argument 0 is unused.
GT_FUNCTION(0x088152F8u, mRaceDisplayFace_beginN, Word, (Game &game, u32, u32 source, u32 first, Ptr<Object_08813284_2> second)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0880F0C0, local_0, 0u);
    const Saved callers(game.rt, game.ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}});
    mRaceDisplayFace_holder_from_2(game, &local_0, source);
    const Ptr<Object_088152F8_object> object = local_0.f0;
    if (object == 0u) gt_core_null_object_check(game);
    set_up_screen_widgets(game, object->screen_widgets, first, second);
    return gt_core_holder_destroy(game, &local_0.f0);
}

} // namespace gt::game
