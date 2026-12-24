// Structured rewrites of functions from 08B39424 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B39424 {

using namespace gt::game::structured;

// Initialises the object at a0: writes vtables 0x08CDA928 then 0x08CDA8E8, table 0x08CDA908, zero fields; +0x10 takes
// the word at a1+4 (retained when non-null). Returns 0x08CDA8E8.
void func_08B39424(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    put(rt, self, 0x08CDA928u);
    put(rt, self + 4u, 0u);
    put16(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0x08CDA8F8u);
    const u32 member = word(rt, source + 4u);
    put(rt, self + 0x10u, member);
    if (member != 0u) retain_block(rt, ctx, member);
    put(rt, self + 0xCu, 0x08CDA8E8u);
    put(rt, self + 0x14u, 0x08CDA908u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0x08CDA908u);
    put(rt, self + 0x20u, 0u);
    give(ctx, 0x08CDA8E8u);
}

// Same initialisation as 0x08B39424 for the object at a0: vtables 0x08CDA928 then 0x08CDA8E8, table 0x08CDA908, zero
// fields; +0x10 takes the word at a1+4 (retained when non-null). Returns 0x08CDA8E8.
void func_08B39484(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    put(rt, self, 0x08CDA928u);
    put(rt, self + 4u, 0u);
    put16(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0x08CDA8F8u);
    const u32 member = word(rt, source + 4u);
    put(rt, self + 0x10u, member);
    if (member != 0u) retain_block(rt, ctx, member);
    put(rt, self + 0xCu, 0x08CDA8E8u);
    put(rt, self + 0x14u, 0x08CDA908u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0x08CDA908u);
    put(rt, self + 0x20u, 0u);
    give(ctx, 0x08CDA8E8u);
}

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

// Rotates the four-float vector `input` by the quaternion's matrix into `out`; the fourth float is copied.
void func_08B4B4A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 input = argument(ctx, 2);
    const float qx = float_at(rt, quaternion);
    const float qy = float_at(rt, quaternion + 4u);
    const float qz = float_at(rt, quaternion + 8u);
    const float qw = float_at(rt, quaternion + 0xCu);
    const float ix = float_at(rt, input);
    const float iy = float_at(rt, input + 4u);
    const float iz = float_at(rt, input + 8u);
    const float xx = qx * qx, yy = qy * qy, zz = qz * qz;
    const float xy = qx * qy, xz = qx * qz, yz = qy * qz;
    const float wx = qw * qx, wy = qw * qy, wz = qw * qz;
    const float m00 = 0.5f - yy - zz;
    const float m01 = xy - wz;
    const float m02 = xz + wy;
    put_float(rt, out, ((m00 * ix + m01 * iy) + m02 * iz) + ((m00 * ix + m01 * iy) + m02 * iz));
    const float m10 = xy + wz;
    const float m11 = 0.5f - xx - zz;
    const float m12 = yz - wx;
    put_float(rt, out + 4u, ((m10 * ix + m11 * iy) + m12 * iz) + ((m10 * ix + m11 * iy) + m12 * iz));
    const float m20 = xz - wy;
    const float m21 = yz + wx;
    const float m22 = 0.5f - xx - yy;
    put_float(rt, out + 8u, ((m20 * ix + m21 * iy) + m22 * iz) + ((m20 * ix + m21 * iy) + m22 * iz));
    put_float(rt, out + 0xCu, float_at(rt, input + 0xCu));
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

// In the float array `values`: values[to] += scale * values[from], and the same two places further on. Gives &values[to].
void func_08B4D1BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 values = argument(ctx, 0);
    const u32 to = argument(ctx, 1);
    const u32 source = values + argument(ctx, 2) * 4u;
    const float scale = float_argument(ctx, 0);
    const u32 target = values + to * 4u;
    const float first = psp_mul(float_at(rt, source), scale);
    put_float(rt, target, float_at(rt, target) + first);
    const u32 second_target = values + (to + 2u) * 4u;
    const float second_source = float_at(rt, source + 8u);
    const float second_value = float_at(rt, second_target);
    put_float(rt, second_target, second_value + psp_mul(scale, second_source));
    give(ctx, target);
}

} // namespace st_08B39424
} // namespace gt::game

GT_DECOMP(0x08B39424u, gt::game::st_08B39424::func_08B39424, gt::ReturnKind::Word);
GT_DECOMP(0x08B39484u, gt::game::st_08B39424::func_08B39484, gt::ReturnKind::Word);
GT_DECOMP(0x08B4AB04u, gt::game::st_08B39424::func_08B4AB04, gt::ReturnKind::Word);
GT_DECOMP(0x08B4B4A0u, gt::game::st_08B39424::func_08B4B4A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BCC0u, gt::game::st_08B39424::func_08B4BCC0, gt::ReturnKind::Word);
GT_DECOMP(0x08B4D1BCu, gt::game::st_08B39424::func_08B4D1BC, gt::ReturnKind::Word);
