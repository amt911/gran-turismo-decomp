// Structured rewrites of functions from 08899E28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08899DDC with a0 = 1, a1 = 0xFFFF (v0 still holds 1 when the callee starts).
GT_FUNCTION(0x08899E28u, func_08899E28, Word, (Game &game)) {
    return func_08899DDC(game, 1u, 0xFFFFu);
}

// Reads the float from virtual slot 0x9C of the object at +0xB04 of a1 (called with a1 = 0) and stores it at *a0.
GT_FUNCTION(0x08899FA8u, func_08899FA8, Void, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, a1 + 0xB04u);
    const float value = call_pointer(game, word(game, word(game, object) + 0x9Cu), {object, 0u}).f0;
    put_float(game, out, value);
}

} // namespace gt::game
