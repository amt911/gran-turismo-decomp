// Structured rewrites of functions from 088E8EB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Update the object (this, a, b, c, d): when shown (+0x2B4) with an object (+0xC) it remembers that in +0x2B5; with b
// set and the object enabled (+0x10) it calls the object's virtual +0x30(0), its virtual +0xD8 when 0x088E85E8 holds,
// then 0x088E8DE0(this, a, b, c, d); in display mode 1 the flags +0x17 / +0x16 follow the display's +0x35 / +0x34 (the
// object's virtuals +0x5C / +0x60, +0x68 / +0x6C when they change); finally 0x088E8D1C and +0x2B5 = +0x2B4.
GT_FUNCTION(0x088E8EB0u, update_shown_object_state, Void, (Game &game, Ptr<Object_088E7E94> self, Ptr<Object_088D1858_2> a, Ptr<Object_08898918_1> b, Ptr<Object_08865F04_2> c, u32 d)) {
    GT_FRAME(0x20u);
    u32 live = self->pending_flag != 0u ? 1u : 0u;
    if (live != 0u && self->linked_object == 0u) live = 0u;
    self->live_state = live;
    if (live == 0u) return;
    if (b == 0u) return;
    const Ptr<Object_088A3710> object = self->linked_object;
    if (object == 0u || self->is_loaded == 0u) return;
    call_virtual(game, object, 0x30u, {object, 0u});
    if (is_effective_flag_set(game, self) != 0u) {
        const Ptr<Object_088A3710> again = self->linked_object;
        call_virtual(game, again, 0xD8u, {again});
    }
    update_progress_from_object(game, self, a, b, c, d);
    Ptr<Object_088E82AC_mirror> display = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
    if (display != 0u && self->is_player == 1u) {
        const s32 wanted = display->wanted;
        if (signed_of(self->first_shown_state) != wanted) {
            const bool on = wanted != 0;
            self->first_shown_state = on ? 1u : 0u;
            const Ptr<Object_088A3710> target = self->linked_object;
            call_virtual(game, target, on ? 0x5Cu : 0x60u, {target});
            display = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
        }
        const s32 wanted_second = display->wanted_second;
        if (signed_of(self->second_shown_state) != wanted_second) {
            const bool on = wanted_second != 0;
            self->second_shown_state = on ? 1u : 0u;
            const Ptr<Object_088A3710> target = self->linked_object;
            call_virtual(game, target, on ? 0x68u : 0x6Cu, {target});
        }
    }
    update_mode_from_progress(game, self);
    self->live_state = self->pending_flag;
}

// Forward to the listener at owner+0x134: (sender, index, index) to its virtual +0x88 when index is -1, its virtual
// +0x84 otherwise; v0 is -1 when owner or its listener is null, else the listener's vtable.
GT_FUNCTION(0x088E97B0u, notify_listener_of_index, Void, (Game &game, u32 sender, u32 index, Ptr<Object_088E97B0_2> owner)) {
    if (owner == 0u) return;
    const Ptr<Object_088E97B0_listener> listener = owner->listener;
    if (listener == 0u) {
        return;
    }
    const u32 table = listener->table;
    const u32 slot = index == 0xFFFFFFFFu ? 0x88u : 0x84u;
    call_address(game, word(game, table + slot), {listener, sender, index, index});
}

