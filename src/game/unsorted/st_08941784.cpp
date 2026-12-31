// Structured rewrites of functions from 08941784 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = object. Calls 0x0894A520(object) and stores (f(+0x6DC) * f(+0x6F8) * 4.0) / f0 at +0x6C0 of word(object + 8).
GT_FUNCTION(0x0894A5BCu, store_ratio_over_wheel_sum, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x10u);
    const Ptr<CarState> owner = self->state;
    const float divisor = sum_wheel_value_products(game, self);
    const float scale = owner->planar_speed;
    const float factor = owner->body_yaw_rate;
    float result = psp_mul(scale, factor);
    result = psp_mul(result, 4.0f);
    result = result / divisor;
    owner->wheel_sum_ratio = result;
}

// world = object, target = second object. Takes a value from 0x0894D048(object, -1, 1) (or -1 for a null object) into
// 0x089466A0(second, value, 1), runs 0x0895FE28(object) and a chain of plug-in initialisers, and tail-calls 0x0893BA0C.
GT_FUNCTION(0x0894D114u, initialize_parameters_and_tables, Void, (Game &game, Ptr<World> world, Ptr<Object_089426C4_5> target)) {
    const Ptr<World> object = world;
    const Ptr<Object_089426C4_5> second = target;
    {
        GT_FRAME(0x10u);
        if (object != 0u) {
            const u32 value = func_0894D048(game, object);
            load_parameters_once(game, second, value, 0x1u);
        } else {
            load_parameters_once(game, second, 0xFFFFFFFFu, 0x1u);
        }
        initialize_tables_and_settings(game, object);
        load_byte_tables_as_floats(game);
        load_float_triples(game);
        build_parameters_from_record(game, &g_wheel_angle_limits, pointer_cast<Object_0895EEF8_1>(&g_wheel_angle_params), 0x4u, 0x2u);
        unpack_six_byte_records(game);
        convert_byte_records(game);
        load_percentage_tables(game);
        load_feedback_settings(game);
        unpack_feedback_settings(game);
        load_two_setting_bytes(game);
        compute_derived_settings(game);
        rebuild_tuning_globals(game);
    }
    initialize_global_tables(game);
}

// Whether car i was loaded: checks i < world->count and the slot from 0x0894CF40, binds it (0x089555B4), copies the
// setup from `source`, completes it (0x08957478) and builds it (0x089408D0) with the tint.
GT_FUNCTION(0x0894D2E0u, load_car_into_world, Void, (Game &game, Ptr<World> world, u32 i, u32 type_source, u32 build_option, Ptr<Object_088A6068_1> source, Ptr<u8> tint, Ptr<Object_0894D2E0_6> colour)) {
    GT_FRAME(0x6D0u);
    if (!(signed_of(i) < signed_of(world->car_slot_count))) {
        return;
    }
    const Ptr<Object_08BDFFB0> slot = func_0894CF40(game, world, i);
    if (slot->f4 == 0u) {
        return;
    }
    slot->present = 0u;
    const u32 colour_index = colour != 0u ? u32(colour->colour_index) : 255u;
    const u32 type = keep_two_or_four(game, type_source);
    const Ptr<Car> car = get_entry_member_2010(game, world, i);
    bind_car_to_world_slot(game, car, world, i);
    const u32 setup = frame.at(16u);
    for (u32 offset = 0u; offset < 1680u; offset += 4u) put(game, setup + offset, word(game, source + offset));
    const u32 world_mode = func_0894D048(game, world);
    apply_setting_defaults(game, setup, colour_index, world_mode);
    func_0894BF50(game, frame.at(0u));
    if (tint != 0u) {
        for (u32 byte = 0u; byte < 16u; ++byte) put8(game, frame.at(byte), tint[byte]);
    }
    build_car_physics(game, car, setup, type, build_option, i, frame.at(0u), 0u, colour_index);
}

// a0 = object, state record = word(object + 8). Raises the limit at record + 0x534 from the manager's count through
// 0x0894F514, returns 0 when bit 2 of byte(record + 7) is clear or the signed byte +3 / byte +0xE is non-zero, else raises
// the limit from a quadratic in the record fields. Returns word(object) in v0.
GT_FUNCTION(0x0894FCA8u, apply_throttle_limits, Void, (Game &game, Ptr<Car> object)) {
    GT_FRAME(0x20u);
    const Ptr<World> base = object->world;
    const Ptr<CarState> record = object->state;
    const Ptr<Object_08898FF8> manager = base->manager;
    if (manager != 0u) {
        const u32 count = call_virtual(game, manager, 0x20u, {manager, record->slot_state[0u]}).v0;
        if (signed_of(count) > 0) {
            const float drive_limit = compute_load_ratio(game, object, psp_mul(static_cast<float>(signed_of(count)), float_of(0x3E8E38E4u)));
            if (drive_limit < record->throttle_input) {
                const bool flag_a = record->drive_direction == 0;
                const bool flag_b = u32(record->gear) == 0;
                if (flag_a != flag_b) record->throttle_input = drive_limit;
            }
        }
    }
    if ((record->option_flags & 2u) == 0u) {
        return;
    }
    const s32 signed_3 = record->balance_mode;
    if (signed_3 != 0) {
        return;
    }
    const u32 byte_e = record->override_flag;
    if (byte_e != 0u) {
        return;
    }
    const float speed_limit = compute_load_ratio(game, object, record->speed);
    const Ptr<World> owner = object->world;
    const float level = record->wheel_sum_ratio;
    const float share = record->brake;
    float linear = owner->linear;
    const float level_sq = psp_mul(level, level);
    linear = psp_mul(linear, share);
    const float quadratic = owner->quadratic;
    float value = owner->f3A8;
    const float curved = psp_mul(quadratic, level_sq);
    value = value - linear;
    value = value + curved;
    if (1.0f < value) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }
    const float result = psp_mul(value, speed_limit);
    if (record->throttle < result) record->throttle_input = result;
}

} // namespace gt::game
