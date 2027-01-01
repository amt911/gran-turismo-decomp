// Structured rewrites of functions from 08947C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC6.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Records two bytes on the object (at +0x16 and +0x17) and sets its byte at +3 to 2 when the signed byte there is below 2.
GT_FUNCTION(0x08948B54u, set_two_bytes_and_raise_level, Void, (Game &game, Ptr<Object_08948B54> object, u32 first, u32 second)) {
    const s32 level = object->level;
    object->f16 = first;
    const bool below = level < 2;
    object->f17 = second;
    if (!below) {
        return;
    }
    object->level = 2u;
}

// Scales the float pair of the object at car+8 by f12: the flag byte at +0x579 selects whether the sum is the pair
// (flag clear, while the signed half at +0x58E is below the limit at cfg+0xCC) or the pair minus the limit and 0x1F4
// (flag set); the scaled sum minus the float at +0x590 (f13) goes to 0x0894BFF4 with car = cfg and a1 = self.
GT_FUNCTION(0x08949128u, apply_limiter_with_hysteresis, Float, (Game &game, Ptr<Car> car, float factor)) {
    const Ptr<CarState> self = car->state;
    const Ptr<Object_0894BFA0> cfg = address_of(car->record->engine);
    const s32 half = self->rpm_limit;
    bool sum = false;
    if (self->limiter_flag == 0u) {
        if (half < static_cast<s32>(cfg->limit)) {
            sum = true;
        } else {
            self->limiter_flag = 1u;
        }
    } else {
        const u32 threshold = cfg->limit - 0x1F4u;
        if (half < static_cast<s32>(threshold)) {
            self->limiter_flag = 0u;
            sum = true;
        }
    }
    float scaled = 0.0f;
    const float second = self->extra_torque;
    if (sum) {
        scaled = psp_mul(self->engine_torque + second, factor);
    }
    scaled = scaled - second;
    const float extra = self->engine_speed;
    return apply_soft_limit_curve(game, cfg, scaled, extra);
}

// Returns the float of the table at [a0+0xC]+0x270 entry n * +0x58 times the scale 0x08949D40(a0), where n is the byte
// at [a0+8]+0x5F8 (clamped to 1 when 0x0895BBB4(table) is nonzero); a value that is not positive becomes 0.
GT_FUNCTION(0x0894A0DCu, get_scaled_gear_ratio, Float, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}, {52u, 0x10u}});
    const Ptr<Object_0893EB08> table = address_of(self->record->vehicle_state);
    const float scale = select_value_by_drive_kind(game, self);
    const Ptr<CarState> record = self->state;
    u32 index = record->gear;
    if (func_0895BBB4(game, table) != 0u && index > 1u) index = 1u;
    const float scaled = scale * table->gear_ratios[index];
    const float result = scaled <= 0.0f ? 0.0f : scaled;
    return result;
}

// Fills the 16-byte settings record at a0 with its defaults (0x7F, 0, 1, 0, 1, 2, 0, 0, 0, 0, 0xFF, 1, 0, 0, 0, 0).
GT_FUNCTION(0x0894BEFCu, set_default_settings, Word, (Game &game, Ptr<u8> self)) {
    static constexpr u8 kDefaults[16]{0x7F, 0, 1, 0, 1, 2, 0, 0, 0, 0, 0xFF, 1, 0, 0, 0, 0};
    for (u32 i = 0u; i < 16u; ++i) self[i] = kDefaults[i];
    return 0xFFFFFFFFu;
}

