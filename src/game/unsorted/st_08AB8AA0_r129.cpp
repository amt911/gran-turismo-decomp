// Structured rewrites of functions from 08AB8AA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AB.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns the global object at 0x08CFF980 (created via 0x08B62344(0x40E0) and 0x08AD31E0 when null), stored at *out (a0 = out).
GT_FUNCTION(0x08AB8AA0u, func_08AB8AA0, Void, (Game &game, Ptr<Object_08AB8AA0> out)) {
    Frame frame(game, 0x10u);
    Ptr<Object_08AD1528> value = word(game, 0x08CFF980u);
    if (value == 0u) {
        value = static_cast<u32>(func_08B62344(game, 0x40E0u));
        func_08AD31E0(game, value);
        put(game, 0x08CFF980u, value);
    }
    out->f0 = value;
}

} // namespace gt::game
