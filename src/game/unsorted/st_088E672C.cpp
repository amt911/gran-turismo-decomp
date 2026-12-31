// Structured rewrites of functions from 088E672C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Under the heap lock of the object in *holder, asks it for up to four entries (virtual +0x50) and returns 1 when enough of
// them count (all of them if arg 1 is set, else those with byte +7) and their byte +0xA matches the first one's; 1 also if the gate fails.
GT_FUNCTION(0x088E672Cu, do_entries_match_first, Word, (Game &game, Ptr<Object_088DE24C_2> holder, u32 count_all_flag)) {
    const bool count_all = (count_all_flag & 0xFFu) != 0u;
    GT_FRAME(0x20u);
    if (is_match_id_confirmed_2(game, pointer_cast<u32>(holder)) == 0u) {
        return 1u;
    }
    gt_libc_page_heap_heap_lock(game, holder->f0 + 0xECu);
    Ptr<Object_088EB410> object = holder->f0;
    const Ptr<Object_088E672C_first> first = call_virtual(game, object, 0x50u, {object, 0xFFFFFFFFu}).v0;
    if (first == 0u) {
        gt_libc_page_heap_heap_unlock(game, holder->f0 + 0xECu);
        return 0u;
    }
    const u32 kind = first->kind;
    s32 count = 0;
    u32 all_match = 1u;
    object = holder->f0;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_088E672C_entry> entry = call_virtual(game, object, 0x50u, {object, index}).v0;
        object = holder->f0;
        if (entry == 0u) continue;
        if (!count_all && entry->f7 == 0u) continue;
        ++count;
        if (object->has_present_slots != 0u && object->f4AC[index] == 0) continue;
        if (entry->kind != kind) {
            all_match = 0u;
            break;
        }
    }
    const u32 result = count < signed_of(object->required_count) ? 0u : all_match;
    gt_libc_page_heap_heap_unlock(game, object + 0xECu);
    return result;
}

