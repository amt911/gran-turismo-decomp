// RaceOperator: the engine side and the natives of MRaceOperator, the object that runs the race session on
// the script side (layout and evidence: include/gt/game/race_operator.hpp; names from GT's registration,
// config/symbol_addrs.txt).
//
// Engine functions take the RaceOperatorHandle in a0 (the script object's engine object); the natives are
// `MRaceOperator_<method>`. Engine functions with no script name keep func_XXXXXXXX. Registered functions
// replace the recompiled originals; the ones commented out at the end are never compared on their own by
// the pad routes (nested in decompiled callers they ran as originals until nested verification; see their registrations), so the gate can't verify them.
//
// Modding: window_max, the memory plan and the series course codes live in RaceOperatorData; most of their
// readers here aren't verified by the gate yet (see the unregistered list at the end). Keep the original
// behaviour for the differential gate and make changes opt-in.
#include "gt/types/0885.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/race_operator.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

using gt::guest::View;
using namespace natives;

// The script object MRaceOperator: its engine object.
constexpr u32 kEngineObject = 0x14u;

// The data of the operator handle.
View<RaceOperatorData> data_of(Game &game, u32 handle) {
    return *View<RaceOperatorHandle>(game.rt.memory(), handle).data();
}

// The address of the slot `index` (392 bytes each) of the data the operator handle holds.
u32 slot_address(Game &game, u32 handle, u32 index) {
    return word(game, word(game, handle)) + index * 392u;
}

// The address of one of the blocks of the memory plan.
u32 memory_assign(Game &game, u32 handle, u32 index) {
    return data_of(game, handle).memory_assign(index).address();
}

// self as MRaceOperator (through `holder`, in the frame of the caller), then its engine object; the holder is dropped.
u32 race_operator(Game &game, u32 holder, u32 self) {
    mRaceOperator_holder_from(game, holder, self);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 engine = word(game, object + kEngineObject);
    gt_core_holder_destroy(game, holder);
    return engine;
}

// The toInt() of the argument `index`; a null argument is only reported.
u32 checked_int_argument(Game &game, u32 argv, u32 index) {
    const u32 argument_object = word(game, argv + 4u * index);
    if (argument_object == 0u) gt_core_null_object_check(game);
    return to_int(game, argument_object);
}

// A native without arguments: *out = the boolean `query` answers for the engine object.
void return_query(Game &game, u32 out, u32 self, u32 (*query)(Game &, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 engine = race_operator(game, address_of(local_4), self);
    const u32 answer = query(game, engine);
    return_bool(game, out, frame.at(0u), answer);
}

} // namespace

// set_organizer(handle, x): +0x4 = x, then func_0885E424(x, the word +0x0).
GT_FUNCTION(0x0885BB9Cu, RaceOperator_set_organizer, Void, (Game &game, Ptr<Object_0885BB9C> handle, u32 organizer)) {
    const u32 head = handle->head;
    handle->organizer = organizer;
    func_0885E424(game, organizer, head);
}

// personal_id(handle) -> the 64-bit value +0x28 of the data.
GT_FUNCTION(0x0885BBD8u, RaceOperator_personal_id, DoubleWord, (Game &game, Ptr<Object_0885BBD8> handle)) {
    const Ptr<Object_0885BBD8_data> data = handle->f0;
    const u32 low = data->id_low;
    return pair(low, data->id_high);
}

// get_target_slot(handle, n) -> the index of the n-th slot (from 0) of the data (slots, count) that
// get_target_parameter accepts, or -1.
GT_FUNCTION(0x0885BBF0u, RaceOperator_get_target_slot, Word, (Game &game, Ptr<Object_0885BBF0> handle, u32 number)) {
    GT_FRAME(0x20u);
    u32 remaining = number;
    for (s32 index = 0; index < handle->target_slots->f4; ++index) {
        const Ptr<Object_0885D4CC> slot = slot_address(game, handle, static_cast<u32>(index));
        if (get_target_parameter(game, slot) == 0u) continue;
        if (--remaining == 0xFFFFFFFFu) return static_cast<u32>(index);
    }
    return 0xFFFFFFFFu;
}

