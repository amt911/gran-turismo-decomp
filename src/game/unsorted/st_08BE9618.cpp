// Structured rewrites of functions from 08BE9618 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Scales the float the first callee (0x0896A35C) writes at the scratch slot: f12 is kept at frame+0x10 and the callee gets
// (self, 0, 0, scratch, 0); then frame+0x10 = scratch * -0.5 + f12 goes to 0x0896A9C4 as (self, &frame+0x10, 0, 0, 0).
GT_FUNCTION(0x08BE9618u, func_08BE9618, Void, (Game &game, u32 self, float input)) {
    Frame frame(game, 0x30u);
    const u32 scratch = frame.at(0u);
    const u32 value = frame.at(0x10u);
    put_float(game, value, input);
    func_0896A35C(game, self, 0u, 0u, scratch, 0u);
    const float scaled = float_at(game, scratch) * -0.5f + float_at(game, value);
    put_float(game, value, scaled);
    func_0896A9C4(game, self, value, 0u, 0u, 0u);
}

} // namespace gt::game
