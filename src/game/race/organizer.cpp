// Organizer: the engine side and the natives of MOrganizer, the race/session organizer (layout and
// evidence: include/gt/game/organizer.hpp; names from GT's registration, config/symbol_addrs.txt).
//
// Engine functions take the OrganizerHandle in a0 (the script object's engine object) and work on the
// OrganizerData its first word points to. A function is named after the method or attribute whose native
// calls it when only that one does; the ones several natives share keep func_XXXXXXXX. Registered
// functions replace the recompiled originals; the ones commented out at the end were not compared in any
// fast, dense (GT_DECOMP_DENSE: every call of the function compared) or full run of the PR (or reach calls the harness can't replay), so the gate can't verify them.
//
// Modding: the organizer is where a session starts, runs and ends; a mod that wants, say, a different
// session setup changes the engine functions behind enterCourse and the entry setters. Keep the original
// behaviour for the differential gate and make such changes opt-in.
#include "gt/types/0882.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0885.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/organizer.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

using ::gt::guest::View;
using namespace gt::game::natives;

// The OrganizerData behind the OrganizerHandle in a0.
View<OrganizerData> data_of(Game &game, u32 handle) {
    return *View<OrganizerHandle>(game.rt.memory(), handle).data();
}

// self as `self_as` into the holder, then its engine object (`core_of`); the holder is dropped before returning.
template <typename SelfAs, typename CoreOf>
u32 self_core_at(Game &game, u32 holder, u32 source, SelfAs self_as, CoreOf core_of) {
    self_as(game, holder, source);
    const u32 target = word(game, holder);
    if (target == 0u) gt_core_null_object_check(game);
    const u32 core = core_of(game, target);
    gt_core_holder_destroy(game, holder);
    return core;
}

// The organizer core of the handle in `self`.
u32 organizer_core_at(Game &game, u32 holder, u32 self) {
    return self_core_at(game, holder, self, with_words<mOrganizer_holder_from>, with_words<func_088294D0>);
}

// The common shape of argument-less MOrganizer natives: self as the organizer, its core, then `engine(core)`.
template <typename Engine>
void organizer_call(Game &game, u32 self, Engine engine) {
    GT_FRAME(0x20u);
    const u32 core = organizer_core_at(game, frame.at(0u), self);
    engine(game, core);
}

// MOrganizer.setRaceSound / setSoundContext: convert argv[0], fetch self as organizer, set the holder.
template <typename Convert, typename Set>
void organizer_set(Game &game, u32 self, u32 argc, u32 argv, Convert convert, Set set) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, organizer, 0u);
    GT_LOCAL(u32, value, 4u);
    convert(game, address_of(value), argv);
    mOrganizer_holder_from(game, &organizer, self);
    const u32 target = organizer;
    if (target == 0u) gt_core_null_object_check(game);
    set(game, target, address_of(value));
    gt_core_holder_destroy(game, &organizer);
    gt_core_holder_destroy(game, &value);
}

// An Adhoc argument as a whole number (its toInt()).
u32 int_of_object(Game &game, u32 object) {
    if (object == 0u) gt_core_null_object_check(game);
    return to_int(game, object);
}

// An Adhoc argument as a boolean (its toBool()).
u32 bool_of_object(Game &game, u32 object) {
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, kToBool, {object}).v0;
}

// *result = the holder `wrap(out, object)` fills, then the holder is dropped.
template <typename Wrap>
void return_wrapped_at(Game &game, u32 result, u32 holder, u32 object, Wrap wrap) {
    wrap(game, holder, object);
    if (result != holder) gt_core_holder_reset(game, result, word(game, holder));
    gt_core_holder_destroy(game, holder);
}

} // namespace

// MRaceOperator::setOrganizer hands the operator over: the word +0x3F50 = v.
// Stores `value` in the organizer's word +0x3F50.
GT_FUNCTION(0x0885E424u, func_0885E424, Void, (Game &game, u32 handle, u32 value)) {
    data_of(game, handle).unk_3F50() = value;
}

