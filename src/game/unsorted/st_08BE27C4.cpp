// Structured rewrites of functions from 08BE27C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BE.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE27C4 {

using namespace gt::game::structured;

} // namespace st_08BE27C4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BE27C4;

// Calls 0x0896A9C4 on a0 with a pointer to a stack copy of the float f12 in a2; the other arguments up to t0 are 0.
GT_FUNCTION(0x08BE94E4u, mWidget_set_y, Void, (Game &game, u32 self, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    local_0 = value;
    set_bounds_2(game, self, 0u, &local_0, 0u, 0u);
}

// Calls 0x0896A9C4 on a0 with a pointer to a stack copy of the float f12 in a1; the other arguments up to t0 are 0.
GT_FUNCTION(0x08BE9510u, mWidget_set_x, Void, (Game &game, u32 self, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    local_0 = value;
    set_bounds_2(game, self, &local_0, 0u, 0u, 0u);
}

// Copies the float pair at a1 to the stack and calls 0x0896A9C4(a0, 0, 0, &first, &second).
GT_FUNCTION(0x08BE953Cu, mWidget_set_window_size, Void, (Game &game, u32 self, Ptr<Object_08BE953C_1> pair)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const float first = pair->width;
    const float second = pair->height;
    local_4 = first;
    local_0 = second;
    set_bounds_2(game, self, 0u, 0u, &local_4, &local_0);
}

// Copies the float pair at a1 to the stack and calls 0x0896A9C4(a0, &first, &second, 0, 0).
GT_FUNCTION(0x08BE9574u, mWidget_set_window_position, Void, (Game &game, u32 self, Ptr<Object_08BE9574_1> pair)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const float first = pair->x;
    const float second = pair->y;
    local_4 = first;
    local_0 = second;
    set_bounds_2(game, self, &local_4, &local_0, 0u, 0u);
}

// Calls 0x0896A9C4 on a0 with a pointer to a stack copy of the float f12 in t0; the other arguments up to t0 are 0.
GT_FUNCTION(0x08BE9684u, mWidget_set_h, Void, (Game &game, u32 self, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    local_0 = value;
    set_bounds_2(game, self, 0u, 0u, 0u, &local_0);
}

} // namespace gt::game

