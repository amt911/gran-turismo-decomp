// Structured rewrites of functions from 08B4BCC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4BCC0 {

using namespace gt::game::structured;

// Rotates the quaternion at a0 by the angular step a1 scaled by f12: builds a delta from half the angle and the
// product of both, then combines them into a0.
void func_08B4BCC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 rotation = argument(ctx, 0);
    const u32 step = argument(ctx, 1);
    const float half = psp_mul(float_argument(ctx, 0), 0.5f);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {half});

    const float x = float_at(rt, rotation);
    const float y = float_at(rt, rotation + 4u);
    const float z = float_at(rt, rotation + 8u);
    const float w = float_at(rt, rotation + 0xCu);
    const float step_x = float_at(rt, step);
    const float step_y = float_at(rt, step + 4u);
    const float step_z = float_at(rt, step + 8u);
    const float product_x = (psp_mul(w, step_x) - psp_mul(y, step_z)) + psp_mul(z, step_y);
    const float product_y = (psp_mul(w, step_y) + psp_mul(x, step_z)) - psp_mul(z, step_x);
    const float product_z = (psp_mul(-x, step_y) + psp_mul(y, step_x)) + psp_mul(w, step_z);
    const float product_w = (psp_mul(-x, step_x) - psp_mul(y, step_y)) - psp_mul(z, step_z);
    put_float(rt, frame.at(8u), product_x);
    put_float(rt, frame.at(0xCu), product_y);
    put_float(rt, frame.at(0x10u), product_z);
    put_float(rt, frame.at(0x14u), product_w);

    call(rt, ctx, 0x08B4A6A0u, {frame.at(8u)}, {float_at(rt, frame.at(0u))});
    call(rt, ctx, 0x08B4A6A0u, {rotation}, {float_at(rt, frame.at(4u))});
    call(rt, ctx, 0x08B4A890u, {rotation, rotation, frame.at(8u)});
}

} // namespace st_08B4BCC0
} // namespace gt::game

GT_DECOMP(0x08B4BCC0u, gt::game::st_08B4BCC0::func_08B4BCC0, gt::ReturnKind::Word);
