// Functions that share the helpers of this file.
#include "gt/globals/08C98.hpp"
#include "gt/globals/08C99.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 produce(Game &game, u32 producer, u32 object_address, u32 message) {
    call_address(game, producer, {object_address});
    const u32 object = word(game, object_address);
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

} // namespace

// 0x088185F4 (value = the destination string): mCalendar_holder_from fills a temporary at sp + 4, func_08817A54 converts it, the
// temporary is destroyed and the word at +0x10 of the converted record goes through adhoc_new_integer_object into the string at sp,
// which is assigned to value and destroyed. A null object trips the assert at 0x08C98D6C.
GT_FUNCTION(0x088185F4u, MCalendar_getEventSize, Word, (Game &game, u32 value, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = value;
        const u32 object = produce(game, 0x08817FCCu, address_of(local_4), text_08C98D6C);
        const Ptr<Object_088185F4_record> record = func_08817A54(game, object);
        gt_core_holder_destroy(game, &local_4);
        adhoc_new_integer_object(game, frame.at(0u), record->integer_value);
        {
            u32 temporary = frame.at(0u);
            if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
            return gt_core_holder_destroy(game, temporary);
        }
    }
}

// 0x0881D87C (value = the destination string): the same shape, the value being the word at +4 of the converted record.
GT_FUNCTION(0x0881D87Cu, MCarCollection_getMyCarTypeCount, Word, (Game &game, u32 value, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = value;
        const Ptr<Object_0881B068> object = produce(game, 0x0881BD98u, address_of(local_4), text_08C98F48);
        const Ptr<Object_0881D87C_record> record = func_0881B068(game, object);
        gt_core_holder_destroy(game, &local_4);
        adhoc_new_integer_object(game, frame.at(0u), record->count);
        {
            u32 temporary = frame.at(0u);
            if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
            return gt_core_holder_destroy(game, temporary);
        }
    }
}

// 0x088258D4 (destination = the destination string): mRaceOperator_holder_from fills a temporary at sp + 4 whose null trips the assert at
// 0x08C99B4C, the word at +0x14 of it is kept, the temporary destroyed, and join_race_under_lock of that word formatted by
// adhoc_new_bool_object into sp. The string is assigned to destination and destroyed.
GT_FUNCTION(0x088258D4u, MRaceOperator_joinRace, Word, (Game &game, u32 destination, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = destination;
        const Ptr<Object_088258D4_object> object = produce(game, 0x088248E4u, address_of(local_4), text_08C99B4C);
        const Ptr<Object_0885BDA8> member = object->f14;
        gt_core_holder_destroy(game, &local_4);
        const u32 value = join_race_under_lock(game, member);
        adhoc_new_bool_object(game, frame.at(0u), value);
        {
            u32 temporary = frame.at(0u);
            if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
            return gt_core_holder_destroy(game, temporary);
        }
    }
}

// 0x08825AE8: the same wrapper, reading through set_up_race_locked.
GT_FUNCTION(0x08825AE8u, MRaceOperator_checkIn, Word, (Game &game, u32 destination, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = destination;
        const Ptr<Object_08825AE8_object> object = produce(game, 0x088248E4u, address_of(local_4), text_08C99B4C);
        const Ptr<Object_0885BF5C> member = object->f14;
        gt_core_holder_destroy(game, &local_4);
        const u32 value = set_up_race_locked(game, member);
        adhoc_new_bool_object(game, frame.at(0u), value);
        {
            u32 temporary = frame.at(0u);
            if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
            return gt_core_holder_destroy(game, temporary);
        }
    }
}

// 0x0882629C: the same wrapper, reading through forward_series.
GT_FUNCTION(0x0882629Cu, MRaceOperator_forwardSeries, Word, (Game &game, u32 destination, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = destination;
        const Ptr<Object_0882629C_object> object = produce(game, 0x088248E4u, address_of(local_4), text_08C99B4C);
        const Ptr<Object_0885BCC0> member = object->f14;
        gt_core_holder_destroy(game, &local_4);
        const u32 value = forward_series(game, member);
        adhoc_new_bool_object(game, frame.at(0u), value);
        {
            u32 temporary = frame.at(0u);
            if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
            return gt_core_holder_destroy(game, temporary);
        }
    }
}

