// Structured rewrites of functions from 08B4BCC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Rotates the quaternion at a0 by the angular step a1 scaled by f12: builds a delta from half the angle and the
// product of both, then combines them into a0.
GT_FUNCTION(0x08B4BCC0u, func_08B4BCC0, Void, (Game &game, u32 rotation, u32 step, float f0)) {
    const float half = psp_mul(f0, 0.5f);
    Frame frame(game, 0x30u);
    func_08B498AC(game, frame.at(0u), frame.at(4u), half);

    const float x = float_at(game, rotation);
    const float y = float_at(game, rotation + 4u);
    const float z = float_at(game, rotation + 8u);
    const float w = float_at(game, rotation + 0xCu);
    const float step_x = float_at(game, step);
    const float step_y = float_at(game, step + 4u);
    const float step_z = float_at(game, step + 8u);
    const float product_x = (psp_mul(w, step_x) - psp_mul(y, step_z)) + psp_mul(z, step_y);
    const float product_y = (psp_mul(w, step_y) + psp_mul(x, step_z)) - psp_mul(z, step_x);
    const float product_z = (psp_mul(-x, step_y) + psp_mul(y, step_x)) + psp_mul(w, step_z);
    const float product_w = (psp_mul(-x, step_x) - psp_mul(y, step_y)) - psp_mul(z, step_z);
    put_float(game, frame.at(8u), product_x);
    put_float(game, frame.at(0xCu), product_y);
    put_float(game, frame.at(0x10u), product_z);
    put_float(game, frame.at(0x14u), product_w);

    func_08B4A6A0(game, frame.at(8u), float_at(game, frame.at(0u)));
    func_08B4A6A0(game, rotation, float_at(game, frame.at(4u)));
    func_08B4A890(game, rotation, rotation, frame.at(8u));
}

} // namespace gt::game
