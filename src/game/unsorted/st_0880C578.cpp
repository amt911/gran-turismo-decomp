// Structured rewrites of functions from 0880C578 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Hands the object held by the global at 0x08CE2994 to 0x0880C3A8.
GT_FUNCTION(0x0880C578u, mSceneFace_fill_class, Word, (Game &game)) {
      // high half of the global's address, still in v0 when the callee starts
    return mSceneFace_register_members(game, g_scene_face_class);
}

// Calls 0x0880D6E8(1, 0xFFFF).
GT_FUNCTION(0x0880D738u, mPaintingBooth_enlist_at_start, Word, (Game &game)) {
    return mPaintingBooth_enlist_class(game, 1u, 0xFFFFu);
}

// Hands the object held by the global at 0x08CE29CC to 0x0880DA5C.
GT_FUNCTION(0x0880DB3Cu, mPaintingBooth_fill_class, Word, (Game &game)) {
      // high half of the global's address, still in v0 when the callee starts
    return mPaintingBooth_register_members(game, g_painting_booth_class);
}

// (table, index < 10): sets flag 0x4000 at +0xE0 of the entry's object; then, if the float at +0x90 of the first object of its
// group of three is <= 0 or its virtual 0x1A4 returns non-zero, calls virtual 0x1A8 and 0x08A0F0CC on each of the three.
GT_FUNCTION(0x0880DC94u, hide_indexed_widget_group, Void, (Game &game, Ptr<Object_0880DBCC> table, s32 index)) {
    u32 last_object;
    {
        GT_FRAME(0x10u);
        if (index >= 10) {
            return;
        }
        u32 first_of_group = 0u;
        u32 entry = 0x2Eu;
        if (index >= 0) {
            first_of_group = static_cast<u32>(index) * 3u;
            entry = static_cast<u32>(index) + 0x2Eu;
        }
        const Ptr<Object_0880DC94_flagged> flagged = table->widget_groups[entry];
        const Ptr<Object_0880DBCC_first_slot> group = address_of(table->slots[first_of_group + 5u]);
        const u32 flags = flagged->flags | 0x4000u;
        flagged->flags = flags;
        const Ptr<Object_089D83F4> leader = group->f0;
        if (!(leader->current_time <= 0.0f) && call_virtual(game, leader, 0x1A4u, {leader}).v0 == 0u) return;
        for (u32 member = 0u;; ++member) {
            const Ptr<Object_0880DBCC_first_slot> slot = group + member * 4u;
            const Ptr<Object_089D83F4> object = slot->f0;
            call_virtual(game, object, 0x1A8u, {object, 0u});
            last_object = slot->f0;
            if (member == 2u) break;
            mActor_restart(game, last_object);
        }
    }
    mActor_restart(game, last_object);
}

// Calls 0x0880DDC0(1, 0xFFFF).
GT_FUNCTION(0x0880DE34u, mRaceDisplayFace_enlist_at_start, Word, (Game &game)) {
    return mRaceDisplayFace_enlist_class(game, 1u, 0xFFFFu);
}

// Hands the object held by the global at 0x08CE29E8 to 0x0880FA20.
GT_FUNCTION(0x0880FBF4u, mRaceDisplayFace_fill_class, Word, (Game &game)) {
      // high half of the global's address, still in v0 when the callee starts
    return mRaceDisplayFace_register_members(game, g_race_display_face_class);
}

// Returns the entry of the four-word table at 0x08CDC5FC selected by the object's byte at +4, or 0 when it is out of range.
GT_FUNCTION(0x08817934u, get_entry_for_kind, Word, (Game &game, Ptr<Object_08817934> object)) {
    const u32 kind = object->kind;
    u32 value = 0u;
    if (kind < 4u) value = table_kind_entries[kind];
    return value;
}

// Calls 0x08817A68(1, 0xFFFF).
GT_FUNCTION(0x08817AFCu, mCalendar_enlist_at_start, Word, (Game &game)) {
    return mCalendar_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08817A54, then virtual 0xDC(object, 0) of the object held at argument 1, and hands both results to 0x08817C2C.
GT_FUNCTION(0x08817EBCu, mCalendar_load_records_from_script_array, Word, (Game &game, Ptr<mCalendar> self, Ptr<Object_08817EBC_1> holder)) {
    u32 first;
    u32 second;
    {
        GT_FRAME(0x10u);
        first = func_08817A54(game, pointer_cast<Object_08817A54>(self));
        const u32 object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        second = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    }
    return load_records_from_array(game, first, second);
}

// Appends the 0x94-byte record at argument 1 to the array of the container at argument 0 + 4 (count at +4, records from +0x10),
// after calling 0x08B89DAC when the word at +0xC is 0x64; ends in 0x08B89DD4(container, 1).
GT_FUNCTION(0x08818168u, append_record_to_ring, Void, (Game &game, Ptr<Object_08818168> self, Ptr<Object_08818168_1> source)) {
    const Ptr<Object_08B89DAC> container = address_of(self->container);
    u32 final_word;
    {
        GT_FRAME(0x10u);
        if (container->entry_count == 0x64u) consume_ring_entries(game, container, 1u);
        const u32 count = container->write_position;
        const Ptr<Object_08818168_record> record = container + count * 0x94u + 0x10u;
        for (u32 offset = 0u; offset != 0x90u; offset += 0x10u) {
            const u32 word0 = word(game, source + offset);
            const u32 word1 = word(game, source + offset + 4u);
            const u32 word2 = word(game, source + offset + 8u);
            const u32 word3 = word(game, source + offset + 0xCu);
            put(game, record + offset, word0);
            put(game, record + offset + 4u, word1);
            put(game, record + offset + 8u, word2);
            put(game, record + offset + 0xCu, word3);
        }
        final_word = source->final_word;
        record->final_word = final_word;
    }
    add_ring_entries(game, container, 1u);
}

// Hands the object held by the global at 0x08CE2A94 to 0x08818A04.
GT_FUNCTION(0x08818C2Cu, mCalendar_fill_class, Word, (Game &game)) {
      // high half of the global's address, still in v0 when the callee starts
    return mCalendar_register_members(game, g_mcalendar_class);
}

// Calls 0x0881AB64 with the object and its member at +0x1C4.
GT_FUNCTION(0x0881AC30u, remove_added_car_entry, Void, (Game &game, Ptr<Object_0881A880> object, u32, u32 key, Ptr<Object_0881A880> tag, u32 extra)) {
    GT_FRAME(0x10u);
    remove_keyed_entry(game, object, address_of(object->added_car_map), key, tag, extra);
}

} // namespace gt::game
