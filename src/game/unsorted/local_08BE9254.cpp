// Functions that share the helpers of this file.
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

float out_float(Game &game, u32 self, u32 function, u32 position) {
    GT_FRAME(0x20u);
    const u32 outs[4] = {position == 1u ? frame.at(0u) : 0u, position == 2u ? frame.at(0u) : 0u,
                                   position == 3u ? frame.at(0u) : 0u, position == 4u ? frame.at(0u) : 0u};
    (void)call_address(game, function, {self, outs[0], outs[1], outs[2], outs[3]});
    return float_at(game, frame.at(0u));
}

} // namespace

GT_FUNCTION(0x08BE9254u, func_08BE9254, Float, (Game &game, u32 self)) {
    return out_float(game, self, 0x08969B98u, 2u);
}

GT_FUNCTION(0x08BE9280u, func_08BE9280, Float, (Game &game, u32 self)) {
    return out_float(game, self, 0x08969B98u, 1u);
}

GT_FUNCTION(0x08BE92F4u, func_08BE92F4, Float, (Game &game, u32 self)) {
    return out_float(game, self, 0x0896A35Cu, 4u);
}

GT_FUNCTION(0x08BE9320u, func_08BE9320, Float, (Game &game, u32 self)) {
    return out_float(game, self, 0x0896A35Cu, 3u);
}

GT_FUNCTION(0x08BE934Cu, func_08BE934C, Float, (Game &game, u32 self)) {
    return out_float(game, self, 0x0896A35Cu, 2u);
}

GT_FUNCTION(0x08BE9378u, func_08BE9378, Float, (Game &game, u32 self)) {
    return out_float(game, self, 0x0896A35Cu, 1u);
}

} // namespace gt::game
