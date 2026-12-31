// Structured rewrites of functions from 08865FF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Per-frame update of the object in a0: decides from 0x088DE9CC / 0x088D9CCC (and, with byte +0x19, the state of 0x0892BB10)
// whether to run an action and which of two kinds, then reports it to 0x088936A4 when word +0x10 is set.
GT_FUNCTION(0x08865FF4u, update_race_action_state, Void, (Game &game, Ptr<Object_08865E54> self)) {
    GT_FRAME(0xC0u);
    const Ptr<Object_08865F04_2> object = self->f8;
    if (object == 0u) return;
    const u32 enabled = self->enabled;
    if (enabled == 0u) return;
    const Ptr<Object_08895E74_2> owner = self->owner;
    if (owner == 0u) return;
    const u32 uses_state = self->uses_state;
    bool run = false;
    u32 kind = 0u;
    if (uses_state != 0u) {
        const Ptr<Object_08865FF4_state> state = func_0892BB10(game, owner);
        const u32 state_flags = state->state_flags;
        const u32 changed = state_flags & (state_flags ^ self->last_state_flags);
        run = bit_field(changed, 7u, 1u) != 0u;
        const u32 state_value = state->f28;
        if (run) {
            if (is_online_link_ready(game, self->f8) != 0u) {
                const u32 field_24 = self->f24;
                kind = field_24 == 0u ? 1u : 0u;
            } else {
                kind = is_busy(game, self->f8) != 0u ? 0u : 1u;
            }
        }
        self->last_state_flags = state_flags;
        self->state_value = state_value;
    } else {
        if (is_online_link_ready(game, object) != 0u) {
            const u32 field_24 = self->f24;
            run = field_24 != 0u;
        } else {
            run = is_busy(game, self->f8) != 0u;
        }
        self->last_state_flags = 0u;
        self->state_value = 0u;
    }
    if (!run) return;
    if (func_088DA0BC(game, self->f8) == 0u) return;
    if (is_online_link_ready(game, self->f8) != 0u) {
        set_byte_on_accepting_objects(game, self, kind);
    } else {
        set_first_busy_flag(game, self->f8, kind);
    }
    const u32 listener = self->listener;
    if (listener == 0u) return;
    const Ptr<Object_08865F04_2> target = self->f8;
    put8(game, frame.at(8u), kind);
    put(game, frame.at(0u), 0u);
    const u32 answer = is_online_link_ready(game, target);
    const u32 receiver = self->listener;
    put8(game, frame.at(9u), answer);
    invoke_object_callback(game, receiver, frame.at(0u));
}

// a0 = phase, a1 = priority: at priority 0xFFFF, phase 1 jumps to 0x08B28DCC and phase 0 to 0x08B28DC4 for the object at 0x08CE2DCC.
GT_FUNCTION(0x088664B4u, init_or_delete_static_mutex, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase == 1u) {
        if (priority == 0xFFFFu) return LightMutex_create(game, &g_car_parameter_record_mutex);
    } else if (phase == 0u) {
        if (priority == 0xFFFFu) return LightMutex_delete_mutex(game, &g_car_parameter_record_mutex);
    }
    return 0xFFFFu;
}

// a0 = owner, a1 = source object: for each row of the table 0x08893788 returns, asks the source (virtual +0x1C) for the row's
// item, lets the item fill a stack buffer (virtual +0x10) and hands it to 0x088679D4 with the row's float and 0x80-byte cell.
GT_FUNCTION(0x08867D0Cu, draw_item_labels, Void, (Game &game, Ptr<Object_0885DD70> owner, Ptr<Object_08867D0C_1> source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Vector3, local_0, 0u);
    const Ptr<Object_08867D0C_table> table = get_voice_table_record(game, address_of(owner->session));
    const s32 count = table->count;
    for (s32 i = 0; i < count; ++i) {
        const Ptr<s8> cell = table + 0x230Cu + static_cast<u32>(i) * 0x80u;
        const u32 key = table->keys[i];
        const float amount = table->amounts[i];
        const Ptr<Object_08867D0C_item> item = call_virtual(game, source, 0x1Cu, {source, key}).v0;
        if (item != 0u) {
            const Ptr<Object_08867D0C_methods> methods = item->method_table;
            low_word_before(game, methods);
            call_address(game, methods->f10, {item, address_of(local_0)});
            draw_text_at_world_point(game, owner, &local_0, cell, 50.0f, amount, 1.0f);
        }
    }
}

