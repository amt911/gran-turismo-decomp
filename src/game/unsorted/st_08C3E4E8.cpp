// Structured rewrites of functions from 08C3E4E8 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08C468E4u, func_08C468E4, Void, (Game &game, u32 out, u32 matrix, u32 in)) {
    Frame frame(game, 0x30u);
    if (out == in) {
        const float x = float_at(game, out);
        const float y = float_at(game, out + 4u);
        const float z = float_at(game, out + 8u);
        const float new_x = psp_mul(x, float_at(game, matrix)) + 0.0f
            + psp_mul(y, float_at(game, matrix + 0xCu)) + psp_mul(z, float_at(game, matrix + 0x18u));
        const float new_y = psp_mul(x, float_at(game, matrix + 4u)) + 0.0f
            + psp_mul(y, float_at(game, matrix + 0x10u)) + psp_mul(z, float_at(game, matrix + 0x1Cu));
        const float new_z = psp_mul(x, float_at(game, matrix + 8u)) + 0.0f
            + psp_mul(y, float_at(game, matrix + 0x14u)) + psp_mul(z, float_at(game, matrix + 0x20u));
        put(game, frame.at(0x18u), bits_of(new_x));
        put(game, frame.at(0x1Cu), bits_of(new_y));
        put(game, frame.at(0x20u), bits_of(new_z));
        put_float(game, out, new_x);
        put_float(game, out + 8u, new_z);
        put_float(game, out + 4u, new_y);
        return;
    }
    for (u32 column = 0u; column < 3u; ++column) {
        const u32 offset = column * 4u;
        const float value = psp_mul(float_at(game, in), float_at(game, matrix + offset)) + 0.0f
            + psp_mul(float_at(game, in + 4u), float_at(game, matrix + 0xCu + offset))
            + psp_mul(float_at(game, in + 8u), float_at(game, matrix + 0x18u + offset));
        put_float(game, out + offset, value);
    }
}

} // namespace gt::game

