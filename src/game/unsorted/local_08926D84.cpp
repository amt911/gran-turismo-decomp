// Functions that share the helpers of this file.
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Polls the level (0x08B1ED60 / 0x08B1EFF8) and eases the object's +4 value towards its +8 target; returns +4 times 0.00390625.
// With the byte at 0x08CF28AC set it only returns the scaled +4. Every third call with a loud level polls again for a new target,
// and a requested value above 1.0 forces the target to 256.0.
GT_FUNCTION(0x08926D84u, Class_08CC6150_step_random_eased_value, Float, (Game &game, Ptr<Object_089264E8> self, float requested)) {
    GT_FRAME(0x20u);
    const float level = convert_bits_to_unit_float(game, step_random_state(game, &g_08CF28A8));
    if (g_frozen_flag != 0u) return psp_mul(self->f4, float_of(0x3B800000u));
    const u32 counter = self->counter;
    const bool loud = float_of(0x3F55F92Du) < level;
    if (signed_of(counter) < 2) {
        self->counter = counter + 1u;
    } else {
        self->counter = 0u;
        if (loud) {
            const float fresh = convert_bits_to_unit_float(game, step_random_state(game, &g_08CF28A8));
            self->f8 = psp_mul(fresh, float_of(0x43800000u));
        }
    }
    if (1.0f < requested) self->f8 = float_of(0x43800000u);
    const float top = self->f8;
    const float base = self->f4;
    integrate_value_in_substeps(game, pointer_cast<Object_08926564>(self), top - base);
    const float increment = psp_mul(self->rate, g_frame_step);
    const float total = self->f4 + increment;
    self->f4 = total;
    return psp_mul(total, float_of(0x3B800000u));
}

// Places entry `index` of `list` at `position` (z negated) with the heading rotation[1], advanced by `steps` steps when positive.
// Does nothing when the index is out of range or the system (0x0894CF40) is not ready.
GT_FUNCTION(0x0894D484u, place_entry_at_pose, Void, (Game &game, Ptr<World> list, u32 index, Ptr<Vector3> position, Ptr<Object_088A1D84_3> rotation, u32 steps)) {
    GT_FRAME(0x20u);
    if (signed_of(index) >= signed_of(list->car_slot_count)) return;
    const Ptr<Object_08BDFFB0> system = static_cast<u32>(func_0894CF40(game, list, index));
    if (system->f4 == 0u) return;
    system->present = 0u;
    // a1 is not set for the placing call: it is passed on as this call leaves it.
    const GuestResult found = call_address(game, 0x0894CFF8u, {list, index});
    const Ptr<Car> object = found.v0;
    const float z = -position->z;
    const float y = position->y;
    const float heading = rotation->heading;
    const float x = position->x;
    reset_at_pose(game, object, found.a1, 0xFFFFFFFFu, 0xFFFFFFFFu, 0u, x, z, y, heading);
    func_089559B8(game, object, 0.0f);
    if (signed_of(steps) > 0) reset_state_at_speed(game, object, static_cast<float>(signed_of(steps)) * float_of(0x3E8E38E4u));
    func_08945EE8(game, object);
    fill_telemetry_record(game, object);
    save_interpolation_snapshot(game, object);
    advance_and_wrap_angles(game, object);
    clear_entry_and_notify_listener(game, list, index);
}

} // namespace gt::game
