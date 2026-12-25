// Structured rewrites of functions from 089C3CF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C3CF0 {

using namespace gt::game::structured;

// Scales f12 by 0.017453293 (0x3C8EFA35), asks 0x08B49F68 for a factor and adds factor * (self[0], self[4]) to
// (self[0xC], self[0x10]); f0 = factor * y (psp_mul keeps inf*0 as the PSP NaN).
void func_089C3CF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const float angle = psp_mul(float_argument(ctx, 0), float_of(0x3C8EFA35u));
    const float scale = call_float(rt, ctx, 0x08B49F68u, {}, {angle});
    const float x = float_at(rt, self);
    const float y = float_at(rt, self + 4u);
    const float vx = float_at(rt, self + 0xCu);
    const float vy = float_at(rt, self + 0x10u);
    const float dx = psp_mul(scale, x);
    const float dy = psp_mul(scale, y);
    put_float(rt, self + 0xCu, vx + dx);
    put_float(rt, self + 0x10u, vy + dy);
    give_float(ctx, dy);
}

} // namespace st_089C3CF0
} // namespace gt::game

GT_DECOMP(0x089C3CF0u, gt::game::st_089C3CF0::func_089C3CF0, gt::ReturnKind::Word);
