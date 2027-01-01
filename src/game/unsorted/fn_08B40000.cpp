// Functions from 08B40000 on, in address order.
#include "gt/globals/08D69.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B40140u, func_08B40140, Void, (Game &game, Ptr<Object_08B08450> self, u32 value)) {
    self->f98C = value;
}

// Allocates a 0x4000-byte buffer, then creates and starts the object that uses it.
GT_FUNCTION(0x08B40158u, create_and_start_thread_3, Word, (Game &game, u32 argument_value)) {
    GT_FRAME(0x20u);
    const u32 buffer = allocate_aligned_with_retry(game, 0x10u, 0x4000u);
    g_global_thread_buffer = buffer;
    put(game, frame.at(0x0u), buffer);
    put(game, frame.at(0x8u), 0x08B40860u);
    put(game, frame.at(0xCu), argument_value);
    put(game, frame.at(0x4u), 0x4000u);
    const u32 first = get_ranged_priority(game, 0x5u, 0x1u);
    const u32 second = func_08B2E134(game, first);
    const Ptr<Object_08B1BA0C> object = create_thread_record(game, frame.at(0x8u), frame.at(0x0u), second);
    g_global_thread_object = object;
    return func_08B2E214(game, address_of(object->thread));
}

// Clears the state word at 0x08D6CE00-based global (0x0900 bank: -0x3000 / -0x3004 slots) and releases each non-null
// object through destroy_and_delete_global_thread and gt_libc_free.
GT_FUNCTION(0x08B401DCu, release_global_objects_2, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 first = g_global_thread_object;
    g_global_thread_object = 0u;
    if (first != 0u) destroy_and_delete_global_thread(game, first);
    const u32 second = g_global_thread_buffer;
    if (second != 0u) {
        gt_libc_free(game, second);
        g_global_thread_buffer = 0u;
    }
}

GT_FUNCTION(0x08B40230u, func_08B40230, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B402D4u, func_08B402D4, Word, (Game &game, Ptr<Object_08B08450> self)) {
    return gt_libc_page_heap_heap_lock(game, self + 0x12Cu);
}

GT_FUNCTION(0x08B402DCu, func_08B402DC, Word, (Game &game, Ptr<Object_08B08450> self)) {
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0x12Cu));
}

GT_FUNCTION(0x08B404A8u, func_08B404A8, Word, (Game &game, Ptr<Object_08B08450> self)) {
    return self->current_value;
}

GT_FUNCTION(0x08B404B0u, func_08B404B0, Word, (Game &game, Ptr<Object_08B08450> self)) {
    return self->flags[0u];
}

GT_FUNCTION(0x08B404B8u, func_08B404B8, Word, (Game &game, Ptr<Object_08B08450> self)) {
    return self->fBC;
}

GT_FUNCTION(0x08B404C0u, func_08B404C0, Word, (Game &)) {
    return 0u;
}

// Releases the member at +0xCC when its +4 word is set, then clears +0xC8 when that is set; answers the old +0xC8.
GT_FUNCTION(0x08B404C8u, release_held_members_3, Void, (Game &game, Ptr<Object_08B08450> self)) {
    {
        GT_FRAME(0x10u);
        if (self->allocator.first_free_block != 0u) clear_released_member_fields(game, address_of(self->allocator));
        const u32 value = self->held_members;
        if (value != 0u) self->held_members = 0u;
    }
}

GT_FUNCTION(0x08B4050Cu, func_08B4050C, Void, (Game &)) {
}

