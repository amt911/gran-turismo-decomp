// Structured rewrites of functions from 08945664 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08945664 {

using namespace gt::game::structured;

// The value of 0x08945EF8, scaled by 0.625 when the word at 0x08D6950C is 1.
void func_08945F2C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    float value = call_float(rt, ctx, 0x08945EF8u, {argument(ctx, 0)});
    if (word(rt, 0x08D6950Cu) == 1u) value = value * 0.625f;
    give_float(ctx, value);
}

} // namespace st_08945664
} // namespace gt::game

GT_DECOMP(0x08945F2Cu, gt::game::st_08945664::func_08945F2C, gt::ReturnKind::Float);
