// Structured rewrites of functions from 089AA708 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF4.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089AA708 {

using namespace gt::game::structured;

} // namespace st_089AA708
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089AA708;

// Updates self's position channels (x at +0x74, y at +0x80, z at +0x8C) toward the targets at +0xE4/+0xE8/+0xEC with a step from dt,
// under the mutex 0x08CF4A2C; +0xC0, +0xFC, +0xFD, +0xFA must be set and +0x6D clear. z moves only once x and y arrived, then +0xFB is set.
GT_FUNCTION(0x089AA708u, move_position_toward_target, Void, (Game &game, Ptr<Object_089A8920> self, float dt)) {
    const u32 lock = data_position_pair_lock;
    {
        GT_FRAME(0x30u);
        add_seconds_as_ticks(game, self, dt);
        const u32 source = self->source;
        if (source == 0u) {
            return;
        }
        if (self->fFC == 0u || self->fFD == 0u) {
            return;
        }
        const u32 blocked = self->blocked;
        if (blocked != 0u) {
            return;
        }
        const u32 active = self->active;
        if (active == 0u) {
            return;
        }

        gt_libc_page_heap_heap_lock(game, lock);
        const Ptr<Object_089AA708_x_channel> x_channel = address_of(self->x_channel);
        const Ptr<Object_089AA708_y_channel> y_channel = address_of(self->y_channel);
        const float target_x = self->target_x;
        const float current_x = x_channel->f8;
        const float one = 1.0f;
        const float step = (dt * 60.0f) * float_of(0x3E666667u);
        const float target_y = self->target_y;
        const float current_y = y_channel->current_y;
        const float distance_x = std::fabs(target_x - current_x);
        const float distance_y = std::fabs(target_y - current_y);

        if (distance_x < one) {
            x_channel->f8 = target_x;
        } else {
            const float moved = approach_target_value_2(game, target_x, current_x, 8.0f, step);
            x_channel->f8 = moved;
        }
        x_channel->f0 = 0u;
        x_channel->f4 = 0u;

        if (distance_y < one) {
            const float arrived = self->target_y;
            y_channel->f0 = 0u;
            y_channel->current_y = arrived;
            y_channel->f4 = 0u;
        } else {
            const float from = self->target_y;
            const float moved = approach_target_value_2(game, from, y_channel->current_y, 8.0f, step);
            y_channel->current_y = moved;
            y_channel->f0 = 0u;
            y_channel->f4 = 0u;
        }

        if (distance_x < one && distance_y < one) {
            const Ptr<Object_08B29034> z_channel = address_of(self->z_channel);
            const float target_z = self->target_z;
            const float current_z = z_channel->z_position;
            if (std::fabs(target_z - current_z) < one) {
                z_channel->z_position = target_z;
                z_channel->f4 = 0u;
                z_channel->f0 = 0u;
                self->active = 0u;
            } else {
                blend_value_toward_target(game, z_channel, target_z, step);
            }
            self->fFB = 1u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game

