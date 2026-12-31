// Adhoc natives of GT's game-side classes (names from GT's registrations, config/symbol_addrs.txt).
// Same shape as the UI natives: fetch self as the engine class (helpers take the native's self in
// a1, left untouched here unless an argument is converted instead), call the engine, drop holders.
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

using namespace gt::game::natives;

constexpr u32 kWatcherRemoveSlot = 0x108u;             // watcher->remove() virtual slot (byte offset)
constexpr u32 kTemporalAntialias = data_08CF6568;        // u8 flag
constexpr u32 kEnterButtonParameter = &g_08CF6540;
constexpr u32 kTextCross = text_08CABB64;                // "cross"
constexpr u32 kTextCircle = text_08CABB5C;               // "circle"
constexpr u32 kGameRecordStructure = &g_game_record_value;      // global: the game-record structure object

// The native-page calls go through their address constants: natives.hpp already declares them.
void destroy_holder(Game &game, u32 holder) { (void)call_address(game, gt_core_holder_destroy_address, {holder}); }
void reset_holder(Game &game, u32 out, u32 value) { (void)call_address(game, gt_core_holder_reset_address, {out, value}); }
void check_null_object(Game &game) { (void)call_address(game, gt_core_null_object_check_address, {}); }

using CoreCall = void (*)(Game &, u32);

// self as `cls` into a frame holder, `use(object)`, then drop the holder.
template <typename AsClass, typename Use>
void with_self(Game &game, u32 self, AsClass as_class, Use use) {
    GT_FRAME(0x20u);
    const u32 holder = frame.at(0u);
    as_class(game, holder, self);
    const u32 object = word(game, holder);
    if (object == 0u) check_null_object(game);
    use(object);
    destroy_holder(game, holder);
}

// The common shape of the MCarParameter/CarSettings natives: self as the engine class, its engine object, then
// `engine(core)` — called after the holder is dropped (`drop_first`) or before, as each original does.
void car_parameter_call(Game &game, u32 self, CoreCall engine, bool drop_first) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    mCarParameter_holder_from(game, &holder, self);
    const u32 object = holder;
    if (object == 0u) check_null_object(game);
    const u32 core = func_08854678(game, object);
    if (!drop_first) engine(game, core);
    destroy_holder(game, address_of(holder));
    if (drop_first) engine(game, core);
}

// Argument `index` as a whole number, after the null check the original does on the argument object.
u32 argument_int(Game &game, u32 arguments, u32 index) {
    const u32 object = word(game, arguments + 4u * index);
    if (object == 0u) check_null_object(game);
    return to_int(game, object);
}

// Argument `index` as a float, after the null check the original does on the argument object.
float argument_float(Game &game, u32 arguments, u32 index) {
    const u32 object = word(game, arguments + 4u * index);
    if (object == 0u) check_null_object(game);
    return to_float(game, object);
}

// Argument `index` as a string at `out`, after the null check the original does on the argument object.
void argument_string(Game &game, u32 arguments, u32 index, u32 out) {
    const u32 object = word(game, arguments + 4u * index);
    if (object == 0u) check_null_object(game);
    to_string(game, object, out);
}

} // namespace

// Watcher.append(): fetch self as the watcher engine object and append it to the watcher list.
GT_FUNCTION(0x08974058u, MWatcher_append, Void, (Game &game, u32, u32 self)) {
    with_self(game, self, with_words<mWatcher_holder_from>, [&](u32 watcher) { stamp_and_queue_pending(game, watcher); });
}

// Watcher.remove(): fetch self as the watcher engine object and call its remove virtual function.
GT_FUNCTION(0x08974004u, MWatcher_remove, Void, (Game &game, u32, u32 self)) {
    with_self(game, self, with_words<mWatcher_holder_from>, [&](u32 watcher) { call_virtual(game, watcher, kWatcherRemoveSlot, {watcher}); });
}

// MCarParameter: a car's parameter set (parts, info). begin*/end* bracket changes to it.
GT_FUNCTION(0x08854ACCu, MCarParameter_endPartsChange, Void, (Game &game, u32, u32 self)) {
    car_parameter_call(game, self, CarParameter_end_parts_change, false);
}

// MCarParameter.beginInfo(): bracket the parameter info change.
GT_FUNCTION(0x08854B74u, MCarParameter_beginInfo, Void, (Game &game, u32, u32 self)) {
    car_parameter_call(game, self, with_words<CarParameter_begin_info>, false);
}

