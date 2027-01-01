// Structured rewrites of functions from 08B42850 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fills the next record of a stack builder with `bounds` (+8/+0xC), the object's 64-bit value (virtual +0x8C) and their difference, then applies it
// through 0x08B42618. `size` must be 0x10; `selector` and the two wanted words go to the slot query.
GT_FUNCTION(0x08B42850u, send_timing_reply, Void, (Game &game, Ptr<Object_08B08450> object, u32 selector, u32, Ptr<Object_08B42850_3> bounds, u32 size, u32, u32 wanted_first, u32 wanted_second)) {
    GT_FRAME(0x550u);
    if (size != 0x10u) {
        return;
    }
    const Ptr<Object_08B42618_1> slot = find_element_by_word_pair(game, address_of(object->slot_map), selector, wanted_first, wanted_second);
    if (slot == 0u) return;

    const GuestResult clock = call_virtual(game, object, 0x8Cu, {object, 0u});
    const u32 now_low = clock.v0;
    const u32 now_high = clock.v1;
    GT_LOCAL(Object_08B47B28, builder, 0u);
    func_08B47AB8(game, pointer_cast<u8>(&builder));
    builder.message_type = 0x2712u;
    func_08B47AD4(game, &builder.answer, 0x20u);
    const Ptr<Object_08B42850_record> record = func_08B47B40(game, &builder, 0u);

    record->f8 = 0u;
    record->fC = 0u;
    record->f10 = 0u;
    record->f14 = 0u;
    put(game, record + 0x18u, 0u);
    record->f1C = 0u;
    record->f0 = 0u;
    record->f4 = 0u;
    const u32 start_low = bounds->start_low;
    const u32 start_high = bounds->start_high;
    record->f10 = now_low;
    record->f14 = now_high;
    record->f8 = start_low;
    record->fC = start_high;
    // 64-bit now - bounds, read again after the stores.
    const u32 base_low = bounds->start_low;
    const u32 base_high = bounds->start_high;
    const u32 difference_low = now_low - base_low;
    const u32 borrow = now_low < difference_low ? 1u : 0u;
    const u32 difference_high = now_high - base_high - borrow;
    put(game, record + 0x18u, difference_low);
    record->f1C = difference_high;
    apply_value_descriptor_to_device(game, object, slot, pointer_cast<Object_08B42618_2>(&builder), 1u);
    func_08B47ACC(game);
}

// Sends message 0x4E28 to the object with an 8-byte record: the inverted answer of virtual +0xA0 and the halfword a1.
GT_FUNCTION(0x08B42D10u, send_halfword_command, Void, (Game &game, Ptr<Object_08B08450> object, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0u), 0u);
    put16(game, frame.at(8u), value);
    put(game, frame.at(4u), 0u);
    const u32 answer = call_virtual(game, object, 0xA0u, {object}).v0;
    put8(game, frame.at(0u), answer ^ 1u);
    put(game, frame.at(4u), 0xFFFFFFFFu);
    send_command_to_entries(game, object, 0x4E28u, frame.at(0u), 0xCu, 1u, 1u, 0u, 0u);
}

// For a record of size 0xC: when entry +8 (< 0x20, with +0xA >= 0) is the one the object holds at +0x948 and matches the current selection,
// runs 0x08B40B48 and then 0x08B43370(object, entry, value). `selector` and the two wanted words go to the selection query.
GT_FUNCTION(0x08B4341Cu, handle_entry_release_message, Void, (Game &game, Ptr<Object_08B08450> object, u32 selector, u32, Ptr<Object_08B4341C_3> record, u32 size, u32, u32 wanted_first, u32 wanted_second)) {
    u32 entry = 0u;
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        if (size != 0xCu) {
            return;
        }
        if (record->index >= 0x20u) {
            return;
        }
        const s32 requested = record->requested;
        if (requested < 0) {
            return;
        }
        const Ptr<Object_08B42618_1> selection = find_element_by_word_pair(game, address_of(object->slot_map), selector, wanted_first, wanted_second);
        if (selection == 0u) return;
        const u32 index = record->index;
        const u32 selected = selection->id;
        if (selected != static_cast<u32>(object->table_entries[index])) return;
        set_table_entry(game, object, static_cast<u32>(static_cast<s16>(index)), 0u);
        value = static_cast<u32>(record->requested);
        entry = static_cast<u32>(s16(record->index));
    }
    send_indexed_value_command(game, object, entry, value);
}

