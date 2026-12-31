// Structured rewrites of functions from 0881F3D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0885.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881F3D4 {

using namespace gt::game::structured;

namespace {

// Drops one reference to a string whose characters are at `text`; the empty string is never counted.
static void release_text_r500(Runtime &rt, AllegrexContext &ctx, u32 text, u32 tag) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, tag});
}

} // namespace

} // namespace st_0881F3D4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0881F3D4;

// The shared body of 0x0881F3D4 / 0x0881F4D0: with a positive count, stores what argument 0 returns from its virtual slot
// 0x3C in the record's field; otherwise builds an integer object from that field into result.
static u32 member_accessor_r500(Game &game, u32 result, u32 self, s32 count, u32 arguments, u32 field) {
    GT_FRAME(0x30u);
    const u32 holder = frame.at(count > 0 ? 8u : 4u);
    mCarCollection_holder_from(game, holder, self);
    const u32 owner = word(game, holder);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 record = func_0881B068(game, owner);
    gt_core_holder_destroy(game, holder);
    if (count > 0) {
        const u32 object = word(game, arguments);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
        put(game, record + field, value);
        return value;
    }
    adhoc_new_integer_object(game, frame.at(0u), word(game, record + field));
    const u32 made = word(game, frame.at(0u));
    if (result != frame.at(0u)) gt_core_holder_reset(game, result, made);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Accessor of the record field at +0x28: with count (a2) > 0 sets it from the first argument (a3), else returns it in *a0.
GT_FUNCTION(0x0881F3D4u, mCarCollection_recv_car_num, Word, (Game &game, u32 result, u32 self, s32 count, u32 arguments)) {
    return member_accessor_r500(game, result, self, count, arguments, 0x28u);
}

// Accessor of the record field at +0x2C: with count (a2) > 0 sets it from the first argument (a3), else returns it in *a0.
GT_FUNCTION(0x0881F4D0u, mCarCollection_trade_car_num, Word, (Game &game, u32 result, u32 self, s32 count, u32 arguments)) {
    return member_accessor_r500(game, result, self, count, arguments, 0x2Cu);
}

// (result, key, count, arguments): with at least 3 arguments, passes their values and the owner found by key to
// 0x0885C250 and stores its answer in *result as a new bool object.
GT_FUNCTION(0x0882736Cu, MRaceOperator_setOtherSlotDriverParameter, Void, (Game &game, u32 result, u32 key, s32 count, Ptr<Object_0882736C_3> arguments)) {
    GT_FRAME(0x30u);
    if (count < 3) return;

    GT_LOCAL(u32, record_holder, 8u);
    mRaceOperator_holder_from(game, &record_holder, key);
    const Ptr<Object_0882736C_record> record = record_holder;
    if (record == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C250> owner = record->owner;
    gt_core_holder_destroy(game, &record_holder);

    const u32 first_object = arguments->f0;
    if (first_object == 0u) gt_core_null_object_check(game);
    const u32 first = call_virtual(game, first_object, 0x3Cu, {first_object}).v0;

    const u32 second_object = arguments->f4;
    if (second_object == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, second_object, 0x3Cu, {second_object}).v0;

    GT_LOCAL(u32, third_holder, 4u);
    mCarDriverParameter_holder_from(game, &third_holder, arguments + 8u);
    const u32 third_object = third_holder;
    if (third_object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C1D0_3> third = func_0884D3D8(game, third_object);
    gt_core_holder_destroy(game, &third_holder);

    const u32 answer = set_other_slot_driver_parameter(game, owner, first, second, third);
    GT_LOCAL(u32, made, 0u);
    adhoc_new_bool_object(game, address_of(made), answer);
    const u32 made_object = made;
    if (result != address_of(made)) gt_core_holder_reset(game, result, made_object);
    gt_core_holder_destroy(game, &made);
}

// (result, key, count, arguments): with at least 3 arguments, looks the first one up with 0x0885C2C0; unless that gives
// -1, calls 0x0885C1D0 with it and the other two. *result becomes a bool object: the lookup succeeded.
GT_FUNCTION(0x08827B98u, MRaceOperator_setSlotDriverParameter, Void, (Game &game, u32 result, u32 key, s32 count, Ptr<Object_08827B98_3> arguments)) {
    GT_FRAME(0x30u);
    if (count < 3) return;

    GT_LOCAL(u32, record_holder, 8u);
    mRaceOperator_holder_from(game, &record_holder, key);
    const Ptr<Object_08827B98_record> record = record_holder;
    if (record == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C2C0> owner = record->owner;
    gt_core_holder_destroy(game, &record_holder);

    const u32 first_object = arguments->f0;
    if (first_object == 0u) gt_core_null_object_check(game);
    const u32 first = call_virtual(game, first_object, 0x3Cu, {first_object}).v0;
    const u32 found = func_0885C2C0(game, owner, first);
      // the "not found" value it is compared with

    if (found != 0xFFFFFFFFu) {
        const u32 second_object = arguments->f4;
        if (second_object == 0u) gt_core_null_object_check(game);
        const u32 second = call_virtual(game, second_object, 0x3Cu, {second_object}).v0;

        GT_LOCAL(u32, third_holder, 4u);
        mCarDriverParameter_holder_from(game, &third_holder, arguments + 8u);
        const u32 third_object = third_holder;
        if (third_object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0885C1D0_3> third = func_0884D3D8(game, third_object);
        gt_core_holder_destroy(game, &third_holder);
        set_driver_parameter(game, pointer_cast<Object_0885C1D0>(owner), found, second, third);
    }

    GT_LOCAL(u32, made, 0u);
    adhoc_new_bool_object(game, address_of(made), found != 0xFFFFFFFFu ? 1u : 0u);
    const u32 made_object = made;
    if (result != address_of(made)) gt_core_holder_reset(game, result, made_object);
    gt_core_holder_destroy(game, &made);
}

} // namespace gt::game