// MCarParameter.endInfo(): close the parameter info change.
GT_FUNCTION(0x08854BC8u, MCarParameter_endInfo, Void, (Game &game, u32, Ptr<Object_0881BF5C_2> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    mCarParameter_holder_from(game, &holder, self);
    const Ptr<Object_0881B068> object = holder;
    if (object == 0u) check_null_object(game);
    const u32 core = func_08854678(game, object);
    CarParameter_end_info(game, core);
    destroy_holder(game, address_of(holder));
}

// MCarParameter.updateScratch(): drop the holder before updating the scratch.
GT_FUNCTION(0x08854C1Cu, MCarParameter_updateScratch, Void, (Game &game, u32, u32 self)) {
    car_parameter_call(game, self, with_words<refresh_cached_performance_figures>, true);
}

// The car-settings class registered by initializer 0x04B808 (suspension, gears, wing, ... — its
// script name isn't known yet). It takes self as MCarParameter, like the class above.
GT_FUNCTION(0x0884F760u, adhoc_init_04B808_beginSetting, Void, (Game &game, u32, u32 self)) {
    car_parameter_call(game, self, with_words<create_and_unpack_record_sections>, false);
}

// CarSettings.endSetting(): close the car-settings change.
GT_FUNCTION(0x0884F7B4u, adhoc_init_04B808_endSetting, Void, (Game &game, u32, u32 self)) {
    car_parameter_call(game, self, with_words<end_info_2>, false);
}

// MSceneFace.setClearColorBuffer(flag) -> 1 after setting the scene's clear-colour flag to
// toInt(argv[0]) != 0; 0 (and nothing set) without an argument. Method: (result, self, argc, argv).
GT_FUNCTION(0x0880C2D4u, MSceneFace_setClearColorBuffer, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_0880C2D4_3> argv)) {
    GT_FRAME(0x30u);
    u32 done = 0u;
    if (static_cast<s32>(argc) > 0) {
        mSceneFace_holder_from_2(game, frame.at(4u), self);
        const u32 flag = argv->f0;
        if (flag == 0u) check_null_object(game);
        const u32 truth = to_int(game, flag);
        const Ptr<Object_0880C2D4_scene_object> scene_object = word(game, frame.at(4u));
        if (scene_object == 0u) check_null_object(game);
        set_clear_color_buffer(game, scene_object->member, truth != 0u ? 1u : 0u);
        destroy_holder(game, frame.at(4u));
        done = 1u;
    }
    return_integer(game, result, frame.at(0u), done);
}

// pdistd.IsDebugVersion() -> 0: this is the release build.
GT_FUNCTION(0x08A4C848u, pdistd_IsDebugVersion, Void, (Game &game, u32 result)) {
    GT_FRAME(0x20u);
    return_integer(game, result, frame.at(0u), 0u);
}