// Clears a0+8; with an array at a0+4 (its count at array-4, elements of 0x2100 bytes whose first word is a vtable),
// calls the virtual destructor (slot 0) of each element from the last to the first until a0+4 equals the element just
// destroyed, then frees the block with 0x08B61FC0(last - 8) and clears a0+4.
GT_FUNCTION(0x0894CE2Cu, destroy_element_array_2, Void, (Game &game, Ptr<Object_0894CE2C> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const Ptr<Object_0894CE2C_array> array = self->f4;
    self->f8 = 0u;
    if (array == 0u) return;
    const u32 count = word(game, array - 4u);
    const Ptr<Object_0894CE2C_array> end = array + count * 0x2100u;
    Ptr<Object_0894CE2C_array> element = end - 0x2100u;
    Ptr<Object_0894CE2C_array> last = end;
    if (array != end) {
        for (;;) {
            const Ptr<u32> vtable = element->vtable;
            last = element;
            call_pointer(game, *vtable, {element});
            if (self->f4 == last) break;
            element = last - 0x2100u;
        }
    }
    operator_delete_array(game, last - 8u);
    self->f4 = 0u;
}

// Sets the vtable at a0 to 0x08CC6818 and, with a member at a0+4, tail-calls 0x0894CE2C(a0, member).
GT_FUNCTION(0x0894CEF8u, Class_08CC6818_destroy, Void, (Game &game, Ptr<World> self)) {
    const Ptr<Object_08BDFFB0> member = self->elements;
    self->method_table = methods_08CC6818;
    if (member != 0u) destroy_element_array_2(game, pointer_cast<Object_0894CE2C>(self));
}

// Sets the vtable at a0 to 0x08CC6818 and, with a member at a0+4, tail-calls 0x0894CE2C(a0, member).
GT_FUNCTION(0x0894CF1Cu, destroy_element_array_member, Void, (Game &game, Ptr<World> self)) {
    const Ptr<Object_08BDFFB0> member = self->elements;
    self->method_table = methods_08CC6818;
    if (member != 0u) destroy_element_array_2(game, pointer_cast<Object_0894CE2C>(self));
}

// Classifies the state byte at +0x270 of the object 0x0894CF58 returns: 0..11 through the table at 0x08C8B3E8
// (0, 1, 3, 2, 4, 4, 4, 4, 2, 3, 2, 3), 2 for any other state.
GT_FUNCTION(0x0894D934u, classify_entry_type, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x0u}});
    const Ptr<Object_0894D934_object> object = get_entry_member_0c(game, self, index);
    const u32 state = object->state;
    static constexpr u32 kClass[12] = {0u, 1u, 3u, 2u, 4u, 4u, 4u, 4u, 2u, 3u, 2u, 3u};
    if (state < 12u) {
        return kClass[state];
    }
    return 2u;
}

// Mixes the value for `index` of `object` with x, y and the low byte of the flag argument: index < 2 gives x * [+0x1390] scaled by the side
// float +0x138 (the other side when x < 0); otherwise kind +0x146C = 1 gives -x * [+0x1468] scaled, 5 with the flag set gives y scaled,
// anything else 0; the offset float at +0x1398 + (index >> 1) * 4 is subtracted for an even index and added for an odd one.
GT_FUNCTION(0x0894E87Cu, compute_indexed_side_value, Float, (Game &game, Ptr<CarRecord> object, s32 index, u32 flag_word, float x, float y)) {
    const u32 flag = flag_word & 0xFFu;
    const u32 side = static_cast<u32>(index) & 1u;
    float value = 0.0f;
    if (index < 2) {
        const float scaled = x * object->scale;
        value = scaled * object->side_values[(x >= 0.0f) ? side : 1u - side];
    } else {
        const u32 kind = object->kind;
        if (kind == 1u) {
            const float scaled = -x * object->side_scale;
            value = scaled * object->side_values[(x >= 0.0f) ? side : 1u - side];
        } else if (kind == 5u) {
            if (flag != 0u) {
                value = y * object->side_values[(x >= 0.0f) ? side : 1u - side];
            }
        }
    }
    const float offset = object->angle_offset[index >> 1];
    return side == 0u ? value - offset : value + offset;
}

// Calls 0x0894E87C with the same object and index, a zero flag and y = 0.
GT_FUNCTION(0x0894E9B4u, func_0894E9B4, Float, (Game &game, Ptr<CarRecord> object, u32 index, float x)) {
    return compute_indexed_side_value(game, object, index, 0u, x, 0.0f);
}

} // namespace gt::game
