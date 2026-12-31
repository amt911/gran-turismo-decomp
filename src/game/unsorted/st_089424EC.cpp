// Structured rewrites of functions from 089424EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089424EC {

using namespace gt::game::structured;

} // namespace st_089424EC
} // namespace gt::game

namespace gt::game {

using namespace structured;

// For channel a1 (1..6) of the table object a0: when 0x089445D8 answers > 0, adds rate * a2 to the channel's signed level and
// stores the old limit if it is below that sum, else the larger of the sum and the channel's other limit.
GT_FUNCTION(0x0894499Cu, add_to_channel_level, Void, (Game &game, Ptr<Car> table, s32 channel, u32 weight)) {
    GT_FRAME(0x20u);
    const Ptr<CarState> levels = table->state;
    if (channel <= 0 || channel >= 7) return;
    if (signed_of(is_action_allowed(game, table, static_cast<u32>(channel))) <= 0) return;
    const u32 index = static_cast<u32>(channel) - 1u;
    const Ptr<Object_0894499C_cell> cell = levels + index;
    const u32 level = static_cast<u32>(cell->f540);
    const u32 rate = static_cast<u32>(s8_at(game, table_channel_rates + index));
    const s32 sum = signed_of(level + rate * weight);
    s32 limit, floor;
    if (index == 1u) {
        const Ptr<Object_0893EB08> record = address_of(table->record->vehicle_state);
        limit = signed_of(record->f17);
        floor = signed_of(record->channel_floor);
    } else {
        limit = table_channel_upper_limits[index];
        floor = table_channel_lower_limits[index];
    }
    const s32 larger = sum > floor ? sum : floor;
    cell->f540 = static_cast<u32>(limit < sum ? limit : larger);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089424EC;

// Gets the engine data from 0x08944A70, configures it and `rec` by `selection`, then continues in 0x089426C4.
GT_FUNCTION(0x08944100u, build_physics_with_engine_data, Void, (Game &game, Ptr<CarRecord> record, Ptr<Object_0893C2C0> rec, u32 torque_mode, u32 selection)) {
    u32 engine_data;
    {
        GT_FRAME(0x20u);
        engine_data = func_08944A70(game);
        load_parameters_once(game, engine_data, selection, (selection + 1u) != 0u ? 1u : 0u);
        apply_setting_defaults(game, rec, 0x7Fu, selection);
    }
    build_physics_from_record(game, record, rec, 0u, 0u, 0x7Fu, engine_data, torque_mode);
}

// For the four records of object a0: takes the length of the pair at +0x2C / +0x30, stores a 0..1 intensity at +0x70 and,
// when it is not zero, the result of 0x08B4A430(-first, second) at +0x28 (else 0).
GT_FUNCTION(0x08946C70u, compute_wheel_intensity_and_angle, Void, (Game &game, Ptr<Car> object)) {
    GT_FRAME(0x30u);
    const float slope = float_of(0x3ECCCCCDu);  // 0.4
    const float high = float_of(0x4031C71Du);   // 2.7778
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_08946C70_record> record = get_indexed_state_member(game, object, index);
        const float along = record->f30;
        const float across = record->f2C;
        const float length = sqrt_or_zero(game, across * across + along * along);
        float intensity = 1.0f;
        if (!(high <= length)) {
            const float low = float_of(0x3E8E38E4u);  // 0.2778
            intensity = length <= low ? 0.0f : (length - low) * slope;
        }
        record->f70 = intensity;
        float angle = 0.0f;
        if (!(intensity == 0.0f)) angle = compute_arctangent2(game, -across, along);
        record->angle = angle;
    }
}

// Adds the magnitudes of the float at +0x34 of records 0 and 1 of a0, stores a level derived from their mean at a1 and
// returns a quarter of the float at +0x5F4 of the car (word at a0 + 8).
GT_FUNCTION(0x08947918u, compute_first_pair_slip_factor, Float, (Game &game, Ptr<Car> object, Ptr<float> out)) {
    GT_FRAME(0x30u);
    const Ptr<CarState> car = object->state;
    float total = 0.0f;
    for (u32 index = 0u; index != 2u; ++index) {
        const Ptr<Object_08947918_record> record = get_indexed_state_member(game, object, index);
        float value = record->f34;
        if (value < 0.0f) value = -value;
        total = total + value;
    }
    *out = total * 0.5f * float_of(0x3C449BA5u) + float_of(0x3ECCCCCDu);
    return car->drive_torque * 0.25f;
}

// Adds `amount`, scaled by the global factor at 0x08CF2EC0, to the signed byte at +0x77D of the car's state, clamped to
// -100..100.
GT_FUNCTION(0x08947B50u, add_to_feedback_level, Void, (Game &game, Ptr<Car> car, float amount)) {
    const float factor = g_feedback_level_factor;
    const Ptr<Object_0893F010_base> block = address_of(car->state->f778);
    const u32 previous = static_cast<u32>(s8_at(game, block + 5u));
    const u32 delta = static_cast<u32>(gt::trunc_word(psp_mul(factor, amount)));
    const s32 sum = signed_of(previous + delta);
    s32 clamped = 100;
    if (sum < 101) clamped = sum < -100 ? -100 : static_cast<s8>(sum);
    put8(game, block + 5u, static_cast<u32>(clamped));
}

// Unless 0x0895E3F4(a0) answers -1, updates the state bytes +0x5F9 / +0x74F of the car at a0 + 8 from that answer and
// continues in 0x0895DCAC(a0, answer).
GT_FUNCTION(0x08949F44u, apply_requested_gear, Void, (Game &game, Ptr<Car> object)) {
    u32 wanted;
    {
        GT_FRAME(0x20u);
        const Ptr<CarState> car = object->state;
        wanted = get_requested_gear(game, object);
        if (wanted == 0xFFFFFFFFu) return;
        const u32 state = car->f5F9;
        if (state != 0u) {
            if (wanted == 0u || car->gear == 0u) {
                car->f5F9 = 2u;
            } else {
                const u32 answer = func_0895BBB4(game, address_of(object->record->vehicle_state));
                if (answer == 0u) car->f5F9 = 3u;
                const s32 current = signed_of(car->gear);
                if (current < signed_of(wanted)) {
                    car->gear_change_flag = 1u;
                } else {
                    const bool lower = signed_of(wanted) < current;
                    if (lower) car->gear_change_flag = 0xFFu;
                }
            }
        }
    }
    func_0895DCAC(game, object, wanted);
}

// Builds the array of a1 elements (0x2100 bytes each, count stored before the first) for the container a0: constructs each
// element, stores the array at +4 and the count at +8, then clears words +4 and +8 of every element.
GT_FUNCTION(0x0894CD28u, create_element_array, Void, (Game &game, Ptr<World> container, u32 count)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0894CD28_block> block = static_cast<u32>(operator_new_array(game, count * 0x2100u + 8u));
    const Ptr<Object_08BDFFB0> elements = address_of(block->elements);
    block->count = count;
    if (count != 0u) {
        for (u32 index = 0u; index != count; ++index) {
            const Ptr<Object_08BDFFB0> element = elements + index * 0x2100u;
            element->method_table = methods_08CC6828;
            element->present = 0u;
            func_08958324(game, element + 0x19B0u);
            for (u32 part = 0u; part != 4u; ++part) reset_surface_query_record(game, address_of(element->f1E70[part]));
            func_08949AEC(game, address_of(element->f2000));
        }
    }
    container->elements = elements;
    container->car_slot_count = count;
    if (signed_of(count) <= 0) return;
    for (u32 index = 0u; index != count; ++index) {
        const u32 offset = index * 0x2100u;
        put(game, container->elements + offset + 4u, 0u);
        const Ptr<Object_0894CD28_element> element = container->elements + offset;
        element->f8 = 0u;
    }
}

// Updates the type byte (+3 of the car's state) of entry `index` of `list` to what 0x0894D2C0(type_source) says, notifying
// the list when type 4 is left or entered; with `extra` != 0 also calls 0x089405AC. Returns 1, or 0 when it cannot.
GT_FUNCTION(0x0894D9D0u, set_entry_type, Word, (Game &game, Ptr<World> list, u32 index, u32 type_source, Ptr<Object_08940218_1> extra, Ptr<Object_088A6068_1> extra_option)) {
    GT_FRAME(0x20u);
    if (signed_of(index) >= signed_of(list->car_slot_count)) {
        return 0u;
    }
    const Ptr<Object_08BDFFB0> slot = func_0894CF40(game, list, index);
    if (slot->f4 == 0u) {
        return 0u;
    }
    const Ptr<Car> entry = get_entry_member_2010(game, list, index);
    const Ptr<CarState> state = entry->state;
    const u32 type = keep_two_or_four(game, type_source);
    const s32 old_type = state->balance_mode;
    if (type != static_cast<u32>(old_type)) {
        if (old_type == 4) {
            send_entry_state_record(game, list, index);
        } else if (type == 4u) {
            reset_entry_state_record(game, list, index);
        }
        state->balance_mode = type;
    }
    if (extra != 0u) {
        apply_car_mode_balance_feedback(game, entry, extra, extra_option);
        return 1u;
    }
    return 1u;
}

} // namespace gt::game