// Tail-calls func_088D9F80 on the object at +0x5AC; v0 is first loaded with *a0, as the original does.
GT_FUNCTION(0x0885EC1Cu, func_0885EC1C, Word, (Game &game, u32 handle)) {
    return func_088D9F80(game, u32(data_of(game, handle).unk_5AC()));
}

// canEnterCourse: the boolean from can_enter_course_2 on the object at +0x5AC.
GT_FUNCTION(0x0885E8B8u, Organizer_can_enter_course, Word, (Game &game, u32 handle)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08865F04_2> object = u32(data_of(game, handle).unk_5AC());
    const u32 can = can_enter_course_2(game, object);
    return can != 0u ? 1u : 0u;
}

// requestLoadingCourse: wait_until_ready(this), then store_course_code_and_signal(the object at +0x5AC) as a tail call.
GT_FUNCTION(0x0885E848u, Organizer_request_loading_course, Word, (Game &game, Ptr<Object_0885E7DC> handle)) {
    GT_FRAME(0x10u);
    wait_until_ready(game, handle);
    frame.close();
    return store_course_code_and_signal(game, handle->organizer->f5AC);
}

// The race display (+0x600) inside the organizer data.
GT_FUNCTION(0x0885EE58u, func_0885EE58, Word, (Game &game, u32 handle)) {
    return data_of(game, handle).race_display().address();
}

// The replay buffer (+0x3F80) inside the organizer data.
GT_FUNCTION(0x0885EE70u, func_0885EE70, Word, (Game &game, u32 handle)) {
    return data_of(game, handle).replay_buffer().address();
}

// Forwards to func_0889366C on the race display (+0x600).
GT_FUNCTION(0x0885E758u, func_0885E758, Void, (Game &game, u32 handle, u32 first, u32 second)) {
    func_0889366C(game, data_of(game, handle).race_display().address(), first, second);
}

// Forwards to func_08865F68 on the pause object (+0x3F58).
GT_FUNCTION(0x0885EF44u, func_0885EF44, Void, (Game &game, u32 handle)) {
    func_08865F68(game, data_of(game, handle).unk_3F58().address());
}

// Forwards to func_08865F70 on the pause object (+0x3F58).
GT_FUNCTION(0x0885EF50u, func_0885EF50, Void, (Game &game, u32 handle)) {
    func_08865F70(game, data_of(game, handle).unk_3F58().address());
}

// Forwards to func_08865F54 on the pause object (+0x3F58).
GT_FUNCTION(0x0885EF18u, func_0885EF18, Void, (Game &game, Ptr<Object_0885EEEC> handle)) {
    func_08865F54(game, data_of(game, handle).unk_3F58().address());
}

// attribute window_max setter: forwards to set_window_max on the camera (+0x5CC).
GT_FUNCTION(0x0885E734u, Organizer_set_window_max, Void, (Game &game, u32 handle, u32 value)) {
    set_window_max(game, data_of(game, handle).camera().address(), value);
}

// func_0885E6E0(a, b): func_08917870(camera, b, a).
GT_FUNCTION(0x0885E6E0u, func_0885E6E0, Void, (Game &game, u32 handle, u32 first, u32 second)) {
    func_08917870(game, data_of(game, handle).camera().address(), second, first);
}

// func_0885E498(this, x): func_08891C54(the replay buffer, x or the word +0x8C).
GT_FUNCTION(0x0885E498u, func_0885E498, Void, (Game &game, Ptr<Object_0885E498> handle, u32 value)) {
    const View<OrganizerData> data = data_of(game, handle);
    const u32 x = value != 0u ? value : data.unk_8C().value();
    func_08891C54(game, data.replay_buffer().address(), x);
}

// func_0885EC80(a, b): rebuild_entry_car_parameter(data, a, b, 0).
GT_FUNCTION(0x0885EC80u, func_0885EC80, Void, (Game &game, Ptr<Object_0885E4D0> handle, u32 first, Ptr<Object_0881AFA0_1> second)) {
    rebuild_entry_car_parameter(game, handle->entry_table, first, second, 0u);
}

