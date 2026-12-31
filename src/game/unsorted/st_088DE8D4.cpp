// Structured rewrites of functions from 088DE8D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B1.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DE8D4 {

using namespace gt::game::structured;

namespace {

// Allocates and constructs the 0x5C0-byte object for a kind (0x10 or 0x100); any other kind gives null.
static u32 make_of_kind_039(Runtime &rt, AllegrexContext &ctx, u32 kind) {
    if (kind != 0x10u && kind != 0x100u) return 0u;
    const u32 object = call(rt, ctx, 0x08B62344u, {0x5C0u});
    if (kind == 0x10u) {
        call(rt, ctx, 0x088EB088u, {object, 1u});
    } else {
        call(rt, ctx, 0x088EAA7Cu, {object});
    }
    return object;
}

} // namespace

} // namespace st_088DE8D4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088DE8D4;

// Updates record `index` (760 bytes each, table at object+0xC0) of the object unless its state at +4 is 3.
// Returns 0 when it is 3 or 0x088DE24C answers 0, else 1.
GT_FUNCTION(0x088DE8D4u, withdraw_entry, Word, (Game &game, Ptr<Object_08865F04_2> object, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088E7E94> record = address_of(object->slot_table->entries[index]);
    if (record->entry_type == 3u) {
        return 0u;
    }
    if (acquire_lock_and_set_object(game, object, 0u, 0u) == 0u) {
        return 0u;
    }
    release_slot_entry(game, object, index);
    const Ptr<Object_088DE24C_2> field_640 = object->race_session.channel.node.f4;
    if (field_640 != 0u && record->is_player == 0u) forward_inactive_slot_to_session(game, field_640, index);
    if (record->pending_flag != 0u) {
        record->f2C8 = 3u;
        const u32 field_90 = object->timestamp_low;
        const u32 field_94 = object->timestamp_high;
        const u64 result = func_088D9C24(game, object, 0u, field_90, field_94);
        record->timestamp_low = static_cast<u32>(result);
        record->timestamp_high = static_cast<u32>(result >> 32);
        record->pending_flag = 0u;
    }
    stop_race_session_and_unlock(game, object, 0u, 0u);
    const Ptr<Object_08865F04_2> field_14C = word(game, object + 0x14Cu);
    if (field_14C != 0u) mask_slot(game, field_14C, index);
    return 1u;
}

// Walks the object's entries (0x2F8 bytes, table at +0xC0) if the list at +0x65C has room for 0x088DAA8C's count.
// Returns 1 when 0x088E884C accepted at least one entry, else 0.
GT_FUNCTION(0x088DF220u, query_idle_entries, Void, (Game &game, Ptr<Object_08865F04_2> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B9A958> list = object + 0x65Cu;
    const u32 list_end = list->f4;
    const Ptr<Object_088E884C_1> list_begin = word(game, object + 0x65Cu);
    const s32 room = signed_of(list_end - list_begin) >> 4;
    if (room < signed_of(func_088DAA8C(game, object))) {
        return;
    }
    u32 found = 0u;
    u32 offset = 0u;
    for (s32 index = 0; index < signed_of(func_088D9F80(game, object)); ++index, offset += 0x2F8u) {
        const Ptr<Object_088E7E94> entry = object->slot_table + offset;
        if (entry->busy_flag != 0u) {
            start_pending_busy_state(game, entry);
        } else if (entry->is_loaded == 0u) {
            const u32 key = func_088E7F14(game, entry);
            if (key != 0xFFFFFFFFu) {
                const Ptr<Object_088E884C_1> slot = list->f0 + key * 16u;
                if (query_object_and_keep_result(game, entry, slot, key, list + 0xCu) != 0u) found = 1u;
            }
        }
    }
}

// Copies to `out` (a2) the four words that record `index` (a1) of object a0 answers through its child's virtual
// getter (+0x40 when the flag flag_word is set, else +0x38). Returns 1, or 0 when the index or the child is missing.
GT_FUNCTION(0x088E060Cu, copy_entry_object_quad, Word, (Game &game, Ptr<Object_08865F04_2> object, u32 index, u32 out, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    if (signed_of(index) < 0 || !(signed_of(index) < signed_of(func_088D9F80(game, object)))) {
        return 0u;
    }
    const u32 child = object->slot_table->entries[index].linked_object;
    if (child == 0u) {
        return 0u;
    }
    const u32 quad = call_virtual(game, child, flag != 0u ? 0x40u : 0x38u, {child}).v0;
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, out + offset, word(game, quad + offset));
    return 1u;
}

// When object+0x5D0 and +0x5D4 are set, visits the records of the list 0x088FE398 gives for object+0x14 and hands
// every 0x30-byte entry of each record with a non-negative state to 0x088E0984.
GT_FUNCTION(0x088E0A58u, add_items_from_list_records, Void, (Game &game, Ptr<Object_08865F04_2> object)) {
    GT_FRAME(0x20u);
    if (object->list_table == 0u || object->member_table == 0u) {
        return;
    }
    const Ptr<Object_08900058> list = func_088FE398(game, word(game, object + 0x14u));
    if (list == 0u) return;
    const s32 count = signed_of(list->count);
    if (count <= 0) {
        return;
    }
    s32 index = 0;
    do {
        const Ptr<Object_088E0A58_record> record = list->record_table + static_cast<u32>(index) * 0x20u;
        const u32 state = get_element_index_by_key(game, word(game, object + 0x14u), record->state_key);
        if (signed_of(state) >= 0) {
            u32 offset = 0u;
            for (s32 item = 0; item < record->item_count; ++item, offset += 0x30u) {
                const Ptr<Vector3> entry = record->entries + offset;
                add_item_for_key(game, object, state, entry, entry + 0x10u, 0u, 0u);
            }
        }
        ++index;
    } while (index < signed_of(list->count));
}

// If the owner's list (+0x65C..+0x660) has room, stamps each pending entry (+0x77C, 0x38 bytes) with the time and,
// when 0x088E8348 accepts its state (+0xC0, 0x2F8 bytes), queues task 0x088DCFD0 for it on +0x718 and marks it done.
GT_FUNCTION(0x088E1404u, queue_pending_entry_tasks, Void, (Game &game, Ptr<Object_08865F04_2> owner)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B1A338_2, local_8, 8u);
    const u32 list_end = word(game, owner + 0x660u);
    const Ptr<Object_088E884C_1> list_begin = word(game, owner + 0x65Cu);
    const s32 room = signed_of(list_end - list_begin) >> 4;
    if (room < signed_of(func_088DAA8C(game, owner))) return;
    const Ptr<Object_08ACD7F4_1> lock = address_of(owner->lock);
    u32 state_offset = 0u;
    u32 entry_offset = 0u;
    for (s32 index = 0; index < signed_of(func_088D9F80(game, owner));
         ++index, state_offset += 0x2F8u, entry_offset += 0x38u) {
        const Ptr<Object_088E1404_entry> entry = word(game, owner + 0x77Cu) + entry_offset;
        const Ptr<Object_088E7E94> state = owner->slot_table + state_offset;
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 id = entry->f20;
        const bool pending = entry->f2C == 0u && id != 0xFFFFFFFFu;
        gt_libc_page_heap_heap_unlock(game, lock);
        if (!pending) continue;
        const u32 stamp_low = entry->stamp_low;
        const u32 stamp_high = entry->f34;
        if (stamp_low == 0xFFFFFFFFu && stamp_high == 0xFFFFFFFFu) {
            const u64 now = func_08B2E05C(game);
            entry->stamp_low = static_cast<u32>(now);
            entry->f34 = static_cast<u32>(now >> 32);
        }
        if (check_state_ready_for_queue(game, state) == 0u) {
            func_08B2E05C(game);
            continue;
        }
        local_8.callback = 0x088DCFD0u;
        local_8.f4 = entry;
        enqueue_shared_value_with_pair(game, frame.at(0u), address_of(owner->f718.recursive_lock), &local_8);
        release_block(game, word(game, frame.at(4u)));
        entry->f2C = 1u;
    }
}

// Builds up to two objects for the kinds 0x08B092F0 and 0x08B09308 answer (the second stands in when the first is 0)
// and returns the 8-byte wrapper 0x088E4114 makes of them, or 0 without a first object.
GT_FUNCTION(0x088E3FB8u, create_object_pair_wrapper, Word, (Game &game)) {
    GT_FRAME(0x20u);
    u32 primary_kind = func_08B092F0(game);
    u32 secondary_kind = func_08B09308(game);
    bool fell_back = false;
    if (primary_kind == 0u) {
        primary_kind = secondary_kind;
        fell_back = true;
        secondary_kind = 0u;
    }
    const Ptr<Object_088E4114_1> primary = make_of_kind_039(game.rt, game.ctx, primary_kind);
    const Ptr<Object_088E4114_2> secondary = make_of_kind_039(game.rt, game.ctx, secondary_kind);
    if (primary != 0u && fell_back) primary->is_fallback = 1u;
    if (secondary != 0u) secondary->f534 = 2u;
    Ptr<Object_088E4114> wrapper = 0u;
    if (primary != 0u) {
        wrapper = static_cast<u32>(operator_new(game, 8u));
        func_088E4114(game, wrapper, primary, secondary);
    }
    return wrapper;
}

// Under the lock at (*a0)+0x1C8, zeroes the 64-bit value at (*a0) + 0x488 + index * 8 (index = a1).
GT_FUNCTION(0x088E4804u, clear_locked_wide_entry, Void, (Game &game, Ptr<Object_088DE24C_2> handle, u32 index)) {
    u32 lock;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, handle->f0 + 0x1C8u);
        const u32 slot = handle->f0 + index * 8u;
        put(game, slot + 0x488u, 0u);
        put(game, slot + 0x48Cu, 0u);
        lock = handle->f0 + 0x1C8u;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Passes its arguments to 0x088E511C; on a non-zero answer, tail calls virtual +0x7C of *a0 with them
// reordered: (*a0, a1, t0, t1, 1, a2).
GT_FUNCTION(0x088E5234u, forward_if_match_confirmed, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 second, u32 third, u32, u32 fourth, u32 fifth)) {
    u32 object;
    u32 table;
    u32 method;
    {
        GT_FRAME(0x20u);
        if (is_match_id_confirmed_2(game, pointer_cast<u32>(self)) == 0u) return;
        object = self->f0;
        table = Ptr<Object_088EB410>(object)->method_table;
        method = Ptr<Object_088E444C_table>(table)->f7C;
    }
    call_address(game, method, {object, second, fourth, fifth, 1u, third});
}

