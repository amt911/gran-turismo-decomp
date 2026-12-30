// Structured rewrites of functions from 0890F838 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x0890F664(self, object, holder, holder), then 0x08AB8774(object, 0), then tail-calls 0x08AB8768(object) with f12 = 30.0f.
// object is a1; self and holder are the caller's arguments.
GT_FUNCTION(0x0890F838u, refresh_entries_from_holder_2, Word, (Game &game, Ptr<Object_0890F664> self, Ptr<Object_0890F664_1> object, u32, u32 holder)) {
    {
        GT_FRAME(0x10u);
        refresh_entries_from_holder(game, self, object, holder);
        func_08AB8774(game);
    }
    return func_08AB8768(game, object, 30.0f);
}

} // namespace gt::game
