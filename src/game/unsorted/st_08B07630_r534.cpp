// Structured rewrites of functions from 08B07630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B07630_r534 {

using namespace gt::game::structured;

// Product of the two quaternions (four floats each, the scalar last) at `left` and `right`, written to `out`.
void func_08B4B7B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 left = argument(ctx, 1);
    const u32 right = argument(ctx, 2);
    const float left_x = float_at(rt, left), left_y = float_at(rt, left + 4u);
    const float left_z = float_at(rt, left + 8u), left_w = float_at(rt, left + 0xCu);
    const float right_x = float_at(rt, right), right_y = float_at(rt, right + 4u);
    const float right_z = float_at(rt, right + 8u), right_w = float_at(rt, right + 0xCu);
    const float x = ((right_w * left_x + left_w * right_x) - right_y * left_z) + left_y * right_z;
    const float y = ((left_y * right_w + left_w * right_y) + right_x * left_z) - left_x * right_z;
    const float z = ((left_x * right_y - left_y * right_x) + right_w * left_z) + left_w * right_z;
    const float w = ((right_w * left_w - left_x * right_x) - left_y * right_y) - left_z * right_z;
    put_float(rt, out + 0xCu, w);
    put_float(rt, out, x);
    put_float(rt, out + 4u, y);
    put_float(rt, out + 8u, z);
}

} // namespace st_08B07630_r534
} // namespace gt::game

GT_DECOMP(0x08B4B7B4u, gt::game::st_08B07630_r534::func_08B4B7B4, gt::ReturnKind::Word);
