// Structured rewrites of functions from 088DE3F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Runs the 0x2F8-byte entry at word(object + 0xC0) + index for object's index, driving the object's handlers and
// callbacks; returns 1 when the entry's body ran (the +4 word was 1), 0 otherwise.
GT_FUNCTION(0x088DE3F0u, remove_running_entry, Word, (Game &game, Ptr<Object_08865F04_2> object, u32 index)) {
    GT_FRAME(0x30u);
    u32 ran = 0u;
    if (acquire_lock_and_set_object(game, object, 0u, 0u) != 0u) {
        const Ptr<Object_088E7E94> entry = address_of(object->slot_table->entries[index]);
        if (entry->entry_type == 1u) {
            const u32 flag = entry->is_player != 0u ? 1u : 0u;
            const Ptr<Object_088A3710> extra = entry->linked_object;
            const u32 kept = get_selected_slot_object(game, word(game, object + 0x14Cu), index);
            if (func_088DA0BC(game, object) != 0u) {
                const Ptr<Object_08891080_2> handler = word(game, object + 0x148u);
                call_virtual(game, handler, 0x40u, {handler, index, flag, kept});
            }
            const Ptr<Object_0888B208> first_handler = word(game, object + 0x134u);
            if (first_handler != 0u) call_virtual(game, first_handler, 0x14u, {first_handler, index, flag, extra, kept});
            const Ptr<Object_088DB5CC_1> second_handler = object->f5CC;
            if (second_handler != 0u) call_virtual(game, second_handler, 0x18u, {second_handler, index});
            if (is_effective_flag_set(game, entry) != 0u) {
                const Ptr<Object_08891080_2> handler = word(game, object + 0x148u);
                call_virtual(game, handler, 0x38u, {handler, index});
            }
            const Ptr<Object_08891080_2> handler = word(game, object + 0x148u);
            call_virtual(game, handler, 0x28u, {handler, index});
            const Ptr<Object_08865F04_2> third_handler = word(game, object + 0x14Cu);
            call_virtual(game, third_handler, 0xCu, {third_handler, index});
            reset_to_mode_nine(game, entry);
            const u32 callback = object->lock.channel.node.f0;
            if (callback != 0u) {
                const Ptr<Object_08862C90> argument_value = object->lock.channel.node.f8.interrupt_state;
                put(game, frame.at(0x0u), entry->slot_id);
                put(game, frame.at(0x8u), argument_value);
                put(game, frame.at(0x4u), entry->is_player);
                put(game, frame.at(0xCu), entry->linked_object);
                call_pointer(game, callback, {index, frame.at(0u), argument_value});
            }
            release_slot_entry(game, object, index);
            const Ptr<Object_088DE24C_2> gate = object->race_session.channel.node.f4;
            if (gate != 0u && entry->is_player == 0u) forward_inactive_slot_to_session(game, gate, index);
            set_owner(game, entry, 0u);
            enter_state_three(game, entry);
            move_entry_to_place(game, word(game, object + 0x130u), index, 0u, 0xFFFFFFFFu);
            ran = 1u;
        }
        stop_race_session_and_unlock(game, object, 0u, 0u);
    }
    return ran;
}

// When 0x088D9E58(self) answers zero, runs 0x088DC48C(self) if byte +0x20 is set; otherwise runs 0x088DE740(self) if
// byte +0x21 is set. Then calls 0x088D9E58(self) again and returns its answer.
GT_FUNCTION(0x088DE874u, update_race_by_state, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    const u32 first = func_088D9E58(game, self);
    if (first == 0u) {
        if (u8_at(game, self + 0x20u) != 0u) reset_race_and_state_records(game, self);
    } else {
        if (u8_at(game, self + 0x21u) != 0u) stop_race_and_stamp_times(game, self);
    }
    return func_088D9E58(game, self);
}

// When 0x088D9E58(self) is non-zero, returns byte +0x5B8 of self, clearing byte +0x25 when it is zero; returns 0 when
// the gate says no.
GT_FUNCTION(0x088DF394u, get_gated_state_byte, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    const u32 gate = func_088D9E58(game, self);
    if (gate == 0u) return gate;
    const u32 value = self->gated_state;
    if (value == 0u) put8(game, self + 0x25u, 0u);
    return value;
}

