// Structured rewrites of functions from 0886A804 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/types/0886.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Resets the object's table at +0x4240, reinitializes its part at +0x4238 and +0x4210, then tail-calls 0x08875138(self + 8).
GT_FUNCTION(0x0886A804u, func_0886A804, Void, (Game &game, Ptr<Object_0886A804> self)) {
    {
        GT_FRAME(0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        remove_named_objects_and_set_state(game, address_of(self->f4238));
        self->method_table = methods_08CBF6E8;
        Class_08CBF748_destroy(game, address_of(self->f4238));
        LightMutex_delete_mutex(game, self + 0x4210u);
    }
    destroy_owner_subobject(game, address_of(self->owner_subobject));
}

} // namespace gt::game
