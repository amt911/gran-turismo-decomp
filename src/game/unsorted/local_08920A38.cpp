// Functions that share the helpers of this file.
#include "gt/globals/08CDD.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

// The replay camera's roll: apply_dead_zone of the view's two values (virtuals +0x10 / +0x14) and a bank of pi/2, 0 or -pi/2 by its
// flags 8 / 16, eased into self+0xC (12 x 0x08CDDD68 per step, taken directly at 0 or past pi/2) and applied to matrix, mirrored
// when the car's +0x24C is set; a non-zero roll sets the car's +0x24D.
GT_FUNCTION(0x08920A38u, Class_08CC5F60_apply_camera_roll, Void, (Game &game, Ptr<Object_0892020C> self, u32 matrix)) {
    constexpr float kHalfPi = float_of(0x3FC90FDBu);
    GT_FRAME(0x20u);
    const u32 view = func_089260EC(game, pointer_cast<Object_089260EC>(self->f8));
    float bank = kHalfPi;
    if (call_virtual(game, view, 8u, {view, 8u}).v0 == 0u) bank = 0.0f;
    if (call_virtual(game, view, 8u, {view, 16u}).v0 != 0u) bank = float_of(0xBFC90FDBu);
    const float value = call_virtual(game, view, 16u, {view}).f0;
    const float width = call_virtual(game, view, 20u, {view}).f0;
    const float target = apply_dead_zone(game, value, float_of(0xBFC8EF16u), bank, width);
    if (target != 0.0f) self->f8->f24C[1u] = 1u;
    float roll = target;
    if (kHalfPi <= std::fabs(target) || target == 0.0f) {
        self->camera_roll = target;
    } else {
        const float current = self->camera_roll;
        roll = current + psp_mul(target - current, psp_mul(g_frame_step, 12.0f));
        self->camera_roll = roll;
    }
    if (self->f8->f24C[0u] != 0u) roll = -roll;
    frame.close();
    rotate_about_y(game, matrix, roll);
}

// Destroys the 16-byte elements [first, last) in order: each holds two shared-pointer control blocks, at +0xC and then +4,
// released one after the other (a null one is skipped).
GT_FUNCTION(0x08B8FE44u, destroy_shared_entry_range_2, Void, (Game &game, Ptr<Object_088E884C_1> first, u32 last, u32)) {
    GT_FRAME(0x20u);
    for (u32 element = first; element != last; element += 0x10u) {
        release_block(game, word(game, element + 0xCu));
        release_block(game, word(game, element + 4u));
    }
}

} // namespace gt::game