// Unless (*a0)+0xA4 is already set, stores there what virtual +0x18 of the factory a1 returns, sets that new member up
// (virtuals +8, +0x14, +0x18), clears (*a0)+0x50C and +0x508 and tail calls its virtual +0x28.
GT_FUNCTION(0x088E537Cu, create_and_setup_member, Void, (Game &game, Ptr<Object_088E4114> self, u32 factory)) {
    u32 last;
    u32 table;
    u32 method;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088E4114_1> inner = self->inner;
        if (inner->last != 0u) return;
        inner->last = call_virtual(game, factory, 0x18u, {factory}).v0;
        Ptr<Object_088E537C_last> member = self->inner->last;
        call_virtual(game, member, 8u, {member, 0x1010u});
        member = self->inner->last;
        // The third argument of these two calls is what the original happens to hold there.
        call_virtual(game, member, 0x14u, {member, self, member->f0});
        const Ptr<Object_088E4114_1> current = self->inner;
        member = current->last;
        call_virtual(game, member, 0x18u, {member, 0x08BB86BCu, current});
        self->inner->f50C = 0u;
        self->inner->f508 = 0u;
        last = self->inner->last;
        table = Ptr<Object_088E537C_last>(last)->f0;
        method = Ptr<Object_088E537C_table>(table)->f28;
    }
    call_address(game, method, {last});
}

