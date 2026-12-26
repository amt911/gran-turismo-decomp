// Structured rewrites of functions from 089C3CF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089C.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Scales f12 by 0.017453293 (0x3C8EFA35), asks 0x08B49F68 for a factor and adds factor * (self[0], self[4]) to
// (self[0xC], self[0x10]); f0 = factor * y (psp_mul keeps inf*0 as the PSP NaN).
GT_FUNCTION(0x089C3CF0u, func_089C3CF0, Void, (Game &game, u32 self, float f0)) {
    Frame frame(game, 0x10u);
    const float angle = psp_mul(f0, float_of(0x3C8EFA35u));
    const float scale = func_08B49F68(game, angle);
    const float x = float_at(game, self);
    const float y = float_at(game, self + 4u);
    const float vx = float_at(game, self + 0xCu);
    const float vy = float_at(game, self + 0x10u);
    const float dx = psp_mul(scale, x);
    const float dy = psp_mul(scale, y);
    put_float(game, self + 0xCu, vx + dx);
    put_float(game, self + 0x10u, vy + dy);
}

} // namespace gt::game
