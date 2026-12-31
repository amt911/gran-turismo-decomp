// Structured rewrites of functions from 08A25D14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D69.hpp"
#include "gt/types/08A2.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With count > 0: takes the object at *ptr (checked when null), calls its virtual at +0x54 and passes the result
// and 0.5 as a float to new_float_object with a frame slot; that slot goes to self (holder_reset unless it is self)
// and is released.
GT_FUNCTION(0x08A25D14u, MUnit_GetTorqueForDisplayF, Void, (Game &game, u32 self, s32 count, Ptr<Object_08A25D14_2> ptr)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (count <= 0) return;
    const Ptr<Object_08A25D14_object> object = ptr->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const float speed = call_pointer(game, object->method_table->f54, {object}).f0;
    const float torque = UnitSystem_get_torque_for_display(game, &g_unit_system, speed);
    adhoc_new_float_object(game, address_of(local_0), torque + 0.5f);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
