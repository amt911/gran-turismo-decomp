// Structured rewrites of functions from 088DA088 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// call_member_virtual(self, argument): calls the virtual slot +0x48 of the object at self->+0x5CC, when there is one, with the argument.
GT_FUNCTION(0x088DA088u, call_member_virtual, Void, (Game &game, Ptr<Object_088DA088> self, u32 argument)) {
    const u32 inner = self->inner;
    if (inner == 0u) return;
    call_slot(game, inner, 0x48u, {inner, argument});
}

// is_deadline_passed(self): compares the 64-bit pair at self+0xA8/+0xAC with 0x088D9C70(self); a non-zero pair that is smaller
// answers 1, anything else (or a zero pair) answers 0.
GT_FUNCTION(0x088DA288u, is_deadline_passed, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    const u32 low = self->deadline_low;
    const u32 high = self->deadline_high;
    if ((low | high) == 0u) {
        return 0u;
    }
    const u64 now = get_time_milliseconds(game, self);
    const bool smaller = high < static_cast<u32>(now >> 32) || (high == static_cast<u32>(now >> 32) && low < static_cast<u32>(now));
    return smaller ? 1u : 0u;
}

// do_network_entries_match(self): when self->+0x640 is set, answers 0x088E672C(inner, 0); otherwise 1.
GT_FUNCTION(0x088DA3ECu, do_network_entries_match, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088DE24C_2> inner = self->race_session.channel.node.f4;
    if (inner == 0u) {
        return 1u;
    }
    return do_entries_match_first(game, inner, 0u);
}

// func_088DA4B8(self) -> 64-bit pair: the words at self->+0x130 + 0x20 and +0x24.
GT_FUNCTION(0x088DA4B8u, func_088DA4B8, DoubleWord, (Game &game, Ptr<Object_088DA4B8> self)) {
    const Ptr<Object_088DA4B8_inner> inner = self->inner;
    return pair(inner->f20, inner->f24);
}

// find_element_index_by_key_2(self): -1 unless self->+0x14 is set and the byte at self+0x1E is non-zero; then 0x088FE620(inner).
GT_FUNCTION(0x088DAF90u, find_element_index_by_key_2, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 key)) {
    const Ptr<Object_088CEF14_4> inner = word(game, self + 0x14u);
    if (inner == 0u) {
        return 0xFFFFFFFFu;
    }
    if (u8_at(game, self + 0x1Eu) == 0u) {
        return 0xFFFFFFFFu;
    }
    return get_element_index_by_key(game, inner, key);
}

// func_088DB09C(self) -> 64-bit pair: the words at self->+0x130 + 0x40 and +0x44.
GT_FUNCTION(0x088DB09Cu, func_088DB09C, DoubleWord, (Game &game, Ptr<Object_088DB09C> self)) {
    const Ptr<Object_088DB09C_inner> inner = self->inner;
    return pair(inner->f40, inner->f44);
}

// mark_present_slots_2(self): when self->+0x640 is set, tail-calls 0x088E6548(inner); otherwise answers the field (0).
GT_FUNCTION(0x088DB958u, mark_present_slots_2, Word, (Game &game, Ptr<Object_088DB958> self)) {
    const Ptr<Object_088DE24C_2> inner = self->inner;
    if (inner == 0u) return inner;
    return mark_present_slots(game, inner);
}

// clear_slot_present_flags_2(self): when self->+0x640 is set, tail-calls 0x088E4380(inner); otherwise answers the field (0).
GT_FUNCTION(0x088DB974u, clear_slot_present_flags_2, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DE24C_2> inner = self->race_session.channel.node.f4;
    if (inner == 0u) return;
    clear_slot_present_flags(game, inner);
}

// wait_for_peers_and_send_course(self, flag, force): a clear flag or a null self->+0x640 answers 1. Otherwise waits while 0x088E4AA8(inner)
// is 0, delivering 0x088E4A20's answer (when it succeeds, through the virtual +0x70 of the object at self+0x148 and
// 0x088E49D0) or yielding to 0x08B1A844 / 0x08B2E2B8(1000); a failed wait answers 0. Stores 0x088D9C70(self)'s pair at
// self->+0x130 + 0x48/+0x4C; unless `force` is set, waits until the inner byte +0 is 0xFF. Then sends the pair from
// 0x088D5E80(self+4) to 0x088E6A9C(inner, 0, pair), sets the byte at self+0x5B5 and answers 1.
GT_FUNCTION(0x088DC32Cu, wait_for_peers_and_send_course, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 flag_word, u32 force_word)) {
    const u32 flag = flag_word & 0xFFu;
    const bool force = (force_word & 0xFFu) != 0u;
    GT_FRAME(0x10u);
    if (flag == 0u) {
        return 1u;
    }
    if (self->race_session.channel.node.f4 == 0u) {
        return 1u;
    }
    while (is_query_true_and_both_flagged(game, self->race_session.channel.node.f4) == 0u) {
        if (func_088E4A20(game, self->race_session.channel.node.f4) == 0u) {
            const Ptr<Object_08891080_2> object = word(game, self + 0x148u);
            const Ptr<Object_088DE24C_2> queue = self->race_session.channel.node.f4;
            const u32 blocker = call_pointer(game, object->method_table->slot, {object}).v0;
            func_088E49D0(game, queue, blocker);
            self->online_link_ready = 0u;
            return 0u;
        }
        if (query_exit_game_flag(game) != 0u) {
            return 0u;
        }
        sleep_microseconds(game, 0x3E8u);
    }
    const Ptr<Object_088DC180> target = word(game, self + 0x130u);
    const u64 done = get_time_milliseconds(game, self);
    target->done_time_low = static_cast<u32>(done);
    target->done_time_high = static_cast<u32>(done >> 32);
    if (!force) {
        while (u8_at(game, word(game, self + 0x130u)) == 0xFFu) {
            if (func_088E4A20(game, self->race_session.channel.node.f4) == 0u) {
                return 0u;
            }
            if (query_exit_game_flag(game) != 0u) {
                return 0u;
            }
            sleep_microseconds(game, 0x3E8u);
        }
    }
    const Ptr<Object_088DE24C_2> queue = self->race_session.channel.node.f4;
    const u64 view = get_course_code(game, address_of(self->course_codes[0u]));
    set_current_record_words(game, queue, 0u, static_cast<u32>(view), static_cast<u32>(view >> 32));
    self->ready_flag = 1u;
    return 1u;
}

} // namespace gt::game
