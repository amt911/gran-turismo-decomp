// Structured rewrites of functions from 08B40DD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088E.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B40DD8 {

using namespace gt::game::structured;

namespace {

// The slot table of these functions: entry pointers at +0, ids at +0x200, live flags at +0x400, the slot count at +0x480.
static u32 find_slot_by_id_127(Runtime &rt, u32 table, u32 count, u32 id) {
    for (u32 slot = 0u; slot != count; ++slot) {
        if (u8_at(rt, table + 0x400u + slot) != 0u && word(rt, table + 0x200u + slot * 4u) == id) return slot;
    }
    return count;
}

static u32 find_first_slot_127(Runtime &rt, u32 table, u32 count) {
    for (u32 slot = 0u; slot != count; ++slot) {
        if (u8_at(rt, table + 0x400u + slot) != 0u) return slot;
    }
    return count;
}

// The entry of the first live slot from `first` to the last of the 128 that has one, or 0.
static u32 next_entry_127(Runtime &rt, u32 table, u32 first, u32 count) {
    for (u32 slot = first; slot < 0x80u; ++slot) {
        if (signed_of(slot) >= signed_of(count) || u8_at(rt, table + 0x400u + slot) == 0u) continue;
        const u32 entry = word(rt, table + slot * 4u);
        if (entry != 0u) return entry;
    }
    return 0u;
}

} // namespace

} // namespace st_08B40DD8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B40DD8;

// Advances the state machine of every record in the list of the object (a0). Returns 1 when no record has its byte +4 set.
GT_FUNCTION(0x08B40DD8u, advance_record_states, Word, (Game &game, Ptr<Object_08B08450> object)) {
    GT_FRAME(0x30u);
    Ptr<Object_08B40DD8_node> node = func_08B3F3C8(game, address_of(object->slot_map));
    if (node == 0u) {
        return 1u;
    }
    u32 all_clear = 1u;
    for (; node != 0u; node = node->f8) {
        const Ptr<Object_08B40DD8_record> record = node->record;
        const u32 busy = record->f4;
        u32 state = record->state;
        if (busy != 0u) all_clear = 0u;
        if (state == 2u) {
            const u32 name = record + 0x12u;
            func_08B3FA3C(game, name, 20000u);
            const Ptr<Object_08B46270> holder = object->owner;
            const u32 handle = call_virtual(game, holder, 0x44u, {holder, name, 1u}).v0;
            if (signed_of(handle) < 0) {
                record->state = 6u;
                record->fC = 0xFFFFFFFFu;
                continue;
            }
            record->fC = handle;
            state = 3u;
            record->state = state;
        }
        if (state != 3u) continue;
        const u32 handle = record->fC;
        if (signed_of(handle) < 0) continue;
        const Ptr<Object_08B46270> holder = object->owner;
        const u32 status = call_virtual(game, holder, 0x48u, {holder, handle}).v0;
        if (status == 1u) {
            const u32 finished = record->fC;
            record->state = 4u;
            record->f8 = finished;
        } else if (signed_of(status) < 0) {
            record->fC = 0xFFFFFFFFu;
            record->state = 6u;
        }
    }
    return all_clear;
}

// Asks the device of the object (a0, pointer at +0xB0) for 0x4E9C and, if it answers, sends it request 0x4E9B with a
// block built on the stack. Returns 1 when that request's result is not zero.
GT_FUNCTION(0x08B40FD4u, Class_08CDA9A0_send_request_if_device_ready, Word, (Game &game, Ptr<Object_08B08450> object)) {
    GT_FRAME(0x540u);
    const Ptr<Object_08B46270> device = object->owner;
    const u32 status = call_virtual(game, device, 0x54u, {device, 0x4E9Cu, 0u, 0u}).v0;
    u32 accepted = 0u;
    if (signed_of(status) >= 0) {
        const u32 request = frame.at(0u);
        func_08B47AB8(game, request);
        const Ptr<Object_08B46270> target = object->owner;
        put(game, frame.at(0x14u), 5u);
        const u32 method = target->method_table->f58;
        const u32 data = get_data_with_optional_size(game, request, 0u);
        const u32 size = func_08B47BB4(game, request);
        const u32 answer = call_address(game, method, {target, data, size, 0x4E9Bu}).v0;
        accepted = answer != 0u ? 1u : 0u;
        func_08B47ACC(game);
    }
    return accepted;
}

