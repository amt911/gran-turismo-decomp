// Structured rewrites of functions from 088BEB4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BEB4C {

using namespace gt::game::structured;

namespace {

// The extents of the box at `matrix` (its 3x3 rotation part at +0x0C..+0x38), centered on (origin_x, origin_z).
struct BoxExtents_532 {
    float hi_x, lo_x, hi_z, lo_z;
};

} // namespace

} // namespace st_088BEB4C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088BEB4C;

// Scale factor of the object `self` (a0) for `scale` (f12): asks 0x088BE9C4(self, frame.at(0)); when it answers 0 the
// scale is added to 0x088BB5C4(self->0x24, f(inner+0xE4), f(inner+0xF0)) with inner = self->0x14, otherwise
// 0x088BB5EC(self->0x24, frame.at(0)) is clamped to [-1, 1], multiplied by inner->0x28C and added to scale (min 0.1).
GT_FUNCTION(0x088BEB4Cu, apply_random_variation, Float, (Game &game, Ptr<Object_088BBA00_1> self, float scale)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    const Saved saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const Ptr<Object_088BB4B8_1> inner = self->settings;
    const u32 flag = get_lap_based_factor(game, self, &local_0);
    if (flag == 0u) {
        const float first = evaluate_curve_by_bisection(game, address_of(inner->first_curve), scale);
        const float second = evaluate_curve_by_bisection(game, address_of(inner->second_curve), scale);
        const float sum = lerp_by_random_value(game, self->state, first, second);
        return scale + sum;
    }
    const float value = get_scaled_random_offset(game, self->state, local_0);
    float clamped = value;
    if (clamped < -1.0f) clamped = -1.0f;
    else if (1.0f < clamped) clamped = 1.0f;
    float result = clamped * inner->f28C + scale;
    if (result < 0.1f) result = 0.1f;
    return result;
}

// 0.01 times byte 0 of the 4-byte table entry (v0 from 0x088C49F0(self) + 4 * byte at record->0x96, record = self->0x18).
GT_FUNCTION(0x088C4A40u, get_first_table_fraction, Float, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const Ptr<u8> base = func_088C49F0(game);
    const Ptr<Object_088BB664_1> record = self->point;
    const u32 value = u8_at(game, base + record->table_index * 4u);
    return static_cast<float>(static_cast<s32>(value)) * 0.01f;
}

// 0.01 times byte 1 of the 4-byte table entry (v0 from 0x088C49F0(self) + 4 * byte at record->0x96, record = self->0x18).
GT_FUNCTION(0x088C4A90u, get_second_table_fraction, Float, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const Ptr<Object_088C4A90_base> base = func_088C49F0(game);
    const Ptr<Object_088BB664_1> record = self->point;
    const u32 value = base[record->table_index].f1;
    return static_cast<float>(static_cast<s32>(value)) * 0.01f;
}

// 0.01 times byte 2 of the 4-byte table entry (v0 from 0x088C49F0(self) + 4 * byte at record->0x96, record = self->0x18).
GT_FUNCTION(0x088C4AE0u, get_third_table_fraction, Float, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const Ptr<Object_088C4AE0_base> base = func_088C49F0(game);
    const Ptr<Object_088BB664_1> record = self->point;
    const u32 value = base[record->table_index].f2;
    return static_cast<float>(static_cast<s32>(value)) * 0.01f;
}

// Calls the virtual function at slot 0x50 of the object in a1, with (object, a2, a0, 8): a0 goes to the third
// argument, a2 to the first.
GT_FUNCTION(0x088C5088u, call_virtual_with_eight, Word, (Game &game, u32 first, u32 object, u32 second)) {
    return call_slot(game, object, 0x50u, {object, second, first, 8u}).v0;
}

} // namespace gt::game