// Sets the selection (signed byte +0x52E of the object in *holder) to value: under the heap lock, the current record
// (virtual +0x50 with -1) gets value at byte +9 as well. Does nothing when the selection already equals value.
GT_FUNCTION(0x088E6A14u, set_selection, Void, (Game &game, Ptr<Object_088DE24C_2> holder, u32 value)) {
    u32 lock;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088EB410> current_object = holder->f0;
        const s32 current = current_object->selection;
        if (static_cast<u32>(current) == value) {
            return;
        }
        gt_libc_page_heap_heap_lock(game, current_object + 0xECu);
        const Ptr<Object_088EB410> object = holder->f0;
        const Ptr<Object_088E6A14_record> record = call_virtual(game, object, 0x50u, {object, 0xFFFFFFFFu}).v0;
        if (record != 0u) {
            record->selection = value;
            const Ptr<Object_088EB410> updated = holder->f0;
            updated->selection = value;
        }
        lock = holder->f0 + 0xECu;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Stores the bytes arg 1 at object+0x2A1 and arg 2 at object+0x2A0; when the child at +0x2E4 exists and word +0x1C is zero,
// copies them to the child's bytes +0x3E and +0x3D.
GT_FUNCTION(0x088E7EDCu, set_mirrored_byte_pair, Void, (Game &game, Ptr<Object_088E7EDC> object, u32 second, u32 first)) {
    const Ptr<Object_088E7EDC_child> child = object->child;
    object->f2A1 = second;
    object->f2A0 = first;
    if (child == 0u) return;
    const u32 field_1C = object->f1C;
    if (field_1C != 0u) {
        return;
    }
    child->f3D = first;
    const Ptr<Object_088E7EDC_child> reloaded = object->child;
    reloaded->f3E = second;
}

// Insertion sort of the 16-bit index table at object+0x138: the indices select 0x2F8-byte entries at object+0xC0, and
// 0x088E9258(entry, arg 1, previous entry, previous index) says when two neighbours swap. The count comes from 0x088D9F80.
GT_FUNCTION(0x088E9520u, sort_entry_indices, Void, (Game &game, Ptr<Object_08865F04_2> object, u32 context)) {
    GT_FRAME(0x20u);
    for (s32 sorted = 1; sorted < signed_of(func_088D9F80(game, object)); ++sorted) {
        if (sorted <= 0) continue;
        for (u32 index = static_cast<u32>(sorted); index != 0u; --index) {
            const u32 offset = index * 2u;
            const Ptr<u16> cell = word(game, object + 0x138u) + offset;
            const u32 previous = u16_at(game, cell - 2u);
            const u32 current = *cell;
            const Ptr<Object_088D9B9C_table> entries = object->slot_table;
            if (compare_by_sort_key(game, address_of(entries->entries[current]), context, address_of(entries->entries[previous])) != 0u) {
                const Ptr<u16> swap_cell = word(game, object + 0x138u) + offset;
                const u32 left = u16_at(game, swap_cell - 2u);
                const u32 right = *swap_cell;
                *swap_cell = left;
                put16(game, word(game, object + 0x138u) + offset - 2u, right);
            }
        }
    }
}

// Resets both 16-bit index tables (object+0x138 and +0x140) to 0, 1, 2, ..., clears word +0x144, runs 0x088E9614, then tells
// every entry (0x088DA788 of its index) its position through 0x088D0924.
GT_FUNCTION(0x088E96F4u, reset_entry_order, Void, (Game &game, Ptr<Object_08865F04_2> object)) {
    GT_FRAME(0x10u);
    for (s32 index = 0; index < signed_of(func_088D9F80(game, object)); ++index) {
        put16(game, word(game, object + 0x138u) + index * 2u, static_cast<u32>(index));
        put16(game, word(game, object + 0x140u) + index * 2u, static_cast<u32>(index));
    }
    put(game, object + 0x144u, 0u);
    sort_and_assign_entry_order(game, object);
    for (s32 index = 0; index < signed_of(func_088D9F80(game, object)); ++index) {
        const u32 entry_index = u16_at(game, word(game, object + 0x138u) + index * 2u);
        const Ptr<Object_088D0924> entry = get_slot_subobject(game, object, entry_index);
        func_088D0924(game, entry, static_cast<u32>(index));
    }
}

// Picks a start index (online: around the middle of the list; else the first index 0x088DB2C8 accepts), then for every
// active entry of kind 1 that 0x088E85E8 accepts calls 0x088E9838(object, start, index).
GT_FUNCTION(0x088E9A6Cu, update_boost_ratios, Void, (Game &game, Ptr<Object_08865F04_2> object)) {
    GT_FRAME(0x20u);
    u32 start;
    if (RaceParameter_online_on(game, object + 4u) != 0u) {
        const s32 middle = signed_of(func_088D9F80(game, object)) / 2 - 1;
        start = get_id_at_position(game, object, static_cast<u32>(middle > 0 ? middle : 0));
    } else {
        for (s32 index = 0;; ++index) {
            if (!(index < signed_of(func_088D9F80(game, object)))) {
                return;
            }
            if (is_mask_bit_set_2(game, object, static_cast<u32>(index)) != 0u) {
                start = static_cast<u32>(index);
                break;
            }
        }
    }
    if (signed_of(start) < 0) {
        return;
    }
    for (s32 index = 0; index < signed_of(func_088D9F80(game, object)); ++index) {
        const Ptr<Object_088E7E94> entry = address_of(object->slot_table->entries[index]);
        if (entry->linked_object == 0u || entry->entry_type != 1u) continue;
        if (is_effective_flag_set(game, entry) != 0u) {
            update_boost_ratio(game, object, start, static_cast<u32>(index));
        }
    }
}

// Builds a 0x234-byte request on the stack (name, payload, kind, sender) and hands it with the flag (arg 1) to the
// manager's virtual +0x28; when accepted, clears the words +0x560..+0x574 and returns 1, else 0.
GT_FUNCTION(0x088EAC34u, Class_08CC3800_send_request, Word, (Game &game, Ptr<Object_088EAA34> object, u32 flag_word)) {
    GT_FRAME(0x260u);
    GT_LOCAL(u8, local_5, 5u);
    const Ptr<Object_08B08450> gate_manager = object->manager;
    const u32 flag = flag_word & 0xFFu;
    if (call_virtual(game, gate_manager, 0x9Cu, {gate_manager}).v0 == 0u) {
        return 0u;
    }
    gt_libc_memset(game, frame.at(0u), 0u, 0x234u);
    const u32 item = func_08B08A88(game, object->fA8);
    const Ptr<Object_08B089DC> source = object->fA8;
    put(game, frame.at(0u), item);
    const u32 head = func_08B089F8(game, pointer_cast<Object_08B089F8>(source));
    put8(game, frame.at(4u), head);
    libc_strncpy(game, &local_5, table_request_string, 0x20u);
    const u32 size = func_088D4808(game);
    const Ptr<u8> payload = func_08B08AC0(game, object->fA8);
    gt_libc_memcpy(game, frame.at(0x25u), payload, size);
    const Ptr<Object_08B089DC> kind_source = object->fA8;
    put(game, frame.at(0x228u), size);
    const u32 kind = func_08B08A70(game, kind_source);
    const Ptr<Object_08B08450> manager = object->manager;
    put16(game, frame.at(0x22Cu), kind);
    put(game, frame.at(0x230u), object);
    const Ptr<Object_08B089DC> key = object->fA8;
    const Ptr<Object_088EAB7C_vtable> table = manager->method_table;
    const u32 handler = table->send_request;
    const u32 owner = func_08B08AC0(game, key);
    if (call_address(game, handler, {manager, frame.at(0u), key, owner, size, flag}).v0 == 0u) {
        return 0u;
    }
    object->f574 = 0u;
    object->f560 = 0u;
    object->f564 = 0u;
    object->f568 = 0u;
    object->f570 = 0u;
    return 1u;
}

// Under the heap lock: the current record (virtual +0x50 with -1) takes the manager's value at +0x1C and two flags saying
// whether its nonzero bytes among +0..+3 reach bytes +8 / +9; the four slots at +0x5A8 give the object's bytes +0x5B8 / +0x5B9.
GT_FUNCTION(0x088EB530u, update_record_ready_flags, Void, (Game &game, Ptr<Object_088EB530> object)) {
    const u32 lock = object + 0xECu;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088EB530_record> record = call_virtual(game, object, 0x50u, {object, 0xFFFFFFFFu}).v0;
        gt_libc_page_heap_heap_lock(game, lock);
        if (record != 0u) {
            const Ptr<Object_088EB530_manager> manager = object->manager;
            record->f1C = call_virtual(game, manager, 0x98u, {manager}).v0;
            s32 used = 0;
            for (u32 i = 0u; i != 4u; ++i) used += record->f0[i] != 0u ? 1 : 0;
            const u32 limit_9 = record->limit_9;
            const u32 limit_8 = record->limit_8;
            const u32 reaches_9 = used >= signed_of(limit_9) ? 1u : 0u;
            u32 last_loaded = used >= signed_of(limit_8) ? 1u : 0u;  // what v0 holds on the way out
            record->last_loaded = last_loaded;
            record->reaches_9 = reaches_9;
            u32 flag_5B8 = 1u;
            u32 flag_5B9 = 1u;
            for (u32 i = 0u; i != 4u; ++i) {
                const Ptr<Object_088EB530_slot> slot = object->slots[i];
                if (slot == 0u) continue;
                last_loaded = slot->f6;
                if (last_loaded != 0u) continue;
                last_loaded = slot->f4;
                if (last_loaded == 0u) {
                    flag_5B8 = 0u;
                    continue;
                }
                last_loaded = slot->f5;
                if (last_loaded == 0u) flag_5B9 = 0u;
            }
            object->f5B9 = flag_5B9;
            object->f5B8 = flag_5B8;
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Once (byte +0x588): fetches four values from the manager at +0x538 into +0x578..+0x584, then registers up to two records
// built on the stack (global 0x08CE9C54, and words +0x590 / +0x594). Returns 1.
GT_FUNCTION(0x088EBD38u, Class_08CC38B8_register_entries_once, Word, (Game &game, Ptr<Object_088EB088> object)) {
    GT_FRAME(0x30u);
    if (object->done == 0u) {
        Ptr<Object_08B08450> manager = object->manager;
        object->first_id = call_virtual(game, manager, 0x78u, {manager, data_first_entry_descriptor, object}).v0;
        manager = object->manager;
        object->second_id = call_virtual(game, manager, 0x78u, {manager, data_second_entry_descriptor, object}).v0;
        manager = object->manager;
        object->third_id = call_virtual(game, manager, 0x7Cu, {manager, data_third_entry_descriptor, object}).v0;
        manager = object->manager;
        object->fourth_id = call_virtual(game, manager, 0x7Cu, {manager, data_fourth_entry_descriptor, object}).v0;

        const u32 global_value = g_text_request_buffer;
        if (global_value != 0u) {
            manager = object->manager;
            put(game, frame.at(0u), text_08CA0B24);
            put(game, frame.at(4u), global_value);
            put(game, frame.at(8u), 0x3E8u);
            put(game, frame.at(0xCu), 6u);
            put8(game, frame.at(0x11u), 1u);
            put8(game, frame.at(0x10u), 1u);
            put(game, frame.at(0x14u), 0u);
            put(game, frame.at(0x18u), 0u);
            g_text_request_kind = call_virtual(game, manager, 0x7Cu, {manager, frame.at(0u), object}).v0;
        }

        const u32 detail = object->detail;
        if (detail != 0u) {
            const u32 detail_value = object->detail_value;
            manager = object->manager;
            put(game, frame.at(0u), text_08CA0B34);
            put(game, frame.at(4u), detail);
            put(game, frame.at(0xCu), 9u);
            put(game, frame.at(8u), detail_value);
            put8(game, frame.at(0x10u), 0u);
            put8(game, frame.at(0x11u), 0u);
            put(game, frame.at(0x14u), 0u);
            put(game, frame.at(0x18u), 0u);
            object->f58C = call_virtual(game, manager, 0x7Cu, {manager, frame.at(0u), object}).v0;
        }
    }
    object->done = 1u;
    return 1u;
}

// Polls the manager at +0x538 (flag = arg 1). While virtual +0xA8 is 0 it counts polls at +0x560: past 60 * index it reports
// error 0x1F. Returns 0 (failed or waiting on +0x38), 1 (still waiting) or 2 (done, poll count cleared).
GT_FUNCTION(0x088EBEB8u, Class_08CC38B8_poll_manager_with_timeout, Word, (Game &game, Ptr<Object_088EB088> object, u32 flag_word)) {
    GT_FRAME(0x10u);
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_08B099A4> session = func_08B0979C(game);
    const u32 index = get_timeout(game, session, 0u);
    Ptr<Object_08B08450> manager = object->manager;
    const u32 limit = index * 60u;
    if (call_virtual(game, manager, 0xA8u, {manager}).v0 == 0u) {
        const u32 polls = object->poll_count + 1u;
        object->poll_count = polls;
        if (limit < polls) {
            func_08B0A998(game, 0x1Fu);
            return 0u;
        } else {
            return 1u;
        }
    }
    manager = object->manager;
    if (signed_of(call_virtual(game, manager, 0xA8u, {manager}).v0) < 0) {
        func_08B0A998(game, 0x20u);
        return 0u;
    }
    manager = object->manager;
    if (call_virtual(game, manager, 0xA8u, {manager}).v0 != 1u) {
        return 1u;
    }
    manager = object->manager;
    if (call_virtual(game, manager, 0xA0u, {manager}).v0 == 0u) {
        manager = object->manager;
        const Ptr<Object_08B089DC> key = object->pending_object;
        if (call_virtual(game, manager, 0x38u, {manager, key, flag}).v0 == 0u) {
            return 0u;
        }
    }
    object->poll_count = 0u;
    return 2u;
}

// Releases slot `index` of the object (arg 2): 0x08B0A340 gets the record at +0x5A8 (name +0xB, word +0x38), then under the
// heap lock the id at +0x598 becomes -1 and the record pointer null.
GT_FUNCTION(0x088EC3C4u, release_slot_4, Word, (Game &game, u32 index, u32, Ptr<Object_088EC3C4_2> object)) {
    const u32 lock = object + 0xECu;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B09DE4> session = func_08B0979C(game);
        const Ptr<Object_088EC3C4_record> record = object->slot_records[index];
        clear_flag_and_send_event(game, session, record + 0xBu, record->f38);
        gt_libc_page_heap_heap_lock(game, lock);
        object->f598[index] = 0xFFFFFFFFu;
        object->slot_records[index] = 0u;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Creates a session entry: fills a description on the stack (virtual +0x18 pair, names), asks the manager at +0x538 for a new
// id (virtual +0x68), its slot (+0x90) and its record (+0x70), and stores them at +0x598 / +0x5A8 under the heap lock.
GT_FUNCTION(0x088EC42Cu, create_session_entry, Void, (Game &game, Ptr<Object_088EC42C> object)) {
    GT_FRAME(0x90u);
    GT_LOCAL(Object_088D4768_1, local_0, 0u);
    const u32 options = frame.at(0x28u);
    const u32 lock = object + 0xECu;
    gt_libc_memset(game, options, 0u, 0x40u);
    const GuestResult both = call_virtual(game, object, 0x18u, {object, 0u});
    const u32 pair_low = both.v0;
    const u32 pair_high = both.v1;
    put(game, frame.at(0x48u), pair_low);
    put(game, frame.at(0x4Cu), pair_high);
    put8(game, frame.at(0x32u), 0xFFu);
    const u32 session = func_08B0979C(game);
    const Ptr<u8> text = func_08B09974(game, session);
    libc_strncpy(game, frame.at(0x33u), text, 0x11u);
    func_08B09F98(game, &local_0);
    func_08B09528(game);
    const u32 value_60 = func_08B09530(game, &local_0);
    u32 manager = object->manager;
    put(game, frame.at(0x60u), value_60);
    const u32 field_584 = static_cast<u32>(object->f584);
    const u32 id = call_virtual(game, manager, 0x68u, {manager, field_584, text_08CA0AC0, 0u, options, 0u}).v0;
    manager = object->manager;
    const u32 index = call_virtual(game, manager, 0x90u, {manager}).v0;
    manager = object->manager;
    const u32 record = call_virtual(game, manager, 0x70u, {manager, id}).v0;
    gt_libc_page_heap_heap_lock(game, lock);
    object->slot_records[index] = record;
    object->slot_ids[index] = id;
    gt_libc_page_heap_heap_unlock(game, lock);
    func_08B09290(game);
}

} // namespace gt::game
