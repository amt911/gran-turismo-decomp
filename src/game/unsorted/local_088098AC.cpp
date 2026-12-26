// Functions that share the helpers of this file.
#include "gt/functions/0880.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Finishes a callback registration: fills two string holders from `pair`, binds when `count` >= 2, then destroys them.
GT_FUNCTION(0x088098ACu, adhoc_init_005980_setFinishCallback, Void, (Game &game, u32, u32 source, u32 count, u32 pair)) {
    Frame frame(game, 0x30u);
    const u32 object_slot = frame.at(0u);
    const u32 first_slot = frame.at(4u);
    const u32 second_slot = frame.at(8u);
    if (static_cast<s32>(count) <= 0) return;
    func_08A3A9D0(game, object_slot, source);
    func_08A76ABC(game, first_slot, pair);
    func_08A76AA0(game, second_slot);
    if (static_cast<s32>(count) >= 2 && second_slot != pair + 4u) {
        gt_core_holder_reset(game, second_slot, word(game, pair + 4u));
    }
    const u32 object = word(game, object_slot);
    if (object == 0u) gt_core_null_object_check(game);
    func_08A3B330(game, object, 0x08809740u, word(game, object_slot), first_slot, second_slot);
    gt_core_holder_destroy(game, second_slot);
    gt_core_holder_destroy(game, first_slot);
    gt_core_holder_destroy(game, object_slot);
}

// Reads two members' account points through virtual slot +0x3C and passes them with field +0x14 to RaceOperator_set_account_point.
GT_FUNCTION(0x08824924u, MRaceOperator_setAccountPoint, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    Frame frame(game, 0x30u);
    const u32 slot = frame.at(0u);
    if (static_cast<s32>(count) < 2) return;
    func_088248E4(game, slot, source);
    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 field = word(game, object + 0x14u);
    gt_core_holder_destroy(game, slot);
    const u32 first = word(game, holder);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 first_value = call_virtual(game, first, 0x3Cu, {first}).v0;
    const u32 second = word(game, holder + 4u);
    if (second == 0u) gt_core_null_object_check(game);
    const u32 second_value = call_virtual(game, second, 0x3Cu, {second}).v0;
    RaceOperator_set_account_point(game, field, first_value, second_value);
}

} // namespace gt::game
