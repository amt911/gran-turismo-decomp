// Structured rewrites of functions from 088D6D58 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088E.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// For the entry `index` of `object`: when 0x088DAA8C(object) is below 0x088D9F80(object, index), says whether the entry's
// words at +0x58 / +0x5C (8 bytes per entry) are not both zero; otherwise 1.
GT_FUNCTION(0x088D6D58u, is_entry_set_or_count_reached, Word, (Game &game, Ptr<Object_08865F04_2> object, u32 index)) {
    GT_FRAME(0x10u);
    const s32 limit = signed_of(func_088D9F80(game, object));
    const s32 count = signed_of(func_088DAA8C(game, object));
    if (count >= limit) {
        return 1u;
    }
    return (object->entry_slots[index].f0 | object->entry_slots[index].f4) != 0u ? 1u : 0u;
}

// Acts on the 760-byte record `index` of the object (0 when the index is out of range) and returns the record's flag byte +0x2B4.
// A flagged record whose word +4 is 1 first stores the pair from 0x088D9C24 at +0x2D0 and clears the flag.
GT_FUNCTION(0x088D6ECCu, stamp_entry_end_time, Void, (Game &game, Ptr<Object_08865F04_2> object, u32 index)) {
    GT_FRAME(0x10u);
    if (signed_of(index) < 0 || signed_of(index) >= signed_of(func_088D9F80(game, object))) {
        return;
    }
    set_mask_bit(game, pointer_cast<Object_088D1858_2>(object->race_session.channel.head), index, 0u);
    const Ptr<Object_088E7E94> record = address_of(object->slot_table->entries[index]);
    acquire_lock_and_set_object(game, object, 1u, 0u);
    const u32 flag = record->pending_flag;
    if (flag != 0u && record->entry_type == 1u) {
        record->f2C8 = 0u;
        const u64 pair = func_088D9C24(game, object, 0u, object->timestamp_low, object->timestamp_high);
        record->timestamp_low = static_cast<u32>(pair);
        record->timestamp_high = static_cast<u32>(pair >> 32);
        record->pending_flag = 0u;
    }
    stop_race_session_and_unlock(game, object, 0u, 0u);
}

// When the object has a listener at +0x640 and the record 0x088D9B9C(object, value) has 1 at +0x1C, passes the event on to
// 0x088E46F0(listener, argument, record +0x2E4, flag). Arguments: object, argument, value, flag (low byte).
GT_FUNCTION(0x088D74DCu, forward_slot_event_to_listener, Word, (Game &game, Ptr<Object_08865F04_2> object, u32 forwarded, u32 value, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    Ptr<Object_088DE24C_2> listener = 0u;
    u32 detail = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088DE24C_2> present = object->race_session.channel.node.f4;
        if (present == 0u) {
            return 0u;
        }
        const Ptr<Object_088D74DC_record> record = get_slot(game, object, value);
        const u32 kind = record->f1C;
        if (kind != 1u) return 1u;
        listener = object->race_session.channel.node.f4;
        detail = record->event_detail;
    }
    return func_088E46F0(game, listener, forwarded, detail, flag);
}

// When the record 0x088D9B9C(object, a1, a2) has 0 at +0x1C and 0x088E85C4(record) answers 3 or 4, goes on to
// 0x088D6A50 with the same three arguments.
GT_FUNCTION(0x088D7560u, set_entry_if_mode_matches, Void, (Game &game, Ptr<Object_08865F04_2> object, u32 second, Ptr<Object_08860AD8_2> third)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088E7E94> record = get_slot(game, object, second);
        if (record->is_player != 0u) return;
        const bool wanted = get_effective_mode(game, record) - 3u < 2u;
        if (!wanted) return;
    }
    set_entry_and_notify(game, object, second, third);
}

