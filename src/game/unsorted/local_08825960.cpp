// Functions that share the helpers of this file.
#include "gt/types/0882.hpp"
#include "gt/types/0885.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The operator object held at +0x14 of the context, taken through a temporary holder.
u32 take_context_field(Game &game, u32 slot, u32 context) {
    mRaceOperator_holder_from(game, slot, context);
    const u32 held = word(game, slot);
    if (held == 0u) gt_core_null_object_check(game);
    const u32 field = word(game, held + 0x14u);
    gt_core_holder_destroy(game, slot);
    return field;
}

// The value of a script holder: method +0x3C of its object.
u32 holder_value(Game &game, u32 holder) {
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, 0x3Cu, {object}).v0;
}

// Moves the temporary holder into the destination and destroys the temporary.
void move_holder(Game &game, u32 destination, u32 temporary) {
    if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
    gt_core_holder_destroy(game, temporary);
}

} // namespace

// With at least 3 arguments, calls 0x0885CCDC with their values and stores its answer in the result holder as a new bool object.
GT_FUNCTION(0x08825960u, MRaceOperator_loadGhostReplay, Void, (Game &game, u32 result, u32 context, u32 count, Ptr<Object_08825960_3> arguments)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (signed_of(count) < 3) return;
    const Ptr<Object_0885CCDC> operator_object = take_context_field(game, address_of(local_8), context);
    const u32 first = holder_value(game, arguments);

    mReplayInfo_holder_from(game, &local_4, arguments + 4u);
    const Ptr<Object_0881B068> handle = local_4;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885CCDC_2> handle_value = func_0884177C(game, handle);

    const u32 object = arguments->f8;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, object, 0xDCu, {object, 0u}).v0;

    const u32 reloaded = arguments->f8;
    if (reloaded == 0u) gt_core_null_object_check(game);
    const u32 third = call_virtual(game, reloaded, 0xD8u, {reloaded}).v0;

    const u32 answer = load_ghost_replay(game, operator_object, first, handle_value, second, third);
    gt_core_holder_destroy(game, &local_4);
    adhoc_new_bool_object(game, address_of(local_0), answer);
    move_holder(game, result, address_of(local_0));
}

// With at least 2 arguments, passes their values to 0x0885C978 and stores a new integer object 0 in the result holder.
GT_FUNCTION(0x0882650Cu, MRaceOperator_setAccountCarParameter, Void, (Game &game, u32 result, u32 context, u32 count, Ptr<Object_0882650C_3> arguments)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (signed_of(count) < 2) return;
    const Ptr<Object_0885C2C0> operator_object = take_context_field(game, address_of(local_8), context);
    const u32 first = holder_value(game, arguments);

    mCarParameter_holder_from(game, &local_4, address_of(arguments->car_parameter));
    const Ptr<Object_0881B068> handle = local_4;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881AFA0_1> second = func_08854678(game, handle);
    gt_core_holder_destroy(game, &local_4);

    set_slot_car_parameter(game, operator_object, first, second);
    adhoc_new_integer_object(game, address_of(local_0), 0u);
    move_holder(game, result, address_of(local_0));
}