// set_entry_driver_parameter(a, b, c): find the entry's record, then copy_record_data(record + 0x20, c).
GT_FUNCTION(0x0885ED58u, set_entry_driver_parameter, Void, (Game &game, u32 handle, u32 entry, u32 slot, Ptr<Object_0885ED58_3> value)) {
    GT_FRAME(0x10u);
    u32 index = slot;
    if (signed_of(index) < 0) index = func_088F8A14(game, u32(data_of(game, handle).unk_5B4()), entry);
    const Ptr<Object_0885ED58_record> record = get_slot_object(game, u32(data_of(game, handle).unk_5B4()), entry, index);
    frame.close();
    copy_record_data(game, address_of(record->record_data), value);
}

// pauseRace: is_online_link_ready(the object at +0x5AC); non-zero tells the pause object 0, else set_first_busy_flag(the object, flag).
GT_FUNCTION(0x0885EF78u, pause_race, Void, (Game &game, u32 handle, u32 value)) {
    GT_FRAME(0x10u);
    const u32 flag = value & 255u;
    const u32 result = is_online_link_ready(game, u32(data_of(game, handle).unk_5AC()));
    frame.close();
    if (result != 0u) {
        set_byte_on_accepting_objects(game, data_of(game, handle).unk_3F58().address(), 0u);
        return;
    }
    set_first_busy_flag(game, u32(data_of(game, handle).unk_5AC()), flag);
}

// MOrganizer.startGameObjectLoop: self as organizer, its core, then Organizer_start_game_object_loop(core).
GT_FUNCTION(0x0882A530u, MOrganizer_startGameObjectLoop, Void, (Game &game, u32, u32 self)) {
    organizer_call(game, self, with_words<Organizer_start_game_object_loop>);
}

// MOrganizer.enterCourse: self as organizer, its core, then Organizer_enter_course(core).
GT_FUNCTION(0x0882A0C0u, MOrganizer_enterCourse, Void, (Game &game, u32, u32 self)) {
    organizer_call(game, self, with_words<Organizer_enter_course>);
}

// MOrganizer.enableSoundingRace: self as organizer, its core, then Organizer_enable_sounding_race(core).
GT_FUNCTION(0x0882A378u, MOrganizer_enableSoundingRace, Void, (Game &game, u32, u32 self)) {
    organizer_call(game, self, with_words<Organizer_enable_sounding_race>);
}

// MOrganizer.disableSoundingRace: self as organizer, its core, then Organizer_disable_sounding_race(core).
GT_FUNCTION(0x0882A320u, MOrganizer_disableSoundingRace, Void, (Game &game, u32, u32 self)) {
    organizer_call(game, self, with_words<Organizer_disable_sounding_race>);
}

// MOrganizer.enableRenderingRace: self as organizer, its core, then Organizer_enable_rendering_race(core).
GT_FUNCTION(0x0882A428u, MOrganizer_enableRenderingRace, Void, (Game &game, u32, u32 self)) {
    organizer_call(game, self, with_words<Organizer_enable_rendering_race>);
}

// MOrganizer.disableRenderingRace: self as organizer, its core, then Organizer_disable_rendering_race(core).
GT_FUNCTION(0x0882A3D0u, MOrganizer_disableRenderingRace, Void, (Game &game, u32, u32 self)) {
    organizer_call(game, self, with_words<Organizer_disable_rendering_race>);
}

// MOrganizer.setRaceSound(sound): with at least one argument, convert argv[0] as race sound and set it.
GT_FUNCTION(0x088297E8u, MOrganizer_setRaceSound, Void, (Game &game, u32, u32 self, u32 argc, u32 argv)) {
    organizer_set(game, self, argc, argv, with_words<mRaceSound_holder_from>, with_words<func_08829538>);
}

// MOrganizer.setSoundContext(context): with at least one argument, convert argv[0] as sound context and set it.
GT_FUNCTION(0x08829868u, MOrganizer_setSoundContext, Void, (Game &game, u32, u32 self, u32 argc, u32 argv)) {
    organizer_set(game, self, argc, argv, with_words<mSoundContext_holder_from>, with_words<func_088294D8>);
}

// MOrganizer.getEntryMaxAtCurrentRace() -> integer.
GT_FUNCTION(0x0882FE1Cu, MOrganizer_getEntryMaxAtCurrentRace, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    const u32 core = organizer_core_at(game, frame.at(4u), self);
    const u32 max = func_0885EC1C(game, core);
    return_integer(game, result, frame.at(0u), max);
}

