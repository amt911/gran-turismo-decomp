// Structured rewrites of functions from 08AC7A98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reads the word at self + offset under the lock at self + 0x60 and gives it back.
static u32 read_locked_word_107(Game &game, u32 self, u32 offset) {
    const u32 lock = self + 0x60u;
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, lock);
    const u32 value = word(game, self + offset);
    RecursiveLock_release(game, lock);
    return value;
}

// Event handler (a0 = id, a1 = value), acting on value 0xFFFF only: id 1 registers four handlers and ends in
// 0x08AD454C; id 0 ends in 0x08B28DC4.
GT_FUNCTION(0x08AC899Cu, initialize_or_destroy_statics, Void, (Game &game, u32 id, u32 value)) {
    if (id == 1u) {
        if (value != 0xFFFFu) return;
        {
            GT_FRAME(0x10u);
            LightMutex_create(game, &g_video_sound_lock);
            init_module_entry(game, &g_module_entry_300, 2u, 0x300u);
            init_module_entry(game, &g_module_entry_301, 2u, 0x301u);
            init_module_entry(game, &g_module_entry_302, 2u, 0x302u);
        }
        reset_static_event_handler_state(game, pointer_cast<Object_08AD454C>(&g_audio_output_settings));
    } else if (id != 0u) {
    } else {
        if (value == 0xFFFFu) LightMutex_delete_mutex(game, &g_video_sound_lock);
    }
}

// For each of `count` (a3) entries of the pointer list a2: when 0x08ADC4E0 finds the entry in the source a1, adds it to
// the destination a0 as item base (t1) + i, with flags built from the three words found and the top byte t0.
GT_FUNCTION(0x08AC963Cu, add_found_entries_as_slots, Void, (Game &game, Ptr<Object_08AC9240> destination, u32 source, Ptr<u32> list, u32 count, u32 top_byte, u32 base)) {
    const u32 top = top_byte << 24;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (signed_of(count) <= 0) return;
    for (u32 i = 0u; i != count; ++i) {
        const Ptr<u8> entry = list[i];
        if (lookup_sorted_table_entry(game, source, entry, &local_0, address_of(local_4), frame.at(0x8u)) == 0u) continue;
        const u32 kind = local_0;
        const u32 shifted = local_4 << 8;
        const u32 extra = word(game, frame.at(0x8u));
        const u32 mode = kind == 0u ? 0x00020000u : kind == 2u ? 0x00010000u : 0u;
        set_named_slot_value(game, destination, entry, base + i, top | mode | shifted | extra);
    }
}

// Finds the record of the 64-bit key at a1 (sign extended), or creates and loads it, and links it to the owner a0.
// Gives record + 0x28, or 0 when loading fails.
GT_FUNCTION(0x08AC9B54u, Class_08CD6890_find_or_load_bank_by_key, Word, (Game &game, Ptr<Object_08AC9294> self, Ptr<Object_08AC9B54_1> key)) {
    GT_FRAME(0x830u);
    const Ptr<Object_08ADB33C> low = key->f0;
    const Ptr<Object_08AC99A4_result> existing = find_node_by_key_pair(game, low, static_cast<u32>(signed_of(low) >> 31));
    if (existing != 0u) {
        return existing + 0x28u;
    }
    const Ptr<Object_08ADB33C> new_low = key->f0;
    const Ptr<Object_08AC9240> record = add_record_if_absent(game, new_low, static_cast<u32>(signed_of(new_low) >> 31));
    const Ptr<Object_08AD5358> block = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CD6E90_construct_2(game, block);
    if (set_borrowed_buffer(game, block, key) == 0u) {
        if (block != 0u) call_virtual(game, block, 4u, {block});
        remove_and_delete(game, record);
        return 0u;
    }
    reregister_sgxd_bank(game, block);
    const u32 payload = block->bank_handle;
    GT_LOCAL(u32, local, 4u);
    const u32 entry = collect_type_fourteen_entries(game, payload, &local);
    set_capacity(game, record, entry);
    put(game, frame.at(0x0u), block);
    const Ptr<Object_08C3D0C8> list = address_of(record->record_list);
    const Ptr<Object_08C3D0A4_1> end = list->end;
    if (end == list->capacity) {
        insert_single_word_into_vector(game, list, end, frame.at(0x0u));
    } else if (end == 0u) {
        list->end = 4u;
    } else {
        put(game, end, block);
        list->end = list->end + 4u;
    }
    add_found_entries_as_slots(game, record, payload, &local, entry, 0u, 0u);
    if (record == 0u) {
        return 0u;
    }
    record->f28 = self;
    record->f2C = record;
    return record + 0x28u;
}

