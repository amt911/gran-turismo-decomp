// Structured rewrites of functions from 088F6AE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F6AE4 {

using namespace gt::game::structured;

// Writes the normalised direction of (x, y, z) at +0..+8 into +0x10..+0x18 (1, 0, 0 when the horizontal length is zero)
// and returns f0 = x*x + z*z + y*y.
void func_088F6AE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vec = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u},
                                        {23u, 0x1Cu}, {24u, 0x20u}, {25u, 0x24u}});
    const float x = float_at(rt, vec);
    const float y = float_at(rt, vec + 4u);
    const float z = float_at(rt, vec + 8u);
    const float planar = std::sqrt(x * x + z * z);
    const float sum = planar * planar + y * y;
    const float length = std::sqrt(sum);

    float out_10 = 1.0f;
    float out_14 = 0.0f;
    float out_18 = 0.0f;
    if (planar != 0.0f) {
        const float angle = call_float(rt, ctx, 0x088F7A88u, {}, {x, z});
        const float first_part = call_float(rt, ctx, 0x08B662C4u, {}, {angle});
        const float second_part = call_float(rt, ctx, 0x08B66524u, {}, {angle});
        if (planar < y) {
            const float d = y / length;
            const float s = std::sqrt(1.0f - d * d);
            out_10 = d;
            out_14 = first_part * s;
            out_18 = second_part * s;
        } else {
            const float e = planar / length;
            const float s = std::sqrt(1.0f - e * e);
            out_10 = y < 0.0f ? -s : s;
            out_14 = first_part * e;
            out_18 = second_part * e;
        }
    }
    give_float(ctx, sum);
    put_float(rt, vec + 0x18u, out_18);
    put_float(rt, vec + 0x10u, out_10);
    put_float(rt, vec + 0x14u, out_14);
}

} // namespace st_088F6AE4
} // namespace gt::game

GT_DECOMP(0x088F6AE4u, gt::game::st_088F6AE4::func_088F6AE4, gt::ReturnKind::Word);
