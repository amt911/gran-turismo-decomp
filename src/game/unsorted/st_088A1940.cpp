// Structured rewrites of functions from 088A1940 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x0894DAD0 with the object stored at this+0x54 and the second argument (sample) as the new a1.
GT_FUNCTION(0x088A1940u, func_088A1940, Word, (Game &game, Ptr<Object_08891080_2> self, u32, u32 sample)) {
    const Ptr<World> object = self->world;
    return update_active_entry_forces(game, object, sample);
}

// Tail call to 0x088A258C with the object stored at this+0x3C and a2 cleared to 0.
GT_FUNCTION(0x088A26D4u, func_088A26D4, Word, (Game &game, Ptr<Object_08891080_2> self, u32 index)) {
    const Ptr<Object_088A11F8> object = self->record_map;
    return set_record_value(game, object, index, 0u);
}

// Calls 0x088A26E0 with this, the key and a pointer to a small struct on the stack: the value (count?) at +4, zero bytes at +8/+9 and 0 at +0.
GT_FUNCTION(0x088A2898u, create_car_with_value, Word, (Game &game, Ptr<Object_08891080_2> self, u32 key, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(4u), value);
    put8(game, frame.at(8u), 0u);
    put8(game, frame.at(9u), 0u);
    const u32 args = frame.at(0u);
    put(game, args, 0u);
    return create_car_in_free_slot(game, self, key, args);
}

// Returns 0x088AB5B4(this+0x1E4, other+0x1E4) when this+0x1E4 is set (the other value is 0 if object is null), otherwise 0.
GT_FUNCTION(0x088A36C0u, is_pair_flag_set_2, Word, (Game &game, Ptr<Object_088A36C0> self, Ptr<Object_088A36C0_1> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088AB4A4> mine = self->pair_object;
    u32 result = 0u;
    if (mine != 0u) {
        const Ptr<Object_088AB4A4_1> other = object != 0u ? Ptr<Object_088AB4A4_1>(object->pair_object) : nullptr;
        result = is_pair_flag_three_set(game, mine, other);
    }
    return result;
}

// Resets the part at this+0x270 (0x088AB024, 0x088AA698), clears this+0x18 and returns 1.
GT_FUNCTION(0x088A3750u, Class_08CC29A8_reset_and_detach_car, Word, (Game &game, Ptr<Object_088A3654> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {17u, 4u}, {31u, 8u}});
    const Ptr<Object_088AA698> part = self + 0x270u;
    func_088AB024(game, part);
    destroy_both_members(game, part);
    self->car = 0u;
    return 1u;
}

// Returns the float from the object at this+0x18 via 0x08945F2C, or -1.0f when there is none.
GT_FUNCTION(0x088A3B60u, Class_08CC29A8_get_car_scaled_value, Float, (Game &game, Ptr<Object_088A3654> self, u32 query)) {
    const Ptr<Car> object = self->car;
    if (object != 0u) return get_scaled_value_or_difference(game, object, query);
    return -1.0f;
}

// Forwards to 0x089444F8(object at this+0x18, total and the two outputs) when it exists; otherwise stores 0 in both outputs and returns 0.
GT_FUNCTION(0x088A3BACu, get_balance_and_limits_2, Word, (Game &game, Ptr<Object_088A3B8C> self, u32 total, Ptr<u32> first_out, Ptr<u32> second_out)) {
    const Ptr<Car> car = self->car;
    if (car != 0u) {
        return get_balance_and_limits(game, car, total, first_out, second_out);
    }
    *second_out = 0u;
    *first_out = 0u;
    return 0u;
}

// Returns the sign bit of the signed byte at +0x2F of 0x0893C780(object at this+0x18), or 0 when there is no object.
GT_FUNCTION(0x088A3E80u, Class_08CC29A8_is_entry_high_bit_set, Word, (Game &game, Ptr<Object_088A3654> self, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Car> member = self->car;
    u32 result = 0u;
    if (member != 0u) {
        const Ptr<Object_088A3E80_object> object = func_0893C780(game, member, index);
        result = static_cast<u32>(object->flags) >> 31;
    }
    return result;
}

} // namespace gt::game
