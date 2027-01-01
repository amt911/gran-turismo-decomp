// Structured rewrites of functions from 08B2EA38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Phase/priority dispatch on the table at 0x08D690C4: with priority 0xFFFF, phase 1 goes to 0x08B28D34 and phase 0 to
// 0x08B28BE0. Returns 0xFFFF.
GT_FUNCTION(0x08B2EA38u, run_static_init_destroy, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) RecursiveLock_reset(game, &g_global_waiter_lock);
    } else if (phase == 0u && priority == 0xFFFFu) {
        func_08B28BE0(game);
    }
}

// Phase/priority dispatch on the table at 0x08D69138: with priority 0xFFFF, phase 1 goes to 0x08B1C548 and phase 0 to
// 0x08B1C7A8. Returns 0xFFFF.
GT_FUNCTION(0x08B2F120u, func_08B2F120, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) Class_08CD9340_construct_2(game, &g_pump_counter);
    } else if (phase == 0u && priority == 0xFFFFu) {
        Class_08CD9340_destroy(game, &g_pump_counter);
    }
}

// When table_size >= 4 and the table at a1 holds 1..16 records, copies them into self+0x928 (stride 0x98) under the lock at
// self+0x8FC, taking self+0x12A8 from a record matching self+0xA0/+0xA4; goes to 0x08B2F690 if it stops being -1.
GT_FUNCTION(0x08B2FAD0u, store_received_entry_table, Void, (Game &game, Ptr<Object_08B2F44C> self, Ptr<Object_08B2FAD0_1> table, u32 table_size)) {
    if (signed_of(table_size) < 4) return;
    bool selected = false;
    {
        GT_FRAME(0x20u);
        const s32 count = table->f0;
        if (static_cast<u32>(count) - 1u >= 0x10u) {
            return;
        }
        const u32 lock = self + 0x8FCu;
        const u32 previous = self->member_slots[14u].f88;
        gt_libc_page_heap_heap_lock(game, lock);
        gt_libc_memset(game, self + 0x928u, 0u, 0x980u);
        Ptr<Object_08B2FAD0_record> record = address_of(table->records);
        u32 slot = self;
        for (s32 i = 0; i < count; ++i) {
            const u32 first = record->f0;
            const u32 second = record->f4;
            const u32 third = record->f8;
            put(game, slot + 0x928u, first);
            put(game, slot + 0x92Cu, second);
            put(game, slot + 0x930u, third);
            if (record->f0 == word(game, self + 0xA0u) && record->f4 == word(game, self + 0xA4u)) {
                self->member_slots[14u].f88 = record->f8;
            }
            slot += 0x98u;
            ++record;
        }
        gt_libc_page_heap_heap_unlock(game, lock);
        if (previous == 0xFFFFFFFFu) {
            const u32 current = self->member_slots[14u].f88;
            selected = signed_of(current) >= 0;
        }
    }
    if (selected) notify_event_with_buffer(game, self);
}

// When the byte at self+5 is set: clears self+6, multiplies the 64-bit result of 0x08B2E05C() by 1000000, stores it at
// self+0x9638 and on the stack, and calls 0x08B308FC(self, stack, 8, 5, 1, 1).
GT_FUNCTION(0x08B30F84u, send_current_time, Word, (Game &game, Ptr<Object_08B2F44C> self)) {
    GT_FRAME(0x20u);
    const u32 enabled = self->is_enabled;
    if (enabled == 0u) return enabled;
    self->f6 = 0u;
    const u64 time = func_08B2E05C(game);
    const u64 scaled = divide_signed_int64(game, static_cast<u32>(time), static_cast<u32>(time >> 32), 1000000u, 0u);
    const u32 low = static_cast<u32>(scaled);
    const u32 high = static_cast<u32>(scaled >> 32);
    self->time_low = low;
    self->time_high = high;
    put(game, frame.at(0u), low);
    put(game, frame.at(4u), high);
    return send_data_to_entries(game, self, frame.at(0u), 8u, 5u, 1u, 1u);
}

// Copies the 6-byte key at a1 to the stack and, for each of the self+0x8F8 entries from 0x08B2F948(self, index) whose
// +4 is set and whose words at +8/+0xC equal the key, calls 0x08B31000(self, entry word 0, 0, 0).
GT_FUNCTION(0x08B31150u, clear_shared_objects_by_key, Void, (Game &game, Ptr<Object_08B2F44C> self, Ptr<Object_08B2F5D0_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 packed = unaligned_word(game, source);
    const u32 byte5 = source->last_key_byte;
    const u32 byte4 = source->key_byte;
    s32 count = signed_of(self->entry_count);
    put(game, frame.at(4u), 0u);
    local_0 = packed;
    put8(game, frame.at(4u), byte4);
    put8(game, frame.at(5u), byte5);
    if (count <= 0) return;
    s32 index = 0;
    do {
        const Ptr<Object_08B31150_entry> entry = func_08B2F948(game, self, static_cast<u32>(index));
        const u32 link = entry->link;
        ++index;
        if (link != 0u && entry->f8 == local_0) {
            const u32 key_high = word(game, frame.at(4u));
            if (entry->key_high == key_high) {
                update_shared_object(game, self, entry->f0, 0u, 0u);
                count = signed_of(self->entry_count);
            }
        }
    } while (index < count);
}

// Constructor: calls 0x08B22C74(self, a1, 0x08C93B34), then sets the vtable 0x08CDA820 at self and returns it in v0.
GT_FUNCTION(0x08B32A98u, Class_08CDA820_construct, Void, (Game &game, Ptr<Object_08B32A98> self, u32 a1)) {
    GT_FRAME(0x10u);
    Class_08CD95C0_construct_3(game, pointer_cast<Object_08B22C04>(self), a1, text_08C93B34);
    self->method_table = methods_08CDA820;
}

} // namespace gt::game