// set_with_ghost(handle, v): the byte with_ghost (+0x18) of the data = v.
GT_FUNCTION(0x0885BC90u, RaceOperator_set_with_ghost, Void, (Game &game, Ptr<Object_0885BC90> handle, u32 value)) {
    handle->f0->f18 = value;
}

// build_race(handle) -> set_up_race_session(the word +0x4, the data's +0x7C, +0x80, +0x84, and +0x88 when the byte +0x19
// is set), under the lock handle + 8.
GT_FUNCTION(0x0885BD3Cu, RaceOperator_build_race, Word, (Game &game, Ptr<Object_0885BD3C> handle)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, handle + 8u);
    const Ptr<Object_0885BD3C_data> data = handle->f0;
    const u32 extra = data->has_extra == 0u ? 0u : u32(data->extra);
    const Ptr<Object_0885E430> organizer = handle->organizer;
    const u32 result = set_up_race_session(game, organizer, data->race_parameter, data->game_condition, data->gadget_condition, extra);
    gt_libc_page_heap_heap_unlock(game, handle + 8u);
    return result;
}

// is_online(handle) -> race_parameter::online_on(the object at +0x7C of the data).
GT_FUNCTION(0x0885BE14u, RaceOperator_is_online, Word, (Game &game, Ptr<Object_0885BE14> handle)) {
    GT_FRAME(0x10u);
    return RaceParameter_online_on(game, handle->f0->f7C);
}

// set_race_parameter(handle, index): copy_race_parameter(the member +0x7C of the data, index) unless index is 0
// (the attribute handler MRaceOperator_race_parameter passes 0 or the race parameter's index from 0x08846E50).
GT_FUNCTION(0x0885BE70u, RaceOperator_set_race_parameter, Void, (Game &game, Ptr<Object_0885BE70> handle, Ptr<Object_0885BE70_1> index)) {
    if (index == 0u) return;
    copy_race_parameter(game, handle->f0->f7C, index);
}

// set_game_condition(handle, x): copy_block_contents(the member +0x80 of the data, x).
GT_FUNCTION(0x0885BE98u, RaceOperator_set_game_condition, Void, (Game &game, Ptr<Object_0885BE98> handle, u32 value)) {
    copy_block_contents(game, handle->f0->f80, value);
}

// set_gadget_condition(handle, x): copy_array_contents(the member +0x84 of the data, x).
GT_FUNCTION(0x0885BEBCu, RaceOperator_set_gadget_condition, Void, (Game &game, Ptr<Object_0885BEBC> handle, u32 value)) {
    copy_array_contents(game, handle->f0->f84, value);
}

// get_account_car_parameter(handle, i): func_0885D54C(slot i).
GT_FUNCTION(0x0885C188u, RaceOperator_get_account_car_parameter, Word, (Game &game, u32 handle, u32 index)) {
    return func_0885D54C(game, slot_address(game, handle, index));
}

// get_account_fixed_car_parameter(handle, i): func_0885D55C(slot i).
GT_FUNCTION(0x0885C1ACu, RaceOperator_get_account_fixed_car_parameter, Word, (Game &game, u32 handle, u32 index)) {
    return func_0885D55C(game, slot_address(game, handle, index));
}

// get_account_driver_parameter(handle, i, x): get_account_driver_parameter_2(slot i, x).
GT_FUNCTION(0x0885C228u, RaceOperator_get_account_driver_parameter, Word, (Game &game, u32 handle, u32 index, u32 driver)) {
    return get_account_driver_parameter_2(game, slot_address(game, handle, index), static_cast<s32>(driver));
}

// is_theater(handle) -> the byte +0x17 of the data.
GT_FUNCTION(0x0885C35Cu, RaceOperator_is_theater, Word, (Game &game, Ptr<Object_0885C35C> handle)) {
    return handle->f0->f17;
}

// attribute window_max
GT_FUNCTION(0x0885BBBCu, RaceOperator_window_max, Word, (Game &game, Ptr<Object_0885BBB0> handle)) {
    return static_cast<u32>(data_of(game, handle).window_max().value());
}

// attribute race_parameter
GT_FUNCTION(0x0885BE8Cu, RaceOperator_race_parameter, Word, (Game &game, Ptr<Object_0885BE70> handle)) {
    return data_of(game, handle).race_parameter();
}

