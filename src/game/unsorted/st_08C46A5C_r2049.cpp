// Structured rewrites of functions from 08C46A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C46A5C_r2049 {

using namespace gt::game::structured;

// out[k] = sum_j v[j] * m[4*j + k] for a 4-float vector v and 4x4 row-major matrix m (the products are psp_mul, and a
// +0.0f on the first term normalises -0.0); out == v reads all of v first and stores k = 0, 1, 3, 2, leaving v0/v1 = out[0]/out[1].
// Otherwise each out[k] is stored right after its sum. In the out == v arm v1 and v0 hold the bits of out[1] and out[0].
void func_08C46A5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), matrix = argument(ctx, 1), vector = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (out == vector) {
        const float c0 = float_at(rt, vector), c1 = float_at(rt, vector + 4u);
        const float c2 = float_at(rt, vector + 8u), c3 = float_at(rt, vector + 0xCu);
        float r[4];
        for (u32 k = 0u; k < 4u; ++k) {
            const float a = psp_mul(c0, float_at(rt, matrix + 4u * k));
            const float b = psp_mul(c1, float_at(rt, matrix + 0x10u + 4u * k));
            const float c = psp_mul(c2, float_at(rt, matrix + 0x20u + 4u * k));
            const float d = psp_mul(c3, float_at(rt, matrix + 0x30u + 4u * k));
            r[k] = (((a + 0.0f) + b) + c) + d;
        }
        put(rt, out, bits_of(r[0]));
        put(rt, out + 4u, bits_of(r[1]));
        put(rt, out + 0xCu, bits_of(r[3]));
        put(rt, out + 8u, bits_of(r[2]));
        give_pair(ctx, bits_of(r[0]), bits_of(r[1]));
        return;
    }
    for (u32 k = 0u; k < 4u; ++k) {
        const float a = psp_mul(float_at(rt, vector), float_at(rt, matrix + 4u * k));
        const float b = psp_mul(float_at(rt, vector + 4u), float_at(rt, matrix + 0x10u + 4u * k));
        const float c = psp_mul(float_at(rt, vector + 8u), float_at(rt, matrix + 0x20u + 4u * k));
        const float d = psp_mul(float_at(rt, vector + 0xCu), float_at(rt, matrix + 0x30u + 4u * k));
        put_float(rt, out + 4u * k, (((a + 0.0f) + b) + c) + d);
    }
}

} // namespace st_08C46A5C_r2049
} // namespace gt::game

GT_DECOMP(0x08C46A5Cu, gt::game::st_08C46A5C_r2049::func_08C46A5C, gt::ReturnKind::Void);
