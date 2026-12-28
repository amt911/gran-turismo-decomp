// Structured rewrites of functions from 089B30F8 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x089B30F8u, func_089B30F8, Void, (Game &game, Ptr<Vector4> result, u32 transform, Ptr<Vector4> box)) {
    Frame frame(game, 0x20u);
    const u32 near_corner = frame.at(0u);
    const u32 far_corner = frame.at(8u);
    const float top = box->y;
    const float left = box->x;
    const float width = box->z;
    const float height = box->w;
    put_float(game, near_corner, left);
    put_float(game, far_corner, left + width);
    put_float(game, far_corner + 4u, top + height);
    put_float(game, near_corner + 4u, top);
    func_08B4AD64(game, near_corner, transform, near_corner);
    func_08B4AD64(game, far_corner, transform, far_corner);
    const float x = float_at(game, near_corner);
    const float y = float_at(game, near_corner + 4u);
    const float right = float_at(game, far_corner);
    const float bottom = float_at(game, far_corner + 4u);
    result->x = x;
    result->y = y;
    result->w = bottom - y;
    result->z = right - x;
}

} // namespace gt::game
