// Structured rewrites of functions from 089C3CF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Scales f12 by 0.017453293 (0x3C8EFA35), asks 0x08B49F68 for a factor and adds factor * (self[0], self[4]) to
// (self[0xC], self[0x10]); angle_degrees = factor * y (psp_mul keeps inf*0 as the PSP NaN).
GT_FUNCTION(0x089C3CF0u, shear_second_axis_by_angle, Void, (Game &game, Ptr<Object_089C3CF0> self, float angle_degrees)) {
    GT_FRAME(0x10u);
    const float angle = psp_mul(angle_degrees, float_of(0x3C8EFA35u));
    const float scale = compute_tangent(game, angle);
    const float x = self->m00;
    const float y = self->m01;
    const float vx = self->m10;
    const float vy = self->m11;
    const float dx = psp_mul(scale, x);
    const float dy = psp_mul(scale, y);
    self->m10 = vx + dx;
    self->m11 = vy + dy;
}

} // namespace gt::game