// Sends message 0x4E2A to the object with a record: the inverted answer of virtual +0xA0 and the two halfword ids a1, a2.
GT_FUNCTION(0x08B43554u, send_id_pair_command, Void, (Game &game, Ptr<Object_08B08450> object, u32 first, u32 second)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    const u32 answer = call_virtual(game, object, 0xA0u, {object}).v0;
    put8(game, frame.at(0u), answer ^ 1u);
    put16(game, frame.at(8u), first);
    put16(game, frame.at(0xAu), second);
    put(game, frame.at(4u), 0xFFFFFFFFu);
    send_command_to_entries(game, object, 0x4E2Au, frame.at(0u), 0xCu, 1u, 1u, 0u, 0u);
}

// Update step of the object: refreshes +0x940 from its +0x8DC block, handles the case with no current selection, and when virtual +0xA4
// and 0x08B40DD8 both answer, continues in 0x08B439A4 (flag +0x936) or in virtual +0x40.
GT_FUNCTION(0x08B43A38u, update_state, Void, (Game &game, Ptr<Object_08B08450> object)) {
    u32 flag = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B3EBF4> block = address_of(object->slot_map);
        const u32 current = func_08B3EBF4(game, block);
        const Ptr<Object_088EAB7C_vtable> table = object->method_table;
        object->current_value = current;
        bool missing = true;
        if (call_pointer(game, table->fA4, {object}).v0 != 0u) {
            const Ptr<Object_08B46270> source = object->owner;
            const GuestResult both = call_virtual(game, source, 0x3Cu, {source});
            const u32 low = both.v0;
            const u32 high = both.v1;
            // a1 is not set here: it is what the virtual left.
            missing = find_element_by_word_pair(game, block, 0u, low, high) == 0u;
        }
        if (missing && object->flags[0u] == 0u && signed_of(object->request_id) >= 0) {
            poll_pending_request(game, object);
        }
        const u32 step = advance_record_states(game, object);
        if (call_virtual(game, object, 0xA4u, {object}).v0 == 0u) return;
        if (step == 0u) return;
        flag = object->slot_kind;
    }
    if (flag != 0u) {
        refresh_handles_if_top_ranked(game, object);
    } else {
        const Ptr<Object_088EAB7C_vtable> table = object->method_table;
        call_address(game, table->update_state, {object});
    }
}

// Selects entry value (< 0x20) of the object: 0 when it is the current id or already in use, else applies it (virtual +0xA0 true: 0x08B40B48
// and 0x08B43370, answer 1) or reports it through 0x08B429D0.
GT_FUNCTION(0x08B44420u, Class_08CDA9A0_claim_table_entry, Word, (Game &game, Ptr<Object_08B08450> object, u32 value)) {
    const s32 index = static_cast<s16>(value);
    GT_FRAME(0x30u);
    const Ptr<s16> slot = address_of(object->table_entries[index]);
    if (index >= 0x20) {
        return 0u;
    }
    const Ptr<Object_088EAB7C_vtable> table = object->method_table;
    const s32 held = *slot;
    if (static_cast<u32>(held) == call_pointer(game, table->ownership_check, {object}).v0) {
        return 0u;
    }
    if (call_virtual(game, object, 0xA0u, {object}).v0 != 0u) {
        if (*slot != 0) {
            return 0u;
        }
        const u32 current = call_virtual(game, object, 0x90u, {object}).v0;
        set_table_entry(game, object, static_cast<u32>(index), static_cast<u32>(static_cast<s16>(current)));
        send_indexed_value_command(game, object, static_cast<u32>(index), static_cast<u32>(*slot));
        return 1u;
    }
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0u), 0u);
    put16(game, frame.at(8u), static_cast<u32>(index));
    put(game, frame.at(4u), 0u);
    const u32 current = call_virtual(game, object, 0x90u, {object}).v0;
    put16(game, frame.at(0xAu), current);
    return send_to_flagged_record(game, object, 9u, frame.at(0u), 0xCu, 1u);
}

