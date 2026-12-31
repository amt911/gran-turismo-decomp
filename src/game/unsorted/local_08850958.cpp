// Functions that share the helpers of this file.
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_value(Game &game, u32 object) {
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x3Cu);
    return call_pointer(game, target, {object}).v0;
}

} // namespace

GT_FUNCTION(0x08850958u, adhoc_init_04B808_getGearRatioTuningRange, Word, (Game &game, u32 destination, u32, u32, Ptr<Object_08850958_3> argv)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(u32, local_8, 8u);
    put(game, frame.at(0x60u), destination);
    Ptr<Object_08850958_object> object = argv->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 count = call_value(game, object);
    hArray_holder_from(game, &local_8, address_of(argv->array));
    const u32 shorts = frame.at(0x18u);
    put16(game, shorts, 0u);
    for (u32 index = 0u; index < 11u; ++index) {
        object = word(game, word(game, local_8 + 0x14u) + index * 4u);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = call_value(game, object);
        put16(game, shorts + 2u + index * 2u, value & 0xFFFFu);
    }
    const u32 lows = frame.at(0x30u);
    const u32 highs = frame.at(0x48u);
    compute_gear_ratio_tuning_range(game, count, shorts, lows, highs);

    GT_LOCAL(u32, low_array, 0xCu);
    GT_LOCAL(u32, high_array, 0x10u);
    ArrayObject_make(game, &low_array, 12u);
    ArrayObject_make(game, &high_array, 12u);
    GT_LOCAL(u32, box_low, 4u);
    GT_LOCAL(u32, box_high, 0u);
    for (u32 index = 0u; index < 11u; ++index) {
        const u32 offset = index * 2u;
        u32 slot = word(game, low_array + 0x14u);
        const u32 low = static_cast<u32>(s16_at(game, lows + offset + 2u));
        adhoc_new_integer_object(game, address_of(box_low), low);
        slot += offset * 2u;
        if (slot != address_of(box_low)) gt_core_holder_reset(game, slot, box_low);
        gt_core_holder_destroy(game, &box_low);

        slot = word(game, high_array + 0x14u);
        const u32 high = static_cast<u32>(s16_at(game, highs + offset + 2u));
        adhoc_new_integer_object(game, address_of(box_high), high);
        slot += offset * 2u;
        if (slot != address_of(box_high)) gt_core_holder_reset(game, slot, box_high);
        gt_core_holder_destroy(game, &box_high);
    }

    GT_LOCAL(u32, pair_value, 0x14u);
    ArrayObject_make(game, &pair_value, 2u);
    const u32 elements = word(game, pair_value + 0x14u);
    if (elements != address_of(low_array)) gt_core_holder_reset(game, elements, low_array);
    {
        u32 slot = word(game, pair_value + 0x14u) + 4u;
        if (slot != address_of(high_array)) gt_core_holder_reset(game, slot, high_array);
    }
    {
        u32 slot = word(game, frame.at(0x60u));
        if (slot != address_of(pair_value)) gt_core_holder_reset(game, slot, pair_value);
    }
    gt_core_holder_destroy(game, &pair_value);
    gt_core_holder_destroy(game, &high_array);
    gt_core_holder_destroy(game, &low_array);
    return gt_core_holder_destroy(game, &local_8);
}

} // namespace gt::game