// Calls 0x08869CCC and 0x08869CE8 with 0 on the member at a0 + 0x1B0, then jumps to 0x08869148(a0).
GT_FUNCTION(0x088691D8u, clear_and_release_children, Void, (Game &game, Ptr<Object_08869148> self)) {
    {
        GT_FRAME(0x10u);
        set_first_child_and_notify(game, address_of(self->f1B0), 0u);
        set_second_child_and_notify(game, address_of(self->f1B0), 0u);
    }
    func_08869148(game, self);
}

// Under the lock of a0, looks up an object by (a1, a2) in the member at +0x1B0 and returns its virtual +0x18, or 0 without one.
GT_FUNCTION(0x088693CCu, find_object_and_get_value, Word, (Game &game, Ptr<Object_088693CC> self, Ptr<u8> first_key, Ptr<u8> second_key)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self);
    const u32 object = func_0886A020(game, address_of(self->f1B0), first_key, second_key);
    u32 answer = 0u;
    if (object != 0u) answer = call_virtual(game, object, 0x18u, {object}).v0;
    gt_libc_page_heap_heap_unlock(game, self);
    return answer;
}

// a0 = this: resets the member at +0x90, reloads it from the source at +0x1B0 when 0x08869E84 says so, then builds a 0x30-byte
// description of it for 0x089098B8 and passes it to the listener at +0x1C0 (virtual +0x30), refreshed under the lock.
GT_FUNCTION(0x08869514u, update_menu_view_from_source, Void, (Game &game, Ptr<Object_08869254> self)) {
    const Ptr<Object_08869D04_1> state = address_of(self->f90);
    const Ptr<Object_08869D04> source = address_of(self->f1B0);
    GT_FRAME(0x50u);
    reset_all_channels(game, state);
    func_0890B3D8(game, state);
    if (is_member_check_true_at(game, source, 0u) != 0u) {
        const u32 data = func_08869EC0(game, source, 0u);
        const Ptr<Object_0890B014> count = func_08869ECC(game, source, 0u);
        append_entry_if_room(game, state, data, 0u, 1.0f);
        state->count = count;
        if (count != 0u) {
            const u32 field_8 = state->f8;
            const Ptr<Object_08AF11A0> field_20 = state->target_slot.f0;
            func_0890B00C(game);
        }
    }
    const u32 field_E0 = state->fE0;
    const u32 current = func_08869ECC(game, source, 0u);
    // All loads come before the first store into the record.
    const Ptr<Object_08AF11A0> field_28 = state->secondary_channels;
    const Ptr<Object_08AF11A0> field_20 = state->target_slot.f0;
    const u32 field_8 = state->f8;
    const Ptr<Object_08AF11A0> field_10 = state->channels;
    const u32 field_18 = state->f18;
    put(game, frame.at(4u), field_20);
    put(game, frame.at(8u), field_8);
    put(game, frame.at(0xCu), field_10);
    put(game, frame.at(0x10u), field_18);
    put(game, frame.at(0x14u), field_28);
    put(game, frame.at(0x18u), current);
    put(game, frame.at(0u), self + 0x1A0u);
    put(game, frame.at(0x24u), field_E0);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x20u), 0u);
    put8(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    forward_value_to_children(game, frame.at(0u), 0u);
    const Ptr<Object_08869CCC_1> listener = self->second_child;
    call_virtual(game, listener, 0x30u, {listener, frame.at(0u)});
    gt_libc_page_heap_heap_lock(game, self);
    const Ptr<Object_08869CCC_1> locked_listener = self->second_child;
    call_virtual(game, locked_listener, 0x14u, {locked_listener});
    gt_libc_page_heap_heap_unlock(game, self);
    const Ptr<Object_08869CCC_1> last_listener = self->second_child;
    call_virtual(game, last_listener, 0x30u, {last_listener, 0u});
}

// Jumps to 0x0886B9AC for the member at +0x4238 of the object in word +4 of self, with 0 and the constant at 0x08C9F654.
GT_FUNCTION(0x08869D58u, func_08869D58, Word, (Game &game, Ptr<Object_08869D04> self)) {
    const Ptr<Object_0886A13C> object = self->f4;
    return attach_entry_by_name(game, address_of(object->entry_table), 0u, text_08C9F654);
}

