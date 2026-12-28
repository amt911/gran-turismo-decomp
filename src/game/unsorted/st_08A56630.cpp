// Structured rewrites of functions from 08A56630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A5.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (out, holder, value): asks holder's handler (holder+0x14) through vtable slot +0x140 with (out, handler, holder, value) and returns out.
GT_FUNCTION(0x08A56630u, func_08A56630, Void, (Game &game, Ptr<Object_08A54104_1> out, Ptr<Object_08A56630_1> holder, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 handler = holder->f14;
    if (handler == 0u) gt_core_null_object_check(game);
    call_virtual(game, handler, 0x140u, {out, handler, holder, value});
}

} // namespace gt::game