// Shuts down the children at a0+4 and a0+0 that are active (byte +0x521): waits while their word +0x508 is 1,
// releases what they hold and clears the flag. Ends with 0x08B09918(0x08B0979C()).
GT_FUNCTION(0x088E57CCu, shut_down_active_children, Void, (Game &game, Ptr<u32> self)) {
    u32 last;
    {
        GT_FRAME(0x20u);
        sleep_microseconds(game, 0x2710u);
        for (u32 slot = 2u; slot != 0u; --slot) {
            const Ptr<Object_088EB410> child = self[slot - 1u];
            if (child == 0u || child->is_active == 0u) continue;
            child->f50C = 0u;
            if (child->f508 == 1u) {
                do {
                    sleep_microseconds(game, 0x1F4u);
                } while (child->f508 == 1u);
            }
            call_virtual(game, child, 0xCu, {child});
            const u32 converted = func_088EEEB0(game, child->f118);
            func_088ECB14(game, child, converted);
            set_child_value(game, child, 0u);
            const Ptr<Object_08B089DC> resource = child->children[3u].f8;
            child->f530 = 0u;
            child->is_flagged = 0u;
            clear_state_if_two(game, resource);
            set_byte_under_lock(game, child->children[3u].f8, 0u);
            set_use_lan(game, child->children[3u].f8, 0u);
            child->is_active = 0u;
        }
        last = func_08B0979C(game);
    }
    func_08B09918(game, last);
}

