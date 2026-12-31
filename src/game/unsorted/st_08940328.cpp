// Structured rewrites of functions from 08940328 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08940328 {

using namespace gt::game::structured;

} // namespace st_08940328
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08940328;

// Configures the record writer (argument 0) from the source bytes (argument 1) and the owner (argument 2): six fields
// through 0x089448AC, then, when the target's byte +3 is zero, rebuilds its flags byte +7.
GT_FUNCTION(0x08940328u, configure_balance_values, Void, (Game &game, Ptr<Car> writer, Ptr<Object_08940218_1> source, Ptr<Object_088A6068_1> owner)) {
    GT_FRAME(0x30u);
    s32 byte6 = source->f6;
    const Ptr<CarState> target = writer->state;
    const Ptr<World> object = writer->world;
    s32 byte3 = source->f3;
    s32 byte2 = source->f2;
    if (func_0895B58C(game, owner) != 0u) byte6 = 0;
    u32 enabled = byte3 != 0 ? 1u : 0u;
    if (get_mode_code(game, object) != 0u) {
        enabled = 0u;
        byte3 = 0;
        byte2 = 0;
    }
    set_balance_value(game, writer, 3u, enabled);
    set_balance_value(game, writer, 1u, static_cast<u32>(owner->balance_value_1));
    const u32 count = step_clamped_level(game, owner);
    set_balance_value(game, writer, 2u, count);
    set_balance_value(game, writer, 5u, static_cast<u32>(owner->balance_value_5));
    set_balance_value(game, writer, 6u, static_cast<u32>(owner->balance_value_6));
    set_balance_value(game, writer, 4u, static_cast<u32>(owner->balance_value_4));
    const Ptr<u8> flags = address_of(target->option_flags);
    const s32 locked = target->balance_mode;
    *flags = 0u;
    if (locked != 0) return;
    if (byte2 != 0) *flags = 1u;
    if (byte3 != 0) *flags |= 4u;
    const u32 mode = g_08CDE685;
    u32 result = 1u;
    bool set_bit = false;
    switch (mode) {
    case 0u:
        break;
    case 1u:
        set_bit = byte2 != 0;
        break;
    case 2u:
        set_bit = byte3 != 0;
        break;
    case 3u:
        set_bit = true;
        break;
    case 4u:
        result = func_089499F8(game, pointer_cast<Object_0893C2C0>(owner));
        set_bit = result != 0u;
        break;
    default:
        result = 4u;
        break;
    }
    if (set_bit) {
        result = *flags | 2u;
        *flags = result;
    }
    if (byte6 != 0) {
        const u32 first = *flags;
        *flags = first | 8u;
        if (byte6 == 1) *flags = first | 0x48u;
        const u32 second = *flags;
        result = second | 0x10u;
        *flags = result;
        if (byte6 == 1) {
            result = second | 0x50u;
            *flags = result;
        }
    }
}

// Builds a new record (0x08955300) for the object (argument 0): scale 1.0 at +0x5C, zeroed fields +0xA4..+0xB9, then
// sets +0xB4, +0xB9, +0x5C and +0xB0 from the block at word(object) + 0x64 as 0x0895EA38 / 0x0895EA44 say.
GT_FUNCTION(0x08940A98u, reset_wheel_record, Void, (Game &game, Ptr<Car> object, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08940A98_record> record = get_indexed_state_member(game, object, index);
    record->f5C = 1.0f;
    record->fA4 = 0u;
    record->fA8 = 1.0f;
    record->fB4 = 0.0f;
    record->fB9 = 0u;
    record->fB8 = 0u;
    record->fAC = 0u;
    record->fB0 = 0.0f;
    const Ptr<World> block = object->world;
    const Ptr<Object_0895E63C> source = address_of(block->wheel_record);
    if (func_0895EA38(game, source) != 0u) {
        record->fB4 = block->wheel_record.negative_slip_threshold;
        if (func_0895EA44(game, source) == 0u) {
            if (record->fB4 < 0.0f) {
                record->fB9 = 0xC1u;
            } else {
                record->fB9 = 0u;
            }
        }
        record->f5C = 1.0f - source->reduction_factor;
    }
    if (func_0895EA44(game, source) != 0u) {
        const float value = source->low_value;
        record->fB0 = value;
        if (value < 0.0f) {
            record->fB9 = 0xC1u;
        } else {
            record->fB9 = 0u;
        }
        record->f5C = psp_mul(record->f5C, 1.0f - source->scaling_reduction);
    }
}

// From the mode byte +0x510 and the speeds of the car at object + 8 decides a direction (0 or 1) and, when the byte
// +0x5F8 asks for a change, calls 0x0895DCAC(object, direction) and may mark +0x5F9 with 2.
GT_FUNCTION(0x0894A01Cu, update_drive_direction, Void, (Game &game, Ptr<Car> object)) {
    GT_FRAME(0x10u);
    const Ptr<CarState> car = object->state;
    const s32 mode = car->drive_direction;
    const u32 current = car->gear;
    u32 direction = 0u;
    if (mode == 0) {
        const float speed = car->speed;
        if (float_of(0x3E8E38E4u) < speed || 0.0f < car->throttle_input) {
            direction = 1u;
        } else if (!(speed < float_of(0xBE8E38E4u))) {
            return;
        }
    }
    if (direction == 1u ? current != 0u : current == 0u) return;
    func_0895DCAC(game, object, direction);
    const u32 marked = func_0895BBC4(game, address_of(object->record->vehicle_state));
    if (marked != 0u) car->f5F9 = 2u;
}

} // namespace gt::game