// --- 0x08B40514: reload a 0x230-byte parameter block into this ------------------------------------------------------------
// a0 = this, a1 = the block. The virtual at +0x9C of *this gates the whole thing; then, when the byte at block + 4 is set, the
// virtual at +0x54 of the object at this + 0xB0 is asked for (0x4E9B, 0, 1) and a negative answer aborts. The 0x348 bytes at
// this + 0x990 are cleared, the words at block + 5 (0x20 bytes) go to this + 0x998 and the 0x200 bytes at block + 0x25 to
// this + 0x9B8; the halfword at block + 0x22C becomes this + 0xBCE and 1 this + 0xBD0. Then this + 0x12C is locked, 0x08B402E4
// runs on (this, this + 0xBB8, -1, 1, 0), unlocked again, and the bytes at this + 0xB6, +0xB7, +0xBA become 1 with this + 0x93C = 0.
GT_FUNCTION(0x08B40514u, Class_08CDA9A0_reload_parameter_block, Word, (Game &game, Ptr<Object_08B08450> self, Ptr<Object_08B40514_1> block)) {
    GT_FRAME(0x10u);
    if (call_pointer(game, self->method_table->f9C, {self}).v0 == 0u) {
        return 0u;
    }
    self->search_flag = block->search_flag;
    const bool reload = block->reload_flag != 0u;
    if (reload) {
        const Ptr<Object_08B46270> owner = self->owner;
        if (static_cast<s32>(call_pointer(game, owner->method_table->f54, {owner, 0x4E9Bu, 0u, 1u}).v0) < 0) {
            return 0u;
        }
        gt_libc_memset(game, address_of(self->f990), 0u, 0x348u);
        libc_strncpy(game, address_of(self->string_buffer), address_of(block->string), 0x20u);
        u32 source_address = block + 0x25u;
        for (Ptr<Object_08B40514_destination_address> destination_address = address_of(self->destination_buffer); source_address != block + 0x225u;
             source_address += 0x10u, ++destination_address) {
            // the source is at an odd offset of the block: the original copies it with lwl / lwr
            destination_address->f0 = unaligned_word(game, source_address);
            destination_address->f4 = unaligned_word(game, source_address + 4u);
            destination_address->f8 = unaligned_word(game, source_address + 8u);
            destination_address->fC = unaligned_word(game, source_address + 0xCu);
        }
        const u32 halfword = block->f22C;
        put16(game, self + 0xBD0u, 1u);
        put16(game, self + 0xBCEu, halfword);
    }
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->mutex);
    gt_libc_page_heap_heap_lock(game, lock);
    add_list_entry(game, self, address_of(self->list_entry), 0xFFFFFFFFu, 1u, 0u);
    gt_libc_page_heap_heap_unlock(game, lock);
    self->flags[4u] = 1u;
    self->flags[0u] = 1u;
    self->record_id = 0u;
    self->flags[1u] = 1u;
    return 1u;
}

// True when the s16 entry `index` (< 0x20) matches what virtual +0x90 reports.
GT_FUNCTION(0x08B4080Cu, is_entry_reported_value, Word, (Game &game, Ptr<Object_08B4080C> self, u32 value)) {
    const s32 index = static_cast<s16>(value);
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (index < 0x20) {
        const Ptr<Object_08B4080C_table> table = self->method_table;
        const s32 stored = static_cast<s16>(self->reported_values[index]);
        const u32 reported = call_pointer(game, table->report_callback, {self, 1u}).v0;
        result = static_cast<u32>(stored) == reported ? 1u : 0u;
    }
    return result;
}

GT_FUNCTION(0x08B40DD0u, func_08B40DD0, Void, (Game &)) {
}

// Looks up a record for an object and, if it matches the kind and is active, compares its stored
// reference against a clock and stores the midpoint of a pair of 64-bit timestamps.
GT_FUNCTION(0x08B413F0u, update_time_offset_2, Void, (Game &game, Ptr<Object_08B413F0> object, u32 first, u32, u32 block, u32 kind, u32, u32 argument_a, u32 argument_b)) {
    GT_FRAME(0x20u);
    if (kind != 0x20u) return;
    const Ptr<Object_08B42618_1> record = find_element_by_word_pair(game, address_of(object->element_list), first, argument_a, argument_b);
    if (record == 0u) return;
    if (record->f4 == 0u) return;
    const u32 handle = object->handle;
    const GuestResult current = call_virtual(game, handle, 0x1Cu, {handle});
    const u64 reference = pair(current.v0, current.v1);
    const auto pair_at = [&](u32 offset) {
        return pair(word(game, block + offset), word(game, block + offset + 4u));
    };
    const s64 difference = static_cast<s64>(pair_at(8u) - reference);
    const u64 magnitude = static_cast<u64>(difference < 0 ? -difference : difference);
    const u32 sign = difference < 0 ? 0xFFFFFFFFu : 0u;
    const u32 borrow = (static_cast<u32>(difference) ^ sign) < static_cast<u32>(magnitude) ? 1u : 0u;
    add_entry_and_sort(game, object->entry_list, borrow, static_cast<u32>(magnitude), static_cast<u32>(magnitude >> 32));
    const u64 limit = get_entry_at_percent(game, object->entry_list, 0x14);
    if (static_cast<s64>(limit) < static_cast<s64>(magnitude)) return;
    const s64 sum = static_cast<s64>(pair_at(0x18u) + (pair_at(0x10u) - reference));
    const u64 half = static_cast<u64>(sum / 2);
    object->time_offset_low = static_cast<u32>(half);
    object->time_offset_high = static_cast<u32>(half >> 32);
}

