// Structured rewrites of functions from 088260FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C99.hpp"
#include "gt/globals/08C9A.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0882.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088260FC {

using namespace gt::game::structured;

namespace {

// The object, or the engine's null check reported with the class name when it is missing (execution goes on either way).
static u32 checked_303(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}
// The value at +0x14 of the record 0x088248E4 puts in the temporary holder for `source`; the holder is destroyed.
static u32 record_value_303(Runtime &rt, AllegrexContext &ctx, u32 temporary, u32 source) {
    call(rt, ctx, 0x088248E4u, {temporary, source});
    const u32 record = checked_303(rt, ctx, word(rt, temporary), text_08C99B4C);
    const u32 value = word(rt, record + 0x14u);
    call(rt, ctx, guest::holder_destroy, {temporary});
    return value;
}
// What 0x088294D0 gives for the object 0x088297A8 puts in the temporary holder for `source`; the holder is destroyed.
static u32 opened_value_303(Runtime &rt, AllegrexContext &ctx, u32 temporary, u32 source) {
    call(rt, ctx, 0x088297A8u, {temporary, source});
    const u32 object = checked_303(rt, ctx, word(rt, temporary), text_08C9A2F8);
    const u32 value = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, guest::holder_destroy, {temporary});
    return value;
}
// Moves the object of the temporary holder into `destination` (unless they are the same holder) and destroys the temporary.
static void hand_over_303(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 temporary) {
    if (destination != temporary) call(rt, ctx, guest::holder_reset, {destination, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

} // namespace st_088260FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088260FC;

// With a positive count (argument 2): asks the object held by argument 3 (virtual +0x50) for a 64-bit value, passes it with the
// record value of argument 1 to 0x0885C848 and returns the answer to argument 0 as a new Adhoc bool.
GT_FUNCTION(0x088260FCu, MRaceOperator_pushSeriesCourseCode, Void, (Game &game, u32 destination, u32 context, s32 count, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    const Ptr<Object_0885C848> inner = record_value_303(game.rt, game.ctx, frame.at(4u), context);
    const u32 object = checked_303(game.rt, game.ctx, *holder, text_08C99B24);
    const GuestResult both = call_virtual(game, object, 0x50u, {object});
    const u32 low = both.v0;
    const u32 high = both.v1;
    const u32 answer = push_series_course_code(game, inner, 0u, low, high);
    adhoc_new_bool_object(game, frame.at(0u), answer);
    hand_over_303(game.rt, game.ctx, destination, frame.at(0u));
}

// With a positive count (argument 2): gets the account car parameter named by the object held by argument 3 (virtual +0x3C);
// when there is one, wraps it with 0x08857EE4 and moves it into the holder of argument 0.
GT_FUNCTION(0x08826628u, MRaceOperator_getAccountCarParameter, Void, (Game &game, u32 destination, u32 context, s32 count, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (count <= 0) return;
    const u32 inner = record_value_303(game.rt, game.ctx, frame.at(4u), context);
    const u32 object = checked_303(game.rt, game.ctx, *holder, text_08C99B24);
    const u32 key = call_virtual(game, object, 0x3Cu, {object}).v0;
    const Ptr<Object_08857B24_1> parameter = RaceOperator_get_account_car_parameter(game, inner, key);
    if (parameter == 0u) return;
    make_car_parameter_holder(game, address_of(local_0), parameter, 0u);
    hand_over_303(game.rt, game.ctx, destination, address_of(local_0));
}

// With a positive count (argument 2): gets the account fixed car parameter named by the object held by argument 3 (virtual +0x3C),
// wraps it with 0x08857EE4 and moves it into the holder of argument 0.
GT_FUNCTION(0x08826B80u, MRaceOperator_getAccountFixedCarParameter, Void, (Game &game, u32 destination, u32 context, s32 count, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (count <= 0) return;
    const u32 inner = record_value_303(game.rt, game.ctx, frame.at(4u), context);
    const u32 object = checked_303(game.rt, game.ctx, *holder, text_08C99B24);
    const u32 key = call_virtual(game, object, 0x3Cu, {object}).v0;
    const Ptr<Object_08857B24_1> parameter = RaceOperator_get_account_fixed_car_parameter(game, inner, key);
    make_car_parameter_holder(game, address_of(local_0), parameter, 0u);
    hand_over_303(game.rt, game.ctx, destination, address_of(local_0));
}

// With a positive count (argument 2): passes to 0x0885EE1C the value opened from argument 1 and what 0x08845798 gives for the
// object 0x088458D0 makes from argument 3.
GT_FUNCTION(0x08829B94u, MOrganizer_setGameCondition, Void, (Game &game, u32, u32 context, s32 count, u32 key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (count <= 0) return;
    const Ptr<Object_0885EE1C> found = opened_value_303(game.rt, game.ctx, frame.at(4u), context);
    mGameCondition_holder_from(game, &local_0, key);
    const Ptr<Object_08845798> object = checked_303(game.rt, game.ctx, local_0, text_08C9A31C);
    const u32 part = func_08845798(game, object);
    func_0885EE1C(game, found, part);
    gt_core_holder_destroy(game, &local_0);
}

// With a positive count (argument 2): passes to 0x0885E83C the value opened from argument 1 and the 64-bit value of the object
// held by argument 3 (virtual +0x50).
GT_FUNCTION(0x0882B31Cu, MOrganizer_loadingCourseSpeculation, Void, (Game &game, u32, u32 context, s32 count, Ptr<u32> holder)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    const Ptr<Object_0885E83C> handle = opened_value_303(game.rt, game.ctx, frame.at(0u), context);
    const u32 object = checked_303(game.rt, game.ctx, *holder, text_08C9A2B4);
    const GuestResult both = call_virtual(game, object, 0x50u, {object});
    const u32 low = both.v0;
    const u32 high = both.v1;
    func_0885E83C(game, handle, 0u, low, high);
}

// With a positive count (argument 2): passes to 0x088DAD9C the target of argument 1 and whether the object held by argument 3
// answers nonzero (virtual +0x3C).
GT_FUNCTION(0x0882B460u, MOrganizer_setApplicationTimeLimitNoStopAtPause, Void, (Game &game, u32, u32 context, s32 count, Ptr<u32> holder)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    const Ptr<Object_0881B068> found = opened_value_303(game.rt, game.ctx, frame.at(0u), context);
    const Ptr<Object_088DAD9C> target = func_0885EDF8(game, found);
    const u32 object = checked_303(game.rt, game.ctx, *holder, text_08C9A2B4);
    const u32 flag = call_virtual(game, object, 0x3Cu, {object}).v0;
    func_088DAD9C(game, target, flag != 0u ? 1u : 0u);
}

// Fills the record (argument 0) from three keys (arguments 1-3) through a temporary string and value holder, then drops the
// string's reference, freeing it on the last one; the shared empty string is left alone.
GT_FUNCTION(0x0882D4BCu, post_script_event, Void, (Game &game, Ptr<Object_08809BB0_1> record, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x30u);
    const u32 text = frame.at(4u);
    GT_LOCAL(u32, value, 8u);
    String_from_text(game, text, second, frame.at(1u));
    add_new_script_event(game, address_of(value), record, first, text, third);
    func_089A9324(game, record, &value);
    gt_core_holder_destroy(game, &value);
    const u32 data = word(game, text);
    const u32 block = data - 0xCu;
    const u32 empty_block = &g_empty_string_sentinel;
    if (block == empty_block) return;
    const s32 references = signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
    if (references <= 0) String_free_block(game, block);
}

// With a positive count (argument 2): calls 0x088D76EC on the target of argument 1 with the answer of the object held by
// argument 3 (virtual +0x3C), then returns the Adhoc integer 0 to argument 0.
GT_FUNCTION(0x0882DE9Cu, MOrganizer_dropRequest, Void, (Game &game, u32 destination, u32 context, s32 count, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    const Ptr<Object_0881B068> found = opened_value_303(game.rt, game.ctx, frame.at(4u), context);
    const Ptr<Object_08865F04_2> target = func_0885EDF8(game, found);
    const u32 object = checked_303(game.rt, game.ctx, *holder, text_08C9A2B4);
    const u32 chosen = call_virtual(game, object, 0x3Cu, {object}).v0;
    drop_slot_request(game, target, chosen);
    adhoc_new_integer_object(game, frame.at(0u), 0u);
    hand_over_303(game.rt, game.ctx, destination, frame.at(0u));
}

// With a positive count (argument 2): sets the byte at +0x5BE of the target of argument 1 to the inverse of the answer of the
// object held by argument 3 (virtual +0x30), then returns the Adhoc integer 0 to argument 0.
GT_FUNCTION(0x0882E548u, MOrganizer_setDataSynchronizeAtStart, Void, (Game &game, u32 destination, u32 context, s32 count, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    const Ptr<Object_0881B068> found = opened_value_303(game.rt, game.ctx, frame.at(4u), context);
    const Ptr<Object_0882E548_target> target = func_0885EDF8(game, found);
    const u32 object = checked_303(game.rt, game.ctx, *holder, text_08C9A2B4);
    const u32 inverse = call_virtual(game, object, 0x30u, {object}).v0 ^ 1u;
    target->data_sync_start = inverse;
    adhoc_new_integer_object(game, frame.at(0u), 0u);
    hand_over_303(game.rt, game.ctx, destination, frame.at(0u));
}

// Only when the count (argument 2) is not positive: returns to argument 0, as an Adhoc integer, what 0x0885E4B8 gives for the
// value opened from argument 1.
GT_FUNCTION(0x0882ED78u, MOrganizer_racers_num, Void, (Game &game, u32 destination, u32 context, s32 count)) {
    GT_FRAME(0x20u);
    if (count > 0) return;
    const Ptr<Object_0885E41C> handle = opened_value_303(game.rt, game.ctx, frame.at(4u), context);
    const u32 number = func_0885E4B8(game, handle);
    adhoc_new_integer_object(game, frame.at(0u), number);
    hand_over_303(game.rt, game.ctx, destination, frame.at(0u));
}

// Returns to argument 0, as an Adhoc bool, what 0x088D7794 gives for the target of argument 1 and an index: the answer of the
// object held by argument 3 (virtual +0x3C) when argument 2 is 1, else -1.
GT_FUNCTION(0x0882F97Cu, MOrganizer_startRaceRequest, Word, (Game &game, u32 destination, u32 source, u32 selector, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 result = frame.at(4u);
    u32 index = 0xFFFFFFFFu;
    if (selector == 1u) {
        const u32 object = checked_303(game.rt, game.ctx, *holder, text_08C9A2B4);
        index = call_virtual(game, object, 0x3Cu, {object}).v0;
    }
    mOrganizer_holder_from(game, &temporary, source);
    const Ptr<Object_0881B068> value = checked_303(game.rt, game.ctx, temporary, text_08C9A2F8);
    const Ptr<Object_0881B068> found = func_088294D0(game, value);
    const Ptr<Object_08865F04_2> target = func_0885EDF8(game, found);
    const u32 answer = schedule_race_start(game, target, index);
    adhoc_new_bool_object(game, result, answer);
    hand_over_303(game.rt, game.ctx, destination, result);
    return gt_core_holder_destroy(game, &temporary);
}

// With a positive count (argument 2): stores at +0x5BA of the target of argument 1 the answer of the object held by argument 3
// (virtual +0x30), then returns the Adhoc integer 0 to argument 0.
GT_FUNCTION(0x0882FA68u, MOrganizer_setLoopSessionMode, Void, (Game &game, u32 destination, u32 source, s32 count, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    const u32 object = checked_303(game.rt, game.ctx, *holder, text_08C9A2B4);
    const u32 flag = call_virtual(game, object, 0x30u, {object}).v0;
    GT_LOCAL(u32, temporary, 4u);
    mOrganizer_holder_from(game, &temporary, source);
    const Ptr<Object_0881B068> value = checked_303(game.rt, game.ctx, temporary, text_08C9A2F8);
    const Ptr<Object_0881B068> found = func_088294D0(game, value);
    const Ptr<Object_0882FA68_target> target = func_0885EDF8(game, found);
    gt_core_holder_destroy(game, &temporary);
    target->loop_session_mode = flag;
    adhoc_new_integer_object(game, frame.at(0u), 0u);
    hand_over_303(game.rt, game.ctx, destination, frame.at(0u));
}

} // namespace gt::game