// Unless (*a0)+0x534 is 1 or the two records from virtual +0x50 disagree, fills the record 0x088ED374 gives with
// {a1, a2} and, if a3 is not null, its five words. Returns 1 when a record was filled, else 0.
GT_FUNCTION(0x088E5E60u, queue_data_record, Word, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<u8> first, u32 second, Ptr<Object_088DEA1C_3> extra)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088EB410> head = self->f0;
    if (head->is_busy == 1u) {
        return 0u;
    }
    gt_libc_page_heap_heap_lock(game, head + 0xECu);
    Ptr<Object_088EB410> object = self->f0;
    const Ptr<Object_088E5E60_found> found = call_virtual(game, object, 0x50u, {object, object->line_id}).v0;
    object = self->f0;
    Ptr<Object_088E5E60_other> other = call_virtual(game, object, 0x50u, {object, 0xFFFFFFFFu}).v0;
    if (found != 0u && other != 0u) {
        if (found->f28 != other->f28) {
            other = 0u;
        } else if (found->f2C != other->f2C) {
            other = 0u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
    if (other == 0u) {
        return 0u;
    }
    gt_libc_page_heap_heap_lock(game, self->f0 + 0xC4u);
    const Ptr<Object_088E43D0_helper> partner = self->partner;
    if (partner != 0u) gt_libc_page_heap_heap_lock(game, partner + 0xC4u);
    const Ptr<Object_088E5E60_record> record = reserve_ring_element(game, self->f0, 1u);
    if (record != 0u) {
        record->f0 = first;
        record->f4 = second;
        record->f8 = 1u;
        record->f9 = 0u;
        if (extra != 0u) {
            // All five are read before the first is written.
            const u32 word_10 = extra->f10;
            const u32 word_0 = extra->f0;
            const u32 word_4 = extra->f4;
            const u32 word_8 = extra->f8;
            const u32 word_c = extra->fC;
            record->fC = word_0;
            record->f10 = word_4;
            record->f14 = word_8;
            record->f18 = word_c;
            record->f1C = word_10;
            record->f9 = 1u;
        }
    }
    const Ptr<Object_088E43D0_helper> partner_after = self->partner;
    if (partner_after != 0u) gt_libc_page_heap_heap_unlock(game, partner_after + 0xC4u);
    gt_libc_page_heap_heap_unlock(game, self->f0 + 0xC4u);
    return record != 0u ? 1u : 0u;
}

// When a1 is not null: virtual +0x3C on *a0 (and on a0+4 if set), then under their locks writes {0, signed byte *a1,
// flag 0} into the record 0x088ED374 gives.
GT_FUNCTION(0x088E5FE4u, queue_byte_record, Void, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<s8> source)) {
    u32 lock;
    {
        GT_FRAME(0x10u);
        if (source == 0u) return;
        const Ptr<Object_088EB410> object = self->f0;
        call_virtual(game, object, 0x3Cu, {object, source});
        const Ptr<Object_088E43D0_helper> partner = self->partner;
        if (partner != 0u) call_virtual(game, partner, 0x3Cu, {partner, source});
        gt_libc_page_heap_heap_lock(game, self->f0 + 0xC4u);
        const Ptr<Object_088E43D0_helper> partner_to_lock = self->partner;
        if (partner_to_lock != 0u) gt_libc_page_heap_heap_lock(game, partner_to_lock + 0xC4u);
        const Ptr<Object_088E5FE4_record> record = reserve_ring_element(game, self->f0, 0u);
        record->f0 = 0u;
        const s32 value = *source;
        record->f8 = 0u;
        record->f4 = static_cast<u32>(value);
        const Ptr<Object_088E43D0_helper> partner_to_unlock = self->partner;
        if (partner_to_unlock != 0u) {
            gt_libc_page_heap_heap_unlock(game, partner_to_unlock + 0xC4u);
        }
        lock = self->f0 + 0xC4u;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
