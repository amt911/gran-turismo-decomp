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

// Inverts the 3x3 matrix given by f12-f19 (a..h) and the stack float at sp+4 (w) into the nine floats pointed to by
// a0-a3, t0-t3 and the stack word at sp+0; f0 returns the determinant (0: nothing written).
void func_08B50DD4(Runtime &rt, AllegrexContext &ctx) {
    const float a = float_argument(ctx, 0);
    const float b = float_argument(ctx, 1);
    const float c = float_argument(ctx, 2);
    const float d = float_argument(ctx, 3);
    const float e = float_argument(ctx, 4);
    const float f = float_argument(ctx, 5);
    const float g = float_argument(ctx, 6);
    const float h = float_argument(ctx, 7);
    GuestFrame frame(ctx, 0x10u);
    const float w = float_at(rt, frame.at(0x14u));
    const float minus_c = -c;
    const float bf = psp_mul(b, f);
    const float cd = psp_mul(c, d);
    const float fa = psp_mul(f, a);
    const float minus_ce = psp_mul(minus_c, e);
    const float gbf = psp_mul(g, bf);
    const float cdh = psp_mul(cd, h);
    const float first = psp_mul(minus_ce, g);
    const float bd = psp_mul(b, d);
    const float hfa = psp_mul(h, fa);
    const float ea = psp_mul(e, a);
    float determinant = first + gbf;
    const float eg = psp_mul(e, g);
    const float minus_cg = psp_mul(minus_c, g);
    determinant = determinant + cdh;
    const float bdw = psp_mul(bd, w);
    const float dw = psp_mul(d, w);
    const float ew = psp_mul(e, w);
    determinant = determinant - hfa;
    const float gf = psp_mul(g, f);
    const float bd2 = psp_mul(b, d);
    const float gb = psp_mul(g, b);
    const float bw = psp_mul(b, w);
    const float ha = psp_mul(h, a);
    determinant = determinant - bdw;
    const float aw = psp_mul(a, w);
    const float wea = psp_mul(w, ea);
    const float ch = psp_mul(c, h);
    const float fh = psp_mul(f, h);
    const float dh = psp_mul(d, h);
    determinant = determinant + wea;
    const float m3 = ch - bw;
    const float m2 = ew - fh;
    const float m4 = minus_ce + bf;
    const float m5 = gf - dw;
    const float m6 = minus_cg + aw;
    const float m7 = cd - fa;
    const float m8 = dh - eg;
    const float m1 = gb - ha;
    const float m9 = ea - bd2;
    give_float(ctx, determinant);
    if (determinant == 0.0f) return;
    const float inverse = 1.0f / determinant;
    const u32 last = argument(ctx, 8);
    put_float(rt, argument(ctx, 0), psp_mul(inverse, m2));
    put_float(rt, argument(ctx, 1), psp_mul(inverse, m3));
    put_float(rt, argument(ctx, 2), psp_mul(inverse, m4));
    put_float(rt, argument(ctx, 3), psp_mul(inverse, m5));
    put_float(rt, argument(ctx, 4), psp_mul(inverse, m6));
    put_float(rt, argument(ctx, 5), psp_mul(inverse, m7));
    put_float(rt, argument(ctx, 6), psp_mul(inverse, m8));
    put_float(rt, argument(ctx, 7), psp_mul(inverse, m1));
    put_float(rt, last, psp_mul(inverse, m9));
    give(ctx, last);
}

} // namespace st_08B4AB04
} // namespace gt::game

GT_DECOMP(0x08B4AB04u, gt::game::st_08B4AB04::func_08B4AB04, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BCC0u, gt::game::st_08B4AB04::func_08B4BCC0, gt::ReturnKind::Word);
GT_DECOMP(0x08B50DD4u, gt::game::st_08B4AB04::func_08B50DD4, gt::ReturnKind::Float);
