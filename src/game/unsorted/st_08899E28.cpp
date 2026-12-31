// Structured rewrites of functions from 08899E28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08899DDC with a0 = 1, a1 = 0xFFFF (v0 still holds 1 when the callee starts).
GT_FUNCTION(0x08899E28u, func_08899E28, Word, (Game &game)) {
    return init_static_floats(game, 1u, 0xFFFFu);
}

// Reads the float from virtual slot 0x9C of the object at +0xB04 of owner (called with owner = 0) and stores it at *a0.
GT_FUNCTION(0x08899FA8u, get_holder_float_i, Void, (Game &game, Ptr<float> out, Ptr<Object_08899FA8_1> owner)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08899FA8_object> object = owner->fB04;
    const float value = call_pointer(game, object->table->f9C, {object, 0u}).f0;
    *out = value;
}

} // namespace gt::game
