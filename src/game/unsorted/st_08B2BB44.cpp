// Structured rewrites of functions from 08B2BB44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/network.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If self+0x40 is non-zero, clears it and tail-calls 0x08B7A3BC(word(self+0x44), word(self+0x48), 8, 0x08B2B8D0);
// returns the word that was at self+0x40.
GT_FUNCTION(0x08B2BB44u, restore_entry_order, Void, (Game &game, Ptr<Object_08B2B918> self)) {
    const u32 answer = self->allocator.channel.owner_thread;
    if (answer == 0u) return;
    const Ptr<Object_08B2B9BC_entries> arg0 = self->allocator.channel.id;
    const u32 arg1 = self->allocator.channel.depth;
    self->allocator.channel.owner_thread = 0u;
    quick_sort(game, arg0, arg1, 8u, 0x08B2B8D0u);
}

// Calls platform::alloc_memory_block(0x08CB5490, (a1 & 0xFF) ^ 1, a0, 0) and returns the result clamped to at least 0 (v1 = 0).
GT_FUNCTION(0x08B2F17Cu, allocate_memory_block, Word, (Game &game, u32 value, u32 flag)) {
    GT_FRAME(0x10u);
    const u32 result = platform::alloc_memory_block(game, text_08CB5490, (flag & 0xFFu) ^ 1u, value, 0u);
    return signed_of(result) < 0 ? 0u : result;
}

// Under the lock at self+0x8FC, takes the first free of the 15 slots at self+0x9B8 (stride 0x98; free when the words at
// +8 and +0xC are zero), fills its header from the 6-byte record at a1 and the index+1, runs platform::net_adhocctl_get_name_by_addr into a stack
// buffer and, when non-negative, copies 0x80 bytes to the slot's data through 0x08B7C830. v0 = unlock result.
GT_FUNCTION(0x08B2FA04u, add_member, Void, (Game &game, Ptr<Object_08B2F44C> self, Ptr<Object_08B2F5D0_1> record)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(u8, local_0, 0u);
    const u32 lock = self + 0x8FCu;
    gt_libc_page_heap_heap_lock(game, lock);
    for (u32 index = 0u; index < 15u; ++index) {
        const Ptr<Object_08B2FA04_slot> slot = self + 0x9B8u + index * 0x98u;
        if ((slot->f8 | slot->fC) == 0u) {
            slot->f8 = unaligned_word(game, record);
            put8(game, slot + 0xCu, record->key_byte);
            const u32 last_byte = record->last_key_byte;
            slot->f10 = index + 1u;
            put8(game, slot + 0xDu, last_byte);
            const s32 status = platform::net_adhocctl_get_name_by_addr(game, record, address_of(local_0));
            if (status >= 0) {
                libc_strncpy(game, address_of(self->member_slots[index].f0), &local_0, 0x80u);
            }
            break;
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Object constructor: sets vtable 0x08CDA720 at self, clears 0x08D69160, under the lock from 0x08B35214
// inits self+0x964C (0x08B2F1B4) and calls 0x08B35238(0), then tail-calls 0x08B28DC4(self+0x8FC).
GT_FUNCTION(0x08B2FF20u, Class_08CDA720_destroy, Word, (Game &game, Ptr<Object_08B2F1EC> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDA720;
        g_event_matcher = 0u;
        const u32 lock = func_08B35214(game);
        gt_libc_page_heap_heap_lock(game, lock);
        free_memory_block_2(game, address_of(self->memory_block));
        clear_reserved_region(game, 0u);
        gt_libc_page_heap_heap_unlock(game, lock);
    }
    return LightMutex_delete_mutex(game, self + 0x8FCu);
}

// Object constructor: same init as 0x08B2FF20 (vtable 0x08CDA720, clear 0x08D69160, lock, init self+0x964C and 0,
// unlock, 0x08B28DC4(self+0x8FC)), then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08B2FF8Cu, Class_08CDA720_destroy_and_free, Void, (Game &game, Ptr<Object_08B2F1EC> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDA720;
        g_event_matcher = 0u;
        const u32 lock = func_08B35214(game);
        gt_libc_page_heap_heap_lock(game, lock);
        free_memory_block_2(game, address_of(self->memory_block));
        clear_reserved_region(game, 0u);
        gt_libc_page_heap_heap_unlock(game, lock);
        LightMutex_delete_mutex(game, self + 0x8FCu);
    }
    operator_delete(game, self);
}

// Sets up the object (a0) with the pool (a1) unless its byte +4 is already set (then returns 1). When every setup step
// succeeds and platform::net_adhoc_matching_init(pool+0x1000) is non-negative, sets the byte and returns 1; on that last failure stores
// 0x08B2F17C's result at 0x08D69164. Any failure returns 0.
GT_FUNCTION(0x08B30000u, init_adhoc_matching, Word, (Game &game, Ptr<Object_08B2F44C> object, u32 pool)) {
    GT_FRAME(0x20u);
    if (object->is_initialized != 0u) {
        return 1u;
    }
    reset_adhoc_matching_state(game, object);
    if (func_08B2ED6C(game, 1u, object + 0x1Cu, 0x80u) != 0u) {
        return 0u;
    }
    if (Class_08CDA730_get_mac_address(game, &g_network_manager, address_of(object->mac_address), 8u) == 0u) {
        return 0u;
    }
    const u32 first = raise_thread_priority(game);
    const u32 lock = func_08B35214(game);
    gt_libc_page_heap_heap_lock(game, lock);
    free_memory_block_2(game, &g_adhoc_matching_block);
    const s32 status = platform::net_adhoc_matching_init(game, pool + 0x1000u);
    if (status < 0) {
        const u32 error = allocate_memory_block(game, 0x1800u, 1u);
        g_adhoc_matching_block->block = error;
        gt_libc_page_heap_heap_unlock(game, lock);
        func_08B2E0A4(game, first);
        return 0u;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    func_08B2E0A4(game, first);
    object->is_initialized = 1u;
    return 1u;
}

} // namespace gt::game
