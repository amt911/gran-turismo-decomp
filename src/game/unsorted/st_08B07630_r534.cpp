// Structured rewrites of functions from 08B07630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Product of the two quaternions (four floats each, the scalar last) at `left` and `right`, written to `out`.
GT_FUNCTION(0x08B4B7B4u, func_08B4B7B4, Void, (Game &game, u32 out, u32 left, u32 right)) {
    const float left_x = float_at(game, left), left_y = float_at(game, left + 4u);
    const float left_z = float_at(game, left + 8u), left_w = float_at(game, left + 0xCu);
    const float right_x = float_at(game, right), right_y = float_at(game, right + 4u);
    const float right_z = float_at(game, right + 8u), right_w = float_at(game, right + 0xCu);
    const float x = ((right_w * left_x + left_w * right_x) - right_y * left_z) + left_y * right_z;
    const float y = ((left_y * right_w + left_w * right_y) + right_x * left_z) - left_x * right_z;
    const float z = ((left_x * right_y - left_y * right_x) + right_w * left_z) + left_w * right_z;
    const float w = ((right_w * left_w - left_x * right_x) - left_y * right_y) - left_z * right_z;
    put_float(game, out + 0xCu, w);
    put_float(game, out, x);
    put_float(game, out + 4u, y);
    put_float(game, out + 8u, z);
}

} // namespace gt::game