// Sets self up for a key: 0x088D4824(self + 4, arg1), 0x088DF790(self), 0x088D5028(self + 4, *(self + 0x130) + 0x5C),
// then checks 0x088D4C9C(self + 4) (returning 0 early on 0x088DC1F0 == 0 or 0x088E4EF8 == 0), drives the handler at
// self + 0x148, updates self's state, sets up the race-type objects and returns 0x088DC32C(self, flag, 1).
GT_FUNCTION(0x088DFB68u, set_up_race_from_parameter, Word, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0885BE70_1> arg1, u32 key, u32, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_08861CB0_1> inner = address_of(self->course_codes[0u]);
    GT_FRAME(0x20u);
    copy_race_parameter(game, inner, arg1);
    reset_race_state_and_entries(game, self);
    write_header_to_buffer(game, inner, word(game, self + 0x130u) + 0x5Cu);
    const u32 ok = RaceParameter_online_on(game, inner);
    if (ok != 0u) {
        if (ensure_pending_object_ready(game, self) == 0u) {
            return 0u;
        }
        if (set_up_world_from_parameter(game, self->race_session.channel.node.f4, inner, key) == 0u) {
            const Ptr<Object_08891080_2> handler = word(game, self + 0x148u);
            const Ptr<Object_088DE24C_2> named = self->race_session.channel.node.f4;
            const u32 answer = call_virtual(game, handler, 0x70u, {handler}).v0;
            func_088E49D0(game, named, answer);
            self->race_session.channel.node.f4 = 0u;
            return 0u;
        }
    }
    const Ptr<Object_08891080_2> handler = word(game, self + 0x148u);
    if (handler != 0u) {
        const u32 named = self->race_session.channel.node.f4 != 0u ? 1u : 0u;
        if (named != 0u) {
            if (key == 0u) {
                key = 0xFFFFFFFFu;
            } else {
                key = word(game, key + 0x7Cu);
                if (signed_of(key) <= 0) key = 0xFFFFFFFFu;
            }
            const u32 answer = call_virtual(game, handler, 0x10u, {handler}).v0;
            forward_to_both_objects(game, self->race_session.channel.node.f4, answer, key);
        }
        const Ptr<Object_08891080_2> again = word(game, self + 0x148u);
        call_virtual(game, again, 0xCu, {again, named});
        const Ptr<Object_08891080_2> last = word(game, self + 0x148u);
        const Ptr<Object_088DE24C_2> current = self->race_session.channel.node.f4;
        call_virtual(game, last, 0x80u, {last, current != 0u ? 1u : 0u});
    }
    self->ready_flag = ok == 0u ? 1u : 0u;
    set_low_flag_bits(game, self, 1u);
    set_second_busy_flag(game, self, 1u);
    const u32 layout = RaceParameter_course_layout_no(game, inner);
    func_088FD974(game, layout);
    if (RaceParameter_race_type(game, inner) == 2u) {
        const Ptr<Object_088CEA34> object = self->race_session.channel.id;
        self->race_session.channel.owner_thread = pointer_cast<Object_08B34748_answer>(object);
        bind_context_pointers(game, object, self, inner, word(game, self + 0x134u), word(game, self + 0x14u));
        func_088CEF38(game, pointer_cast<Object_088CEA34>(self->race_session.channel.owner_thread), 0u);
        const u32 value = RaceParameter_endless(game, inner);
        func_088CEF58(game, pointer_cast<Object_088CEA34>(self->race_session.channel.owner_thread), value);
    }
    if (RaceParameter_race_type(game, inner) == 4u) {
        const Ptr<Object_088E7790> object = pointer_cast<Object_088E7790>(self->race_session.channel.handover_count);
        self->race_session.channel.depth = pointer_cast<Object_08B34748_answer>(object);
        func_088E7790(game, object, self, inner, word(game, self + 0x134u), word(game, self + 0x14u));
        func_088E77A4(game, pointer_cast<Object_088E7790>(self->race_session.channel.depth), 0u);
    }
    return wait_for_peers_and_send_course(game, self, flag, 1u);
}

} // namespace gt::game