// Adds a request (a3, size t0 = 0x58) to the manager: takes a pool record, fills it, drops it when its id is already listed, else sets its
// state (+0x28) from the clock and the listed entry, registers it and notifies the manager.
GT_FUNCTION(0x08B44C10u, handle_add_request, Void, (Game &game, Ptr<Object_08B08450> manager, u32, u32, Ptr<Object_08B44C10_3> request, u32 request_size)) {
    GT_FRAME(0x80u);
    GT_LOCAL(Object_08B40A74_3, local_0, 0u);
    if (request_size != 0x58u) {
        return;
    }
    const Ptr<Object_08B2C2E0> pool = address_of(manager->allocator);
    const Ptr<Object_08B3E788> record = allocate_aligned_block_3(game, pool, 0x50u, 0x10u);
    if (record != 0u) reset_both_records(game, record);
    copy_record_fields(game, record, address_of(request->f8));
    const u32 id = record->id;
    const Ptr<Object_08B3EBF4> table = address_of(manager->slot_map);
    record->fC = 0xFFFFFFFFu;
    put(game, record + 0x28u, 0u);
    record->f8 = 0xFFFFFFFFu;
    if (func_08B3EE8C(game, table, id) != 0u) {
        free_block_3(game, pool, record);
        return;
    }

    bool search = false;
    if (record->f4 == 0u) {
        const Ptr<Object_08B46270> source = manager->owner;
        const u32 want_low = record->stamp_low;
        const Ptr<Object_08B400F0_table> source_table = source->method_table;
        const u32 method = source_table->add_request_handler;
        const u32 want_high = record->stamp_high;
        const GuestResult both = call_pointer(game, method, {source});
        const u32 now_low = both.v0;
        if (now_low != want_low || both.v1 != want_high) search = manager->search_flag == 0u;
    }
    if (!search) {
        put(game, record + 0x28u, 4u);
    } else {
        const Ptr<Object_08B46270> source = manager->owner;
        const GuestResult both_2 = call_virtual(game, source, 0x3Cu, {source});
        const u32 low = both_2.v0;
        const u32 high = both_2.v1;
        // a1 is not set here: it is what the virtual left.
        const Ptr<Object_08B42618_1> found = find_element_by_word_pair(game, table, id, low, high);
        bool newer = false;
        if (found != 0u) {
            const u32 found_high = found->high_part;
            const u32 record_high = record->version_high;
            if (record_high >= found_high) {
                newer = found_high != record_high || record->version_low >= found->low_part;
            }
        }
        if (!newer) {
            put(game, record + 0x28u, 1u);
        } else {
            // Clears 0x58 bytes and copies the listed entry at +8 of them.
            GT_LOCAL(Object_08B3E788, copy, 8u);
            reset_both_records(game, &copy);
            gt_libc_memset(game, &local_0.f0, 0u, 0x58u);
            copy_record_fields(game, &copy, pointer_cast<Object_08B3E7FC_1>(found));
            send_tagged_to_flagged_record(game, manager, record->id, 8u, &local_0, 0x58u, 1u);
        }
    }

    const Ptr<Object_08B46270> source = manager->owner;
    const u32 issued = call_virtual(game, source, 0x84u, {source, 0u, record + 0x12u, 0u}).v0;
    record->f8 = issued;
    insert_item(game, table, address_of(record->id));
    const Ptr<Object_08B46270> clock = manager->owner;
    const u32 mark_low = record->stamp_low;
    const Ptr<Object_08B400F0_table> clock_table = clock->method_table;
    const u32 method = clock_table->add_request_handler;
    const u32 mark_high = record->stamp_high;
    const GuestResult both_3 = call_pointer(game, method, {clock});
    const u32 now_low = both_3.v0;
    if (now_low == mark_low && both_3.v1 == mark_high) {
        manager->record_id = record->id;
        record->f8 = 0xFFFFFFFFu;
    }
    const bool flagged = record->f4 != 0u;
    if (flagged) {
        manager->flags[1u] = 1u;
        send_throttled_timestamp(game, manager, 1u);
    }
    update_cached_byte(game, manager);
}