// Four checks on the same object with the same flag (low byte of flag_word): 1 only when all of them agree.
GT_FUNCTION(0x088D9B1Cu, process_reached_deadlines, Void, (Game &game, Ptr<Object_08865F04_2> object, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    start_when_deadline_reached(game, object, flag);
    take_entries_after_deadline(game, object, flag);
    reset_shared_members_after_deadline(game, object, flag);
    func_088D7F94(game);
}

// Whether the race held at object + 4 has no limit for its completion type: type 0 asks the laps limit, 1 the minute
// limit, 2 is always 1, any other 0.
GT_FUNCTION(0x088D9D50u, is_race_unlimited, Word, (Game &game, u32 owner)) {
    const u32 handler = owner + 4u;
    GT_FRAME(0x10u);
    const u32 type = RaceParameter_complete_type(game, handler);
    if (type == 1u) {
        return RaceParameter_race_limit_minute(game, handler) == 0u ? 1u : 0u;
    } else if (type == 2u) {
        return 1u;
    } else if (type == 0u) {
        return RaceParameter_race_limit_laps(game, handler) == 0u ? 1u : 0u;
    } else {
        return 0u;
    }
}

// Goes on to 0x088E7EDC with the 760-byte record `index` of the object, a3 and a2; a2 == -1 stands for the index itself.
GT_FUNCTION(0x088DA550u, set_slot_mirrored_byte_pair, Void, (Game &game, Ptr<Object_08865F04_2> object, u32 index, u32 target, u32 extra)) {
    const u32 offset = index * 760u;
    const Ptr<Object_088E7EDC> record = object->slot_table + offset;
    set_mirrored_byte_pair(game, record, extra, target == 0xFFFFFFFFu ? index : target);
}

// When 0x088D9F80(object, index) is non-zero, updates record `index` (760 bytes each) and looks the index up in the object
// at +0x14C; what is found goes to 0x088F8924.
GT_FUNCTION(0x088DA964u, clear_slot_flags_and_object, Word, (Game &game, Ptr<Object_08865F04_2> object, u32 index)) {
    u32 result = 0u;
    Ptr<Object_088F8924> found = 0u;
    {
        GT_FRAME(0x10u);
        if ((result = func_088D9F80(game, object)) == 0u) return result;
        clear_flag_pair_if_set(game, address_of(object->slot_table->entries[index]));
        found = (result = get_selected_slot_object(game, word(game, object + 0x14Cu), index));
        if (found == 0u) return result;
    }
    return func_088F8924(game, found);
}

// Waits, in sleeps of 10000, until the 64-bit clock of 0x088D9C70 passes its value on entry plus `index` * 1000 (returns 0),
// or until the counter at +2 of the record at object + 0x130 reaches its limit at +0x10 (returns 1).
GT_FUNCTION(0x088DB810u, wait_for_count_or_timeout, Word, (Game &game, Ptr<Object_08865F04_2> object, u32 index)) {
    GT_FRAME(0x10u);
    const u64 start = get_time_milliseconds(game, object);
    const u64 deadline = start + static_cast<u64>(static_cast<s64>(signed_of(index * 1000u)));
    Ptr<Object_088DC180> record = word(game, object + 0x130u);
    while (u32(record->state_records[0u].f2) < u32(record->target_count)) {
        if (deadline < get_time_milliseconds(game, object)) {
            return 0u;
        }
        sleep_microseconds(game, 10000u);
        record = word(game, object + 0x130u);
    }
    return 1u;
}

// Services the object at +0x640. When it has something pending: either marks the record at +0x130 and raises +0x5BF / +0x5C4,
// or hands the two words 0x088E48B0 wrote to the hook at +0x134 (virtual +0x3C); then 0x088E4910 closes it.
GT_FUNCTION(0x088DBE80u, handle_pending_session_result, Void, (Game &game, Ptr<Object_08865F04_2> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_088E48B0_1, local_0, 0u);
    const Ptr<Object_088DE24C_2> source = object->race_session.channel.node.f4;
    object->fB0 = 0u;
    if (func_088E48DC(game, source) == 0u) return;
    if (get_flagged_value_pair(game, object->race_session.channel.node.f4, &local_0) == 0u) {
        const Ptr<Object_088DC180> record = word(game, object + 0x130u);
        record->session_result = record->state_records[0u].f1;
        object->network_finish_enabled = 1u;
        object->network_finish_state = 1u;
    } else {
        const Ptr<Object_0888B208> hook = word(game, object + 0x134u);
        if (hook != 0u) {
            call_virtual(game, hook, 0x3Cu, {hook, address_of(local_0), local_0.low, local_0.high});
        }
    }
    func_088E4910(game, object->race_session.channel.node.f4);
}

// Forwards an event (first, second, third, fourth) of `owner` (fifth argument) to the node at owner + 0x134: second == -1 goes
// to virtual +0x1C, no third to +0x24; otherwise 0x088DC90C decides between virtual +0x20 and 0x088D74DC.
GT_FUNCTION(0x088DCBD4u, forward_event_to_listener, Void, (Game &game, u32 first, u32 second, u32 third, u32 fourth, Ptr<Object_08865F04_2> owner)) {
    const Ptr<Object_0888B208> node = word(game, owner + 0x134u);
    if (node == 0u) return;
    if (second == 0xFFFFFFFFu) {
        const Ptr<Object_088DB0AC_table> table = node->method_table;
        call_address(game, table->event_callback, {node, first});
        return;
    }
    const u32 flag = fourth != 0u ? 1u : 0u;
    if (third == 0u) {
        const Ptr<Object_088DB0AC_table> table = node->method_table;
        call_address(game, table->f24, {node, first, second, flag});
        return;
    }
    u32 handled = 0u;
    {
        GT_FRAME(0x20u);
        handled = get_entry_type(game, owner, first);
    }
    if (handled == 0u) {
        const Ptr<Object_088DB0AC_table> table = node->method_table;
        call_address(game, table->f20, {node, first, second, third, fourth});
        return;
    }
    forward_slot_event_to_listener(game, owner, first, second, 0u);
}

// Hands record `index` (760 bytes each, table at +0xC0), the object at +0x618 and the lookup of the key at +0x14
// to 0x088E9054 with a float argument of 0.
GT_FUNCTION(0x088DCEF4u, init_record_progress, Word, (Game &game, Ptr<Object_088DCEF4> object, u32 index)) {
    Ptr<Object_088E7E94> record = 0u;
    u32 target = 0u;
    Ptr<Object_08898918_1> found = 0u;
    {
        GT_FRAME(0x10u);
        record = object->fC0 + index * 760u;
        const u32 key = object->f14;
        target = object->f618;
        found = func_088FE518(game, key);
    }
    // The last thing done, with the frame already closed: the original jumps there.
    return init_progress_from_object(game, record, target, found, 0u, 0.0f);
}

} // namespace gt::game
