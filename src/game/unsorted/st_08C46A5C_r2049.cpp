// Structured rewrites of functions from 08C46A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// out[k] = sum_j v[j] * m[4*j + k] for a 4-float vector v and 4x4 row-major matrix m (the products are psp_mul, and a
// +0.0f on the first term normalises -0.0); out == v reads all of v first and stores k = 0, 1, 3, 2, leaving v0/v1 = out[0]/out[1].
// Otherwise each out[k] is stored right after its sum. In the out == v arm v1 and v0 hold the bits of out[1] and out[0].
GT_FUNCTION(0x08C46A5Cu, func_08C46A5C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 out = a0, matrix = a1, vector = a2;
    Frame frame(game, 0x30u);
    if (out == vector) {
        const float c0 = float_at(game, vector), c1 = float_at(game, vector + 4u);
        const float c2 = float_at(game, vector + 8u), c3 = float_at(game, vector + 0xCu);
        float r[4];
        for (u32 k = 0u; k < 4u; ++k) {
            const float a = psp_mul(c0, float_at(game, matrix + 4u * k));
            const float b = psp_mul(c1, float_at(game, matrix + 0x10u + 4u * k));
            const float c = psp_mul(c2, float_at(game, matrix + 0x20u + 4u * k));
            const float d = psp_mul(c3, float_at(game, matrix + 0x30u + 4u * k));
            r[k] = (((a + 0.0f) + b) + c) + d;
        }
        put(game, out, bits_of(r[0]));
        put(game, out + 4u, bits_of(r[1]));
        put(game, out + 0xCu, bits_of(r[3]));
        put(game, out + 8u, bits_of(r[2]));
        return;
    }
    for (u32 k = 0u; k < 4u; ++k) {
        const float a = psp_mul(float_at(game, vector), float_at(game, matrix + 4u * k));
        const float b = psp_mul(float_at(game, vector + 4u), float_at(game, matrix + 0x10u + 4u * k));
        const float c = psp_mul(float_at(game, vector + 8u), float_at(game, matrix + 0x20u + 4u * k));
        const float d = psp_mul(float_at(game, vector + 0xCu), float_at(game, matrix + 0x30u + 4u * k));
        put_float(game, out + 4u * k, (((a + 0.0f) + b) + c) + d);
    }
}

} // namespace gt::game