// a0 = this, a1 = text, flag_word = flag byte. With the flag, appends the text to the 128-entry ring (0x84 bytes each) of the object
// in word +4, under its lock, unless the ring is full; without it, jumps to 0x088750C8 for the member at +8.
GT_FUNCTION(0x0886A074u, queue_or_set_source_text, Void, (Game &game, Ptr<Object_0886A074> self, Ptr<u8> text, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    if (flag == 0u) {
        const Ptr<Object_0886A074_member_owner> member_owner = self->member_owner;
        set_held_slot_source(game, address_of(member_owner->held_slot_source), text);
        return;
    }
    u32 mutex = 0u;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_0886A074_member_owner> owner = self->member_owner;
        mutex = owner + 0x4210u;
        const Ptr<Object_0886A074_ring> ring = address_of(owner->ring);
        gt_libc_page_heap_heap_lock(game, mutex);
        const u32 index = ring->write_index;
        const u32 read_index = ring->read_index;
        const u32 offset = index * 0x84u;
        const Ptr<Object_0886A074_entry> entry = ring + offset;
        const u32 next = (index + 1u) & 0x7Fu;
        if (read_index != next) {
            entry->f4 = 1u;
            libc_strncpy(game, address_of(entry->text), text, 0x7Eu);
            entry->f0 = 0u;
            ring->write_index = next;
        }
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
}

// Constructor of the object in a0: vtable 0x08CBF680, a new 0x4244-byte block at +4 and the static instance 0x08D752D8 at +8,
// which is set up on first use (guard byte at 0x08D752D0).
GT_FUNCTION(0x0886A658u, func_0886A658, Void, (Game &game, Ptr<Object_08869C6C> object)) {
    GT_FRAME(0x10u);
    object->method_table = methods_08CBF680;
    const Ptr<Object_0886A5C8> block = static_cast<u32>(operator_new(game, 0x4244u));
    Class_08CBF6C0_construct_2(game, block);
    object->f4 = block;
    const s32 initialised = g_08D752D0;
    if (initialised == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D752D0)) != 0u) {
            g_08D752D8 = methods_08CBF690;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D752D0));
        }
    }
    object->f8 = &g_08D752D8;
}

// a0 = this, a1 = index, a2 = value: stores the value in the array at +0x10 and forwards (index, value) to the virtual +0x14
// of each of the eight children at +0x24.
GT_FUNCTION(0x0886A8B8u, set_value_and_notify_children, Word, (Game &game, Ptr<Object_0886A8B8> self, u32 index, u32 value)) {
    GT_FRAME(0x20u);
    Ptr<Object_0886A8B8_result> result = address_of(self->results[index]);
    self->f10[index] = value;
    for (u32 i = 0u; i < 8u; ++i) {
        const Ptr<Object_0886A8B8_result> child = self->children[i];
        result = child;
        if (child != 0u) {
            const Ptr<Object_0886A8B8_methods> methods = child->f0;
            low_word_before(game, methods);
            result = call_address(game, methods->f14, {child, index, value}).v0;
        }
    }
    return result;
}

// a0 = this, a1 = index: removes child `index` (below 8) at +0x24: its virtual +0x14 with (0..2, 0), then 0x0887E1C8, then null.
GT_FUNCTION(0x0886AA0Cu, remove_child, Void, (Game &game, Ptr<Object_0886AA0C> self, u32 index)) {
    GT_FRAME(0x20u);
    if (index >= 8u) {
        return;
    }
    const u32 child = self->children[index];
    if (child != 0u) {
        for (u32 channel = 0u; channel < 3u; ++channel) {
            const u32 object = self->children[index];
            call_virtual(game, object, 0x14u, {object, channel, 0u});
        }
        func_0887E1C8(game, self->children[index], 0u);
    }
    self->children[index] = 0u;
}

// a0 = this, flag_word = flag byte: passes the three parts of the member at +0x1C to this's virtual +8, refreshes +4 and +0x64 from
// that member and stores the flag at +0x20.
GT_FUNCTION(0x0886ADECu, apply_member_parts, Void, (Game &game, Ptr<Object_0886ADEC> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    for (u32 i = 0u; i < 3u; ++i) {
        const Ptr<Object_0886ADEC_methods> methods = self->method_table;
        const Ptr<Object_0886AF70> member = self->member;
        const u32 method = methods->method;
        const u32 part = func_0886AF70(game, member, i);
        call_address(game, method, {self, i, part});
    }
    func_0886BD48(game, self->member, address_of(self->f4));
    const Ptr<Object_0887D33C> object = func_0886B438(game, self->member);
    forward_to_child(game, object, self + 0x64u);
    self->f20 = flag;
}

} // namespace gt::game
