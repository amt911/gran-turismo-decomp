// Structured rewrites of functions from 088D5A8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Stores the requested count (a1), capped at 4, byte-swapped inside its halfwords, as a halfword at the pointer in object self + 0x18; returns 4.
GT_FUNCTION(0x088D5A8Cu, RaceParameter_set_over_entry_max, Word, (Game &game, Ptr<Object_088D5A8C> self, u32 requested)) {
    const Ptr<Object_088D5A8C_object> object = self->f0;
    const u32 count = requested < 5u ? requested : 4u;
    const u32 swapped = ((count & 0x00FF00FFu) << 8) | ((count >> 8) & 0x00FF00FFu);
    object->f18 = swapped;
    return 4u;
}

// Forwards the object at self+0x640 to 0x088E4694, or returns 0 when there is none.
GT_FUNCTION(0x088D69B4u, forward_to_child_if_present, Word, (Game &game, Ptr<Object_088D69B4> self, u32 first, u32 second, u32 third)) {
    const Ptr<Object_088E4694> object = self->child;
    if (object != 0u) return func_088E4694(game, object, first, second, third);
    return object;
}

// Forwards the object at self+0x640 to 0x088E6648 when there is one.
GT_FUNCTION(0x088D6FB8u, forward_mark_slots, Void, (Game &game, Ptr<Object_088D6FB8> self, u32 first, u32 second, u32 third)) {
    const Ptr<Object_088DE24C_2> object = self->f640;
    if (object != 0u) mark_slots_and_forward(game, object, first, second, third);
}

// Shuts down the service self (a0); wait (wait_word, low byte) enables the timed retry loops. Waits for the workers to drain,
// runs the three-phase shutdown and clears the state; returns 1 when it ran, 0 when a phase refused.
GT_FUNCTION(0x088D7214u, shut_down_service, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 wait_word)) {
    GT_FRAME(0x20u);
    const u32 wait = wait_word & 0xFFu;
    clear_flag_bits_from(game, self, 0u);
    const Ptr<Object_088DE24C_2> busy = self->race_session.channel.node.f4;
    self->online_link_ready = 0u;
    if (busy != 0u) {
        do {
            sleep_microseconds(game, 0x3E8u);
        } while (self->race_session.channel.node.f4 != 0u);
    }
    if (self->ready_flag == 0u) {
        return;
    }
    if (func_088DAA84(game, self) != 0u) {
        if (wait != 0u) {
            for (;;) {
                if (schedule_delayed_deadline(game, self, 0u, 0u, 0xFFFFFFFFu) != 0u) break;
                if (query_exit_game_flag(game) != 0u) break;
                sleep_microseconds(game, 0x7D0u);
            }
            while (func_088DAA84(game, self) != 0u) {
                if (query_exit_game_flag(game) != 0u) break;
                sleep_microseconds(game, 0x7D0u);
            }
        } else if (schedule_delayed_deadline(game, self, 0u, 0u, 0xFFFFFFFFu) == 0u) {
            return;
        }
    }
    if (func_088D9E58(game, self) != 0u) set_flag_if_state_holds(game, self);
    const s32 pending = static_cast<s32>(func_088DA168(game, self));
    if (pending > 0) {
        bool quiet;
        do {
            sleep_microseconds(game, 0x3E8u);
            quiet = true;
            for (s32 index = 0, stride = 0;; stride += 0x2F8) {
                const s32 total = static_cast<s32>(func_088D9F80(game, self));
                const s32 at = index++;
                if (!(at < total)) break;
                if (word(game, self->slot_table + static_cast<u32>(stride) + 4u) != 3u) {
                    if (withdraw_entry(game, self, static_cast<u32>(at)) == 0u) quiet = false;
                }
            }
        } while (!quiet);
        if (wait == 0u) {
            return;
        }
        s32 ticks = 0;
        for (;;) {
            if (static_cast<s32>(func_088DA168(game, self)) <= 0) break;
            ++ticks;
            if (ticks % 500 == 0) {
                for (s32 index = 0;; ++index) {
                    const s32 total = static_cast<s32>(func_088D9F80(game, self));
                    if (!(index < total)) break;
                    withdraw_entry(game, self, static_cast<u32>(index));
                }
            }
            if (query_exit_game_flag(game) != 0u) {
                self->lock.channel.node.f0 = 0u;
                put(game, self + 0x134u, 0u);
                sleep_microseconds(game, 0x3E80u);
                break;
            }
            sleep_microseconds(game, 0x7D0u);
        }
    }
    func_088D1E78(game);
    if (self->race_session.channel.owner_thread != 0u) self->race_session.channel.owner_thread = 0u;
    if (self->race_session.channel.depth != 0u) self->race_session.channel.depth = 0u;
    release_all_entries_locked(game, self);
    clear_all_lists(game, self->list_table);
    set_default_2(game, address_of(self->course_codes[0u]));
    set_default_2(game, address_of(self->course_codes[1u]));
    clear_delay_start_seconds(game, address_of(self->course_codes[0u]));
    self->ready_flag = 0u;
    self->f80 = 0u;
    self->f84 = 0u;
    self->f59C = 0u;
    self->f5C0 = 0u;
}