// With at least 2 arguments: finds the target slot of the first and, if there is one, passes it with the second's value to
// 0x0885C978. The result holder gets a bool object: whether a slot was found.
GT_FUNCTION(0x08826A4Cu, MRaceOperator_setTargetCarParameter, Void, (Game &game, u32 result, u32 context, u32 count, Ptr<Object_08826A4C_3> arguments)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (signed_of(count) < 2) return;
    const Ptr<Object_0885C2C0> operator_object = take_context_field(game, address_of(local_8), context);
    const u32 target = holder_value(game, arguments);
    const s32 slot = signed_of(RaceOperator_get_target_slot(game, pointer_cast<Object_0885BBF0>(operator_object), target));
    if (slot >= 0) {
        mCarParameter_holder_from(game, &local_4, address_of(arguments->car_parameter));
        const Ptr<Object_0881B068> handle = local_4;
        if (handle == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0881AFA0_1> value = func_08854678(game, handle);
        gt_core_holder_destroy(game, &local_4);
        set_slot_car_parameter(game, operator_object, static_cast<u32>(slot), value);
    }
    adhoc_new_bool_object(game, address_of(local_0), slot >= 0 ? 1u : 0u);
    move_holder(game, result, address_of(local_0));
}

// With at least 3 arguments, passes their values to 0x0885C1D0 and stores a new integer object 0 in the result holder.
GT_FUNCTION(0x08826E68u, MRaceOperator_setAccountDriverParameter, Void, (Game &game, u32 result, u32 context, u32 count, u32 arguments)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (signed_of(count) < 3) return;
    const u32 operator_object = take_context_field(game, address_of(local_8), context);
    const u32 first = holder_value(game, arguments);
    const u32 second = holder_value(game, arguments + 4u);

    mCarDriverParameter_holder_from(game, &local_4, arguments + 8u);
    const u32 handle = local_4;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C1D0_3> third = func_0884D3D8(game, handle);
    gt_core_holder_destroy(game, &local_4);

    set_driver_parameter(game, operator_object, first, second, third);
    adhoc_new_integer_object(game, address_of(local_0), 0u);
    move_holder(game, result, address_of(local_0));
}

// With at least 2 arguments: stores in the result holder the account driver parameter they select, or what 0x08A76AA0 makes
// when there is none.
GT_FUNCTION(0x08826FB8u, MRaceOperator_getAccountDriverParameter, Void, (Game &game, u32 result, u32 context, u32 count, u32 arguments)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (signed_of(count) < 2) return;
    const u32 operator_object = take_context_field(game, address_of(local_8), context);
    const u32 first = holder_value(game, arguments);
    const u32 second = holder_value(game, arguments + 4u);
    const Ptr<Object_0884F2C4_1> parameter = RaceOperator_get_account_driver_parameter(game, operator_object, first, second);
    if (parameter != 0u) {
        mCarDriverParameter_new_object_for(game, &local_4, parameter);
        move_holder(game, result, address_of(local_4));
    } else {
        Holder_make_empty(game, address_of(local_0));
        move_holder(game, result, address_of(local_0));
    }
}

// With at least 2 arguments, stores in the result holder a new bool object: whether their values name a valid driver.
GT_FUNCTION(0x08827658u, MRaceOperator_checkValidDriver, Void, (Game &game, u32 result, u32 context, u32 count, u32 arguments)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (signed_of(count) < 2) return;
    const Ptr<Object_0885C1FC> operator_object = take_context_field(game, address_of(local_4), context);
    const u32 first = holder_value(game, arguments);
    const u32 second = holder_value(game, arguments + 4u);
    const u32 valid = RaceOperator_check_valid_driver(game, operator_object, first, second);
    adhoc_new_bool_object(game, address_of(local_0), valid);
    move_holder(game, result, address_of(local_0));
}

// With at least 2 arguments: looks up the first with 0x0885C2C0 and, unless that gives -1, passes the index with the second's
// value to 0x0885C978. The result holder gets a bool object: whether it was found.
GT_FUNCTION(0x08827758u, MRaceOperator_setSlotCarParameter, Void, (Game &game, u32 result, u32 context, u32 count, Ptr<Object_08827758_3> arguments)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (signed_of(count) < 2) return;
    const Ptr<Object_0885C2C0> operator_object = take_context_field(game, address_of(local_8), context);
    const u32 key = holder_value(game, arguments);
    const u32 index = func_0885C2C0(game, operator_object, key);
    low_word_before(game, 0xFFFFFFFFu);  // the "not found" constant is still in v0 at the next call
    if (index != 0xFFFFFFFFu) {
        mCarParameter_holder_from(game, &local_4, address_of(arguments->car_parameter));
        const Ptr<Object_0881B068> handle = local_4;
        if (handle == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0881AFA0_1> value = func_08854678(game, handle);
        gt_core_holder_destroy(game, &local_4);
        set_slot_car_parameter(game, operator_object, index, value);
    }
    adhoc_new_bool_object(game, address_of(local_0), index + 1u != 0u ? 1u : 0u);
    move_holder(game, result, address_of(local_0));
}

} // namespace gt::game
