// RaceParameter: the engine side of MRaceParameter, the race settings the Adhoc scripts fill in before a
// race (layout and evidence: include/gt/game/race_parameter.hpp; design:
// docs/superpowers/specs/2026-10-13-named-subsystem-race-parameter-design.md).
//
// Every function takes the RaceParameterHandle (the engine object the script wraps) in a0 and works on
// the RaceParameter its first word points to. Names are GT's: the script attribute or method whose
// handler calls the function (config/symbol_addrs.txt lists each address with that evidence).
//
// Registered functions replace the recompiled originals in the game; the ones listed as not registered at
// the end aren't verified yet and don't run (the originals do).
//
// Modding: the defaults a race starts with are what the scripts write through these setters; a mod that
// wants, say, every race endless or without collisions can force the value in the setter (or in the
// getter, for races the scripts don't configure). Keep the original behaviour for the differential gate
// and make such changes opt-in.
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/race_parameter.hpp"


namespace gt::game {

using namespace structured;

namespace {

// RaceParameter: the engine side of MRaceParameter, the race settings the Adhoc scripts fill in before a
// race (layout and evidence: include/gt/game/race_parameter.hpp; design:
// docs/superpowers/specs/2026-10-13-named-subsystem-race-parameter-design.md).
//
// Every function takes the RaceParameterHandle (the engine object the script wraps) first and works on
// the RaceParameter its first word points to. Names are GT's: the script attribute or method whose
// handler calls the function (config/symbol_addrs.txt lists each address with that evidence).
//
// Modding: the defaults a race starts with are what the scripts write through these setters; a mod that
// wants, say, every race endless or without collisions can force the value in the setter (or in the
// getter, for races the scripts don't configure). Keep the original behaviour for the differential gate
// and make such changes opt-in.

using gt::guest::View;

// The RaceParameter of a handle.
View<RaceParameter> data(Game &game, u32 handle) { return *View<RaceParameterHandle>(game.rt.memory(), handle).data(); }

// A flag's getter answers whether the byte is set: `sltu v0, zero, v0` on the sign-extended byte, so a negative byte
// counts too (a "positive" test returned 0 for -1; synthetic cases found it, 2026-10-25 — the routes only store 0 / 1).
u32 nonzero(s8 value) { return value != 0 ? 1u : 0u; }
// Big-endian halves read back signed: the original swaps the word and shifts it right arithmetically.
u32 sign_extended(u16 value) { return static_cast<u32>(static_cast<s32>(static_cast<s16>(value))); }
u32 sign_extended(s8 value) { return static_cast<u32>(static_cast<s32>(value)); }

// MRaceParameter::setBoostParams: value `number` of a side; side 1 is the second set, any other side the first.
void set_boost_param(Game &game, u32 handle, u32 side, u32 value, u32 number) {
    data(game, handle).boost_params(side == 1u ? 1u : 0u).value(number) = static_cast<u8>(value);
}

} // namespace

// Script attribute race_type: stores the low bits of value.
GT_FUNCTION(0x088D5A24u, RaceParameter_set_race_type, Void, (Game &game, Ptr<Object_08861CB0_1> handle, u32 value)) {
    data(game, handle).race_type() = static_cast<u16>(value);
}

// Script attribute race_type, read back signed.
GT_FUNCTION(0x088D62FCu, RaceParameter_race_type, Word, (Game &game, u32 handle)) {
    return sign_extended(data(game, handle).race_type());
}

// Script attribute start_type: stores the low bits of value.
GT_FUNCTION(0x088D5A14u, RaceParameter_set_start_type, Void, (Game &game, Ptr<Object_08861CB0_1> handle, u32 value)) {
    data(game, handle).start_type() = static_cast<u16>(value);
}

// Script attribute start_type, read back signed.
GT_FUNCTION(0x088D6358u, RaceParameter_start_type, Word, (Game &game, u32 handle)) {
    return sign_extended(data(game, handle).start_type());
}

// Script attribute complete_type: stores the low bits of value.
GT_FUNCTION(0x088D5A04u, RaceParameter_set_complete_type, Void, (Game &game, Ptr<Object_08861CB0_1> handle, u32 value)) {
    data(game, handle).complete_type() = static_cast<u16>(value);
}

// Script attribute complete_type, read back signed.
GT_FUNCTION(0x088D63D4u, RaceParameter_complete_type, Word, (Game &game, u32 handle)) {
    return sign_extended(data(game, handle).complete_type());
}

// Script attribute finish_type: stores the low bits of value.
GT_FUNCTION(0x088D59F4u, RaceParameter_set_finish_type, Void, (Game &game, u32 handle, u32 value)) {
    data(game, handle).finish_type() = static_cast<u16>(value);
}

// Script attribute race_limit_laps: stores the low bits of value.
GT_FUNCTION(0x088D5AB8u, RaceParameter_set_race_limit_laps, Void, (Game &game, Ptr<Object_08861CB0_1> handle, u32 value)) {
    data(game, handle).race_limit_laps() = static_cast<u16>(value);
}

// Script attribute race_limit_laps.
GT_FUNCTION(0x088D5D98u, RaceParameter_race_limit_laps, Word, (Game &game, u32 handle)) {
    return data(game, handle).race_limit_laps();
}

// Script attribute race_limit_minute.
GT_FUNCTION(0x088D5D88u, RaceParameter_race_limit_minute, Word, (Game &game, u32 handle)) {
    return data(game, handle).race_limit_minute();
}

// The laps of a lap race: race_limit_laps when complete_type is 0 (by laps), else 0.
GT_FUNCTION(0x088D5910u, RaceParameter_complete_laps, Word, (Game &game, u32 handle)) {
    const View<RaceParameter> race = data(game, handle);
    if (race.complete_type() != 0u) return 0u;
    return race.race_limit_laps();
}

// Script attribute time_to_start.
GT_FUNCTION(0x088D5E70u, RaceParameter_time_to_start, Word, (Game &game, u32 handle)) {
    return data(game, handle).time_to_start();
}

// racers_max: at most 4 (5 or more is stored as 4).
GT_FUNCTION(0x088D5A70u, RaceParameter_set_racers_max, Void, (Game &game, u32 handle, u32 value)) {
    data(game, handle).racers_max() = static_cast<u16>(value < 5u ? value : 4u);
}

// racers_max, one more with a ghost, capped by unk_1A.
GT_FUNCTION(0x088D5DA8u, RaceParameter_racers_max, Word, (Game &game, u32 handle)) {
    Frame frame(game, 0x10u);
    const View<RaceParameter> race = data(game, handle);
    const u32 ghost = RaceParameter_with_ghost(game, handle) != 0u ? 1u : 0u;
    const u32 racers = race.racers_max() + ghost;
    const u32 cap = race.unk_1A();
    return cap < racers ? cap : racers;
}

// over_entry_max (one more with a ghost) when it reaches racers_max in an online race, else racers_max.
GT_FUNCTION(0x088D5DF8u, RaceParameter_over_entry_max, Word, (Game &game, u32 handle)) {
    Frame frame(game, 0x10u);
    const u32 entry_max = data(game, handle).over_entry_max();
    const u32 over = entry_max + (RaceParameter_with_ghost(game, handle) != 0u ? 1u : 0u);
    const u32 racers = RaceParameter_racers_max(game, handle);
    if (over < racers || RaceParameter_online_on(game, handle) == 0u) return racers;
    return over;
}

// Script attribute course_layout_no.
GT_FUNCTION(0x088D4C6Cu, RaceParameter_course_layout_no, Word, (Game &game, Ptr<Object_08861CB0_1> handle)) {
    return data(game, handle).course_layout_no();
}

// Script attribute lucky_slot_id, read back signed.
GT_FUNCTION(0x088D4C84u, RaceParameter_lucky_slot_id, Word, (Game &game, Ptr<Object_08861CB0_1> handle)) {
    return sign_extended(data(game, handle).lucky_slot_id());
}

// Script attribute penalty_level: stores the low bits of value.
GT_FUNCTION(0x088D4CC4u, RaceParameter_set_penalty_level, Void, (Game &game, Ptr<Object_08861CB0_1> handle, u32 value)) {
    data(game, handle).penalty_level() = static_cast<s8>(value);
}

// Script attribute penalty_level, read back signed.
GT_FUNCTION(0x088D4CB8u, RaceParameter_penalty_level, Word, (Game &game, Ptr<Object_08861CB0_1> handle)) {
    return sign_extended(data(game, handle).penalty_level());
}

// Script attribute grid_sort_type, read back signed.
GT_FUNCTION(0x088D4CDCu, RaceParameter_grid_sort_type, Word, (Game &game, Ptr<Object_08861CB0_1> handle)) {
    return sign_extended(data(game, handle).grid_sort_type());
}

// Script attribute rolling_player_grid, read back signed.
GT_FUNCTION(0x088D4FA8u, RaceParameter_rolling_player_grid, Word, (Game &game, u32 handle)) {
    return sign_extended(data(game, handle).rolling_player_grid());
}

// MRaceParameter::useLaunchData(bool).
GT_FUNCTION(0x088D4E18u, RaceParameter_set_use_launch_data, Void, (Game &game, u32 handle, u32 value)) {
    data(game, handle).use_launch_data() = static_cast<u8>(value);
}

// MRaceParameter::setLaunchSpeed(index, value).
GT_FUNCTION(0x088D4E3Cu, RaceParameter_set_launch_speed, Void, (Game &game, u32 handle, u32 index, u32 value)) {
    data(game, handle).launch_speed(index) = static_cast<u8>(value);
}

// MRaceParameter::setLaunchPosition(index, value).
GT_FUNCTION(0x088D59A0u, RaceParameter_set_launch_position, Void, (Game &game, u32 handle, u32 index, u32 value)) {
    data(game, handle).launch_position(index) = static_cast<u16>(value);
}

// MRaceParameter::setEventV(index, value).
GT_FUNCTION(0x088D5988u, RaceParameter_set_event_v, Void, (Game &game, u32 handle, u32 index, u32 value)) {
    data(game, handle).event_v(index) = static_cast<u16>(value);
}

// MRaceParameter::getDelayStartSecond(index).
GT_FUNCTION(0x088D4D14u, RaceParameter_delay_start_second, Word, (Game &game, u32 handle, u32 index)) {
    return sign_extended(data(game, handle).delay_start_second(index));
}

// Script flag auto_start_with_session: 1 when the byte is set.
GT_FUNCTION(0x088D4BFCu, RaceParameter_auto_start_with_session, Word, (Game &game, Ptr<Object_08861CB0_1> handle)) {
    return nonzero(data(game, handle).auto_start_with_session());
}

// Script flag online_on: 1 when the byte is set.
GT_FUNCTION(0x088D4C9Cu, RaceParameter_online_on, Word, (Game &game, u32 handle)) {
    return nonzero(data(game, handle).online_on());
}

// Script flag endless: 1 when the byte is set.
GT_FUNCTION(0x088D4C50u, RaceParameter_endless, Word, (Game &game, Ptr<Object_08861CB0_1> handle)) {
    return nonzero(data(game, handle).endless());
}

// Script flag with_ghost: 1 when the byte is set.
GT_FUNCTION(0x088D4D9Cu, RaceParameter_with_ghost, Word, (Game &game, u32 handle)) {
    return nonzero(data(game, handle).with_ghost());
}

// Script flag disable_collision: 1 when the byte is set.
GT_FUNCTION(0x088D4DD4u, RaceParameter_disable_collision, Word, (Game &game, Ptr<Object_08861CB0_1> handle)) {
    return nonzero(data(game, handle).disable_collision());
}

// MRaceParameter::setBoostParams: value 0 of a side.
GT_FUNCTION(0x088D4E68u, RaceParameter_set_boost_param_0, Void, (Game &game, u32 handle, u32 side, u32 value)) {
    set_boost_param(game, handle, side, value, 0u);
}

// MRaceParameter::setBoostParams: value 1 of a side.
GT_FUNCTION(0x088D4EE4u, RaceParameter_set_boost_param_1, Void, (Game &game, u32 handle, u32 side, u32 value)) {
    set_boost_param(game, handle, side, value, 1u);
}

// MRaceParameter::setBoostParams: value 2 of a side.
GT_FUNCTION(0x088D4F48u, RaceParameter_set_boost_param_2, Void, (Game &game, u32 handle, u32 side, u32 value)) {
    set_boost_param(game, handle, side, value, 2u);
}

} // namespace gt::game