// Marks the entry of id a1 for the request a3 (size t0 = 0x58) as state 2 if its state (+0x28) is below 2, adding the request first
// (0x08B44C10) when there is no entry.
GT_FUNCTION(0x08B44E64u, raise_entry_state_to_two, Void,
            (Game &game, Ptr<Object_08B08450> manager, u32 id, u32 extra, Ptr<Object_08B44C10_3> request, u32 request_size, u32, u32 stack_low, u32 stack_high)) {
    GT_FRAME(0x20u);
    if (request_size != 0x58u) {
        return;
    }
    const Ptr<Object_08B3EBF4> table = address_of(manager->slot_map);
    Ptr<Object_08B42618_1> entry = find_element_by_word_pair(game, table, id, request->f8.f38, request->f8.f3C);
    if (entry == 0u) {
        handle_add_request(game, manager, id, extra, request, 0x58u);
        // a1 is not set here: it is what the call left.
        entry = find_element_by_word_pair(game, table, id, request->f8.f38, request->f8.f3C);
        if (entry == 0u) return;
    }
    if (entry->f28 < 2u) {
        entry->f28 = 2u;
    }
}

// Constructor of the manager: base constructor, vtable 0x08CDA9A0, clears its fields, builds its sub-objects, clears two globals and ends
// in 0x08B3FF98.
GT_FUNCTION(0x08B451A0u, Class_08CDA9A0_construct_2, Void, (Game &game, Ptr<Object_08B08450> self)) {
    {
        GT_FRAME(0x20u);
        Class_08CD79F8_construct_2(game, pointer_cast<Object_08B08420>(self));
        self->method_table = pointer_cast<Object_088EAB7C_vtable>(methods_08CDA9A0);
        self->request_id = 0xFFFFFFFFu;
        self->busy_flag = 0u;
        self->owner = 0u;
        self->fB4 = 0u;
        for (u32 offset = 0xB6u; offset <= 0xBAu; ++offset) put8(game, self + offset, 0u);
        self->fBC = 0u;
        self->pass_count = 0u;
        self->held_members = 0u;
        init_manager_member(game, address_of(self->allocator));
        LightMutex_create(game, address_of(self->mutex));
        reset_all_slots_2(game, self + 0x154u);
        gt_libc_memset(game, self + 0x454u, 0u, 0x200u);
        gt_libc_memset(game, self + 0x654u, 0u, 0x200u);
        gt_libc_memset(game, address_of(self->table.used_flags[0u]), 0u, 0x80u);
        self->table.slot_count = 0x80u;
        self->table.used_count = 0u;
        reset_record_and_slot_map_2(game, address_of(self->slot_map), self + 0xCCu);
        self->timestamps[0u] = 0u;
        self->timestamps[1u] = 0u;
        self->record_id = 0xFFFFFFFFu;
        for (u32 offset = 0x918u; offset <= 0x930u; offset += 4u) put(game, self + offset, 0u);
        self->group_limit = 0u;
        self->slot_kind = 0u;
        self->scale = 0u;
        self->current_value = 0u;
        self->search_flag = 0u;
        self->f988 = 0u;
        self->f98C = 0u;
        reset_record_2(game, address_of(self->list_entry));
        g_global_thread_object = 0u;
        g_global_thread_buffer = 0u;
    }
      // the `lui` of the two globals
    reset_state_record(game, self);
}

// Offers `value` to the eight 0x16-byte entries at +0x489C through 0x08B3F964; 1 as soon as one takes it, else 0.
GT_FUNCTION(0x08B463D4u, has_matching_entry, Word, (Game &game, Ptr<Object_08B46270> object, Ptr<Object_08B3F7CC> value)) {
    GT_FRAME(0x20u);
    Ptr<Object_08B3F7CC> entry = object + 0x489Cu;
    for (u32 i = 0u; i < 8u; ++i, ++entry) {
        if (has_matching_key(game, entry, pointer_cast<Object_08B3F964_1>(value)) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

// Returns byte +0x32 of the listed item (+0x30) whose key is a1, or 0; the list is read between virtuals +0x14 and +0x18 (lock, unlock).
GT_FUNCTION(0x08B464E0u, get_item_byte_by_key, Word, (Game &game, Ptr<Object_08B46270> self, u32 key)) {
    GT_FRAME(0x10u);
    call_virtual(game, self, 0x14u, {self});
    u32 result = 0u;
    for (Ptr<Object_08B464E0_node> node = pointer_cast<Object_08B464E0_node>(self->record_map.head); node != 0u; node = node->next) {
        const Ptr<Object_08B464E0_item> item = node->item;
        if (key == item->key) {
            result = u8_at(game, item + 0x32u);
            break;
        }
    }
    call_virtual(game, self, 0x18u, {self});
    return result;
}

} // namespace gt::game
