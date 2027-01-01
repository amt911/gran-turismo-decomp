// Structured rewrites of functions from 08B41F70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// For event kind 0x58: the child at +0xB0 gets the record through its virtual +0x50, then 0x08B41F70 and 0x08B402AC run.
GT_FUNCTION(0x08B42060u, handle_kind_58_record, Void, (Game &game, Ptr<Object_08B08450> self, u32, u32, Ptr<Object_08B42060_3> record, u32 kind, u32 extra_first, u32 extra_second, u32 extra_third)) {
    {
        GT_FRAME(0x10u);
        if (kind != 0x58u) return;
        const Ptr<Object_08B46270> child = self->owner;
        const u32 method = child->method_table->f50;
        call_virtual(game, child, 0x50u, {child, record + 0x1Au, method, record, kind, extra_first, extra_second, extra_third});
        remove_group_and_entry(game, self, record->f8);
    }
    update_cached_byte(game, self);
}

// For event kind 0xC: calls 0x08B41AF4 with the signed half-word at +8 of the record.
GT_FUNCTION(0x08B42100u, remove_entry_on_event, Void, (Game &game, Ptr<Object_08B08450> self, u32, u32, Ptr<Object_08B42100_3> record, u32 kind)) {
    if (kind != 0xCu) return;
    remove_entry_by_id(game, self, static_cast<u32>(record->id));
}

// One past the highest item number: starts from (virtual +0x90) * (half-word +0x934), and in the first used list of the table at +0x454
// takes the largest number (+0) of the items whose group (+0x16) equals the virtual +0x90 result.
GT_FUNCTION(0x08B42204u, get_next_item_number, Word, (Game &game, Ptr<Object_08B08450> self)) {
    GT_FRAME(0x20u);
    const u32 groups = call_virtual(game, self, 0x90u, {self}).v0;
    const u32 per_group = self->group_limit;
    const Ptr<Object_08B41560_table> table = self + 0x454u;
    const u32 count = table->capacity;
    s32 highest = signed_of(groups * per_group - 1u);
    u32 index = 0u;
    while (index != count && table->used_flags[index] == 0u) ++index;
    if (index != count) {
        for (Ptr<Object_08B42204_node> node = table->entries[index]; node != 0u; node = node->next) {
            const Ptr<Object_08B42204_item> item = node->item;
            if (item == 0u) continue;
            const s32 group = item->f16;
            const u32 wanted = call_virtual(game, self, 0x90u, {self}).v0;
            if (static_cast<u32>(group) != wanted) continue;
            const s32 number = item->number;
            if (number > highest) highest = number;
        }
    }
    return static_cast<u32>(highest) + 1u;
}

// Builds a local block from argument 2 (0x08B3FF90, then 0x08B3FA3C with 0x4E9C) and passes it to the virtual +0x60 of the helper at +0xB0.
GT_FUNCTION(0x08B4257Cu, send_block_4, Void, (Game &game, Ptr<Object_08B4257C> self, u32, Ptr<Object_08B3F7CC> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B3F7CC, block, 0u);
    func_08B3FF90(game, &block, source);
    func_08B3FA3C(game, pointer_cast<Object_08B3FA3C>(&block), 0x4E9Cu);
    const u32 helper = self->fB0;
    call_virtual(game, helper, 0x60u, {helper, 0x2714u, self + 0x990u, 0x348u, address_of(block), 1u});
}

// If the virtual +0xA4 allows it, looks up a record with 0x08B4043C and returns its first half-word; -1 otherwise.
GT_FUNCTION(0x08B42974u, Class_08CDA9A0_get_flagged_record_number, Word, (Game &game, Ptr<Object_08B08450> self)) {
    GT_FRAME(0x60u);
    u32 result = 0xFFFFFFFFu;
    if (call_virtual(game, self, 0xA4u, {self}).v0 != 0u) {
        GT_LOCAL(Object_08B3E788, record, 0u);
        reset_both_records(game, &record);
        const u32 found = copy_first_flagged_record(game, self, &record);
        const u32 number = record.id;
        if (found != 0u) result = number;
    }
    return result;
}

