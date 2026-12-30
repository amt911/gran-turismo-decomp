// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Body shared by the script methods below. It reads the operator out of the holder built from `source`, asks the object in
// `argument_holder` for its integer value (virtual +0x3C), converts it, and stores a new integer object of the outcome in `target`.
template <typename Convert>
void convert_field_value(Game &game, u32 target, u32 source, u32 count, u32 argument_holder, Convert convert) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, slot, 4u);
    if (static_cast<s32>(count) <= 0) return;
    mRaceOperator_holder_from(game, &slot, source);
    const u32 object = slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 field = word(game, object + 0x14u);
    gt_core_holder_destroy(game, &slot);
    const u32 value_object = word(game, argument_holder);
    if (value_object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, value_object, 0x3Cu, {value_object}).v0;
    const u32 converted = convert(field, value);
    adhoc_new_integer_object(game, address_of(local_0), converted);
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    gt_core_holder_destroy(game, &local_0);
}

} // namespace

// Stores in target the account's slot ID for the given index.
// target receives the result, source gives the operator, count is the argument count, argument_holder holds the index.
GT_FUNCTION(0x08826440u, MRaceOperator_getAccountSlotID, Void, (Game &game, u32 target, u32 source, u32 count, u32 argument_holder)) {
    const auto convert = [&game](Ptr<Object_0885CB60> object, u32 index) { return get_account_slot_id(game, object, static_cast<s32>(index)); };
    convert_field_value(game, target, source, count, argument_holder, convert);
}

// Stores in target the account's points for the given index.
// target receives the result, source gives the operator, count is the argument count, argument_holder holds the index.
GT_FUNCTION(0x088267D0u, MRaceOperator_getAccountPoint, Void, (Game &game, u32 target, u32 source, u32 count, u32 argument_holder)) {
    const auto convert = [&game](Ptr<Object_0885C110> object, u32 index) { return RaceOperator_get_account_point(game, object, index); };
    convert_field_value(game, target, source, count, argument_holder, convert);
}

// Restores an account's car parameter; stores integer 0 in target.
// target receives the result, source gives the operator, count is the argument count, argument_holder holds the index.
GT_FUNCTION(0x08826D9Cu, MRaceOperator_restoreAccountCarParameter, Void, (Game &game, u32 target, u32 source, u32 count, u32 argument_holder)) {
    const auto convert = [&game](u32 object, u32 index) {
        restore_car_parameter(game, object, index);
        return 0u;
    };
    convert_field_value(game, target, source, count, argument_holder, convert);
}

// Stores in target the number of drivers of the other slot.
// target receives the result, source gives the operator, count is the argument count, argument_holder holds the index.
GT_FUNCTION(0x088274C0u, MRaceOperator_getOtherSlotDriverNum, Void, (Game &game, u32 target, u32 source, u32 count, u32 argument_holder)) {
    const auto convert = [&game](Ptr<Object_0885C290> object, u32 index) { return count_slot_used_spare_entries(game, object, index); };
    convert_field_value(game, target, source, count, argument_holder, convert);
}

// Stores an account's driver parameter; stores integer 0 in target.
// target receives the result, source gives the operator, count is the argument count, argument_holder holds the index.
GT_FUNCTION(0x0882758Cu, MRaceOperator_storeAccountDriverParameter, Void, (Game &game, u32 target, u32 source, u32 count, u32 argument_holder)) {
    const auto convert = [&game](Ptr<Object_0885CA48> object, u32 index) {
        store_account_driver_parameters(game, object, index);
        return 0u;
    };
    convert_field_value(game, target, source, count, argument_holder, convert);
}

} // namespace gt::game