// MCarParameter.getCarCode() -> the 64-bit code of the parameter's car.
GT_FUNCTION(0x088558F8u, MCarParameter_getCarCode, Void, (Game &game, u32 result, Ptr<Object_0881BF5C_2> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mCarParameter_holder_from(game, &local_4, self);
    const Ptr<Object_0881B068> object = local_4;
    if (object == 0u) check_null_object(game);
    const u32 core = func_08854678(game, object);
    destroy_holder(game, address_of(local_4));
    const u64 code = CarParameter_car_code(game, core);
    return_long(game, result, address_of(local_0), static_cast<u32>(code), static_cast<u32>(code >> 32u));
}

// MMusic.isPlaying() -> integer (the engine's state, not a boolean).
GT_FUNCTION(0x08A3B220u, MMusic_isPlaying, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mMusic_holder_from(game, &local_0, self);
    const Ptr<Object_08A3A788> music = local_0;
    if (music == 0u) check_null_object(game);
    const u32 playing = is_playing(game, music);
    return_integer(game, result, frame.at(4u), playing);
    destroy_holder(game, address_of(local_0));
}

// MCarParameter.isTargetLocal() -> integer: it has a target and the target isn't remote.
GT_FUNCTION(0x0885600Cu, MCarParameter_isTargetLocal, Void, (Game &game, u32 result, Ptr<Object_0881BF5C_2> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    mCarParameter_holder_from(game, &local_4, self);
    const Ptr<Object_0881B068> object = local_4;
    if (object == 0u) check_null_object(game);
    const Ptr<Object_088A5928> core = func_08854678(game, object);
    destroy_holder(game, address_of(local_4));
    u32 local = 0u;
    if (CarParameter_target(game, core) != 0u && func_088A5984(game, core) == 0u) local = 1u;
    return_integer(game, result, frame.at(0u), local);
}

// MRaceParameter.setLaunchPosition(a, b): with at least two arguments, pass both as ints to the engine.
GT_FUNCTION(0x088472C0u, MRaceParameter_setLaunchPosition, Void, (Game &game, u32, u32 self, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(argc) < 2) return;
    mRaceParameter_holder_from(game, &local_0, self);
    const u32 object = local_0;
    if (object == 0u) check_null_object(game);
    const u32 core = func_08846E50(game, object);
    destroy_holder(game, address_of(local_0));
    const u32 a = argument_int(game, argv, 0u);
    const u32 b = argument_int(game, argv, 1u);
    RaceParameter_set_launch_position(game, core, a, b);
}

// MRaceParameter.setLaunchSpeed(a, b): as setLaunchPosition, with b passed as a byte.
GT_FUNCTION(0x088471E4u, MRaceParameter_setLaunchSpeed, Void, (Game &game, u32, u32 self, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(argc) < 2) return;
    mRaceParameter_holder_from(game, &local_0, self);
    const u32 object = local_0;
    if (object == 0u) check_null_object(game);
    const u32 core = func_08846E50(game, object);
    destroy_holder(game, address_of(local_0));
    const u32 a = argument_int(game, argv, 0u);
    const u32 b = argument_int(game, argv, 1u) & 0xFFu;
    RaceParameter_set_launch_speed(game, core, a, b);
}

// MSound.fadeOutMusic([seconds = 1]).
GT_FUNCTION(0x08A35B8Cu, MSound_fadeOutMusic, Void, (Game &game, u32, u32 self, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    float seconds = 1.0f;
    if (argc == 1u) seconds = argument_float(game, argv, 0u);
    mSound_holder_from_2(game, &local_0, self);
    const Ptr<Object_08A35040> sound = local_0;
    if (sound == 0u) check_null_object(game);
    fade_out_music(game, sound, seconds);
    destroy_holder(game, address_of(local_0));
}

// MSound.play(name[, value]): plays the named sound (with a float parameter when given).
GT_FUNCTION(0x08A36608u, MSound_play, Void, (Game &game, u32, u32 self, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (static_cast<s32>(argc) <= 0) return;
    argument_string(game, argv, 0u, frame.at(0xCu));
    if (static_cast<s32>(argc) < 2) {
        GT_LOCAL(u32, sound_holder, 4u);
        mSound_holder_from_2(game, &sound_holder, self);
        const Ptr<Object_08A34DA8> sound = sound_holder;
        if (sound == 0u) check_null_object(game);
        func_08A34DA8(game, sound, local_C);
        destroy_holder(game, address_of(sound_holder));
    } else {
        GT_LOCAL(u32, sound_holder, 8u);
        mSound_holder_from_2(game, &sound_holder, self);
        const u32 sound = sound_holder;
        if (sound == 0u) check_null_object(game);
        const u32 name = local_C;
        const float value = argument_float(game, argv, 1u);
        func_08A34D98(game, sound, name, value);
        destroy_holder(game, address_of(sound_holder));
    }
    release_string(game, word(game, frame.at(0xCu)));
}

// MCarParameter.getPP1000() -> the parameter's PP times 1000, truncated to a whole number.
GT_FUNCTION(0x08857A78u, MCarParameter_getPP1000, Void, (Game &game, u32 result, Ptr<Object_0881BF5C_2> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    mCarParameter_holder_from(game, &local_4, self);
    const Ptr<Object_0881B068> object = local_4;
    if (object == 0u) check_null_object(game);
    const u32 core = func_08854678(game, object);
    const float pp = CarParameter_pp(game, core);
    destroy_holder(game, address_of(local_4));
    return_integer(game, result, frame.at(0u), truncated_word(pp * 1000.0f));
}

// MCarParameter.isATOnly() -> whether the transmission is automatic only.
GT_FUNCTION(0x0885794Cu, MCarParameter_isATOnly, Void, (Game &game, u32 result, Ptr<Object_0881BF5C_2> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    mCarParameter_holder_from(game, &local_4, self);
    const Ptr<Object_0881B068> object = local_4;
    if (object == 0u) check_null_object(game);
    const u32 core = func_08854678(game, object);
    const Ptr<Object_089325E0> transmission = CarParameter_selected_block_address(game, core);
    destroy_holder(game, address_of(local_4));
    return_bool(game, result, frame.at(0u), is_automatic_only(game, transmission));
}

// MCarParameter.getPowerScratch() -> the parameter's power scratch value.
GT_FUNCTION(0x08857584u, MCarParameter_getPowerScratch, Void, (Game &game, u32 result, Ptr<Object_0881BF5C_2> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    mCarParameter_holder_from(game, &local_4, self);
    const Ptr<Object_0881B068> object = local_4;
    if (object == 0u) check_null_object(game);
    const u32 core = func_08854678(game, object);
    destroy_holder(game, address_of(local_4));
    return_integer(game, result, frame.at(0u), CarParameter_power_scratch(game, core));
}

// MCarParameter.setRearTireCategory(category): with an argument, sets the rear tire category.
GT_FUNCTION(0x08855E54u, MCarParameter_setRearTireCategory, Void, (Game &game, u32 result, Ptr<Object_0881BF5C_2> self, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    if (static_cast<s32>(argc) <= 0) return;
    mCarParameter_holder_from(game, &local_4, self);
    const Ptr<Object_0881B068> object = local_4;
    if (object == 0u) check_null_object(game);
    const Ptr<Object_088A6494> core = func_08854678(game, object);
    destroy_holder(game, address_of(local_4));
    const u32 category = argument_int(game, argv, 0u);
    return_integer(game, result, frame.at(0u), CarParameter_set_rear_tire_category(game, core, category));
}

// MCarParameter.setFrontTireCategory(category): with an argument, sets the front tire category.
GT_FUNCTION(0x08855D78u, MCarParameter_setFrontTireCategory, Void, (Game &game, u32 result, Ptr<Object_0881BF5C_2> self, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    if (static_cast<s32>(argc) <= 0) return;
    mCarParameter_holder_from(game, &local_4, self);
    const Ptr<Object_0881B068> object = local_4;
    if (object == 0u) check_null_object(game);
    const Ptr<Object_088A6494> core = func_08854678(game, object);
    destroy_holder(game, address_of(local_4));
    const u32 category = argument_int(game, argv, 0u);
    return_integer(game, result, frame.at(0u), CarParameter_set_front_tire_category(game, core, category));
}

// MRaceParameter.getDelayStartSecond(index): with an argument, returns the delay-start second at that index.
GT_FUNCTION(0x0884BDA8u, MRaceParameter_getDelayStartSecond, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    if (static_cast<s32>(argc) <= 0) return;
    mRaceParameter_holder_from(game, &local_4, self);
    const u32 object = local_4;
    if (object == 0u) check_null_object(game);
    const u32 core = func_08846E50(game, object);
    destroy_holder(game, address_of(local_4));
    const u32 index = argument_int(game, argv, 0u);
    return_integer(game, result, frame.at(0u), RaceParameter_delay_start_second(game, core, index));
}

// MRaceParameter.useLaunchData(flag): with an argument, passes whether its integer is positive.
GT_FUNCTION(0x08847144u, MRaceParameter_useLaunchData, Void, (Game &game, u32, u32 self, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(argc) <= 0) return;
    mRaceParameter_holder_from(game, &local_0, self);
    const u32 object = local_0;
    if (object == 0u) check_null_object(game);
    const u32 core = func_08846E50(game, object);
    destroy_holder(game, address_of(local_0));
    const u32 use = static_cast<s32>(argument_int(game, argv, 0u)) > 0 ? 1u : 0u;
    RaceParameter_set_use_launch_data(game, core, use);
}

// MSystemCondition.IsExitGame() -> integer result of the system query.
GT_FUNCTION(0x08A29540u, MSystemCondition_IsExitGame, Void, (Game &game, u32 result)) {
    GT_FRAME(0x20u);
    return_integer(game, result, frame.at(0u), query_exit_game_flag(game));
}

// MSystemConfiguration.SetTemporalAntialias(flag): with an argument, stores its integer as a byte flag.
GT_FUNCTION(0x08A29730u, MSystemConfiguration_SetTemporalAntialias, Void, (Game &game, u32, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x10u);
    if (static_cast<s32>(argc) <= 0) return;
    put8(game, kTemporalAntialias, argument_int(game, argv, 0u));
}

// MSystemConfiguration.GetEnterButtonAssign() -> "cross" or "circle" (the system's enter button).
GT_FUNCTION(0x08A29FD8u, MSystemConfiguration_GetEnterButtonAssign, Void, (Game &game, u32 result)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (get_system_config_member_value(game, kEnterButtonParameter) != 0u) {
        (void)call_address(game, String_from_text_address, {address_of(local_C), kTextCircle, frame.at(3u)});
        (void)call_address(game, StringObject_make_address, {frame.at(0x10u), address_of(local_C)});
        if (result != frame.at(0x10u)) reset_holder(game, result, word(game, frame.at(0x10u)));
        destroy_holder(game, frame.at(0x10u));
        release_string(game, local_C);
    } else {
        (void)call_address(game, String_from_text_address, {address_of(local_4), kTextCross, frame.at(2u)});
        (void)call_address(game, StringObject_make_address, {address_of(local_8), address_of(local_4)});
        if (result != address_of(local_8)) reset_holder(game, result, local_8);
        destroy_holder(game, address_of(local_8));
        release_string(game, local_4);
    }
}

// MProductInformation.GetGameRegionCode() -> the game region code string.
GT_FUNCTION(0x08A28CE4u, MProductInformation_GetGameRegionCode, Void, (Game &game, u32 result)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 text = get_game_region_code(game);
    (void)call_address(game, String_from_text_address, {address_of(local_4), text, frame.at(1u)});
    (void)call_address(game, StringObject_make_address, {frame.at(8u), address_of(local_4)});
    if (result != frame.at(8u)) reset_holder(game, result, word(game, frame.at(8u)));
    destroy_holder(game, frame.at(8u));
    release_string(game, local_4);
}

// MController.getConfig([index]) -> the controller configuration.
GT_FUNCTION(0x088387DCu, MController_getConfig, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<u32> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    u32 index = 0u;
    if (static_cast<s32>(argc) > 0) index = argument_int(game, argv, 0u);
    mController_holder_from_2(game, &local_4, self);
    const u32 controller = local_4;
    if (controller == 0u) check_null_object(game);
    const u32 owner = func_08837498(game, controller, 0u);
    destroy_holder(game, address_of(local_4));
    build_controller_config_map(game, frame.at(0u), owner, index);
    if (result != frame.at(0u)) reset_holder(game, result, word(game, frame.at(0u)));
    destroy_holder(game, frame.at(0u));
}

// MProductInformation.GetParentalLevel() -> integer.
GT_FUNCTION(0x08A27F20u, MProductInformation_GetParentalLevel, Void, (Game &game, u32 result)) {
    GT_FRAME(0x20u);
    return_integer(game, result, frame.at(0u), get_parental_level(game));
}

// MSound.stopMusic().
GT_FUNCTION(0x08A35648u, MSound_stopMusic, Void, (Game &game, u32, u32 self)) {
    with_self(game, self, with_words<mSound_holder_from_2>, [&](u32 sound) { stop_music_immediately(game, sound); });
}

// GameRecord.CreateGameRecordStructure() -> the global game-record structure.
GT_FUNCTION(0x08805FD0u, adhoc_init_0032F8_CreateGameRecordStructure, Void, (Game &game, u32 result)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = word(game, kGameRecordStructure);
    (void)call_address(game, func_08A53224_address, {frame.at(4u), address_of(local_0)});
    if (result != frame.at(4u)) reset_holder(game, result, word(game, frame.at(4u)));
    destroy_holder(game, frame.at(4u));
}

// GameRecord.InitializeGameRecord(record): initializes the record's data (its own, or its STData's).
GT_FUNCTION(0x08806384u, adhoc_init_0032F8_InitializeGameRecord, Void, (Game &game, u32, u32 argc, u32 argv)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(argc) <= 0) return;
    (void)call_address(game, stRecord_holder_from_2_address, {frame.at(0u), argv});
    const Ptr<Object_08806384_record> record = word(game, frame.at(0u));
    if (record == 0u) check_null_object(game);
    Ptr<Object_08805D9C> data = record->f1C;
    if (data == 0u) {
        const Ptr<Object_08806384_holder> holder = record->holder;
        if (holder == 0u) check_null_object(game);
        data = holder->fC;
    }
    destroy_holder(game, frame.at(0u));
    clear_game_record(game, data);
}

} // namespace gt::game
