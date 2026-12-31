// Structured rewrites of functions from 0888B640 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888B640 {

using namespace gt::game::structured;

namespace {

// Posts message 0xF with two words (a1 at +8, a2 at +0xC) to the object at self+0x18 through 0x088936A4.
static void post_message_720(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 id) {
    put(rt, frame.at(0u), id);
    give(ctx, id);
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
}

} // namespace

} // namespace st_0888B640
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0888B640;

// Moves the selection of self (only in state +0x1C == 1) from `from` (a1) to `to` (a2), using the view at +4 and the list
// at +0x14.
GT_FUNCTION(0x0888BAF0u, Class_08CC1B78_move_selection, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 from, u32 to)) {
    u32 result = 0u;
    u32 target = 0u;
    Ptr<Object_08865F04_2> first = 0u;
    u32 second = 0u;
    {
        GT_FRAME(0x10u);
        if (self->state != 1u) return 1u;
        if (signed_of(to) < 0) {
            target = 0x088DA964u;
            first = self->entry_list;
            second = from;
        } else if (to == from) {
            target = 0x08891E08u;
            first = self->f14;
            second = 0u;
        } else {
            prepare_replay_entry_with_flag(game, self->f14, 1u);
            rebuild_owned_replay_entry(game, self->f14);
            const Ptr<Object_08891014> cursor = func_08891644(game, pointer_cast<Object_08891534>(self->f14));
            const u32 row = func_08891488(game, cursor);
            if (signed_of(row) >= 0) {
                target = 0x088DA8DCu;
                first = self->entry_list;
                second = row;
            } else {
                if ((result = is_current_value_set_2(game, self->f14)) == 0u) return result;
                const Ptr<Object_0888BAF0_item> item = get_slot_subobject(game, self->entry_list, from);
                if (item->f14 <= 0) return item;
                if ((result = is_current_value_set(game, self->f14)) == 0u) return result;
                target = 0x088DA8DCu;
                first = self->entry_list;
                second = to;
            }
        }
    }
    return call_address(game, target, {first, second, to}).v0;
}

// Closes the screen of self: stops the list by the state at +0x1C, resets the slots of every entry unless the race is
// endless, sends message 5 to +0x18 and runs the callback at +0x24 with +0x30.
GT_FUNCTION(0x0888BC00u, Class_08CC1B78_close_screen, Word, (Game &game, Ptr<Object_0888B1F8> self)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(Object_0889349C_1, local_0, 0u);
    const u32 state = self->state;
    if (state == 2u) {
        func_08891560(game, self->f14);
    } else {
        if (state == 1u) func_08891EF8(game, self->f14, 0u);
    }
    func_089178AC(game);
    if (RaceParameter_endless(game, address_of(self->entry_list->course_codes[0u])) == 0u) {
        const s32 count = signed_of(func_088D9F80(game, self->entry_list));
        for (s32 index = 0; index < count; ++index) {
            const u32 object = get_slot_selected_object(game, self->entry_list, static_cast<u32>(index));
            if (object == 0u) continue;
            call_virtual(game, object, 0x1Cu, {object, 1u});
            call_virtual(game, object, 0x18u, {object, 1u, 0x32u});
        }
    }
    local_0.f0 = 5u;
    invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), &local_0);
    const u32 callback = self->close_callback;
    if (callback != 0u) return call_pointer(game, callback, {self->callback_context}).v0;
    return callback;
}

// When entry `key` (a1) of self is flagged 0x20 and idle, and `value` (a2) is one of three named ids, clears the pending
// byte and runs self's virtual slot 0x70 for that key.
GT_FUNCTION(0x0888C0E4u, Class_08CC1B78_trigger_pending_entry_slot, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 key, u32 value)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    const Ptr<Object_0888C0E4_flags> flags = func_0889417C(game, self->fC);
    const u32 flag_bits = flags->flag_bits;
    const Ptr<Object_088D1858_2> pending = pointer_cast<Object_088D1858_2>(self->entry_list->race_session.channel.head);
    if ((flag_bits & 0x20u) == 0u) return flags;
    const Ptr<u8> entry = get_slot_subobject(game, self->entry_list, key);
    for (const u32 offset : {0x25u, 0x27u, 0x26u}) {
        const u32 busy = entry[offset];
        if (busy != 0u) return busy;
    }
    const u32 waiting = pending->entries[0u].f0;
    if (waiting == 0u) return waiting;
    if ((result = is_mask_bit_set_2(game, self->entry_list, key)) == 0u) return result;
    const u32 index = find_value_after_sync(game, self->entry_list, value);
    if (index != (result = find_element_index_by_key_2(game, self->entry_list, text_08CA0770)) &&
        index != (result = find_element_index_by_key_2(game, self->entry_list, text_08CA0778)) &&
        index != (result = find_element_index_by_key_2(game, self->entry_list, text_08CA0780)))
        return result;
    put16(game, frame.at(0u), key);
    put8(game, self->entry_list->race_session.channel.head, 0u);
    return call_slot(game, self, 0x70u, {self, self->entry_list + 4u, frame.at(0u), 1u, 0u, 0u}).v0;
}

