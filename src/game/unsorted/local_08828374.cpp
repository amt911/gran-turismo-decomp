// Functions that share the helpers of this file.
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
    func_088248E4(game, holder, context);
    const u32 target = word(game, checked_object(game, holder, 0x08C99B4Cu) + 0x14u);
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
    Frame frame(game, 0x30u);
    const Ptr<Object_0885BBC8> operation = operation_target(game, frame.at(8u), context);
    if (static_cast<s32>(count) <= 0) {
        const u64 id = RaceOperator_personal_id(game, pointer_cast<Object_0885BBD8>(operation));
        adhoc_new_long_object(game, frame.at(0u), 0u, static_cast<u32>(id), static_cast<u32>(id >> 32));
        return move_holder(game, output, frame.at(0u));
    }
    func_08847008(game, frame.at(4u), slot);
    const u32 held = checked_object(game, frame.at(4u), 0x08C9A1B4u);
    func_08846E50(game, held);
    gt_core_holder_destroy(game, frame.at(4u));
    const u32 source = checked_object(game, slot, 0x08C99B24u);
    const GuestResult converted = call_virtual(game, source, 0x50u, {source});
    return RaceOperator_set_personal_id(game, operation, 0u, converted.v0, converted.v1);
}

// Handler of attribute game_condition of the operation of context a1: a2 == 0 reads it as text into the holder a0, otherwise
// it is set by parsing the value a3.
GT_FUNCTION(0x088285ACu, MRaceOperator_game_condition, Word, (Game &game, u32 output, u32 context, u32 is_set, u32 value)) {
    Frame frame(game, 0x20u);
    if (is_set == 0u) {
        const Ptr<Object_0885BEA4> operation = operation_target(game, frame.at(0xCu), context);
        const Ptr<Object_08846374_1> condition = RaceOperator_game_condition(game, operation);
        func_0884642C(game, frame.at(8u), condition);
        return move_holder(game, output, frame.at(8u));
    }
    const Ptr<Object_0885BE98> operation = operation_target(game, frame.at(4u), context);
    func_088458D0(game, frame.at(0u), value);
    const Ptr<Object_08845798> parsed = checked_object(game, frame.at(0u), 0x08C9A1C4u);
    const u32 condition = func_08845798(game, parsed);
    RaceOperator_set_game_condition(game, operation, condition);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Handler of attribute gadget_condition of the operation of context a1: a2 == 0 reads it as text into the holder a0, otherwise
// it is set by parsing the value a3.
GT_FUNCTION(0x088286B8u, MRaceOperator_gadget_condition, Word, (Game &game, u32 output, u32 context, u32 is_set, u32 value)) {
    Frame frame(game, 0x20u);
    if (is_set == 0u) {
        const Ptr<Object_0885BEC8> operation = operation_target(game, frame.at(0xCu), context);
        const u32 condition = RaceOperator_gadget_condition(game, operation);
        func_08845694(game, frame.at(8u), condition);
        return move_holder(game, output, frame.at(8u));
    }
    const Ptr<Object_0885BEBC> operation = operation_target(game, frame.at(4u), context);
    func_088447E8(game, frame.at(0u), value);
    const Ptr<Object_08844634> parsed = checked_object(game, frame.at(0u), 0x08C9A1D4u);
    const u32 condition = func_08844634(game, parsed);
    RaceOperator_set_gadget_condition(game, operation, condition);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Handler of attribute race_build_parameter of the operation of context a1: a positive a2 sets it from the value in the slot
// at a3 (an empty slot clears it), otherwise it is read as text into the holder a0.
GT_FUNCTION(0x088287C4u, MRaceOperator_race_build_parameter, Word, (Game &game, u32 output, u32 context, u32 count, Ptr<Object_088287C4_3> slot)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_0885BEE0> operation = operation_target(game, frame.at(8u), context);
    if (static_cast<s32>(count) <= 0) {
        const Ptr<Object_08844478_1> parameter = RaceOperator_race_build_parameter(game, operation);
        func_08844530(game, frame.at(0u), parameter);
        return move_holder(game, output, frame.at(0u));
    }
    const u32 held = slot->f0;
    if (held == 0u) return RaceOperator_set_race_build_parameter(game, operation, 0u);
    func_088435A8(game, frame.at(4u), slot);
    const Ptr<Object_08843404> converted = checked_object(game, frame.at(4u), 0x08C9A1E8u);
    const Ptr<Object_0885BEE0_1> parameter = func_08843404(game, converted);
    gt_core_holder_destroy(game, frame.at(4u));
    return RaceOperator_set_race_build_parameter(game, operation, parameter);
}

} // namespace gt::game
