// Calendar: the natives of MCalendar, the game's day counter (layout and evidence:
// include/gt/game/calendar.hpp; names from GT's registration, config/symbol_addrs.txt).
//
// Registered functions replace the recompiled originals in the game. The ones MCalendar has that are
// not written here (dayToDate, getEvent, putRunCourseEvent, putRunLicenseEvent, putGarageEvent) still run
// as the originals.
//
// Modding: the day progression is MCalendar::incDate (one day on the counter) and the date <-> day
// conversions below; a mod that wants longer or shorter seasons changes them here. Keep the original
// behaviour for the differential gate and make such changes opt-in.
#include "gt/functions/0881.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/calendar.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calendar: the natives of MCalendar, the game's day counter (layout and evidence:
// include/gt/game/calendar.hpp; names from GT's registration, config/symbol_addrs.txt).
//
// Registered functions replace the recompiled originals in the game. The other ones MCalendar has (incDate,
// getEventSize, dayToWeekDay, dayToGameDay, gameDayToDay, dateToDay, dayToDate, getEvent, putRunCourseEvent,
// putRunLicenseEvent, putGarageEvent) still run as the originals.
//
// Modding: the day progression is MCalendar::incDate (one day on the counter) and the date <-> day
// conversions; a mod that wants longer or shorter seasons changes them. Keep the original behaviour for the
// differential gate and make such changes opt-in.

using gt::guest::View;
using namespace gt::game::natives;

// The engine object of self: self as a Calendar in `holder`, then func_08817A54 (the pointer at +0x14 of the script
// object; already written as gt::core::field_getter), with the holder dropped. A null object is reported first.
View<CalendarData> engine_of_self(Game &game, u32 self, u32 holder) {
    mCalendar_holder_from(game, holder, self);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 core = func_08817A54(game, object);
    gt_core_holder_destroy(game, holder);
    return View<CalendarData>(game.rt.memory(), core);
}

} // namespace

// The first day of the calendar: 2009-10-01 as a day number (every day <-> game day conversion uses it).
GT_FUNCTION(0x08817924u, func_08817924, Word, (Game &game)) {
    return convert_date_to_day_number(game, 2009u, 10u, 1u);
}

// MCalendar.getGameDay() -> integer: days since the calendar's first day. `out` receives the result, `self` is the script object.
GT_FUNCTION(0x08818560u, MCalendar_getGameDay, Void, (Game &game, u32 out, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const View<CalendarData> calendar = engine_of_self(game, self, address_of(local_4));
    const u32 day = calendar.today();
    const u32 first = func_08817924(game);
    return_integer(game, out, frame.at(0u), day - first);
}

} // namespace gt::game