// Collect the keys: for each index below 0x088D9F80(self), the record at self+0xC0 of the halfword key at
// self+0x138[index] is kept when its +0xC is set, its +4 is 1, 0x088E85E8(record) holds and its bytes +0x55 and +0x56
// are clear; the key goes to the next halfword of self+0x13C and 0x088E8518(record, 0) runs. When any were kept,
// tail-call the listener's (self+0x134) virtual +0x6C with (listener, self+4, keys, count, 1, 1).
GT_FUNCTION(0x088EA900u, send_newly_ready_entries, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x20u);
    u32 collected = 0u;
    for (u32 index = 0u;; ++index) {
        if (signed_of(index) >= signed_of(func_088D9F80(game, self))) break;
        const u32 key = u16_at(game, word(game, self + 0x138u) + index * 2u);
        const Ptr<Object_088E7E94> record = address_of(self->slot_table->entries[key]);
        if (record->linked_object == 0u || record->entry_type != 1u) continue;
        if (is_effective_flag_set(game, record) == 0u) continue;
        if (record->track_progress.f25 != 0u || u8_at(game, record + 0x56u) != 0u) continue;
        put16(game, word(game, self + 0x13Cu) + collected * 2u, key);
        ++collected;
        set_state_timestamp(game, record, 0u);
    }
    if (collected == 0u) {
        return;
    }
    const Ptr<Object_0888B208> object = word(game, self + 0x134u);
    const Ptr<Object_088DB0AC_table> table = object->method_table;
    frame.close();
    call_address(game, table->ready_callback, {object, self + 4u, word(game, self + 0x13Cu), collected, 1u, 1u});
}

// Initialize the object (a0): 0x088EAFA8(self, 0), vtable 0x08CC3800 at +0, then the new object from 0x08B0979C handed
// to 0x08B0A458(created, 5), whose result goes to +0x538.
GT_FUNCTION(0x088EAA34u, Class_08CC3800_construct, Word, (Game &game, Ptr<Object_088EAA34> self)) {
    Ptr<Object_08B08450> result = 0u;
    GT_FRAME(0x10u);
    initialize_slot_object_base(game, self, 0u);
    self->method_table = methods_08CC3800;
    const Ptr<Object_08B0980C> created = func_08B0979C(game);
    self->manager = (result = get_object_for_kind(game, created, 5u));
    return result;
}

// Run the object's (a0) virtual +0x34: a zero answer clears +0x574, +0x560, +0x564, +0x568 and +0x570; a nonzero
// answer leaves them, but a zero word at +0x530 becomes 3. Answers 1.
GT_FUNCTION(0x088EAB20u, Class_08CC3800_reset_fields_on_virtual_zero, Word, (Game &game, Ptr<Object_088EAA34> self)) {
    GT_FRAME(0x10u);
    const u32 answer = call_virtual(game, self, 0x34u, {self}).v0;
    if (answer == 0u) {
        self->f574 = 0u;
        self->f560 = 0u;
        self->f564 = 0u;
        self->f568 = 0u;
        self->f570 = 0u;
    } else if (self->f530 == 0u) {
        self->f530 = 3u;
    }
    return 1u;
}

// Query the member at self+0x538: its virtual +0xA0(self, byte), else its virtual +0x38(self, word(self+0xA8), byte).
// When either answers nonzero, word +0x560 is cleared and the result is 2; otherwise 0.
GT_FUNCTION(0x088EABC8u, Class_08CC3800_try_member_and_clear_word, Word, (Game &game, Ptr<Object_088EAA34> self, u32 byte_word)) {
    const u32 byte = byte_word & 0xFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08B08450> member = self->manager;
    if (call_virtual(game, member, 0xA0u, {member, byte_word}).v0 != 0u) {
        self->f560 = 0u;
        return 2u;
    }
    const Ptr<Object_08B08450> other = self->manager;
    if (call_virtual(game, other, 0x38u, {other, self->fA8, byte}).v0 != 0u) {
        self->f560 = 0u;
        return 2u;
    }
    return 0u;
}

// Forward (byte a1) to the member at self+0x538's virtual +0x8C.
GT_FUNCTION(0x088EB1BCu, func_088EB1BC, Word, (Game &game, Ptr<Object_088EB1BC> self, u32 a1)) {
    const Ptr<Object_088EB1BC_object> object = self->f538;
    const Ptr<Object_088EB1BC_table> table = object->table;
    const u32 target = table->target;
    return call_pointer(game, target, {object, a1 & 0xFFu}).v0;
}

