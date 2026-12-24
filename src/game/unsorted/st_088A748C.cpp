// Structured rewrites of functions from 088A748C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A748C {

using namespace gt::game::structured;

// Tails to 0x08957930(object, self[0x34]) where object = self[0xC]; without one returns 0 in v0 and 0.0 in f0.
void func_088A9060(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0xCu);
    if (object == 0u) {
        give(ctx, 0u);
        give_float(ctx, 0.0f);
        return;
    }
    tail_call(ctx, 0x08957930u, {object, bits_of(float_at(rt, self + 0x34u))});
}

} // namespace st_088A748C
} // namespace gt::game

GT_DECOMP(0x088A9060u, gt::game::st_088A748C::func_088A9060, gt::ReturnKind::Float);