// One-time start of self (a0) with handle a1 and mode a2. Returns 0 when 0x088D9E58(self) is 0 or a1 fails 0x088D4C9C,
// 1 when already started or after starting; returns the previous v0 (0) when the 0x088D6FD4 check refuses.
GT_FUNCTION(0x088D78ECu, start_race_once, Word, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_08861CB0_1> handle, u32 mode)) {
    GT_FRAME(0x30u);
    if (func_088D9E58(game, self) == 0u) {
        return 0u;
    }
    if (word(game, self + 0x30u) != 3u || u8_at(game, self + 0x22u) != 0u) {
        return 1u;
    }
    const Ptr<Object_088DE24C_2> counter = self->race_session.channel.node.f4;
    if (counter != 0u) {
        if (flag_own_entry(game, counter) != 0u) handle = 0u;
    } else if (handle != 0u && RaceParameter_online_on(game, handle) != 0u) {
        return 0u;
    }
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 known = is_mask_bit_set_2(game, self, i);
        for (u32 j = 0u; j != 2u; ++j) {
            const u32 object = get_slot_object(game, word(game, self + 0x14Cu), i, j);
            if (object != 0u) call_virtual(game, object, 0x5Cu, {object, (mode == 1u && known != 0u) ? 1u : 0u});
        }
    }
    const Ptr<Object_08861CB0_1> inner = address_of(self->course_codes[0u]);
    if (handle != 0u) {
        copy_selected_fields(game, inner, handle);
        const u32 value = RaceParameter_grid_sort_type(game, inner);
        sort_grid_order(game, self, value);
        write_header_to_buffer(game, inner, word(game, self + 0x130u) + 0x5Cu);
    } else if (self->race_session.channel.node.f4 != 0u) {
        read_header_from_buffer(game, inner, word(game, self + 0x130u) + 0x5Cu);
    }
    set_course_code(game, inner, 0u, word(game, self + 0x6C0u), word(game, self + 0x6C4u), 0u);
    const Ptr<Object_0888B208> handler = word(game, self + 0x134u);
    if (handler != 0u) call_virtual(game, handler, 0x28u, {handler, inner});
    set_first_busy_flag(game, self, 0u);
    set_second_busy_flag(game, self, 1u);
    func_088D78D8(game, self, 1u);
    put8(game, self + 0x22u, 1u);
    return 1u;
}

// Address of slot index (a1) in the table at self (self) + 0xC0 (0x2F8 bytes each).
GT_FUNCTION(0x088D9B9Cu, get_slot, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    const Ptr<Object_088D9B9C_table> table = self->slot_table;
    return table + ((index << 7) - (index << 5) - index) * 8u;
}

// 64-bit add: low (a2) + 5 plus the high word (high) with carry, returned in v0/v1.
GT_FUNCTION(0x088D9C24u, func_088D9C24, DoubleWord, (Game &, Ptr<Object_08865F04_2>, Ptr<Object_08865F04_2>, u32 low, u32 high)) {
    const u32 sum = low + 5u;
    return pair(sum, high + (sum < low ? 1u : 0u));
}

// Calls 0x088E5DC4 on the object at self (self) + 0x640; returns 0 without one.
GT_FUNCTION(0x088D9C50u, query_attached_object_result, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DE24C_2> object = self->race_session.channel.node.f4;
    if (object != 0u) return poll_match_id_confirmation_record(game, object);
    return 0u;
}

// Stores a2/a3 at self (a0) + 0x80/+0x84 and forwards to 0x088E642C on the object at self + 0x640 (or returns 0).
GT_FUNCTION(0x088D9F88u, set_record_words, Word, (Game &game, Ptr<Object_088D9F88> self, u32 a1, u32 third, u32 fourth)) {
    const Ptr<Object_088E642C> object = self->f640;
    self->third_record_word = third;
    self->fourth_record_word = fourth;
    if (object != 0u) return set_record_words_locked(game, object, a1, third, fourth);
    return object;
}

// Forwards to 0x088E49E4 on the object at self (a0) + 0x640, with override_object defaulting to self + 4; returns 0 without one.
GT_FUNCTION(0x088D9FB4u, forward_to_child_with_default, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_08861CB0_1> override_object)) {
    const Ptr<Object_088DE24C_2> object = self->race_session.channel.node.f4;
    const Ptr<Object_08861CB0_1> second = override_object == 0u ? address_of(self->course_codes[0u]) : override_object;
    if (object != 0u) func_088E49E4(game, object, second);
}

} // namespace gt::game
