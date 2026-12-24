// Structured rewrites of functions from 088B859C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088B859C_r378 {

using namespace gt::game::structured;

// Leaf: a1 points to a state pointer; with the state it stores (at+0x1404 + at+0x1408) / at+0x13CC into a0+0x44 and, when
// the byte at+0x140F is 7, (at+0x141C * 0.8) / at+0x13CC into a0+0x48, else 0.
void func_088BB3F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 state = word(rt, argument(ctx, 1));
    const float scale = float_at(rt, state + 0x13CCu);
    put_float(rt, self + 0x44u, (float_at(rt, state + 0x1404u) + float_at(rt, state + 0x1408u)) / scale);
    float value = 0.0f;
    if (u8_at(rt, state + 0x140Fu) == 7u) {
        value = (float_at(rt, state + 0x141Cu) * float_of(0x3F4CCCCDu)) / float_at(rt, state + 0x13CCu);
    }
    put_float(rt, self + 0x48u, value);
    give(ctx, 7u);
}

} // namespace st_088B859C_r378
} // namespace gt::game

GT_DECOMP(0x088BB3F8u, gt::game::st_088B859C_r378::func_088BB3F8, gt::ReturnKind::Word);