// Run the component's (self+0x538) virtual +0xBC: answers 1 when that is nonzero, word(self+0x558) is not -1 and
// word(self+0x530) is 6; 0 otherwise.
GT_FUNCTION(0x088EB3B0u, is_member_ready_in_state_six, Word, (Game &game, Ptr<Object_088EB3B0> self)) {
    GT_FRAME(0x10u);
    const u32 component = self->f538;
    if (call_virtual(game, component, 0xBCu, {component}).v0 == 0u) {
        return 0u;
    }
    if (self->f558 == 0xFFFFFFFFu) {
        return 0u;
    }
    return self->f530 == 6u ? 1u : 0u;
}

// Forward to the member at self+0x538's virtual +0xE8.
GT_FUNCTION(0x088EB714u, func_088EB714, Word, (Game &game, Ptr<Object_088EB714> self)) {
    const Ptr<Object_088EB714_object> object = self->f538;
    const Ptr<Object_088EB714_table> table = object->f0;
    const u32 target = table->target;
    return call_pointer(game, target, {object}).v0;
}

// Read word(self+0x5A8 + 4*index) (self, index): index -1 first asks the component at self+0x538 through its virtual
// +0x90; the result is 0 when the index (given or answered) is -1.
GT_FUNCTION(0x088EB754u, get_entry_of_slot, Word, (Game &game, Ptr<Object_088EB754> self, u32 index)) {
    GT_FRAME(0x10u);
    if (index == 0xFFFFFFFFu) {
        const u32 component = self->component;
        index = call_virtual(game, component, 0x90u, {component}).v0;
    }
    if (index == 0xFFFFFFFFu) {
        return 0u;
    }
    return self->entries[index];
}

// Run self's virtual +0xA4(self, a1), then the member's (self+0x538) virtual +0x44(self, a1): when that is nonzero,
// word +0x56C is cleared and the answer is 5; otherwise self's virtual +0x10 runs again and the answer is 0.
GT_FUNCTION(0x088EC13Cu, poll_member_and_clear_state, Word, (Game &game, Ptr<Object_088EC13C> self)) {
    GT_FRAME(0x10u);
    call_virtual(game, self, 0xA4u, {self});
    const u32 member = self->member;
    if (call_virtual(game, member, 0x44u, {member}).v0 != 0u) {
        self->f56C = 0u;
        return 5u;
    }
    call_virtual(game, self, 0x10u, {self});
    return 0u;
}

// Advance one animation step (object, argument): 0x08B0979C(object, argument) gives the id and 0x08B099A4(id, 1) a
// scale, whose span (scale * 0x3C) is compared with the counter +0x56C. When the component's (object+0x538) virtual
// +0xBC holds, it runs the component's +0xA0, the object's +0xA8 (only when that answered) and its +0xAC, and answers
// 6; when span < counter it runs the object's virtual +0x10 and 0x08B0A998(0x1E), answering 0; otherwise it answers 5.
// The counter is bumped either way.
GT_FUNCTION(0x088EC1A8u, step_wait_with_timeout, Word, (Game &game, Ptr<Object_088EC1A8> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B099A4> id = func_08B0979C(game);
    const u32 scale = get_timeout(game, id, 1u);
    const u32 span = scale * 0x3Cu;
    const u32 child = object->child;
    u32 answer = 0u;
    if (call_virtual(game, child, 0xBCu, {child}).v0 != 0u) {
        const u32 other_child = object->child;
        if (call_virtual(game, other_child, 0xA0u, {other_child}).v0 != 0u) {
            call_virtual(game, object, 0xA8u, {object});
        }
        call_virtual(game, object, 0xACu, {object});
        answer = 6u;
    } else if (span < object->timeout) {
        call_virtual(game, object, 0x10u, {object});
        func_08B0A998(game, 0x1Eu);
        answer = 0u;
    } else {
        answer = 5u;
    }
    object->timeout += 1u;
    return answer;
}

} // namespace gt::game
