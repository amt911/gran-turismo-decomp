// Structured rewrites of functions from 08B4AB04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4AB04 {

using namespace gt::game::structured;

// Multiplies the 3x3 matrix at a1 (stored by columns) by the vector at a2 and writes the vector to a0.
void func_08B4AB04(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 matrix = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    const float vx = float_at(rt, vector);
    const float vy = float_at(rt, vector + 4u);
    const float vz = float_at(rt, vector + 8u);
    for (u32 row = 0u; row < 3u; ++row) {
        const u32 offset = row * 4u;
        const float sum = float_at(rt, matrix + offset) * vx +
                          float_at(rt, matrix + 0xCu + offset) * vy +
                          float_at(rt, matrix + 0x18u + offset) * vz;
        put_float(rt, result + offset, sum);
    }
}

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
    const u32 product = frame.at(8u);
    put_float(rt, product, (psp_mul(w, step_x) - psp_mul(y, step_z)) + psp_mul(z, step_y));
    put_float(rt, product + 4u, (psp_mul(w, step_y) + psp_mul(x, step_z)) - psp_mul(z, step_x));
    put_float(rt, product + 8u, (psp_mul(-x, step_y) + psp_mul(y, step_x)) + psp_mul(w, step_z));
    put_float(rt, product + 0xCu, (psp_mul(-x, step_x) - psp_mul(y, step_y)) - psp_mul(z, step_z));

    call(rt, ctx, 0x08B4A6A0u, {product}, {float_at(rt, frame.at(0u))});
    call(rt, ctx, 0x08B4A6A0u, {rotation}, {float_at(rt, frame.at(4u))});
    call(rt, ctx, 0x08B4A890u, {rotation, rotation, product});
}

} // namespace st_08B4AB04
} // namespace gt::game

GT_DECOMP(0x08B4AB04u, gt::game::st_08B4AB04::func_08B4AB04, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BCC0u, gt::game::st_08B4AB04::func_08B4BCC0, gt::ReturnKind::Word);
