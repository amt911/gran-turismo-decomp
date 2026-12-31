// Functions that share the helpers of this file.
#include "gt/types/08A3.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0882.hpp"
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
GT_FUNCTION(0x088098ACu, adhoc_init_005980_setFinishCallback, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_088098AC_3> pair)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, object_slot, 0u);
    GT_LOCAL(Object_08A3B330_3, first_slot, 4u);
    GT_LOCAL(Object_08A3B330_4, second_slot, 8u);
    if (static_cast<s32>(count) <= 0) return;
    mMusic_holder_from(game, &object_slot, source);
    Holder_copy_3(game, address_of(first_slot), pointer_cast<u32>(pair));
    Holder_make_empty(game, address_of(second_slot));
    if (static_cast<s32>(count) >= 2 && address_of(second_slot) != pair + 4u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(&second_slot), pair->finish_callback);
    }
    const Ptr<Object_08A3B330> object = object_slot;
    if (object == 0u) gt_core_null_object_check(game);
    set_data_and_holders(game, object, 0x08809740u, object_slot, &first_slot, &second_slot);
    gt_core_holder_destroy(game, &second_slot.holder);
    gt_core_holder_destroy(game, &first_slot.holder);
    gt_core_holder_destroy(game, &object_slot);
}

// Reads two members' account points through virtual slot +0x3C and passes them with field +0x14 to RaceOperator_set_account_point.
GT_FUNCTION(0x08824924u, MRaceOperator_setAccountPoint, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_08824924_3> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, slot, 0u);
    if (static_cast<s32>(count) < 2) return;
    mRaceOperator_holder_from(game, &slot, source);
    const Ptr<Object_08824924_object> object = slot;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C0E8> field = object->f14;
    gt_core_holder_destroy(game, &slot);
    const u32 first = holder->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 first_value = call_virtual(game, first, 0x3Cu, {first}).v0;
    const u32 second = holder->f4;
    if (second == 0u) gt_core_null_object_check(game);
    const u32 second_value = call_virtual(game, second, 0x3Cu, {second}).v0;
    RaceOperator_set_account_point(game, field, first_value, second_value);
}

} // namespace gt::game
