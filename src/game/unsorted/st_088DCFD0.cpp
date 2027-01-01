// Structured rewrites of functions from 088DCFD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DCFD0 {

using namespace gt::game::structured;

} // namespace st_088DCFD0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088DCFD0;

// Why the session in the object cannot go on: 0 none (or flag +0xF set / no entry), 1 not ready, 2 the three packet timeout
// values are below the entry's minima, 3 too few players.
GT_FUNCTION(0x088DDA18u, get_start_blocking_reason, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u16, local_0, 0u);
    GT_LOCAL(u16, local_2, 2u);
    GT_LOCAL(u16, local_4, 4u);
    if (u8_at(game, word(game, self + 0x130u) + 0xFu) != 0u) {
        return 0u;
    }
    if (is_query_true_and_both_flagged(game, self->race_session.channel.node.f4) == 0u ||
        is_override_set_or_unflagged(game, self->race_session.channel.node.f4) != 0u) {
        return 1u;
    }
    if (func_088DA0BC(game, self) != 0u && RaceParameter_race_type(game, self + 4u) == 0u) {
        const s32 required = signed_of(u8_at(game, word(game, self + 0x130u) + 0x12u));
        if (signed_of(get_record_halfword(game, self->race_session.channel.node.f4, 0xFFFFFFFFu)) < required - 1) {
            return 3u;
        }
        if (self->f5C0 == 0u &&
            signed_of(get_record_halfword(game, self->race_session.channel.node.f4, 0xFFFFFFFFu)) < 2) {
            return 1u;
        }
    }
    const s32 index = signed_of(find_nth_matching_entry(game, self, 0u));
    if (index < 0) {
        return 0u;
    }
    const Ptr<Object_088DDA18_entry> entry = self->race_session.channel.node.f8.count + static_cast<u32>(index) * 208u;
    RaceParameter_packet_timeouts(game, address_of(self->course_codes[0u]), &local_0, &local_2, &local_4);
    if (signed_of(local_0) < signed_of(entry->f0[0u]) ||
        signed_of(local_2) < entry->f8 ||
        signed_of(local_4) < entry->f10) {
        return 2u;
    }
    return 0u;
}

// Waits until the halfword at +4 of the block at device+0x130 reaches the limit (a1): returns 1 then, 0 when the device goes
// online without byte +0x5BC or after 0x4651 polls.
GT_FUNCTION(0x088DEC58u, wait_until_count_reaches, Word, (Game &game, Ptr<Object_088DEC58> device, s32 limit)) {
    GT_FRAME(0x20u);
    if (!(signed_of(device->counter->f4) < limit)) {
        return 1u;
    }
    for (u32 polls = 1u;; ++polls) {
        if (RaceParameter_online_on(game, device + 4u) != 0u && device->f5BC == 0u) {
            return 0u;
        }
        sleep_microseconds(game, 0x1388u);
        if (!(signed_of(device->counter->f4) < limit)) {
            return 1u;
        }
        if (polls == 0x4651u) {
            return 0u;
        }
    }
}

// Returns 1 when the object's slots in state 1 with byte +0x10 set number at least the halfword +0xA of the block at +0x130,
// after several readiness checks; 0 otherwise.
GT_FUNCTION(0x088DF3CCu, has_enough_ready_slots, Word, (Game &game, Ptr<Object_08865F04_2> object)) {
    GT_FRAME(0x10u);
    if (func_088D9E58(game, object) == 0u) {
        return 0u;
    }
    if (signed_of(func_088DA160(game, object)) <= 0) {
        return 0u;
    }
    Ptr<Object_088DC180> settings = word(game, object + 0x130u);
    const u32 needed = settings->state_records[0u].fA;
    if (u32(settings->state_records[0u].f4) < needed) {
        return 0u;
    }
    const Ptr<Object_088DE24C_2> session = object->race_session.channel.node.f4;
    if (session != 0u) {
        if (is_query_true_and_both_flagged(game, session) == 0u) {
            return 0u;
        }
        if (is_match_id_confirmed(game, object->race_session.channel.node.f4) == 0u &&
            u8_at(game, word(game, object + 0x130u) + 1u) == 3u) {
            return 0u;
        }
        const u32 check = object->f5BD != 0u ? 0x088E4A80u : 0x088E4A58u;
        if (call_address(game, check, {object->race_session.channel.node.f4}).v0 == 0u) {
            return 0u;
        }
        settings = word(game, object + 0x130u);
    }
    const s32 count = signed_of(func_088D9F80(game, object));
    s32 ready = 0;
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_088E7E94> slot = address_of(object->slot_table->entries[index]);
        if (slot->entry_type == 1u && slot->is_loaded != 0u) ++ready;
    }
    return ready < signed_of(settings->state_records[0u].fA) ? 0u : 1u;
}

