// Functions that share the helpers of this file.
#include "gt/types/08A7.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The item at `slot` of the array `items`; a null one is reported and then used anyway.
u32 checked_item(Game &game, u32 slot) {
    const u32 item = word(game, slot);
    if (item == 0u) gt_core_null_object_check(game);
    return item;
}

} // namespace

// Looks up the target of `key` and calls its method 0xE0 with answers of up to three objects items[0..2]; `mode` 1, 2 or 3 picks which.
// Returns what destroying the holder returns; any other mode returns 3.
GT_FUNCTION(0x08A77940u, Object_setByteData, Word, (Game &game, u32, Ptr<Object_08808608> key, u32 mode, Ptr<Object_08A77940_3> items)) {
    Frame frame(game, 0x30);
    if (mode == 1u) {
        const u32 holder = frame.at(8u);
        func_08A76ABC(game, holder, key);
        const Ptr<Object_08A77940_target> target = word(game, holder);
        if (target == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A77940_table> table = target->f0;
        const u32 item = items->f0;
        const u32 method = table->fE0;
        if (item == 0u) gt_core_null_object_check(game);
        const u32 third_argument = call_virtual(game, item, 0xDCu, {item, 0u}).v0;
        const u32 again = checked_item(game, items);
        const u32 fourth_argument = call_virtual(game, again, 0xD8u, {again}).v0;
        call_address(game, method, {target, 0u, third_argument, fourth_argument});
        return gt_core_holder_destroy(game, holder);
    }
    if (mode == 2u) {
        const u32 first = checked_item(game, items);
        const u32 second_argument = call_virtual(game, first, 0x3Cu, {first}).v0;
        const u32 holder = frame.at(4u);
        func_08A76ABC(game, holder, key);
        const Ptr<Object_08A77940_target_v2> target = word(game, holder);
        if (target == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A77940_table_v2> table = target->f0;
        const u32 item = items->f4;
        const u32 method = table->fE0;
        if (item == 0u) gt_core_null_object_check(game);
        const u32 third_argument = call_virtual(game, item, 0xDCu, {item, 0u}).v0;
        const u32 again = checked_item(game, items + 4u);
        const u32 fourth_argument = call_virtual(game, again, 0xD8u, {again}).v0;
        call_address(game, method, {target, second_argument, third_argument, fourth_argument});
        return gt_core_holder_destroy(game, holder);
    }
    if (mode != 3u) return 3u;
    const u32 first = checked_item(game, items);
    const u32 second_argument = call_virtual(game, first, 0x3Cu, {first}).v0;
    const u32 third = checked_item(game, items + 8u);
    const u32 fourth_argument = call_virtual(game, third, 0x3Cu, {third}).v0;
    const u32 holder = frame.at(0u);
    func_08A76ABC(game, holder, key);
    const Ptr<Object_08A77940_target_v3> target = word(game, holder);
    if (target == 0u) gt_core_null_object_check(game);
    const u32 item = items->f4;
    const u32 method = target->f0->fE0;
    if (item == 0u) gt_core_null_object_check(game);
    const u32 third_argument = call_virtual(game, item, 0xDCu, {item, 0u}).v0;
    call_address(game, method, {target, second_argument, third_argument, fourth_argument});
    return gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
