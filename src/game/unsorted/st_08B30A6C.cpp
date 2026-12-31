// Structured rewrites of functions from 08B30A6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D69.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Default message handler (self, selector, first record, second = length, third = payload): under the lock at self+0x8FC
// builds a message block on the stack, treats the id 11 short message and passes the block to the callback at self+0x14.
// Commands 12 and 13 instead clear the matching entry of the table at self+0x95B8 and skip the callback.
GT_FUNCTION(0x08B30A6Cu, handle_matching_message, Word, (Game &game, Ptr<Object_08B2F44C> self, u32 selector, Ptr<Object_08B2F5D0_1> first, u32 second, Ptr<Object_08B30A6C_4> third)) {
    GT_FRAME(0x200u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(Object_0880D054_2, local_E0, 0xE0u);
    const u32 lock = self + 0x8FCu;
    const u32 message = frame.at(0x20u);
    const u32 request = frame.at(0x38u);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 callback = self->callback;
    if (callback == 0u) {
        return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
    }
    for (u32 at = 0u; at <= 0x14u; at += 4u) put(game, message + at, 0u);
    if (first != 0u) {
        put(game, message + 8u, unaligned_word(game, first));
        put8(game, message + 0xCu, first->key_byte);
        put8(game, message + 0xDu, first->last_key_byte);
    }
    const u32 id = sanitize_selector(game, self, selector);
    put(game, message, id);
    put(game, message + 0x10u, second);
    put(game, message + 0x14u, third);
    if (id == 11u && third != 0u && signed_of(second) > 0) {
        const u32 low = unaligned_word(game, third + 4u);
        const u32 high = unaligned_word(game, third + 8u);
        const u32 type = unaligned_word(game, third);
        const Ptr<u8> data = address_of(third->fC);
        const u32 size = second - 0xCu;
        local_18 = low;
        local_1C = high;
        put(game, message + 0x14u, data);
        local_10 = type;
        put(game, message + 4u, type);
        put(game, message + 0x10u, size);
        if ((low | high) != 0u && self->is_enabled != 0u) {
            if (word(game, self + 0xA0u) != low || word(game, self + 0xA4u) != high) {
                if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
                    send_data_to_entries(game, self, data, size, type, 1u, 1u);
                } else {
                    local_0 = 1u;
                    local_4 = 0u;
                    send_matching_data(game, self, data, low, high, data, size, type, 1u);
                }
            }
        }
        switch (word(game, message + 4u) - 3u) {
        case 0u: {
            const Ptr<Object_08B30A6C_record> record = word(game, message + 0x14u);
            put(game, request, record->f0);
            put(game, request + 4u, record->f4);
            const u32 field_C = record->fC;
            const u32 field_8 = record->f8;
            put(game, request + 0xA4u, field_C);
            put(game, request + 0xA0u, field_8);
            gt_libc_memcpy(game, &local_E0, address_of(record->f10), record->f4);
            const u32 header_low = word(game, message + 8u);
            const u32 header_high = word(game, message + 0xCu);
            put(game, request + 8u, header_low);
            put(game, request + 0xCu, header_high);
            update_entry_data(game, self, request);
            break;
        }
        case 1u:
            store_received_entry_table(game, self, word(game, message + 0x14u), word(game, message + 0x10u));
            break;
        case 2u:
            if (self->is_enabled == 0u) {
                const Ptr<Object_08B30A6C_pair> pair = word(game, message + 0x14u);
                const u32 pair_low = pair->f0;
                const u32 pair_high = pair->f4;
                self->time_low = pair_low;
                self->time_high = pair_high;
            }
            break;
        case 9u:
        case 10u: {
            const u32 key_low = word(game, message + 8u);
            const u32 key_high = word(game, message + 0xCu);
            for (u32 index = 0u; index != 16u; ++index) {
                const Ptr<Object_08B30660_slot> entry = address_of(self->slots[index]);
                if (entry->key_low == key_low && entry->key_high == key_high) {
                    entry->key_low = 0u;
                    entry->key_high = 0u;
                    break;
                }
            }
            return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
        }
        default:
            break;
        }
        callback = self->callback;
    }
    call_address(game, callback, {message, self->callback_arg});
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Clears the hash table (a0: bucket array at +4, count at +8): every chained node gets the tag 0x08CDA8F8, drops its
// owner (+4, virtual +4 at zero) and is freed; then the bucket array is freed and +4/+8/+0xC are zeroed.
GT_FUNCTION(0x08B379E0u, clear_hash_table, Void, (Game &game, Ptr<Object_08B376F4> table)) {
    GT_FRAME(0x20u);
    s32 count = signed_of(table->count);
    Ptr<Object_08B379E0_buckets> buckets = table->buckets;
    if (count > 0) {
        s32 index = 0;
        do {
            Ptr<Object_08C5068C> node = buckets[index].f0;
            if (node != 0u) {
                do {
                    const Ptr<Object_08B379E0_owner> owner = node->owner;
                    node->method_table = methods_08CDA8F8;
                    const Ptr<Object_08C5068C> next = node->next;
                    if (owner != 0u) {
                        const u32 uses = owner->use_count - 1u;
                        owner->use_count = uses;
                        if (uses == 0u) call_virtual(game, owner, 4u, {owner});
                    }
                    operator_delete(game, node);
                    node = next;
                } while (node != 0u);
                count = signed_of(table->count);
                buckets = table->buckets;
            }
            ++index;
        } while (index < count);
    }
    if (buckets != 0u) operator_delete_array(game, buckets);
    table->fC = 0u;
    table->buckets = 0u;
    table->count = 0u;
}

// Empties the entry array (a0: array at +4, count at +0x10): every chained node gets the tag 0x08CDA8F8, drops its
// owner (+4, virtual +4 at zero) and is freed; then the array is freed and +0x10/+4 are zeroed.
GT_FUNCTION(0x08B3846Cu, clear_entries_2, Void, (Game &game, Ptr<Object_08B37B34> self)) {
    GT_FRAME(0x20u);
    s32 count = signed_of(self->count);
    Ptr<Object_08B37C24_table> entries = self->entries;
    if (count > 0) {
        s32 index = 0;
        do {
            Ptr<Object_08C5068C> node = pointer_cast<Object_08C5068C>(entries[index].head);
            if (node != 0u) {
                do {
                    const Ptr<Object_08B379E0_owner> owner = node->owner;
                    node->method_table = methods_08CDA8F8;
                    const Ptr<Object_08C5068C> next = node->next;
                    if (owner != 0u) {
                        const u32 uses = owner->use_count - 1u;
                        owner->use_count = uses;
                        if (uses == 0u) call_virtual(game, owner, 4u, {owner});
                    }
                    operator_delete(game, node);
                    node = next;
                } while (node != 0u);
                count = signed_of(self->count);
                entries = self->entries;
            }
            ++index;
        } while (index < count);
    }
    if (entries != 0u) operator_delete_array(game, entries);
    self->count = 0u;
    self->entries = 0u;
}

// What the matching library tells a console that plays with an equal: 1 and 2 are the other one asking, the rest goes on.
GT_FUNCTION(0x08B30D64u, handle_equal_matching_event, Void, (Game &game, Ptr<Object_08B2F44C> self, u32 selector, Ptr<Object_08B2F5D0_1> first, u32 second, Ptr<Object_08B30A6C_4> third)) {
    if (selector != 1u && selector != 2u) {
        handle_matching_message(game, self, selector, first, second, third);
    } else if (self->f7 != 0u) {
        select_matching_target(game, self, first, 0u, 0u);
    }
}

// The two handlers that the matching library gets: they put the matcher of the game in the place of the library's number.
GT_FUNCTION(0x08B30DA0u, on_equal_matching_event, Void, (Game &game, u32, u32 selector, Ptr<Object_08B2F5D0_1> first, u32 second, Ptr<Object_08B30A6C_4> third)) {
    handle_equal_matching_event(game, g_event_matcher, selector, first, second, third);
}

// What the matching library tells the console that joins a game.
GT_FUNCTION(0x08B30DACu, handle_client_matching_event, Void, (Game &game, Ptr<Object_08B2F44C> self, u32 selector, Ptr<Object_08B2F5D0_1> first, u32 second, Ptr<Object_08B30A6C_4> third)) {
    GT_FRAME(0x20u);
    const auto pending = [&](u32 event) {
        notify_event(game, self, event);
        self->pending = 1u;
    };
    switch (selector) {
    case 1u:
        if (self->f7 == 0u) return;
        if (signed_of(self->time_high) < 0) {
            frame.close();
            select_matching_target(game, self, first, 0u, 0u);
            return;
        }
        select_matching_target(game, self, first, 8u, address_of(self->time_low));
        self->is_timed = 0u;
        return;
    case 4u: return pending(4u);
    case 7u:
        put(game, self + 0xA8u, 0u);
        put(game, self + 0xACu, 0u);
        put(game, self + 0xA8u, unaligned_word(game, first));
        put8(game, self + 0xACu, u8_at(game, first + 4u));
        put8(game, self + 0xADu, u8_at(game, first + 5u));
        break;
    case 8u: {
        if (signed_of(self->time_high) < 0) return pending(8u);
        const u64 now = func_08B2E05C(game);
        self->is_timed = 1u;
        self->start_low = static_cast<u32>(now);
        self->start_high = static_cast<u32>(now >> 32);
        break;
    }
    case 9u: return pending(8u);
    case 10u: return pending(10u);
    default: break;
    }
    frame.close();
    handle_matching_message(game, self, selector, first, second, third);
}

GT_FUNCTION(0x08B30F78u, on_client_matching_event, Void, (Game &game, u32, u32 selector, Ptr<Object_08B2F5D0_1> first, u32 second, Ptr<Object_08B30A6C_4> third)) {
    handle_client_matching_event(game, g_event_matcher, selector, first, second, third);
}

} // namespace gt::game
