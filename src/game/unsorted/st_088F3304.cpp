// Structured rewrites of functions from 088F3304 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F3304 {

using namespace gt::game::structured;

// a0 = owner, a1 = output (five floats), a2 = index i: interpolates the 12-byte point record i toward record (i+1) & 3
// using the coefficients at owner+0x1AC and the 8-byte scale records at owner+0x1A4, writing (x, y, z, scale x, scale y).
// v0 = scale record i, v1 = scale record (i+1) & 3, f0 = the parameter q.
void func_088F3304(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1);
    const u32 table = word(rt, argument(ctx, 0) + 0x1A8u);
    const u32 coeff = word(rt, argument(ctx, 0) + 0x1ACu);
    const u32 scale = word(rt, argument(ctx, 0) + 0x1A4u);
    const u32 i = argument(ctx, 2);
    const u32 j = (i + 1u) & 3u;
    const u32 cur = table + 12u * i;
    const u32 next = table + 12u * j;
    const u32 scale_cur = scale + 8u * i;
    const u32 scale_next = scale + 8u * j;

    const float p0 = float_at(rt, cur);
    const float p4 = float_at(rt, cur + 4u);
    const float p8 = float_at(rt, cur + 8u);
    const float b0 = float_at(rt, coeff);
    const float b4 = float_at(rt, coeff + 4u);
    const float b8 = float_at(rt, coeff + 8u);
    const float b12 = float_at(rt, coeff + 0xCu);

    const float sum = -(((p0 * b0 + p4 * b4) + p8 * b8) + b12);
    const float dx = float_at(rt, next) - p0;
    const float dy = float_at(rt, next + 4u) - p4;
    const float q = sum / (dx * b0 + dy * b4);

    const float sx = float_at(rt, scale_cur);
    const float sy = float_at(rt, scale_cur + 4u);
    const float ex = float_at(rt, scale_next) - sx;
    const float ey = float_at(rt, scale_next + 4u) - sy;

    put_float(rt, out, p0 + dx * q);
    put_float(rt, out + 4u, float_at(rt, cur + 4u) + dy * q);
    put_float(rt, out + 8u, float_at(rt, cur + 8u));
    put_float(rt, out + 0xCu, sx + ex * q);
    put_float(rt, out + 0x10u, sy + ey * q);

    give_pair(ctx, scale_cur, scale_next);
    give_float(ctx, q);
}

} // namespace st_088F3304
} // namespace gt::game

GT_DECOMP(0x088F3304u, gt::game::st_088F3304::func_088F3304, gt::ReturnKind::Word);