// When virtual +0xA4 is true and +0xA0 false, looks up a record and passes it with arguments 1-3 and the low byte of argument 4 to 0x08B40950.
GT_FUNCTION(0x08B429D0u, send_to_flagged_record, Word, (Game &game, Ptr<Object_08B08450> self, u32 event, Ptr<u8> data, u32 size, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x70u);
    if (call_virtual(game, self, 0xA4u, {self}).v0 != 0u && call_virtual(game, self, 0xA0u, {self}).v0 == 0u) {
        GT_LOCAL(Object_08B3E788, record, 0u);
        reset_both_records(game, &record);
        if (copy_first_flagged_record(game, self, &record) != 0u) {
            return send_to_entry(game, self, pointer_cast<Object_08B40950_1>(&record), event, data, size, flag);
        }
    }
    return 0u;
}

// For a 0x10-byte message with a timestamp at +8: finds the sender's slot by the two key words, answers it with both clocks, sends it every
// matching item of the first used list, and finishes with event 0x4E26.
GT_FUNCTION(0x08B43FC8u, handle_sync_request, Void, (Game &game, Ptr<Object_08B08450> self, u32 selector, u32, Ptr<Object_08B43FC8_3> message, u32 size, u32, u32 wanted_first, u32 wanted_second)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_0, 0u);
    if (size != 0x10u) return;
    const Ptr<Object_08B42618_1> slot = find_element_by_word_pair(game, address_of(self->slot_map), selector, wanted_first, wanted_second);
    if (slot == 0u) return;
    slot->f5 = 1u;
    const GuestResult clock = call_virtual(game, self, 0x8Cu, {self, 0u});
    const u32 now_low = clock.v0;
    const u32 now_high = clock.v1;

    const u32 sent_low = message->sent_low;
    const u32 sent_high = message->sent_high;
    const u64 elapsed = (static_cast<u64>(now_high) << 32 | now_low) - (static_cast<u64>(sent_high) << 32 | sent_low);

    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x30u), sent_low);
    put(game, frame.at(0x34u), sent_high);
    put(game, frame.at(0x38u), now_low);
    put(game, frame.at(0x3Cu), now_high);
    put(game, frame.at(0x40u), static_cast<u32>(elapsed));
    put(game, frame.at(0x44u), static_cast<u32>(elapsed >> 32));
    put(game, frame.at(0x48u), 1u);
    put(game, frame.at(0x4Cu), 0u);
    send_to_entry(game, self, pointer_cast<Object_08B40950_1>(slot), 0x2713u, frame.at(0x28u), 0x28u, 1u);

    const Ptr<Object_08B4173C_table> table = address_of(self->table);
    const u32 count = table->slot_count;
    u32 index = 0u;
    while (index != count && table->used_flags[index] == 0u) ++index;
    if (index != count) {
        for (Ptr<Object_08B43FC8_node> node = table->entries[index]; node != 0u; node = node->next) {
            const Ptr<Object_08B3E65C> item = node->item;
            if (item == 0u || has_buffer_and_size(game, item) == 0u) continue;
            const u32 field_8 = item->f8;
            const u32 number = static_cast<u32>(s16(item->number));
            const u32 field_28 = static_cast<u32>(item->f28);
            const u32 group = static_cast<u32>(item->group);
            const u32 field_18 = item->key_low;
            const u32 field_1C = item->key_high;
            const Ptr<Object_08838DA8_1> field_4 = item->buffer;
            const u32 slot_id = slot->id;
            local_0 = slot_id;
            send_create_voice_request(game, self, number, field_28, group, field_18, field_1C, pointer_cast<u8>(field_4), field_8);
        }
    }

    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x24u), 0u);
    put(game, frame.at(0x20u), slot->id);
    put(game, frame.at(0x18u), slot->f38);
    put(game, frame.at(0x1Cu), slot->f3C);
    const u32 key_low = slot->f38;
    const u32 key_high = slot->f3C;
    send_command_to_entries(game, self, 0x4E26u, frame.at(0x10u), 0x18u, 0u, 1u, key_low, key_high);
}