GT_FUNCTION(0x08B41560u, Class_08CDA9A0_find_value_by_key, Word, (Game &game, Ptr<Object_08B08450> owner, u32 key)) {
    // Finds the used slot with this key and returns the value behind its object.
    const Ptr<Object_08B41560_table> table = owner + 0x454;
    const u32 count = table->capacity;
    u32 result = 0;
    for (u32 index = 0; index != count; ++index) {
        if (u32(table->used_flags[index]) == 0) continue;
        if (table->keys[index] != key) continue;
        if (static_cast<s32>(index) >= 0) {
            const Ptr<Object_08B41560_object> object = table->entries[index];
            if (object != 0) {
                const Ptr<Object_08B41560_inner> inner = object->f0;
                if (inner != 0) result = inner->f4;
            }
        }
        break;
    }
    return result;
}

// Calls add_or_refresh_record with its two arguments swapped.
GT_FUNCTION(0x08B41AD0u, add_or_refresh_record_2, Word, (Game &game, Ptr<Object_08B41954_1> first, Ptr<Object_08B08450> second, u32 extra_1, u32 extra_2, u32 extra_3, u32 extra_4, u32 extra_5, u32 extra_6)) {
    GT_FRAME(0x10u);
    return add_or_refresh_record(game, second, first, extra_1, extra_2, extra_3, extra_4, extra_5, extra_6);
}

// 0x08B41FAC (a0 = object with a table at +0x8DC, a1 = a key): 0x08B3F3C8(+0x8DC) answers the first node; each node's word
// at +0 is a record whose field at +0x12 is tested with 0x08B3F9E0(record, key) and 0x08B3F980(record), and the walk
// continues through the node's word at +8. The first hit tail-calls 0x08B41F70(a0, the record's halfword at +0); an
// exhausted walk answers 0.
GT_FUNCTION(0x08B41FACu, remove_group_by_record_key, Void, (Game &game, Ptr<Object_08B08450> self, Ptr<Object_08838DA8_1> key)) {
    GT_FRAME(0x20u);
    Ptr<Object_08B41FAC_current> current = func_08B3F3C8(game, address_of(self->slot_map));
    if (current == 0u) {
        return;
    }
    Ptr<Object_08B41FAC_record> record = 0u;
    for (;;) {
        record = current->record;
        const Ptr<Object_08838DA8_1> field = record + 0x12u;
        if (is_sixteen_byte_key_equal(game, field, key) != 0u) break;
        if (is_four_byte_key_equal(game, pointer_cast<Object_08B3F7CC>(field), key) != 0u) break;
        current = current->next;
        if (current == 0u) {
            return;
        }
    }
    frame.close();
    remove_group_and_entry(game, self, record->f0);
}

// Class_08CDA9A0_shut_down_and_release (232 bytes): teardown of the object at a0: two sub-objects, the 0xB0 owner (two virtual
// calls, then a release), a pending slot at 0x930, then a tail call to gt_libc_page_heap_heap_unlock with a0 = self + 0x12C.
GT_FUNCTION(0x08B4211Cu, Class_08CDA9A0_shut_down_and_release, Word, (Game &game, Ptr<Object_08B08450> self)) {
    const Ptr<Object_08ACD7F4_1> part = address_of(self->mutex);
    {
        // The frame lives until the asm's `addiu $sp, $sp, 0x10` in the delay slot of the final `j`.
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, part);
        clear_all_entries(game, self + 0x154u);
        if (call_pointer(game, self->method_table->fA4, {self}).v0 != 0u) {
            call_pointer(game, self->method_table->update_state, {self});
        }
        const Ptr<Object_08B46270> owner = self->owner;
        if (owner != 0u) {
            call_pointer(game, owner->method_table->fC, {owner});
            const Ptr<Object_08B46270> owner2 = self->owner;
            call_pointer(game, owner2->method_table->f0, {owner2});
            const Ptr<Object_08B46270> owner3 = self->owner;
            free_block_3(game, address_of(self->allocator), owner3);
            self->owner = 0u;
        }
        remove_entry_by_id(game, self, 0xFFFFFFFFu);
        clear_slot_map(game, address_of(self->slot_map));
        const Ptr<Object_08B3E8B4> pending = self->throttle_state;
        if (pending != 0u) {
            free_block_3(game, address_of(self->allocator), pending);
            self->throttle_state = 0u;
        }
        release_held_members_3(game, self);
        reset_state_record(game, self);
    }
    // Tail jump: a0 = part, sp already restored, ra left as the caller's.
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, part));
}

