// Structured rewrites of functions from 08BE95AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Takes the float argument (f12) and the value 0x0896A35C writes to the frame, as value = out * -0.5 + f12, then calls
// 0x0896A9C4 on self (a0) with the frame slot holding value. Arguments: self in a0, a float in f12.
GT_FUNCTION(0x08BE95ACu, func_08BE95AC, Void, (Game &game, u32 self, float input)) {
    Frame frame(game, 0x30u);
    const u32 out = frame.at(0u);
    const u32 value = frame.at(0x10u);
    put_float(game, value, input);
    func_0896A35C(game, self, 0u, 0u, 0u, out);
    const float scaled = float_at(game, out) * -0.5f;
    const float result = scaled + float_at(game, value);
    put_float(game, value, result);
    func_0896A9C4(game, self, 0u, value, 0u, 0u);
}

} // namespace gt::game