// Compares the clock of the member at +0xB0 with the stamp at +0x910; unless it is too recent (and argument 1's low byte is 0), stores the
// new stamp and calls 0x08B429D0 with a cleared 12-byte block.
GT_FUNCTION(0x08B4485Cu, send_throttled_timestamp_2, Void, (Game &game, Ptr<Object_08B08450> self, u32 flags)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B46270> member = self->owner;
    const GuestResult both = call_virtual(game, member, 0x1Cu, {member, flags});
    const u32 now_low = both.v0;
    const u32 now_high = both.v1;
    const u32 stamp_low = self->timestamps[0u];
    const u32 stamp_high = self->timestamps[1u];
    const u64 difference =
        (static_cast<u64>(now_high) << 32 | now_low) - (static_cast<u64>(stamp_high) << 32 | stamp_low);
    const u64 distance = static_cast<s64>(difference) < 0 ? 0u - difference : difference;
    const u32 distance_low = static_cast<u32>(distance);
    const s32 distance_high = signed_of(static_cast<u32>(distance >> 32));
    const bool forced = (flags & 0xFFu) != 0u;
    if (!forced && (distance_high < 0 || (distance_high == 0 && distance_low < 0xBB9u))) {
        const Ptr<Object_08B3E8B4> state = self->throttle_state;
        if (state->throttle_counter == 0x64u) {
            return;
        }
        if (distance_high < 0 || distance_low < 0xC9u) {
            return;
        }
    }
    self->timestamps[0u] = now_low;
    self->timestamps[1u] = now_high;
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    send_to_flagged_record(game, self, 1u, frame.at(0u), 0xCu, 1u);
}

// With the flag at +0xAD set and a member at +0xB0: under the lock at +0x12C, records the clock (virtual +0x8C), runs the update
// calls and the member's virtual +0x10, and counts the pass at +0xC4.
GT_FUNCTION(0x08B44B24u, Class_08CDA9A0_run_locked_update_pass, Word, (Game &game, Ptr<Object_08B08450> self)) {
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->mutex);
    {
        GT_FRAME(0x10u);
        if (self->busy_flag == 0u) {
            return 0u;
        }
        if (self->owner == 0u) {
            return 0u;
        }
        gt_libc_page_heap_heap_lock(game, lock);
        if (self->owner != 0u) {
            const GuestResult both = call_virtual(game, self, 0x8Cu, {self, 0u});
            const u32 now_low = both.v0;
            const u32 now_high = both.v1;
            self->timestamps[6u] = now_low;
            self->timestamps[7u] = now_high;
            service_next_pending_entry(game, self, 0u, now_low, now_high);
            update_state(game, self);
            if (call_virtual(game, self, 0xBCu, {self}).v0 != 0u) {
                refill_and_send_buffer(game, self, 0u, self->timestamps[6u], self->timestamps[7u]);
            }
            const Ptr<Object_08B46270> member = self->owner;
            call_virtual(game, member, 0x10u, {member});
        }
        call_all_handlers(game, self);
        const u32 passes = self->pass_count + 1u;
        self->pass_count = passes;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Runs the object's virtual +0x14, clears the byte at +0x8C, runs virtual +0x4C (with the table as argument 1) and tail-calls virtual +0x18.
GT_FUNCTION(0x08B46328u, Class_08CDAAB8_clear_flag_under_lock, Word, (Game &game, Ptr<Object_08B46270> self)) {
    u32 last_method = 0u;
    {
        GT_FRAME(0x10u);
        call_virtual(game, self, 0x14u, {self});
        const Ptr<Object_08B400F0_table> table = self->method_table;
        put8(game, self + 0x8Cu, 0u);
        call_pointer(game, table->clear_flag_handler, {self, table});
        last_method = self->method_table->service_callback;
    }
    return call_address(game, last_method, {self}).v0;
}

} // namespace gt::game