// MOrganizer.canEnterCourse() -> boolean.
GT_FUNCTION(0x0882F498u, MOrganizer_canEnterCourse, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    const u32 core = organizer_core_at(game, frame.at(4u), self);
    const u32 can = Organizer_can_enter_course(game, core);
    return_bool(game, result, frame.at(0u), can);
}

// MOrganizer.setChangeableDriverParameterAtBeginningOfSession(entry, slot or nil, driver parameter), with at least three arguments.
GT_FUNCTION(0x0882B9C4u, MOrganizer_setChangeableDriverParameterAtBeginningOfSession, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_0882B9C4_3> argv)) {
    if (signed_of(argc) <= 2) return;
    GT_FRAME(0x30u);
    const u32 core = organizer_core_at(game, frame.at(4u), self);
    const u32 entry = int_of_object(game, argv->entry);
    const u32 slot_object = argv->slot_object;
    const u32 slot = slot_object != 0u ? int_of_object(game, slot_object) : 0xFFFFFFFFu;
    const Ptr<Object_0885ED58_3> driver = self_core_at(game, frame.at(0u), argv + 8u, with_words<mCarDriverParameter_holder_from>, with_words<func_0884D3D8>);
    set_entry_driver_parameter(game, core, entry, slot, driver);
}

// MOrganizer.getEntriedDriverParameter(entry[, slot]) -> the driver parameter, if there is one.
GT_FUNCTION(0x08830874u, MOrganizer_getEntriedDriverParameter, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_08830874_3> argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x30u);
    const Ptr<Object_0885ECF4> core = organizer_core_at(game, frame.at(4u), self);
    const s32 entry = static_cast<s32>(int_of_object(game, argv->entry));
    if (entry < 0) return;
    const u32 slot = signed_of(argc) < 2 ? 0xFFFFFFFFu : int_of_object(game, argv->slot);
    const u32 driver = Organizer_get_entried_driver_parameter(game, core, static_cast<u32>(entry), static_cast<s32>(slot));
    if (driver != 0u) return_wrapped_at(game, result, frame.at(0u), driver, with_words<mCarDriverParameter_new_object_for>);
}

// MOrganizer.getCurrentRaceParameter() -> the current race's parameter.
GT_FUNCTION(0x0883332Cu, MOrganizer_getCurrentRaceParameter, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0881B068> core = organizer_core_at(game, frame.at(4u), self);
    const u32 race = func_0885EDF8(game, core);
    return_wrapped_at(game, result, frame.at(0u), race + 4u, mRaceParameter_new_object_for);
}

// MOrganizer.setDrivingLineDispFlag(entry, flag), with at least two arguments.
GT_FUNCTION(0x0882BFA0u, MOrganizer_setDrivingLineDispFlag, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_0882BFA0_3> argv)) {
    if (signed_of(argc) <= 1) return;
    GT_FRAME(0x30u);
    const u32 core = organizer_core_at(game, frame.at(0u), self);
    const u32 entry = int_of_object(game, argv->entry);
    const u32 flag = bool_of_object(game, argv->f4);
    set_driving_line_disp_flag(game, core, entry, flag);
}

// MOrganizer.setCameraTarget(a, b), with at least two arguments.
GT_FUNCTION(0x0882AFB4u, MOrganizer_setCameraTarget, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_0882AFB4_3> argv)) {
    if (signed_of(argc) <= 1) return;
    GT_FRAME(0x30u);
    const u32 core = organizer_core_at(game, frame.at(0u), self);
    const u32 first = int_of_object(game, argv->f0);
    const u32 second = int_of_object(game, argv->f4);
    func_0885E6E0(game, core, first, second);
}

// MOrganizer.setNoInputLimitSecond(seconds), with at least one argument.
GT_FUNCTION(0x0882B50Cu, MOrganizer_setNoInputLimitSecond, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_0882B50C_3> argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x20u);
    const Ptr<Object_0885E9F8> core = organizer_core_at(game, frame.at(0u), self);
    const u32 value = int_of_object(game, argv->input_limit_second);
    Organizer_set_no_input_limit_second(game, core, value);
}