// Starts the job of `object` from the 0x18-byte `setup` block, under the lock at +0x12C: builds the two records at +0x930 / +0xB0
// and asks the second one through its virtuals. Returns 1 and sets byte +0xAD when it starts; 0 on refusal or if already started.
GT_FUNCTION(0x08B4235Cu, Class_08CDA9A0_start_job, Word, (Game &game, Ptr<Object_08B08450> object, Ptr<Object_08B4235C_1> setup)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B3F7CC, local_0, 0u);
    if (object->busy_flag != 0u) return 0u;
    const Ptr<Object_08ACD7F4_1> lock = address_of(object->mutex);
    gt_libc_page_heap_heap_lock(game, lock);
    reset_and_clear_handlers(game, object);
    reset_state_record(game, object);
    const u32 limit = setup->limit;
    object->group_limit = limit != 0u ? limit : 0x20u;
    const Ptr<Object_08B2C2E0> heap = address_of(object->allocator);
    const Ptr<Object_08B46270> previous = object->owner;
    if (previous != 0u) {
        call_virtual(game, previous, 0u, {previous});
        free_block_3(game, heap, object->owner);
        object->owner = 0u;
    }
    release_held_members_3(game, object);
    object->held_members = object + 0xCE0u;
    init_memory_pool(game, heap, object + 0xCE0u, 0x20000u);
    const Ptr<Object_08B3E8B4> first = allocate_aligned_block_3(game, heap, 0x648u, 0x10u);
    if (first != 0u) func_08B3E900(game, first);
    object->throttle_state = first;
    const Ptr<Object_08B46270> second = allocate_aligned_block_3(game, heap, 0x4950u, 0x10u);
    if (second != 0u) Class_08CDAAB8_construct(game, second);
    object->owner = second;
    bool ready = call_virtual(game, second, 8u, {second, heap}).v0 != 0u;
    if (ready) {
        Ptr<Object_08B46270> record = object->owner;
        call_virtual(game, record, 0x28u, {record, setup->f10});
        record = object->owner;
        call_virtual(game, record, 0x30u, {record, setup->f11});
        object->f98C = setup->f8;
        object->f988 = setup->f14;
        register_callbacks(game, object);
        record = object->owner;
        ready = call_virtual(game, record, 0x5Cu, {record, 0x4E9Du}).v0 != 0u && object->fB4 == 0u;
    }
    u32 result = 0u;
    if (ready) {
        const u32 timeout = setup->timeout;
        object->fB4 = timeout != 0u ? timeout : 0x4E20u;
        reset_record_2(game, &local_0);
        const Ptr<Object_08B46270> record = object->owner;
        if (call_virtual(game, record, 0x40u, {record, object->fB4, address_of(local_0)}).v0 != 0u) {
            gt_libc_memset(game, address_of(object->f990), 0u, 0x348u);
            copy_record_4(game, address_of(object->list_entry), &local_0);
            object->busy_flag = 1u;
            result = 1u;
        }
    }
    if (result == 0u) call_virtual(game, object, 0x14u, {object});
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// 0x08B426A8 (a0 = an object, a1 = a key, a2 = a word, flags_word = a byte): looks the key up in the table at a0 + 0x8DC through 0x08B3EE18 and, only
// when it is found, passes the entry with the object, a2 and the byte to 0x08B42618 and returns its answer; otherwise v0 = 0.
GT_FUNCTION(0x08B426A8u, apply_to_entry_by_key, Void, (Game &game, Ptr<Object_08B08450> object, u32 key, Ptr<Object_08B42618_2> argument_value, u32 flags_word)) {
    const u32 flags = flags_word & 0xFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08B42618_1> found = find_flagged_entry_by_key(game, address_of(object->slot_map), key);
    u32 answer = 0u;
    if (found != 0u) answer = apply_value_descriptor_to_device(game, object, found, argument_value, flags);
}