// Looks up the key a1 in the object a0 and reads its items into the list a2 (+0 buffer, +4 capacity, +8 output).
// Gives a negative error: 0x80001000 for bad arguments, 0x80001003 when the list is too small.
GT_FUNCTION(0x08ACAEB0u, load_file_into_buffer, Word, (Game &game, u32 self, Ptr<Object_08ACA674_1> key, Ptr<Object_08A1B3B8_1> list)) {
    GT_FRAME(0xB0u);
    if (key == 0u || func_08ACA4BC(game, address_of(key->f0)) == 0u || list == 0u || list->f4 == 0u) {
        return 0x80001000u;
    }
    GT_LOCAL(Object_08ACADA8_2, handle_slot, 0u);
    GT_LOCAL(u32, count_slot, 4u);
    const u32 found = frame.at(0x8u);
    u32 answer = format_name_and_count(game, self, key, found, 0x81u);
    if (signed_of(answer) >= 0) {
        answer = open_drm_file(game, self, found, &handle_slot);
        if (signed_of(answer) >= 0) {
            const u32 handle = handle_slot.handle;
            count_slot = 0u;
            answer = get_file_size(game, self, handle, &count_slot);
            if (signed_of(answer) >= 0) {
                const u32 count = count_slot;
                if (list->f4 < count) {
                    answer = 0x80001003u;
                } else {
                    answer = read_in_chunks(game, self, handle_slot.handle, list->buffer, count, address_of(list->f8));
                }
            }
        }
        const u32 handle = handle_slot.handle;
        if (signed_of(handle) >= 0) platform::close(game, handle);
    }
    return answer;
}

// Gives the word at +0x90 of the object a0, read under its lock at +0x60.
GT_FUNCTION(0x08ACB30Cu, get_word_locked, Word, (Game &game, Ptr<Object_08ACB30C> self)) {
    return read_locked_word_107(game, self, 0x90u);
}

// Under the lock at +0xA8 of the object a0: waits while its byte +0xA4 is set, then runs its virtual method at +0x20.
GT_FUNCTION(0x08ACBC10u, run_when_not_busy, Word, (Game &game, Ptr<Object_08ACB788> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, lock);
        while (self->is_busy != 0u) wait_releasing_lock(game, lock);
        call_virtual(game, self, 0x20u, {self});
    }
    return static_cast<u32>(RecursiveLock_release(game, lock));
}

// When the mode at 0x08D69170 allows it and the 0x44-byte request of a0 builds, adds the 8 bytes at a1 and the value a2
// to it and submits it; gives 0 otherwise.
GT_FUNCTION(0x08ACBD20u, request_join_adhoc, Word, (Game &game, Ptr<Object_08ACB910> self, Ptr<u8> data, u32 extra)) {
    GT_FRAME(0x70u);
    const u32 copy = frame.at(0x0u);
    GT_LOCAL(Object_08ACB788_1, request, 0xCu);
    if (func_08B31990(game) == 0u && Class_08CDA730_switch_network_mode(game, &g_network_manager, 2u) == 0u) {
        return 0u;
    }
    if (initialize_record_from_global_table(game, self, pointer_cast<Object_08ACB910_1>(&request)) == 0u) {
        return 0u;
    }
    request.requests[3].f0 = 5u;
    put(game, frame.at(0x8u), 0u);
    put(game, copy, 0u);
    put(game, frame.at(0x4u), 0u);
    if (data != 0u) libc_strncpy(game, copy, data, 8u);
    put(game, frame.at(0x8u), extra);
    request.requests[3].f4 = copy;
    return start_with_record_if_idle(game, self, &request);
}

// Gives the word at +0x90 of the object a0, read under its lock at +0x60.
GT_FUNCTION(0x08ACC458u, get_first_locked_word, Word, (Game &game, Ptr<Object_08ACB30C> self)) {
    return read_locked_word_107(game, self, 0x90u);
}

