// Structured rewrites of functions from 08C46A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// out[k] = sum_j v[j] * m[4*j + k] for a 4-float vector v and 4x4 row-major matrix m (the products are psp_mul, and a
// +0.0f on the first term normalises -0.0); out == v reads all of v first and stores k = 0, 1, 3, 2.
// Otherwise each out[k] is stored right after its sum.
GT_FUNCTION(0x08C46A5Cu, transform_vector4, Void, (Game &game, Ptr<float> out, Ptr<float> matrix, Ptr<Vector4> vector)) {
    GT_FRAME(0x30u);
    if (out == vector) {
        const float x = vector->x, y = vector->y;
        const float z = vector->z, w = vector->w;
        float sums[4];
        for (u32 column = 0u; column < 4u; ++column) {
            const float from_x = psp_mul(x, matrix[column]);
            const float from_y = psp_mul(y, matrix[column + 4u]);
            const float from_z = psp_mul(z, matrix[column + 8u]);
            const float from_w = psp_mul(w, matrix[column + 12u]);
            sums[column] = (((from_x + 0.0f) + from_y) + from_z) + from_w;
        }
        bits(*out) = bits_of(sums[0]);
        bits(out[1u]) = bits_of(sums[1]);
        bits(out[3u]) = bits_of(sums[3]);
        bits(out[2u]) = bits_of(sums[2]);
        return;
    }
    for (u32 column = 0u; column < 4u; ++column) {
        const float from_x = psp_mul(vector->x, matrix[column]);
        const float from_y = psp_mul(vector->y, matrix[column + 4u]);
        const float from_z = psp_mul(vector->z, matrix[column + 8u]);
        const float from_w = psp_mul(vector->w, matrix[column + 12u]);
        out[column] = (((from_x + 0.0f) + from_y) + from_z) + from_w;
    }
}

} // namespace gt::game
