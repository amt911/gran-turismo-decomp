// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static u32 race_object(Game &game, u32 temporary, u32 self_handle) {
    mRaceParameter_holder_from(game, temporary, self_handle);
    const u32 object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08846E50(game, object);
    gt_core_holder_destroy(game, temporary);
    return converted;
}
static u32 held_value(Game &game, u32 holder) {
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, 0x3Cu, {object}).v0;
}
static u32 give_integer(Game &game, u32 output, u32 temporary, u32 value) {
    adhoc_new_integer_object(game, temporary, value);
    if (output != temporary) gt_core_holder_reset(game, output, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}
template <class Get, class Set>
static u32 race_attribute(Game &game, u32 output, u32 self_handle, u32 count, u32 holder, Get get, Set set) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (static_cast<s32>(count) > 0) {
        const u32 self = race_object(game, address_of(local_8), self_handle);
        const u32 value = held_value(game, holder);
        return set(game, self, value);
    }
    const u32 self = race_object(game, address_of(local_4), self_handle);
    const u32 value = get(game, self);
    return give_integer(game, output, frame.at(0u), value);
}

} // namespace

// Integer attribute of the object of `self_handle`: with `count` zero gives it to `output`, otherwise sets it from `holder`.
GT_FUNCTION(0x08845BA8u, mGameCondition_game_mode, Word, (Game &game, u32 output, u32 self_handle, u32 count, u32 holder)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(count == 0u ? 8u : 0u);
    mGameCondition_holder_from(game, temporary, self_handle);
    const Ptr<Object_08845798> object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088940E4> self = func_08845798(game, object);
    gt_core_holder_destroy(game, temporary);
    if (count == 0u) {
        const Ptr<Object_088940E4_result> attribute = func_088940E4(game, self);
        return give_integer(game, output, frame.at(4u), attribute->f0);
    }
    const u32 value = held_value(game, holder);
    return func_088940F4(game, self, value);
}

// Attribute race_limit_minute: with `count` > 0 sets it on the object of `self_handle` from `holder`, otherwise gives it to `output`.
GT_FUNCTION(0x08849408u, MRaceParameter_race_limit_minute, Word, (Game &game, u32 output, u32 self_handle, u32 count, u32 holder)) {
    return race_attribute(game, output, self_handle, count, holder, RaceParameter_race_limit_minute, with_words<RaceParameter_set_race_limit_minute>);
}

// Attribute time_to_finish: with `count` > 0 sets it on the object of `self_handle` from `holder`, otherwise gives it to `output`.
GT_FUNCTION(0x08849628u, MRaceParameter_time_to_finish, Word, (Game &game, u32 output, u32 self_handle, u32 count, u32 holder)) {
    return race_attribute(game, output, self_handle, count, holder, with_words<RaceParameter_time_to_finish>, with_words<RaceParameter_set_time_to_finish>);
}

// Attribute over_entry_max: with `count` > 0 sets it on the object of `self_handle` from `holder`, otherwise gives it to `output`.
GT_FUNCTION(0x08849738u, MRaceParameter_over_entry_max, Word, (Game &game, u32 output, u32 self_handle, u32 count, u32 holder)) {
    return race_attribute(game, output, self_handle, count, holder, RaceParameter_over_entry_max, with_words<RaceParameter_set_over_entry_max>);
}

// Attribute class_id: with `count` > 0 sets it on the object of `self_handle` from `holder`, otherwise gives it to `output`.
GT_FUNCTION(0x08849A7Cu, MRaceParameter_class_id, Word, (Game &game, u32 output, u32 self_handle, u32 count, u32 holder)) {
    return race_attribute(game, output, self_handle, count, holder, with_words<RaceParameter_class_id>, with_words<RaceParameter_set_class_id>);
}

// Attribute lucky_slot_id: with `count` > 0 sets it on the object of `self_handle` from `holder`, otherwise gives it to `output`.
GT_FUNCTION(0x08849E5Cu, MRaceParameter_lucky_slot_id, Word, (Game &game, u32 output, u32 self_handle, u32 count, u32 holder)) {
    return race_attribute(game, output, self_handle, count, holder, with_words<RaceParameter_lucky_slot_id>, with_words<RaceParameter_set_lucky_slot_id>);
}

// Attribute auto_start_with_session: with `count` > 0 sets it on the object of `self_handle` from `holder`, otherwise gives it to `output`.
GT_FUNCTION(0x08849F6Cu, MRaceParameter_auto_start_with_session, Word, (Game &game, u32 output, u32 self_handle, u32 count, u32 holder)) {
    const auto set_flag = [](Game &g, u32 self, u32 value) { return RaceParameter_set_auto_start_with_session(g, self, value != 0u ? 1u : 0u); };
    return race_attribute(game, output, self_handle, count, holder, with_words<RaceParameter_auto_start_with_session>, set_flag);
}

// Attribute complete_laps: with `count` > 0 sets it on the object of `self_handle` from `holder`, otherwise gives it to `output`.
GT_FUNCTION(0x0884AB1Cu, MRaceParameter_complete_laps, Word, (Game &game, u32 output, u32 self_handle, u32 count, u32 holder)) {
    return race_attribute(game, output, self_handle, count, holder, RaceParameter_complete_laps, with_words<RaceParameter_set_complete_laps>);
}

} // namespace gt::game
