// Structured rewrites of functions from 088FB338 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088FB338 {

using namespace gt::game::structured;

// Builds three components in a0 from the pair at a1 / a2 and the parameter f12: the component at index a3 is the
// parameter itself, the others are the linear combination of the two arrays. v0 ends as 2 (the last index compared).
void func_088FB338(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    const float parameter = float_argument(ctx, 0);
    const u32 offset = index << 2;
    const float a = float_at(rt, offset + first);
    const float b = float_at(rt, offset + second);
    const float inverse = 1.0f / (b - a);
    const float weight_first = inverse * (b - parameter);
    const float weight_second = inverse * (parameter - a);
    for (u32 k = 0u; k < 3u; ++k) {
        float component = parameter;
        if (index != k) {
            component = psp_mul(weight_first, float_at(rt, first + k * 4u)) + psp_mul(weight_second, float_at(rt, second + k * 4u));
        }
        put_float(rt, out + k * 4u, component);
    }
    give(ctx, 2u);
}

} // namespace st_088FB338
} // namespace gt::game

GT_DECOMP(0x088FB338u, gt::game::st_088FB338::func_088FB338, gt::ReturnKind::Word);
