// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_value_slot(Game &game, u32 object) {
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x3Cu);
    return call_pointer(game, method, {object}).v0;
}

u32 cast_self_record(Game &game, u32 temporary, u32 source) {
    mRaceParameter_holder_from(game, temporary, source);
    const u32 self = word(game, temporary);
    if (self == 0u) gt_core_null_object_check(game);
    const u32 record = func_08846E50(game, self);
    gt_core_holder_destroy(game, temporary);
    return record;
}

} // namespace

GT_FUNCTION(0x0884B478u, mRaceParameter_slow_car_boost_params, Word, (Game &game, u32 result_slot, u32 self_ref, s32 argc, Ptr<Object_0881E0AC_3> argv)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, table_ref, 0x20u);
    u32 values[6];

    if (argc > 0) {
        hArray_holder_from(game, &table_ref, argv);
        for (u32 index = 0u; index < 6u; ++index) {
            const Ptr<Object_0884B478_entry> entry = word(game, word(game, table_ref + 0x14u) + 4u * index);
            if (entry == 0u) gt_core_null_object_check(game);
            values[index] = call_value_slot(game, entry);
        }
        const u32 record = cast_self_record(game, address_of(local_1C), self_ref);
        RaceParameter_set_boost_param_0(game, record, 0u, values[0]);
        RaceParameter_set_boost_param_1(game, record, 0u, values[1]);
        RaceParameter_set_boost_param_2(game, record, 0u, values[2]);
        RaceParameter_set_boost_param_0(game, record, 1u, values[3]);
        RaceParameter_set_boost_param_1(game, record, 1u, values[4]);
        RaceParameter_set_boost_param_2(game, record, 1u, values[5]);
        return gt_core_holder_destroy(game, &table_ref);
    }

    const u32 record = cast_self_record(game, address_of(local_18), self_ref);
    for (u32 index = 0u; index < 2u; ++index) {
        values[3u * index] = get_first_boost_byte(game, record, index);
        values[3u * index + 1u] = get_second_boost_byte(game, record, index);
        values[3u * index + 2u] = get_third_boost_byte(game, record, index);
    }
    ArrayObject_make(game, &table_ref, 6u);
    for (u32 index = 0u; index < 6u; ++index) {
        const u32 temporary = frame.at(0x14u - 4u * index);
        const u32 slot = word(game, table_ref + 0x14u) + 4u * index;
        adhoc_new_integer_object(game, temporary, values[index]);
        if (slot != temporary) gt_core_holder_reset(game, slot, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
    if (result_slot != address_of(table_ref)) gt_core_holder_reset(game, result_slot, table_ref);
    return gt_core_holder_destroy(game, &table_ref);
}

} // namespace gt::game