// When the object (a0) reports ready (virtual +0x24), sets up the record held in slot a2 with type byte t1, copies t0
// bytes from a3 into the object. Returns 1 when it ran, 0 when not ready.
GT_FUNCTION(0x08B41084u, Class_08CDA9A0_set_up_slot_record, Word, (Game &game, Ptr<Object_08B08450> object, u32 a1, Ptr<Object_08B41084_2> slot, Ptr<u8> data, u32 size, u32 type_word)) {
    const u32 type = type_word & 0xFFu;
    GT_FRAME(0x20u);
    if (call_virtual(game, object, 0x24u, {object, a1}).v0 == 0u) {
        return 0u;
    }
    const Ptr<Object_08B089A8> record = slot->record;
    func_08B089A8(game, record, 0x100u, type);
    record->f38 = 1u;
    const Ptr<Object_08B3F7CC> name = func_08B08998(game, record, type);
    copy_record_4(game, name, address_of(object->list_entry));
    if (data != 0u && size != 0u) {
        gt_libc_memcpy(game, object + 0xBD2u, data, size);
        object->size = size;
    }
    object->record_type = type;
    const u32 kind = func_08B08A58(game, pointer_cast<Object_08B08A58>(slot));
    object->slot_kind = kind;
    return 1u;
}

// Hands the record held in slot a1, with type byte type_word, to the object (a0, virtual +0x34). Returns 1 when accepted.
GT_FUNCTION(0x08B4115Cu, Class_08CDA9A0_submit_slot_record, Word, (Game &game, Ptr<Object_08B08450> object, Ptr<Object_08B4115C_1> slot, u32 type_word)) {
    const u32 type = type_word & 0xFFu;
    GT_FRAME(0x10u);
    const u32 record = slot->f0;
    const u32 kind = func_08B08A58(game, pointer_cast<Object_08B08A58>(slot));
    const Ptr<Object_088EAB7C_vtable> table = object->method_table;
    object->slot_kind = kind;
    const u32 handler = table->submit_record;
    const u32 name = func_08B08998(game, record, type);
    u32 accepted = 0u;
    if (call_address(game, handler, {object, name}).v0 != 0u) {
        object->record_type = type;
        accepted = 1u;
    }
    return accepted;
}

// Under the lock of the object (a0): finds the record for a1 and passes it with a2, a3, t0 and byte t1 to 0x08B40950.
// Returns that result, or 0 when there is no record.
GT_FUNCTION(0x08B411D4u, send_to_entry_by_key, Word, (Game &game, Ptr<Object_08B08450> object, u32 key, u32 data, u32 size, u32 extra, u32 type_word)) {
    const u32 type = type_word & 0xFFu;
    const Ptr<Object_08ACD7F4_1> lock = address_of(object->mutex);
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 record = find_flagged_entry_by_key(game, address_of(object->slot_map), key);
    u32 result = 0u;
    if (record != 0u) result = send_to_entry(game, object, record, data, size, extra, type);
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// Refills the record held in slot a1 for the object (a0): builds a temporary on the stack, copies it to record +0x10
// and stores the answer of the object's virtual +0x98 at record +0x38.
GT_FUNCTION(0x08B41288u, Class_08CDA9A0_refresh_slot_record, Void, (Game &game, Ptr<Object_08B08450> object, Ptr<Object_08B41288_1> slot)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088D4768_1, temporary, 0u);
    const Ptr<Object_08B089A8> record = slot->record;
    func_08B09F98(game, &temporary);
    func_08B0979C(game);
    func_08B09528(game);
    copy_ten_words(game, record + 0x10u, address_of(temporary));
    func_08B089A8(game, record, 0x100u, object->record_type);
    const u32 answer = call_virtual(game, object, 0x98u, {object}).v0;
    record->f38 = answer;
    const Ptr<Object_08B3F7CC> name = func_08B08998(game, record, object->record_type);
    copy_record_4(game, name, address_of(object->list_entry));
    func_08B09290(game);
}

