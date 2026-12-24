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

// Inverts the 4x4 matrix given as f12-f19 (rows 0-1) and the eight stack floats at sp+0x20..0x3C (rows 2-3); the 16
// inverse entries go to the pointers a0-a3, t0-t3 and the eight pointers in the caller's frame at sp+0x10..0x2C.
// f0 returns the determinant (0: outputs untouched, f0 = 0).
void func_08B50EFC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const float in0 = float_at(rt, frame.at(0xA0u));
    const float in1 = float_at(rt, frame.at(0xA4u));
    const float in2 = float_at(rt, frame.at(0xA8u));
    const float in3 = float_at(rt, frame.at(0xACu));
    const float in4 = float_at(rt, frame.at(0xB0u));
    const float in5 = float_at(rt, frame.at(0xB4u));
    const float in6 = float_at(rt, frame.at(0xB8u));
    const float in7 = float_at(rt, frame.at(0xBCu));

    float slot[32] = {};
    const auto at = [&slot](u32 offset) -> float & { return slot[offset / 4u]; };
    float f[28];
    for (unsigned i = 0; i < 20u; ++i) f[i] = float_argument(ctx, i);

    f[8] = in1;
    f[9] = in0;
    at(0x28) = f[17];
    f[5] = psp_mul(f[16], f[13]);
    f[7] = psp_mul(f[12], f[17]);
    f[0] = in2;
    f[17] = in6;
    f[1] = in7;
    f[2] = in6;
    f[4] = in3;
    at(0x5C) = f[19];
    f[19] = f[16];
    f[3] = psp_mul(f[2], f[4]);
    f[16] = in7;
    f[6] = psp_mul(f[0], f[1]);
    f[4] = psp_mul(f[12], f[8]);
    f[1] = psp_mul(f[13], f[9]);
    f[0] = psp_mul(f[17], f[19]);
    f[2] = psp_mul(f[16], f[18]);
    at(0x58) = f[18];
    f[6] = f[6] - f[3];
    f[4] = f[4] - f[1];
    f[18] = in2;
    at(0x54) = f[17];
    f[2] = f[2] - f[0];
    f[1] = psp_mul(f[18], f[19]);
    f[17] = in3;
    f[16] = in5;
    at(0x50) = f[16];
    f[3] = psp_mul(f[17], f[18]);
    f[7] = f[7] - f[5];
    f[16] = in4;
    at(0x10) = f[2];
    f[3] = f[3] - f[1];
    f[2] = psp_mul(f[12], f[16]);
    at(0x60) = f[20];
    f[0] = psp_mul(f[13], f[16]);
    f[1] = psp_mul(f[17], f[15]);
    f[20] = at(0x28);
    at(0x1C) = f[7];
    f[16] = f[2] - f[0];
    f[5] = psp_mul(f[20], f[9]);
    at(0x18) = f[6];
    f[6] = psp_mul(f[19], f[8]);
    f[7] = f[15];
    at(0x14) = f[4];
    f[6] = f[6] - f[5];
    at(0x64) = f[21];
    f[5] = psp_mul(f[19], f[16]);
    f[21] = in7;
    f[2] = at(0x18);
    f[8] = at(0x10);
    at(0x6C) = f[23];
    f[4] = psp_mul(f[21], f[14]);
    at(0x0C) = f[3];
    f[4] = f[4] - f[1];
    f[3] = at(0x14);
    f[23] = at(0x1C);
    at(0x7C) = f[27];
    f[0] = psp_mul(f[23], f[2]);
    f[2] = psp_mul(f[3], f[8]);
    at(0x78) = f[26];
    f[26] = f[14];
    at(0x74) = f[25];
    f[0] = f[0] - f[2];
    f[2] = psp_mul(f[18], f[15]);
    at(0x70) = f[24];
    at(0x68) = f[22];
    at(0x20) = f[12];
    at(0x24) = f[13];
    at(0x08) = f[6];
    f[9] = in4;
    f[15] = at(0x0C);
    at(0x04) = f[4];
    f[1] = psp_mul(f[20], f[9]);
    f[4] = psp_mul(f[17], f[14]);
    f[3] = psp_mul(f[16], f[15]);
    f[18] = at(0x08);
    f[17] = in0;
    f[21] = in1;
    f[20] = at(0x04);
    f[27] = f[4] - f[2];
    f[8] = f[5] - f[1];
    f[0] = f[0] + f[3];
    f[1] = psp_mul(f[21], f[9]);
    f[3] = psp_mul(f[18], f[20]);
    f[6] = psp_mul(f[17], f[16]);
    f[4] = psp_mul(f[19], f[14]);
    f[2] = psp_mul(f[18], f[7]);
    f[5] = psp_mul(f[8], f[27]);
    f[18] = f[6] - f[1];
    f[0] = f[0] + f[3];
    f[4] = f[4] - f[2];
    f[0] = f[0] - f[5];
    f[1] = psp_mul(f[18], f[4]);
    f[0] = f[0] + f[1];
    at(0x00) = f[0];

    f[0] = 0.0f;
    f[21] = at(0x00);
    f[25] = f[18];
    if (f[21] != f[0]) {
        f[23] = psp_mul(f[17], f[4]);
        f[1] = at(0x08);
        f[6] = in4;
        f[2] = at(0x14);
        f[24] = psp_mul(f[16], f[4]);
        f[22] = psp_mul(f[21], f[4]);
        f[17] = psp_mul(f[1], f[7]);
        f[21] = psp_mul(f[25], f[16]);
        f[2] = psp_mul(f[2], f[25]);
        f[4] = psp_mul(f[6], f[4]);
        f[0] = 1.0f;
        f[0] = f[0] / f[21];
        f[3] = at(0x28);
        f[5] = at(0x18);
        at(0x34) = f[23];
        f[11] = psp_mul(f[19], f[20]);
        f[13] = psp_mul(f[12], f[15]);
        f[20] = at(0x0C);
        f[21] = in1;
        f[23] = at(0x04);
        at(0x48) = f[2];
        f[10] = psp_mul(f[12], f[5]);
        f[2] = psp_mul(f[21], f[23]);
        at(0x2C) = f[4];
        f[9] = psp_mul(f[3], f[27]);
        f[4] = psp_mul(f[3], f[5]);
        f[15] = at(0x14);
        f[5] = at(0x10);
        at(0x3C) = f[17];
        f[18] = psp_mul(f[1], f[14]);
        f[12] = psp_mul(f[15], f[19]);
        at(0x40) = f[21];
        f[21] = psp_mul(f[16], f[20]);
        f[15] = psp_mul(f[16], f[27]);
        f[3] = at(0x24);
        f[6] = in0;
        f[17] = at(0x18);
        f[20] = in4;
        f[21] = in3;
        f[23] = in3;
        f[16] = psp_mul(f[19], f[17]);
        f[1] = psp_mul(f[3], f[5]);
        f[17] = psp_mul(f[20], f[27]);
        f[3] = psp_mul(f[6], f[5]);
        f[20] = psp_mul(f[21], f[8]);
        f[6] = psp_mul(f[19], f[18]);
        f[21] = psp_mul(f[7], f[18]);
        f[5] = psp_mul(f[23], f[16]);
        f[19] = psp_mul(f[19], f[16]);
        f[7] = psp_mul(f[7], f[8]);
        f[14] = psp_mul(f[14], f[18]);
        f[18] = psp_mul(f[25], f[18]);
        f[25] = in2;
        f[26] = psp_mul(f[26], f[8]);
        f[4] = f[4] + f[21];
        f[16] = psp_mul(f[25], f[16]);
        f[6] = f[6] - f[20];
        f[5] = f[5] - f[21];
        f[7] = f[7] - f[19];
        f[21] = at(0x10);
        f[19] = at(0x40);
        f[17] = at(0x1C);
        f[20] = at(0x20);
        f[26] = f[19] - f[26];
        f[17] = psp_mul(f[17], f[25]);
        f[20] = psp_mul(f[20], f[21]);
        f[8] = psp_mul(f[25], f[8]);
        f[19] = psp_mul(f[19], f[27]);
        f[2] = f[2] - f[15];
        f[3] = f[3] - f[16];
        f[15] = at(0x2C);
        f[16] = at(0x34);
        f[10] = f[10] + f[17];
        f[14] = f[14] - f[16];
        f[17] = at(0x3C);
        f[16] = at(0x48);
        f[11] = f[11] - f[15];
        f[13] = f[13] + f[16];
        at(0x38) = f[19];
        f[12] = f[12] - f[17];
        f[8] = f[8] - f[18];
        f[19] = at(0x0C);
        f[18] = at(0x24);
        at(0x44) = f[26];
        f[18] = f[18] - f[16];
        f[1] = f[1] + f[24];
        at(0x4C) = f[17];
        f[9] = f[9] - f[22];
        f[22] = psp_mul(f[18], f[19]);
        at(0x30) = f[20];
        f[25] = in7;
        f[23] = at(0x1C);
        f[15] = in3;
        f[16] = at(0x1C);
        f[17] = in6;
        f[19] = in1;
        f[20] = at(0x18);
        f[21] = at(0x28);
        f[24] = psp_mul(f[23], f[25]);
        f[26] = psp_mul(f[16], f[17]);
        f[23] = psp_mul(f[23], f[15]);
        f[16] = psp_mul(f[18], f[20]);
        f[15] = psp_mul(f[19], f[21]);
        f[18] = at(0x04);
        f[21] = in0;
        f[20] = in4;
        f[17] = psp_mul(f[21], f[18]);
        f[21] = psp_mul(f[21], f[18]);
        f[18] = at(0x08);
        f[19] = psp_mul(f[20], f[19]);
        f[4] = f[4] - f[15];
        f[20] = psp_mul(f[25], f[18]);
        f[19] = at(0x14);
        f[15] = at(0x30);
        f[2] = f[2] - f[16];
        f[16] = at(0x38);
        f[18] = psp_mul(f[25], f[19]);
        f[1] = f[1] - f[17];
        f[3] = f[3] - f[19];
        f[9] = f[9] - f[22];
        f[10] = f[10] - f[21];
        f[11] = f[11] - f[15];
        f[13] = f[13] - f[16];
        f[6] = f[6] + f[20];
        f[4] = psp_mul(f[0], f[4]);
        f[2] = psp_mul(f[0], f[2]);
        f[1] = psp_mul(f[0], f[1]);
        f[9] = psp_mul(f[0], f[9]);
        f[3] = psp_mul(f[0], f[3]);
        f[10] = psp_mul(f[0], f[10]);
        f[11] = psp_mul(f[0], f[11]);
        f[13] = psp_mul(f[0], f[13]);
        f[6] = psp_mul(f[0], f[6]);
        f[5] = f[5] - f[18];
        put_float(rt, argument(ctx, 0), f[4]);
        f[7] = f[7] + f[24];
        f[5] = psp_mul(f[0], f[5]);
        put_float(rt, argument(ctx, 1), f[2]);
        f[12] = f[12] - f[23];
        f[7] = psp_mul(f[0], f[7]);
        put_float(rt, argument(ctx, 2), f[1]);
        f[12] = psp_mul(f[0], f[12]);
        put_float(rt, argument(ctx, 3), f[9]);
        f[25] = in6;
        put_float(rt, argument(ctx, 4), f[3]);
        f[23] = at(0x08);
        put_float(rt, argument(ctx, 5), f[10]);
        f[20] = psp_mul(f[25], f[23]);
        f[17] = at(0x44);
        f[19] = at(0x4C);
        put_float(rt, argument(ctx, 6), f[11]);
        f[25] = psp_mul(f[25], f[19]);
        f[8] = f[8] - f[20];
        put_float(rt, argument(ctx, 7), f[13]);
        f[26] = f[17] - f[26];
        f[14] = f[14] + f[25];
        put_float(rt, word(rt, frame.at(0x80u)), f[6]);
        f[8] = psp_mul(f[0], f[8]);
        f[18] = f[18] + f[19];
        put_float(rt, word(rt, frame.at(0x84u)), f[5]);
        f[14] = psp_mul(f[0], f[14]);
        f[18] = psp_mul(f[0], f[18]);
        f[0] = psp_mul(f[0], f[26]);
        put_float(rt, word(rt, frame.at(0x88u)), f[7]);
        put_float(rt, word(rt, frame.at(0x8Cu)), f[12]);
        put_float(rt, word(rt, frame.at(0x90u)), f[8]);
        put_float(rt, word(rt, frame.at(0x94u)), f[14]);
        put_float(rt, word(rt, frame.at(0x98u)), f[0]);
        put_float(rt, word(rt, frame.at(0x9Cu)), f[18]);
    }
    give_float(ctx, at(0x00));
}

} // namespace st_08B4AB04
} // namespace gt::game

GT_DECOMP(0x08B4AB04u, gt::game::st_08B4AB04::func_08B4AB04, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BCC0u, gt::game::st_08B4AB04::func_08B4BCC0, gt::ReturnKind::Word);
GT_DECOMP(0x08B50DD4u, gt::game::st_08B4AB04::func_08B50DD4, gt::ReturnKind::Float);
GT_DECOMP(0x08B50EFCu, gt::game::st_08B4AB04::func_08B50EFC, gt::ReturnKind::Float);
