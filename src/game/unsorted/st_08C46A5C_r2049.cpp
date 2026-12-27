// Structured rewrites of functions from 08C46A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// out[k] = sum_j v[j] * m[4*j + k] for a 4-float vector v and 4x4 row-major matrix m (the products are psp_mul, and a
// +0.0f on the first term normalises -0.0); out == v reads all of v first and stores k = 0, 1, 3, 2, leaving v0/v1 = out[0]/out[1].
// Otherwise each out[k] is stored right after its sum. In the out == v arm v1 and v0 hold the bits of out[1] and out[0].
GT_FUNCTION(0x08C46A5Cu, func_08C46A5C, Void, (Game &game, Ptr<float> a0, Ptr<float> a1, Ptr<Vector4> a2)) {
    const Ptr<float> out = a0;
    const Ptr<float> matrix = a1;
    const Ptr<Vector4> vector = a2;
    Frame frame(game, 0x30u);
    if (out == vector) {
        const float c0 = vector->x, c1 = vector->y;
        const float c2 = vector->z, c3 = vector->w;
        float r[4];
        for (u32 k = 0u; k < 4u; ++k) {
            const float a = psp_mul(c0, matrix[k]);
            const float b = psp_mul(c1, matrix[k + 4u]);
            const float c = psp_mul(c2, matrix[k + 8u]);
            const float d = psp_mul(c3, matrix[k + 12u]);
            r[k] = (((a + 0.0f) + b) + c) + d;
        }
        bits(*out) = bits_of(r[0]);
        bits(out[1u]) = bits_of(r[1]);
        bits(out[3u]) = bits_of(r[3]);
        bits(out[2u]) = bits_of(r[2]);
        return;
    }
    for (u32 k = 0u; k < 4u; ++k) {
        const float a = psp_mul(vector->x, matrix[k]);
        const float b = psp_mul(vector->y, matrix[k + 4u]);
        const float c = psp_mul(vector->z, matrix[k + 8u]);
        const float d = psp_mul(vector->w, matrix[k + 12u]);
        out[k] = (((a + 0.0f) + b) + c) + d;
    }
}

} // namespace gt::game
