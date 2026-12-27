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

GT_FUNCTION(0x08850958u, adhoc_init_04B808_getGearRatioTuningRange, Word, (Game &game, u32 a0, u32, u32, Ptr<Object_08850958_3> argv)) {
    Frame frame(game, 0xA0u);
    put(game, frame.at(0x60u), a0);
    Ptr<Object_08850958_object> object = argv->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 count = call_value(game, object);
    func_08A98674(game, frame.at(0x8u), address_of(argv->f4));
    const u32 shorts = frame.at(0x18u);
    put16(game, shorts, 0u);
    for (u32 index = 0u; index < 11u; ++index) {
        object = word(game, word(game, word(game, frame.at(0x8u)) + 0x14u) + index * 4u);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = call_value(game, object);
        put16(game, shorts + 2u + index * 2u, value & 0xFFFFu);
    }
    const u32 lows = frame.at(0x30u);
    const u32 highs = frame.at(0x48u);
    func_08949730(game, count, shorts, lows, highs);

    const u32 low_array = frame.at(0xCu);
    const u32 high_array = frame.at(0x10u);
    func_08A98C1C(game, low_array, 12u);
    func_08A98C1C(game, high_array, 12u);
    const u32 box_low = frame.at(0x4u);
    const u32 box_high = frame.at(0x0u);
    for (u32 index = 0u; index < 11u; ++index) {
        const u32 offset = index * 2u;
        u32 slot = word(game, word(game, low_array) + 0x14u);
        const u32 low = static_cast<u32>(s16_at(game, lows + offset + 2u));
        adhoc_new_integer_object(game, box_low, low);
        slot += offset * 2u;
        if (slot != box_low) gt_core_holder_reset(game, slot, word(game, box_low));
        gt_core_holder_destroy(game, box_low);

        slot = word(game, word(game, high_array) + 0x14u);
        const u32 high = static_cast<u32>(s16_at(game, highs + offset + 2u));
        adhoc_new_integer_object(game, box_high, high);
        slot += offset * 2u;
        if (slot != box_high) gt_core_holder_reset(game, slot, word(game, box_high));
        gt_core_holder_destroy(game, box_high);
    }

    const u32 pair_value = frame.at(0x14u);
    func_08A98C1C(game, pair_value, 2u);
    const u32 elements = word(game, word(game, pair_value) + 0x14u);
    if (elements != low_array) gt_core_holder_reset(game, elements, word(game, low_array));
    {
        u32 slot = word(game, word(game, pair_value) + 0x14u) + 4u;
        if (slot != high_array) gt_core_holder_reset(game, slot, word(game, high_array));
    }
    {
        u32 slot = word(game, frame.at(0x60u));
        if (slot != pair_value) gt_core_holder_reset(game, slot, word(game, pair_value));
    }
    gt_core_holder_destroy(game, pair_value);
    gt_core_holder_destroy(game, high_array);
    gt_core_holder_destroy(game, low_array);
    return gt_core_holder_destroy(game, frame.at(0x8u));
}

} // namespace gt::game
