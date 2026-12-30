// Structured rewrites of functions from 089B30F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Transforms the box at `box` (x, y, width, height) by `transform`: both corners go through 0x08B4AD64 and `result` gets the
// new origin and extent.
GT_FUNCTION(0x089B30F8u, transform_box, Void, (Game &game, Ptr<Vector4> result, u32 transform, Ptr<Vector4> box)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_089C5148_3, near_corner, 0u);
    GT_LOCAL(Object_089C5148_3, far_corner, 8u);
    const float top = box->y;
    const float left = box->x;
    const float width = box->z;
    const float height = box->w;
    near_corner.f0 = left;
    far_corner.f0 = left + width;
    far_corner.f4 = top + height;
    near_corner.f4 = top;
    transform_point2_copy(game, pointer_cast<Object_08B4AD10>(&near_corner), transform, &near_corner);
    transform_point2_copy(game, pointer_cast<Object_08B4AD10>(&far_corner), transform, &far_corner);
    const float x = near_corner.f0;
    const float y = near_corner.f4;
    const float right = far_corner.f0;
    const float bottom = far_corner.f4;
    result->x = x;
    result->y = y;
    result->w = bottom - y;
    result->z = right - x;
}

} // namespace gt::game