// Joins with key (a1) and a flag byte (flag_word): returns 0 if 0x088DC1F0 or 0x088E44BC refuses, else notifies the handler at +0x148
// and ends with 0x088DC32C(object, flag, 0).
GT_FUNCTION(0x088DFA68u, join_race_with_key, Word, (Game &game, Ptr<Object_08865F04_2> object, Ptr<Object_088D46B8> key, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    if (ensure_pending_object_ready(game, object) == 0u) {
        return 0u;
    }
    put8(game, word(game, object + 0x130u), 0xFFu);
    if (prepare_pair_for_join(game, object->race_session.channel.node.f4, key) == 0u) {
        return 0u;
    }
    const u32 made = create_join_request_object(game);
    read_header_from_buffer(game, address_of(object->course_codes[0u]), made);
    reset_race_state_and_entries(game, object);
    const Ptr<Object_08891080_2> handler = word(game, object + 0x148u);
    if (handler != 0u) {
        s32 number = -1;
        if (key != 0u) {
            number = signed_of(key->race_key);
            if (number <= 0) number = -1;
        }
        const u32 produced = call_virtual(game, handler, 0x10u, {handler}).v0;
        forward_to_both_objects(game, object->race_session.channel.node.f4, produced, static_cast<u32>(number));
        const Ptr<Object_08891080_2> current = word(game, object + 0x148u);
        call_virtual(game, current, 0xCu, {current, 1u});
    }
    object->ready_flag = 0u;
    set_low_flag_bits(game, object, 1u);
    return wait_for_peers_and_send_course(game, object, flag, 0u);
}

// Refreshes the screen at +0x640 from the object: optional reset (flag flag_word), a local profile, each slot shown or hidden, then
// the two counts.
GT_FUNCTION(0x088DFDA0u, refresh_session_screen, Void, (Game &game, Ptr<Object_08865F04_2> object, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    if (flag != 0u) {
        const Ptr<Object_088DA1C8_list> field_138 = word(game, object + 0x138u);
        const Ptr<Object_088DE24C_2> screen = object->race_session.channel.node.f4;
        const u32 count = func_088D9F80(game, object);
        set_halfword_data(game, screen, pointer_cast<u8>(field_138), count);
        copy_halfword_array(game, object->race_session.channel.node.f4, word(game, object + 0x138u));
    }
    if (u8_at(game, object + 0x27u) != 0u) {
        const Ptr<Object_088D1858_2> holder = pointer_cast<Object_088D1858_2>(object->race_session.channel.head);
        if (get_entry_control_type(game, object, holder->threshold_entry.key) == 0u) {
            gather_entry_first_words(game, holder, &local_0);
            submit_best_record(game, object->race_session.channel.node.f4, holder->threshold_entry.key, holder->threshold_entry.f4, 0u, holder->threshold_entry.f8, &local_0);
        }
    }
    s32 index = 0;
    for (; index < signed_of(func_088D9F80(game, object)); ++index) {
        const u32 number = static_cast<u32>(index);
        const Ptr<Object_088E7E94> slot = address_of(object->slot_table->entries[number]);
        if (slot->linked_object != 0u && slot->is_loaded != 0u) {
            set_flag_if_clear(game, object->race_session.channel.node.f4, number);
        } else {
            clear_flag_if_set(game, object->race_session.channel.node.f4, number);
        }
    }
    if (func_088FE2A4(game, word(game, object + 0x14u)) != 0u) {
        mark_current_record(game, object->race_session.channel.node.f4);
    } else {
        unmark_current_record(game, object->race_session.channel.node.f4);
    }
    const Ptr<Object_088DE24C_2> first_screen = object->race_session.channel.node.f4;
    const u32 slots = func_088D9F80(game, object);
    set_selection(game, first_screen, slots);
    const Ptr<Object_088DE24C_2> second_screen = object->race_session.channel.node.f4;
    const u32 total = func_088DA160(game, object);
    set_current_record_value(game, second_screen, total);
}

// Forwards to virtual +0x7C of the object held at owner, with (object, index, 0, 0, 1, -1).
GT_FUNCTION(0x088E469Cu, forward_active_slot_to_session, Void, (Game &game, Ptr<Object_088DE24C_2> owner, u32 index)) {
    const Ptr<Object_088EB410> object = owner->f0;
    const Ptr<Object_088E444C_table> table = object->method_table;
    call_address(game, table->f7C, {object, index, 0u, 0u, 1u, 0xFFFFFFFFu});
}

// Takes and clears the signed byte at offset (a1) + 0x460 of the structure held at a0, under its lock at +0x1C8.
GT_FUNCTION(0x088E4754u, take_pending_byte, Word, (Game &game, Ptr<Object_088DE24C_2> holder, u32 offset)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, holder->f0 + 0x1C8u);
    const Ptr<s8> address = offset + holder->f0 + 0x460u;
    const s32 value = *address;
    *address = 0u;
    gt_libc_page_heap_heap_unlock(game, holder->f0 + 0x1C8u);
    return static_cast<u32>(value);
}

// When byte +0x52C of the structure held at self is set, copies its 8 bytes at +0x500 to a1 and returns 1; else 0.
GT_FUNCTION(0x088E48B0u, get_flagged_value_pair, Word, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<Object_088E48B0_1> out)) {
    const Ptr<Object_088EB410> object = self->f0;
    if (object->has_flagged_pair == 0u) {
        return 0u;
    }
    const u32 low = object->flagged_low;
    const u32 high = object->flagged_high;
    out->low = low;
    out->high = high;
    return 1u;
}

} // namespace gt::game