// Under the lock at +0x60 of the object a0, sets up its request block at +0x98 (mode a1, values a2 and a3, and for mode 1
// the 0x200 bytes at t0) and starts it through the virtual method at +0x1C.
GT_FUNCTION(0x08ACC704u, start_message_dialog, Void, (Game &game, Ptr<Object_08ACB30C> self, u32 mode, u32 third, u32 fourth, Ptr<u8> source)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    const Ptr<Object_08ACC704_block> block = self + 0x98u;
    {
        GT_FRAME(0x30u);
        RecursiveLock_acquire(game, lock);
        run_while_flagged_and_take(game, self);
        self->lock.node.f8.count = 0xFFFFFFFFu;
        self->lock.node.f4 = 0u;
        // A 13-way jump table in the original: 0, 1, 1, 2, ... 0xB.
        const u32 setting = g_language_setting->language_index;
        u32 selected = 0u;
        if (setting < 0xDu) selected = setting < 2u ? setting : setting - 1u;
        block->f4 = selected;
        func_08B2ED74(game, 9u, block + 0x8u);
        block->f0 = 0x2C4u;
        block->priority_5_1 = get_ranged_priority(game, 5u, 1u);
        block->priority_1_2 = get_ranged_priority(game, 1u, 2u);
        block->priority_1_1 = get_ranged_priority(game, 1u, 1u);
        block->priority_6_0 = get_ranged_priority(game, 6u, 0u);
        block->f23C = third;
        block->f38 = fourth;
        block->f34 = mode;
        if (mode == 1u) {
            libc_strncpy(game, address_of(block->message_text), source, 0x200u);
            block->f23B = 0u;
        }
        block->f284 = 0u;
        block->f240 = 0u;
        block->f244 = 0u;
        call_virtual(game, self, 0x1Cu, {self});
        put8(game, self + 0x8Cu, 1u);
    }
    RecursiveLock_release(game, lock);
}

// Gives the word at +0x94 of the object a0, read under its lock at +0x60.
GT_FUNCTION(0x08ACC8F0u, get_second_locked_word, Word, (Game &game, Ptr<Object_08ACB30C> self)) {
    return read_locked_word_107(game, self, 0x94u);
}

// Picks an entry in row a1 (236 bytes each) of the object a0: the first whose +0xC is not below a2 (only when a3 is 0),
// else the last one; ages the use counters at +0x10 on the way and calls 0x08B24A60 with the first used index.
GT_FUNCTION(0x08ACCFF8u, pick_row_entry, Word, (Game &game, Ptr<Object_08ACCB50> self, u32 row_index, u32 limit, u32 flag)) {
    const u32 row = self + 236u * row_index;
    GT_FRAME(0x20u);
    if (u8_at(game, row + 0x41Du) == 0u) {
        return 0u;
    }
    const Ptr<Object_08ACD404_1> lock = row + 0x334u;
    const Ptr<Object_08B242AC> list = lock->list;
    RecursiveLock_acquire(game, lock);
    const u32 count = list->count;
    Ptr<Object_08ACCFF8_result> found = 0u;
    if (count != 0u) {
        for (u32 i = 0u; i != count; ++i) {
            const Ptr<Object_08ACCFF8_result> entry = get_item_address(game, list, i);
            if (flag == 0u && entry->fC >= limit) {
                found = entry;
                entry->f10 = 1u;
                break;
            }
            const u32 uses = entry->f10;
            if (uses != 0u) {
                const u32 aged = uses + 1u;
                entry->f10 = aged;
                if (signed_of(aged) >= 4) entry->f10 = 0u;
            }
        }
        if (found == 0u) {
            found = get_item_address(game, list, count - 1u);
            found->f10 = 1u;
        }
        u32 first_used = 0u;
        do {
            const Ptr<Object_08ACCFF8_entry> entry = get_item_address(game, list, first_used);
            if (entry->f10 != 0u) break;
            ++first_used;
        } while (first_used < count);
        if (first_used != 0u) {
            advance_read_position(game, list, first_used);
            pulse_first_waiter(game, lock);
        }
    }
    RecursiveLock_release(game, lock);
    return found;
}

} // namespace gt::game