// 0x08826328: the same wrapper, reading through RaceOperator_get_current_series_race_number and formatting with adhoc_new_integer_object.
GT_FUNCTION(0x08826328u, MRaceOperator_getCurrentSeriesRaceNumber, Word, (Game &game, u32 destination, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = destination;
        const Ptr<Object_08826328_object> object = produce(game, 0x088248E4u, address_of(local_4), text_08C99B4C);
        const Ptr<Object_0885BD24> member = object->f14;
        gt_core_holder_destroy(game, &local_4);
        const u32 value = RaceOperator_get_current_series_race_number(game, member);
        adhoc_new_integer_object(game, frame.at(0u), value);
        {
            u32 temporary = frame.at(0u);
            if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
            return gt_core_holder_destroy(game, temporary);
        }
    }
}

// 0x088263B4: the same wrapper, reading through RaceOperator_get_max_series_race and formatting with adhoc_new_integer_object.
GT_FUNCTION(0x088263B4u, MRaceOperator_getMaxSeriesRace, Word, (Game &game, u32 destination, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = destination;
        const Ptr<Object_088263B4_object> object = produce(game, 0x088248E4u, address_of(local_4), text_08C99B4C);
        const Ptr<Object_0885BD30> member = object->f14;
        gt_core_holder_destroy(game, &local_4);
        const u32 value = RaceOperator_get_max_series_race(game, member);
        adhoc_new_integer_object(game, frame.at(0u), value);
        {
            u32 temporary = frame.at(0u);
            if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
            return gt_core_holder_destroy(game, temporary);
        }
    }
}

// mWidget_prev_widget with other constants:
GT_FUNCTION(0x0896D994u, get_next_widget, Word, (Game &game, u32 value, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = value;
        const Ptr<Object_08808D54> object = produce(game, 0x08969244u, frame.at(0u), text_08CA2880);
        local_4 = func_08968A38(game, object);
        Holder_copy_2(game, frame.at(8u), address_of(local_4));
        {
            u32 temporary = frame.at(8u);
            u32 object_address = frame.at(0u);
            {
                if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
                gt_core_holder_destroy(game, temporary);
            }
            return gt_core_holder_destroy(game, object_address);
        }
    }
}

// 0x0896DA20 (value = the destination string): mWidget_holder_from fills a temporary at sp whose null trips the assert at
// 0x08CA2880, func_08965BCC answers a word from it, and Holder_copy_2 builds the string at sp + 8 out of sp + 4. The
// string is assigned to value; string and temporary are destroyed in that order.
GT_FUNCTION(0x0896DA20u, mWidget_prev_widget, Word, (Game &game, u32 value, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = value;
        const Ptr<Object_08808D54> object = produce(game, 0x08969244u, frame.at(0u), text_08CA2880);
        local_4 = func_08965BCC(game, object);
        Holder_copy_2(game, frame.at(8u), address_of(local_4));
        {
            u32 temporary = frame.at(8u);
            u32 object_address = frame.at(0u);
            {
                if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
                gt_core_holder_destroy(game, temporary);
            }
            return gt_core_holder_destroy(game, object_address);
        }
    }
}

// 0x0896DAAC: the same wrapper, reading through find_next_window.
GT_FUNCTION(0x0896DAACu, mWidget_next_window, Word, (Game &game, u32 value, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const u32 out = value;
        const Ptr<Object_08808D54> object = produce(game, 0x08969244u, frame.at(0u), text_08CA2880);
        local_4 = find_next_window(game, object);
        Holder_copy_2(game, frame.at(8u), address_of(local_4));
        {
            u32 temporary = frame.at(8u);
            u32 object_address = frame.at(0u);
            {
                if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
                gt_core_holder_destroy(game, temporary);
            }
            return gt_core_holder_destroy(game, object_address);
        }
    }
}

// 0x089C0008: the same wrapper, reading through get_current_pts.
GT_FUNCTION(0x089C0008u, MMovieFace_getCurrentPts, Word, (Game &game, u32 destination, u32 a1)) {
    GT_FRAME(0x20u);
    {
        const u32 out = destination;
        const Ptr<Object_089BF1B0> object = produce(game, 0x089BEE4Cu, frame.at(0u), text_08CA5EB4);
        const u64 value = get_current_pts(game, object);
        new_long_holder_from_words(game, frame.at(4u), a1, static_cast<u32>(value), static_cast<u32>(value >> 32));
        {
            u32 temporary = frame.at(4u);
            u32 object_address = frame.at(0u);
            {
                if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
                gt_core_holder_destroy(game, temporary);
            }
            return gt_core_holder_destroy(game, object_address);
        }
    }
}

} // namespace gt::game
