// Structured rewrites of functions from 08AA2244 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AA.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA2244 {

using namespace gt::game::structured;

} // namespace st_08AA2244
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AA2244;

// argument 1 (container, +0x18/+0x1C) and argument 2 (pointer to an object; argument 0 unused): takes the word at +0x1C
// or, when zero, the object at +0x18 (assert 0x08CB31E0 when null) and its +0xC word as the destination; when *pointer is
// non-null stores its virtual +0x48 halfword there. v0 holds the destination, or the virtual call's result.
GT_FUNCTION(0x08AABDA4u, func_08AABDA4, Void, (Game &game, Ptr<Object_08AABD2C>, Ptr<Object_08AABDA4_1> container, Ptr<Object_08AABDA4_2> pointer)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    Ptr<u16> dest = container->f1C;
    if (dest == 0u) {
        const Ptr<Object_08AABDA4_owner> owner = container->f18;
        if (owner == 0u) gt_core_null_object_check(game);
        dest = owner->fC;
    }
    const u32 object = pointer->f0;
    if (object != 0u) {
        const u32 value = call_virtual(game, object, 0x48u, {object}).v0;
        *dest = value;
    }
}

} // namespace gt::game

