// Functions that share the helpers of this file.
#include "gt/globals/08C99.hpp"
#include "gt/globals/08C9A.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0885.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 checked_object(Game &game, u32 holder, u32 class_name) {
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}
u32 operation_target(Game &game, u32 holder, u32 context) {
    mRaceOperator_holder_from(game, holder, context);
    const u32 target = word(game, checked_object(game, holder, text_08C99B4C) + 0x14u);
    gt_core_holder_destroy(game, holder);
    return target;
}
u32 move_holder(Game &game, u32 destination, u32 temporary) {
    const u32 value = word(game, temporary);
    if (destination != temporary) gt_core_holder_reset(game, destination, value);
    return gt_core_holder_destroy(game, temporary);
}

} // namespace

// Handler of attribute personal_id: with a positive count (a2) sets it on the operation of context a1 from the object in the
// slot at a3; otherwise reads the 64-bit id into the holder a0.
GT_FUNCTION(0x08828374u, MRaceOperator_personal_id, Word, (Game &game, u32 output, u32 context, u32 count, u32 slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_0885BBC8> operation = operation_target(game, address_of(local_8), context);
    if (static_cast<s32>(count) <= 0) {
        const u64 id = RaceOperator_personal_id(game, pointer_cast<Object_0885BBD8>(operation));
        adhoc_new_long_object(game, &local_0, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32));
        return move_holder(game, output, address_of(local_0));
    }
    mRaceParameter_holder_from(game, &local_4, slot);
    const u32 held = checked_object(game, address_of(local_4), text_08C9A1B4);
    func_08846E50(game, held);
    gt_core_holder_destroy(game, &local_4);
    const u32 source = checked_object(game, slot, text_08C99B24);
    const GuestResult converted = call_virtual(game, source, 0x50u, {source});
    return RaceOperator_set_personal_id(game, operation, 0u, converted.v0, converted.v1);
}

// Handler of attribute game_condition of the operation of context a1: a2 == 0 reads it as text into the holder a0, otherwise
// it is set by parsing the value a3.
GT_FUNCTION(0x088285ACu, MRaceOperator_game_condition, Word, (Game &game, u32 output, u32 context, u32 is_set, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (is_set == 0u) {
        const Ptr<Object_0885BEA4> operation = operation_target(game, address_of(local_C), context);
        const Ptr<Object_08846374_1> condition = RaceOperator_game_condition(game, operation);
        mGameCondition_new_object_for(game, &local_8, condition);
        return move_holder(game, output, address_of(local_8));
    }
    const Ptr<Object_0885BE98> operation = operation_target(game, address_of(local_4), context);
    mGameCondition_holder_from(game, &local_0, value);
    const Ptr<Object_08845798> parsed = checked_object(game, address_of(local_0), text_08C9A1C4);
    const u32 condition = func_08845798(game, parsed);
    RaceOperator_set_game_condition(game, operation, condition);
    return gt_core_holder_destroy(game, &local_0);
}

// Handler of attribute gadget_condition of the operation of context a1: a2 == 0 reads it as text into the holder a0, otherwise
// it is set by parsing the value a3.
GT_FUNCTION(0x088286B8u, MRaceOperator_gadget_condition, Word, (Game &game, u32 output, u32 context, u32 is_set, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (is_set == 0u) {
        const Ptr<Object_0885BEC8> operation = operation_target(game, address_of(local_C), context);
        const u32 condition = RaceOperator_gadget_condition(game, operation);
        mGadgetCondition_new_object_for(game, &local_8, condition);
        return move_holder(game, output, address_of(local_8));
    }
    const Ptr<Object_0885BEBC> operation = operation_target(game, address_of(local_4), context);
    mGadgetCondition_holder_from(game, &local_0, value);
    const Ptr<Object_08844634> parsed = checked_object(game, address_of(local_0), text_08C9A1D4);
    const u32 condition = func_08844634(game, parsed);
    RaceOperator_set_gadget_condition(game, operation, condition);
    return gt_core_holder_destroy(game, &local_0);
}

// Handler of attribute race_build_parameter of the operation of context a1: a positive a2 sets it from the value in the slot
// at a3 (an empty slot clears it), otherwise it is read as text into the holder a0.
GT_FUNCTION(0x088287C4u, MRaceOperator_race_build_parameter, Word, (Game &game, u32 output, u32 context, u32 count, Ptr<Object_088287C4_3> slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_0885BEE0> operation = operation_target(game, address_of(local_8), context);
    if (static_cast<s32>(count) <= 0) {
        const Ptr<Object_08844478_1> parameter = RaceOperator_race_build_parameter(game, operation);
        mRaceBuildParameter_new_object_for(game, &local_0, parameter);
        return move_holder(game, output, address_of(local_0));
    }
    const u32 held = slot->f0;
    if (held == 0u) return RaceOperator_set_race_build_parameter(game, operation, 0u);
    mRaceBuildParameter_holder_from(game, &local_4, slot);
    const Ptr<Object_08843404> converted = checked_object(game, address_of(local_4), text_08C9A1E8);
    const Ptr<Object_0885BEE0_1> parameter = func_08843404(game, converted);
    gt_core_holder_destroy(game, &local_4);
    return RaceOperator_set_race_build_parameter(game, operation, parameter);
}

} // namespace gt::game