// 0x08B43B3C (holder = the holder, key_low/key_high = the key, key_argument = the caller's a1): asks the object at +0xB0
// through its vtable's +0x3C for the value the whole function answers with, then looks for the first slot of the +0x454 table
// whose presence byte at +0x400 is set, keeps the first node of that bucket list whose range (+0x20 / +0x24, length
// +0x10) holds the key and whose +0x16 tag matches the holder's virtual +0x90, and hands it to 0x08B42A90 (or walks the
// +0x8DC table's entries whose +5 flag is set through 0x08B42618).
GT_FUNCTION(0x08B43B3Cu, refill_and_send_buffer, Void, (Game &game, Ptr<Object_08B08450> holder, u32 key_argument, u32 key_low, u32 key_high)) {
    GT_FRAME(0x560u);
    GT_LOCAL(Object_08B47B28, local_0, 0u);
    const Ptr<Object_08B46270> object = holder->owner;
    const GuestResult first = call_virtual(game, object, 0x3Cu, {object, key_argument, key_low, key_high});
    const u32 answered = first.v0;
    const u32 tag = first.v1;
    const Ptr<Object_08B3E6BC_result> list = holder + 0x454u;
    const u32 count = list->f480;
    if (count == 0u) return;
    u32 result = answered;
    u32 index = 0u;
    u32 cursor = list;
    u32 head_address;
    if (list->f400 != 0u) {
        head_address = list;
    } else {
        for (;;) {
            ++index;
            result = u8_at(game, cursor + 0x401u);
            if (index == count) return;
            cursor += 1u;
            if (result != 0u) break;
        }
        head_address = list + index * 4u;
    }
    Ptr<Object_08B42618_1> node = Ptr<Object_08B3E6BC_result>(head_address)->item;
    result = head_address;
    while (node != 0u) {
        const Ptr<Object_08B3E65C> entry = word(game, node);
        if (entry != 0u) {
            result = has_buffer_and_size(game, entry);
            if (result != 0u) {
                result = entry->f10;
                if (result != 0u) {
                    const u32 low = key_low - entry->previous_key_low;
                    const u32 borrow = key_low < low ? 1u : 0u;
                    const u32 high = key_high - entry->previous_key_high - borrow;
                    const u32 sign = static_cast<u32>(static_cast<s32>(high) >> 31);
                    const u32 magnitude_low_a = low ^ sign;
                    const u32 magnitude_high_a = high ^ sign;
                    const u32 magnitude_low = magnitude_low_a - sign;
                    const u32 carry = magnitude_low_a < magnitude_low ? 1u : 0u;
                    const u32 magnitude_high = (magnitude_high_a - sign) - carry;
                    const bool negative = static_cast<s32>(magnitude_high) < 0;
                    const bool within = magnitude_low < entry->f10;
                    if (negative || (magnitude_high == 0u && within)) {
                        result = 1u;
                    } else {
                        result = 0u;
                        const u32 wanted = static_cast<u32>(entry->group);
                        const GuestResult own = call_virtual(game, holder, 0x90u, {holder});
                        result = own.v0;
                        if (wanted == result) {
                            entry->previous_key_low = key_low;
                            entry->previous_key_high = key_high;
                            result = has_buffer_mismatch(game, entry);
                            if (result != 0u) {
                                func_08B3E65C(game, entry);
                                entry->key_low = key_low;
                                entry->key_high = key_high;
                                func_08B47AB8(game, pointer_cast<u8>(&local_0));
                                local_0.message_type = 0x4E29u;
                                local_0.answered = answered;
                                local_0.tag = tag;
                                func_08B47AD4(game, &local_0.answer, entry->size + 0x18u);
                                const Ptr<Object_08B42850_record> built = func_08B47B40(game, &local_0, 0u);
                                built->f0 = 0u;
                                built->f8 = 0u;
                                built->fC = 0u;
                                built->f10 = 0u;
                                built->f14 = 0u;
                                built->f4 = 0u;
                                put8(game, built, 0u);
                                put16(game, built + 8u, entry->number);
                                put16(game, built + 0xAu, u16(entry->group));
                                built->fC = entry->size;
                                built->f14 = entry->key_high;
                                built->f10 = entry->key_low;
                                gt_libc_memcpy(game, address_of(built->buffer), address_of(entry->copy_buffer->buffer[0u]), entry->size);
                                const u32 marker = local_0.answer;
                                if (entry->f14 != 0u || entry->f15 != 0u) {
                                    send_command_to_entries(game, holder, 0x4E29u, pointer_cast<u8>(built), marker, 0u, 1u, 0u, 0u);
                                } else {
                                    result = func_08B3F3C8(game, address_of(holder->slot_map));
                                    if (result != 0u) {
                                        Ptr<Object_08B3E6BC_result> link = result;
                                        for (;;) {
                                            const Ptr<Object_08B42618_1> item = link->item;
                                            const u32 item_tag = item->id;
                                            const GuestResult tag_call = call_virtual(game, holder, 0x90u, {holder});
                                            result = tag_call.v0;
                                            if (item_tag != result) {
                                                result = item->f5;
                                                if (result != 0u)
                                                    result = apply_value_descriptor_to_device(game, holder, item, pointer_cast<Object_08B42618_2>(&local_0), 1u);
                                            }
                                            link = link->f8;
                                            if (link == 0u) break;
                                        }
                                    }
                                }
                                func_08B47ACC(game);
                            }
                        }
                    }
                }
            }
        }
        node = node->next;
    }
}

} // namespace gt::game
