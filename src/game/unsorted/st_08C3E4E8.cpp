// Structured rewrites of functions from 08C3E4E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C3E4E8 {

using namespace gt::game::structured;

} // namespace st_08C3E4E8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C3E4E8;

// out (a0) = in (a2) * matrix (a1), 3x3 floats. When out is in, all three components are computed before storing and v0 is
// left with the bits of out.x; otherwise each component is stored before the next one reads in and matrix again.
GT_FUNCTION(0x08C468E4u, transform_vector3, Void, (Game &game, Ptr<Object_08BAE2B0> out, Ptr<Object_08C468E4_1> matrix, Ptr<Vector3> in)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    if (out == in) {
        const float x = out->f0;
        const float y = out->f4;
        const float z = out->f8;
        const float new_x = psp_mul(x, matrix->f0) + 0.0f
            + psp_mul(y, matrix->fC) + psp_mul(z, matrix->f18);
        const float new_y = psp_mul(x, matrix->f4) + 0.0f
            + psp_mul(y, matrix->f10) + psp_mul(z, matrix->f1C);
        const float new_z = psp_mul(x, matrix->f8) + 0.0f
            + psp_mul(y, matrix->f14) + psp_mul(z, matrix->f20);
        local_18 = bits_of(new_x);
        local_1C = bits_of(new_y);
        local_20 = bits_of(new_z);
        out->f0 = new_x;
        out->f8 = new_z;
        out->f4 = new_y;
        return;
    }
    for (u32 column = 0u; column < 3u; ++column) {
        const u32 offset = column * 4u;
        const float value = psp_mul(in->x, float_at(game, matrix + offset)) + 0.0f
            + psp_mul(in->y, float_at(game, matrix + 0xCu + offset))
            + psp_mul(in->z, float_at(game, matrix + 0x18u + offset));
        put_float(game, out + offset, value);
    }
}

} // namespace gt::game