// Forwards (a1, a2, 1) to 0x088D08E0; then, in state +0x1C == 1 with the flag flag_word set and `value` (a2) below the limit of
// the table, tail calls 0x088D2594(table, value, 0).
GT_FUNCTION(0x0888C228u, set_value_and_update_table, Void, (Game &game, Ptr<Object_0888B1F8> self, Ptr<Object_0888C228_1> object, u32 value, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    Ptr<Object_088D1858_2> table = 0u;
    {
        GT_FRAME(0x10u);
        set_value_and_track_lowest(game, object, value, 1u);
        if (self->state != 1u) return;
        table = pointer_cast<Object_088D1858_2>(self->entry_list->race_session.channel.head);
        if (flag == 0u) return;
        const bool below = value < table->threshold_entry.f4;
        if (!below) return;
    }
    init_entry_table_2(game, table, value, 0u);
}

// Two differences for entry a1 of self: (object word - table word, table word - record word), from the pair at table+0x210
// when the selector selector_word is 1, else from the 12-byte entry picked by record+0x30. A nonzero reverse_word reverses both.
GT_FUNCTION(0x0888CAFCu, get_entry_differences, DoubleWord, (Game &game, Ptr<Object_0888B1F8> self, u32 key, u32 selector_word, u32 reverse_word)) {
    const u32 selector = selector_word & 0xFFu;
    const u32 reverse = reverse_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_08865F04_2> world = self->entry_list;
    const Ptr<Object_088D1858_2> table = pointer_cast<Object_088D1858_2>(world->race_session.channel.head);
    const Ptr<Object_0888C228_1> record = get_slot_subobject(game, world, key);
    u32 table_time = 0u;
    u32 object_word = 0u;
    u32 table_word = 0u;
    if (selector == 1u) {
        table_time = table->extra_time_entries[16u].f8;
        table_word = table->extra_time_entries[16u].f4;
        object_word = record->position;
    } else {
        const u32 index = record->f30;
        table_time = table->button_entries[index].f8;
        object_word = record->current_values[index];
        table_word = table->button_entries[index].f4;
    }
    const u32 record_word = record->current_lap;
    if (reverse == 0u)
        return pair(object_word - table_word, table_time - record_word);
    else
        return pair(table_word - object_word, record_word - table_time);
}

// Like 0x0888C0E4 for the flag bits 0x40 or 4 of entry `key` (a1) and no name test; with bit 4 set, `time` (f12) divided by
// the object's virtual slot 0x10 must also reach 5.0.
GT_FUNCTION(0x0888E62Cu, Class_08CC1B78_try_dispatch_flagged_entry, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 key, float time)) {
    u32 result = 0u;
    GT_FRAME(0x40u);
    const Ptr<Object_0888E62C_flags> flags = func_0889417C(game, self->fC);
    const u32 flag_bits = flags->flag_bits;
    const Ptr<Object_088D1858_2> pending = pointer_cast<Object_088D1858_2>(self->entry_list->race_session.channel.head);
    if ((flag_bits & 0x40u) == 0u) {
        if ((flag_bits & 4u) == 0u) return flag_bits & 4u;
    }
    const Ptr<u8> entry = get_slot_subobject(game, self->entry_list, key);
    for (const u32 offset : {0x25u, 0x27u, 0x26u}) {
        const u32 busy = entry[offset];
        if (busy != 0u) return busy;
    }
    const u32 waiting = pending->entries[0u].f0;
    if (waiting == 0u) return waiting;
    if ((result = is_mask_bit_set_2(game, self->entry_list, key)) == 0u) return result;
    const Ptr<Object_0888E62C_object> object = get_entry_vehicle(game, self->entry_list, key);
    const u32 method = object->f0->f10;
    low_word_before(game, method);
    const float duration = call_pointer(game, method, {object}).f0;
    const u32 timed = flags->flag_bits & 4u;
    if (timed != 0u && !(5.0f <= time / duration)) return timed;
    put16(game, frame.at(0u), key);
    put8(game, self->entry_list->race_session.channel.head, 0u);
    return call_slot(game, self, 0x70u, {self, self->entry_list + 4u, frame.at(0u), 1u, 0u, 0u}).v0;
}

// Returns the word at [row a1][column a2] of the two-column table at +0x1B0 of the block self (self) points to.
GT_FUNCTION(0x0888EBF4u, get_table_entry, Word, (Game &game, Ptr<Object_0885CCDC_2> self, u32 row, u32 column)) {
    const Ptr<Object_0888EBE0_answer> table = self->answer;
    return table->table_entries[row * 2u + column];
}

} // namespace gt::game

