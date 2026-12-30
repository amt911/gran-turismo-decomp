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

GT_FUNCTION(0x08BE9254u, mWidget_get_sy, Float, (Game &game, u32 self)) {
    return out_float(game, self, 0x08969B98u, 2u);
}

GT_FUNCTION(0x08BE9280u, mWidget_get_sx, Float, (Game &game, u32 self)) {
    return out_float(game, self, 0x08969B98u, 1u);
}

GT_FUNCTION(0x08BE92F4u, mWidget_get_h, Float, (Game &game, u32 self)) {
    return out_float(game, self, 0x0896A35Cu, 4u);
}

GT_FUNCTION(0x08BE9320u, mWidget_get_w, Float, (Game &game, u32 self)) {
    return out_float(game, self, 0x0896A35Cu, 3u);
}

GT_FUNCTION(0x08BE934Cu, mWidget_get_y, Float, (Game &game, u32 self)) {
    return out_float(game, self, 0x0896A35Cu, 2u);
}

GT_FUNCTION(0x08BE9378u, mWidget_get_x, Float, (Game &game, u32 self)) {
    return out_float(game, self, 0x0896A35Cu, 1u);
}

} // namespace gt::game