// getMemoryAssign_Standard: the address of block 0 of the memory plan.
GT_FUNCTION(0x0885C380u, RaceOperator_get_memory_assign_standard, Word, (Game &game, u32 handle)) {
    return memory_assign(game, handle, 0u);
}

// getMemoryAssign_WithGhost: the address of block 4 of the memory plan.
GT_FUNCTION(0x0885C38Cu, RaceOperator_get_memory_assign_with_ghost, Word, (Game &game, u32 handle)) {
    return memory_assign(game, handle, 4u);
}

// MRaceOperator.setOrganizer(organizer): with at least one argument.
GT_FUNCTION(0x08824E88u, MRaceOperator_setOrganizer, Void, (Game &game, u32, u32 self, u32 argc, u32 argv)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    if (signed_of(argc) <= 0) return;
    const Ptr<Object_0885BB9C> engine = race_operator(game, address_of(local_4), self);
    GT_LOCAL(u32, holder, 0u);
    mOrganizer_holder_from(game, &holder, argv);
    const Ptr<Object_0881B068> organizer = holder;
    if (organizer == 0u) gt_core_null_object_check(game);
    const u32 core = func_088294D0(game, organizer);
    RaceOperator_set_organizer(game, engine, core);
    gt_core_holder_destroy(game, &holder);
}

// MRaceOperator.getTargetSlot(index) -> integer, with at least one argument.
GT_FUNCTION(0x0882689Cu, MRaceOperator_getTargetSlot, Void, (Game &game, u32 out, u32 self, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    if (signed_of(argc) <= 0) return;
    const u32 engine = race_operator(game, address_of(local_4), self);
    const u32 index = checked_int_argument(game, argv, 0u);
    const u32 slot = RaceOperator_get_target_slot(game, engine, index);
    return_integer(game, out, frame.at(0u), slot);
}

// MRaceOperator.isOnline() -> boolean.
GT_FUNCTION(0x08826070u, MRaceOperator_isOnline, Void, (Game &game, u32 out, u32 self)) {
    return_query(game, out, self, with_words<RaceOperator_is_online>);
}

// MRaceOperator.getTargetCarParameter(index): the car parameter of the target slot, when there is one.
GT_FUNCTION(0x08826968u, MRaceOperator_getTargetCarParameter, Void, (Game &game, u32 out, u32 self, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    if (signed_of(argc) <= 0) return;
    const u32 engine = race_operator(game, address_of(local_4), self);
    const u32 slot = RaceOperator_get_target_slot(game, engine, checked_int_argument(game, argv, 0u));
    if (signed_of(slot) < 0) return;
    const Ptr<Object_08857B24_1> car = RaceOperator_get_account_car_parameter(game, engine, slot);
    if (car == 0u) return;
    GT_LOCAL(u32, made, 0u);
    make_car_parameter_holder(game, address_of(made), car, 0u);
    hand_back(game, out, address_of(made));
}

// MRaceOperator.getTargetDriverParameter(index, driver): that driver parameter of the target slot, when there is one.
GT_FUNCTION(0x088270E8u, MRaceOperator_getTargetDriverParameter, Void, (Game &game, u32 out, u32 self, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    if (signed_of(argc) <= 1) return;
    const u32 engine = race_operator(game, address_of(local_4), self);
    const u32 slot = RaceOperator_get_target_slot(game, engine, checked_int_argument(game, argv, 0u));
    if (signed_of(slot) < 0) return;
    const u32 driver = checked_int_argument(game, argv, 1u);
    const Ptr<Object_0884F2C4_1> parameter = RaceOperator_get_account_driver_parameter(game, engine, slot, driver);
    if (parameter == 0u) return;
    GT_LOCAL(u32, made, 0u);
    mCarDriverParameter_new_object_for(game, &made, parameter);
    hand_back(game, out, address_of(made));
}

// MRaceOperator.isTheater() -> boolean.
GT_FUNCTION(0x08825FE4u, MRaceOperator_isTheater, Void, (Game &game, u32 out, u32 self)) {
    return_query(game, out, self, with_words<RaceOperator_is_theater>);
}

// MRaceOperator.clear()
GT_FUNCTION(0x08824CB0u, MRaceOperator_clear, Void, (Game &game, u32, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    RaceOperator_clear(game, race_operator(game, address_of(local_0), self));
}

} // namespace gt::game
