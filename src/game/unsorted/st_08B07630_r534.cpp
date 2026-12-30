// Structured rewrites of functions from 08B07630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Product of the two quaternions (four floats each, the scalar last) at `left` and `right`, written to `out`.
GT_FUNCTION(0x08B4B7B4u, multiply_quaternions_preloaded, Void, (Game &game, Ptr<Vector4> out, Ptr<Vector4> left, Ptr<Vector4> right)) {
    const float left_x = left->x, left_y = left->y;
    const float left_z = left->z, left_w = left->w;
    const float right_x = right->x, right_y = right->y;
    const float right_z = right->z, right_w = right->w;
    const float x = ((right_w * left_x + left_w * right_x) - right_y * left_z) + left_y * right_z;
    const float y = ((left_y * right_w + left_w * right_y) + right_x * left_z) - left_x * right_z;
    const float z = ((left_x * right_y - left_y * right_x) + right_w * left_z) + left_w * right_z;
    const float w = ((right_w * left_w - left_x * right_x) - left_y * right_y) - left_z * right_z;
    out->w = w;
    out->x = x;
    out->y = y;
    out->z = z;
}

} // namespace gt::game
