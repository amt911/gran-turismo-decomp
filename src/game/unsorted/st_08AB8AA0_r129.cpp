// Structured rewrites of functions from 08AB8AA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CFF.hpp"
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
GT_FUNCTION(0x08AB8AA0u, get_or_create_global_instance, Void, (Game &game, Ptr<Object_08AB8AA0> out)) {
    GT_FRAME(0x10u);
    Ptr<Object_08AD1528> value = g_global_instance;
    if (value == 0u) {
        value = static_cast<u32>(operator_new(game, 0x40E0u));
        initialize_members(game, value);
        g_global_instance = value;
    }
    out->global_instance = value;
}

} // namespace gt::game
