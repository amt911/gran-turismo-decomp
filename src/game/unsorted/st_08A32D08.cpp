// Structured rewrites of functions from 08A32D08 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A32D08 {

using namespace gt::game::structured;

} // namespace st_08A32D08
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A32D08;

// Forwards the word at 0x08CF66A0 to 0x08A32BF4.
GT_FUNCTION(0x08A32D08u, mXml_fill_class, Word, (Game &game)) {
    return mXml_register_members(game, g_m_xml_class);
}

// The entry of the word table at 0x08CDECFC for the object's byte at +0x16, counted from 1 and taken mod 12 (entry 0 when below 1).
GT_FUNCTION(0x08A331D4u, get_month_table_entry, Word, (Game &game, Ptr<Object_08A331D4> record)) {
    const s32 slot = static_cast<s32>(record->date_time.month) - 1;
    const u32 index = slot < 0 ? 0u : static_cast<u32>(slot % 12);
    return table_month_entries[index];
}

// Runs 0x08A33274 with the arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A332C4u, mTime_enlist_at_start, Word, (Game &game)) {
    return mTime_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards the word at 0x08CF66BC to 0x08A33D28.
GT_FUNCTION(0x08A33FA0u, mTime_fill_class, Word, (Game &game)) {
    return mTime_register_members(game, g_m_time_class);
}

// Passes the member at +0x14 of the object to 0x08B2E224, if there is one.
GT_FUNCTION(0x08A3412Cu, join_thread_if_present, Void, (Game &game, Ptr<Object_08A3412C> self)) {
    const Ptr<u32> member = self->thread;
    if (member != 0u) func_08B2E224(game, member);
}

// Runs 0x08A34148 with the arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A34198u, mThread_enlist_at_start, Word, (Game &game)) {
    return mThread_enlist_class(game, 1u, 0xFFFFu);
}

// Passes the member at +0x14 of the object to 0x08B2E214; 0x08A341A4 runs on the object first when the member is null.
GT_FUNCTION(0x08A3420Cu, start_thread_2, Void, (Game &game, Ptr<Object_08A341A4> object)) {
    Ptr<Object_08B1BA0C> member = 0u;
    {
        GT_FRAME(0x10u);
        member = object->previous_thread;
        if (member == 0u) {
            restart_thread(game, object);
            member = object->previous_thread;
        }
    }
    func_08B2E214(game, address_of(member->thread));
}

// Forwards the word at 0x08CF66D8 to 0x08A34BAC.
GT_FUNCTION(0x08A34D28u, mThread_fill_class, Word, (Game &game)) {
    return mThread_register_members(game, g_m_thread_class);
}

// Runs 0x08ABC4C4 on key with 0x7FFFFFFF, the three floats rotated: the first one goes last.
GT_FUNCTION(0x08A34D78u, play_sound_with_floats, Void, (Game &game, u32, u32 key, float first, float second, float third)) {
    play_sound_by_key(game, key, 0x7FFFFFFFu, second, third, first);
}

// Runs 0x08A34D78 with `value` as given, followed by 0 and 1.
GT_FUNCTION(0x08A34D98u, func_08A34D98, Void, (Game &game, u32 sound, u32 name, float value)) {
    play_sound_with_floats(game, sound, name, value, 0.0f, 1.0f);
}

// Runs 0x08A34DBC with the float at +0x24 of the object (a0), followed by 0 and 1.
GT_FUNCTION(0x08A34E98u, func_08A34E98, Void, (Game &game, Ptr<mSound> object, u32 owner)) {
    replace_held_sound(game, object, owner, float_at(game, object + 0x24u), 0.0f, 1.0f);
}

} // namespace gt::game