// MOrganizer.setApplicationEndSessionSecond(seconds), with at least one argument.
GT_FUNCTION(0x0882B3C0u, MOrganizer_setApplicationEndSessionSecond, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_0882B3C0_3> argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x20u);
    const Ptr<Object_0885E9EC> core = organizer_core_at(game, frame.at(0u), self);
    const u32 value = int_of_object(game, argv->session_end_second);
    Organizer_set_application_end_session_second(game, core, value);
}

// MOrganizer.getEntryControlType(entry) -> integer.
GT_FUNCTION(0x0882FEB0u, MOrganizer_getEntryControlType, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_0882FEB0_3> argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x30u);
    const u32 entry = int_of_object(game, argv->entry);
    GT_LOCAL(u32, organizer, 4u);
    mOrganizer_holder_from(game, &organizer, self);
    const Ptr<Object_0881B068> target = organizer;
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> core = func_088294D0(game, target);
    const Ptr<Object_08865F04_2> race = func_0885EDF8(game, core);
    gt_core_holder_destroy(game, &organizer);
    const u32 control = get_entry_control_type(game, race, entry);
    return_integer(game, result, frame.at(0u), control);
}

// MOrganizer.hasLoadingCarDone() -> boolean.
GT_FUNCTION(0x0882F404u, MOrganizer_hasLoadingCarDone, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0885E91C> core = organizer_core_at(game, frame.at(4u), self);
    const u32 done = Organizer_has_loading_car_done(game, core);
    return_bool(game, result, frame.at(0u), done);
}

// MOrganizer.setRaceDisplayTarget(a, b), with at least two arguments.
GT_FUNCTION(0x0882BAD4u, MOrganizer_setRaceDisplayTarget, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_0882BAD4_3> argv)) {
    if (signed_of(argc) <= 1) return;
    GT_FRAME(0x30u);
    const u32 core = organizer_core_at(game, frame.at(0u), self);
    const Ptr<Object_08889BB4> display = func_0885EE58(game, core);
    const u32 first = int_of_object(game, argv->f0);
    const u32 second = int_of_object(game, argv->f4);
    func_0889368C(game, display, first, second);
}

// MOrganizer.getGameCondition() -> the game condition.
GT_FUNCTION(0x08832BB4u, MOrganizer_getGameCondition, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0885EE04> core = organizer_core_at(game, frame.at(4u), self);
    const u32 condition = Organizer_get_game_condition(game, core);
    return_wrapped_at(game, result, frame.at(0u), condition, with_words<mGameCondition_new_object_for>);
}

// MOrganizer.getRaceSound() -> a copy of the race sound holder.
GT_FUNCTION(0x08833C24u, MOrganizer_getRaceSound, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, organizer, 0u);
    GT_LOCAL(u32, sound, 4u);
    mOrganizer_holder_from(game, &organizer, self);
    const Ptr<Object_08829314> target = organizer;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 source = func_08829314(game, target);
    func_08835AB8(game, address_of(sound), source);
    gt_core_holder_destroy(game, &organizer);
    if (result != address_of(sound)) gt_core_holder_reset(game, result, sound);
    gt_core_holder_destroy(game, &sound);
}

// MOrganizer.setBackRaceParameter(parameter), with at least one argument.
GT_FUNCTION(0x08829A78u, MOrganizer_setBackRaceParameter, Void, (Game &game, u32, u32 self, u32 argc, u32 argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x20u);
    const Ptr<Object_0881B068> core = organizer_core_at(game, frame.at(4u), self);
    const Ptr<Object_08829A78_race> race = func_0885EDF8(game, core);
    GT_LOCAL(u32, parameter_holder, 0u);
    mRaceParameter_holder_from(game, &parameter_holder, argv);
    const u32 target = parameter_holder;
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885BE70_1> parameter = func_08846E50(game, target);
    copy_race_parameter(game, address_of(race->race_parameter), parameter);
    gt_core_holder_destroy(game, &parameter_holder);
}

} // namespace gt::game