// Under the lock of the object (a0): looks up id a1 in its slot table and returns word +4 of what the slot's entry
// points to, or 0 when there is none.
GT_FUNCTION(0x08B415E4u, Class_08CDA9A0_get_value_by_id, Word, (Game &game, Ptr<Object_08B08450> object, u32 id)) {
    const Ptr<Object_08ACD7F4_1> lock = address_of(object->mutex);
    const Ptr<Object_08B41560_table> table = object + 0x454u;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 count = table->capacity;
    const u32 slot = find_slot_by_id_127(game, table, count, id);
    Ptr<Object_08B415E4_record> record = 0u;
    if (slot != count) {
        const Ptr<Object_08B415E4_entry> entry = table->entries[slot];
        if (entry != 0u) record = entry->f0;
    }
    u32 result = 0u;
    if (record != 0u) result = record->f4;
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// Handles a message (a3, total length t0, packet a1) for the object (a0): when the length is consistent and the id at
// message +8 has a slot whose record accepts its sequence (+0x10, +0x14), forwards the data to 0x08B3E670.
GT_FUNCTION(0x08B41834u, receive_sequenced_data, Void, (Game &game, Ptr<Object_08B41834> object, Ptr<Object_08B41834_1> packet, u32, Ptr<Object_08B41834_3> message, u32 length)) {
    u32 record;
    u32 data;
    u32 sequence_low;
    u32 sequence_high;
    u32 count;
    u32 id;
    {
        GT_FRAME(0x10u);
        if (length < 0x18u) {
            return;
        }
        if (message->payload_length != length - 0x18u) {
            return;
        }
        data = func_08B47B54(game, packet->f10, 0x18u);
        const Ptr<Object_08B41834_table> table = address_of(object->table);
        count = table->f480;
        id = message->id;
        if (count == 0u) return;
        u32 slot = 0u;
        u32 last_read = 0u;  // v0 when the search fails: the last flag (0) or the last id looked at
        for (; slot != count; ++slot) {
            last_read = table->last_read_flag[slot];
            if (last_read == 0u) continue;
            last_read = table->f200[slot];
            if (id == last_read) break;
        }
        if (slot == count) {
            return;
        }
        const Ptr<Object_08B41834_entry> entry = table->f0[slot];
        if (entry == 0u) return;
        record = entry->record;
        if (record == 0u) return;
        const u32 ordered = Ptr<Object_08B3E670>(record)->f15;
        sequence_low = message->f10;
        sequence_high = message->sequence_high;
        if (ordered != 0u) {
            const s32 expected_high = signed_of(Ptr<Object_08B3E670>(record)->f1C);
            if (expected_high >= signed_of(sequence_high)) {
                if (expected_high != signed_of(sequence_high)) return;
                if (Ptr<Object_08B3E670>(record)->f18 >= sequence_low) return;
            }
        }
    }
    copy_into_buffer(game, record, data, sequence_low, sequence_high);
}

// Handles an open request (a1: word at +0, name at +0x1A) for the object (a0): creates a new record, or refreshes the
// records that match the name. Returns 0 when the named record is in state 3 or 4 or the creation fails, else 1.
GT_FUNCTION(0x08B41954u, add_or_refresh_record, Word, (Game &game, Ptr<Object_08B08450> object, Ptr<Object_08B41954_1> request, u32, u32, u32, u32, u32, u32)) {
    const Ptr<Object_08B3F7CC> name = address_of(request->name);
    const Ptr<Object_08B3EBF4> records = address_of(object->slot_map);
    GT_FRAME(0x30u);
    const Ptr<Object_08B42618_1> existing = find_record_by_key_2(game, records, pointer_cast<Object_08838DA8_1>(name));
    if (existing != 0u && existing->f28 - 3u < 2u) {
        return 0u;
    }
    if (call_virtual(game, object, 0xA0u, {object}).v0 != 0u) {
        const u32 handle = add_list_entry(game, object, name, request->f0, 0u, 0xFFFFFFFFu);
        if (signed_of(handle) <= 0) {
            return 0u;
        }
        const Ptr<Object_08B41954_record> record = func_08B3EE8C(game, records, handle);
        record->f28 = 4u;
        const Ptr<Object_08B46270> device = object->owner;
        const GuestResult both = call_virtual(game, device, 0x20u, {device});
        const u32 now_low = both.v0;
        const u32 now_high = both.v1;
        const u32 delay_low = object->timestamps[4u];
        const u32 delay_high = object->timestamps[5u];
        const u32 low = now_low + delay_low;
        const u32 carry = low < now_low ? 1u : 0u;
        record->f48 = low;
        record->f4C = carry + now_high + delay_high;
    } else {
        for (Ptr<Object_08B41954_node> node = func_08B3F3C8(game, records); node != 0u; node = node->next) {
            const Ptr<Object_08B41954_record_v2> record = node->f0;
            const Ptr<Object_08B3F7CC> record_name = address_of(record->f12);
            if (is_four_byte_key_equal(game, record_name, pointer_cast<Object_08838DA8_1>(name)) != 0u) {
                record->f8 = request->f0;
                copy_record_4(game, record_name, name);
                if (word(game, record + 0x28u) != 3u) put(game, record + 0x28u, 4u);
            }
        }
    }
    update_cached_byte(game, object);
    return 1u;
}

// Under the lock of the object (a0): removes the entry with id a1 (-1: the chain from the first live slot) from the slot
// table, relinking its neighbours, and destroys its record. Returns 1 when a record was removed, else 0.
GT_FUNCTION(0x08B41AF4u, remove_entry_by_id, Word, (Game &game, Ptr<Object_08B08450> object, u32 id)) {
    const Ptr<Object_08ACD7F4_1> lock = address_of(object->mutex);
    const Ptr<Object_08B4173C_table> table = address_of(object->table);
    const Ptr<Object_08B2C2E0> pool = address_of(object->allocator);
    GT_FRAME(0x30u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 slots = table->slot_count;
    const u32 start = id != 0xFFFFFFFFu ? find_slot_by_id_127(game, table, slots, id) : find_first_slot_127(game, table, slots);
    Ptr<Object_08B41AF4_entry> entry = start != slots ? u32(table->entries[start]) : 0u;
    Ptr<Object_08B3E5F8> record = entry != 0u ? Ptr<Object_08B3E5F8>(entry->f0) : nullptr;
    if (record == 0u) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return 0u;
    }
    while (true) {
        const s32 pending = record->pending;
        if (pending >= 0) {
            const Ptr<Object_08B3ED24> holder = get_element_at(game, object + 0x154u, static_cast<u32>(pending));
            if (holder != 0u && holder->handler != 0u) {
                const u32 channel = static_cast<u32>(record->channel);
                call_channel_handler(game, holder, channel, static_cast<u32>(record->f0));
            }
        }
        const u32 count = table->slot_count;
        const u32 record_id = static_cast<u32>(record->f0);
        const u32 slot = find_slot_by_id_127(game, table, count, record_id);
        if (slot != count) {
            const u32 used = table->used_count - 1u;
            table->entries[slot] = 0u;
            table->used_flags[slot] = 0u;
            table->used_count = used;
            Ptr<Object_08B41AF4_previous> previous = 0u;
            for (s32 before = signed_of(slot) - 1; before >= 0; --before) {
                const u32 index = static_cast<u32>(before);
                if (before >= signed_of(count) || table->used_flags[index] == 0u) continue;
                previous = table->entries[index];
                if (previous != 0u) break;
            }
            const Ptr<Object_08B41AF4_next> next = next_entry_127(game, table, slot + 1u, count);
            if (previous != 0u) {
                if (next != 0u) next->previous = previous;
                previous->f8 = next;
            } else if (next != 0u) {
                next->previous = 0u;
            }
        }
        free_held_blocks(game, record);
        free_block_3(game, pool, record);
        if (id != 0xFFFFFFFFu) break;
        const Ptr<Object_08B41AF4_entry> following = entry->next;
        free_block_3(game, pool, entry);
        if (following == 0u) break;
        record = following->f0;
        if (record == 0u) break;
        entry = following;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return 1u;
}

// Under the lock of the object (a0): removes (0x08B41AF4) every record of group value (signed halfword) whose byte +8 is
// clear, walking the chain from the first live slot. Returns 0 when a removal fails, else 1.
GT_FUNCTION(0x08B41E58u, remove_unflagged_group_entries, Void, (Game &game, Ptr<Object_08B08450> object, u32 value)) {
    const s32 group = static_cast<s16>(value);
    const Ptr<Object_08ACD7F4_1> lock = address_of(object->mutex);
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08B4173C_table> table = address_of(object->table);
    const u32 count = table->slot_count;
    u32 result = 1u;
    const u32 slot = find_first_slot_127(game, table, count);
    if (slot != count) {
        for (Ptr<Object_08B41E58_entry> entry = table->entries[slot]; entry != 0u; entry = entry->next) {
            const Ptr<Object_08B41E58_record> record = entry->f0;
            if (record == 0u || record->group != group || record->is_flagged != 0u) continue;
            const u32 id = static_cast<u32>(record->f0);
            if (remove_entry_by_id(game, object, id) == 0u) result = 0u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
