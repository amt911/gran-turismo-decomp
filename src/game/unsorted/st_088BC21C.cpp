// Structured rewrites of functions from 088BC21C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BC21C {

using namespace gt::game::structured;

namespace {

// A tail call with one float argument in f12.
static void float_call_tail_531(AllegrexContext &ctx, float value, u32 target, std::initializer_list<u32> arguments) {
    ctx.fpr[12] = value;
    tail_call(ctx, target, arguments);
}

} // namespace

} // namespace st_088BC21C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088BC21C;

// a0 = self (state = self[0x24], object = self[0x2C]): countdown at state+0xA3. When state bytes 0xF and 0x6D are zero and
// state[0x6E] < 60, an odd word at object raises the count up to 180 while the squared distance between object and
// self[8] reaches 10000, otherwise lowers it; reaching zero (or an early exit) zeroes it and tail-calls 088BB5A0(state).
GT_FUNCTION(0x088BC21Cu, update_distance_countdown, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    const Ptr<Object_088BB57C> state = self->state;
    const Ptr<Object_088B8F38_1> object = self->f2C;
    if (state->mode != 0u) {
        state->fA3 = 0u;
        advance_second_random_seed(game, state);
        return;
    }
    if (state->f6D != 0u) {
        state->fA3 = 0u;
        advance_second_random_seed(game, state);
        return;
    }
    if (state->distance_count >= 0x3Cu) {
        state->fA3 = 0u;
        advance_second_random_seed(game, state);
        return;
    }
    if ((object->flags & 1u) != 0u) {
        const Ptr<Object_088BC000_result> other = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
        const float across = object->start_x - other->x;
        const float along = object->start_z + other->y;
        const float distance2 = across * across + along * along;
        if (10000.0f <= distance2) {
            const u32 count = state->fA3;
            if (count < 180u) {
                state->fA3 = count + 1u;
                return;
            }
            return;
        }
    }
    const u32 count = state->fA3;
    if (count != 0u) {
        state->fA3 = count - 1u;
        if (count != 1u) return;
    }
    advance_second_random_seed(game, state);
}

} // namespace gt::game
