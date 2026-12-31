// Structured rewrites of functions from 08B2F1B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/network.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2F1B4 {

using namespace gt::game::structured;

} // namespace st_08B2F1B4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B2F1B4;

// Passes the value at +0 of the object to platform::free_memory_block when it is positive, then clears it.
GT_FUNCTION(0x08B2F1B4u, free_memory_block_2, Void, (Game &game, Ptr<Object_08B2F1B4> object)) {
    GT_FRAME(0x10u);
    const u32 count = object->block;
    if (signed_of(count) > 0) {
        platform::free_memory_block(game, count);
        object->block = 0u;
    }
}

// Constructor of the object in a0: vtable, cleared fields and tables, a 0x4C00 block at +0x964C. It becomes the global at 0x08D69160.
GT_FUNCTION(0x08B2F31Cu, Class_08CDA720_construct_2, Void, (Game &game, Ptr<Object_08B2F1EC> self)) {
    GT_FRAME(0x10u);
    const u32 high_fields = self + 0x10000u;
    self->method_table = methods_08CDA720;
    self->fA0 = 0u;
    self->fA8 = 0u;
    self->fA4 = 0u;
    self->fAC = 0u;
    self->f6 = 1u;
    self->fC = 0xFFFFFFFFu;
    self->f4 = 0u;
    self->f5 = 0u;
    self->f7 = 0u;
    self->f8 = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f8F8 = 0u;
    LightMutex_create(game, address_of(self->mutex));
    self->f12B0 = 0u;
    self->f12B4 = 0u;
    put(game, high_fields - 0x69C0u, 0u);
    put(game, high_fields - 0x69BCu, 0u);
    put(game, high_fields - 0x69C4u, 0xFFFFFFFFu);
    self->f12A8 = 0xFFFFFFFFu;
    put(game, high_fields - 0x69C8u, 0xFFFFFFFFu);
    put8(game, high_fields - 0x69B8u, 0u);
    const u32 block = allocate_memory_block(game, 0x4C00u, 0u);
    put(game, high_fields - 0x69B4u, block);
    gt_libc_memset(game, address_of(self->f1C), 0u, 0x80u);
    gt_libc_memset(game, address_of(self->fB0), 0u, 0x848u);
    gt_libc_memset(game, self + 0x928u, 0u, 0x980u);
    gt_libc_memset(game, address_of(self->f12B8), 0u, 0x8300u);
    gt_libc_memset(game, address_of(self->f95B8), 0u, 0x80u);
    g_event_matcher = self;
}

// Resets the fields and tables of the object in a0, then calls 0x08B2F44C on it. Returns 0.
GT_FUNCTION(0x08B2F468u, reset_adhoc_matching_state, Void, (Game &game, Ptr<Object_08B2F44C> self)) {
    GT_FRAME(0x10u);
    self->f6 = 1u;
    self->member_slots[14u].f88 = 0xFFFFFFFFu;
    self->matching_id = 0xFFFFFFFFu;
    put(game, self + 0xA0u, 0u);
    put(game, self + 0xA4u, 0u);
    put(game, self + 0xA8u, 0u);
    self->mac_address.fC = 0u;
    self->member_slots[14u].f90 = 0u;
    self->member_slots[14u].f94 = 0u;
    self->is_enabled = 0u;
    self->f7 = 0u;
    self->pending = 0u;
    self->send_count = 0u;
    self->entry_count = 0u;
    gt_libc_memset(game, address_of(self->name_buffer), 0u, 0x80u);
    gt_libc_memset(game, address_of(self->fB0), 0u, 0x848u);
    gt_libc_memset(game, self + 0x928u, 0u, 0x980u);
    gt_libc_memset(game, self + 0x12B8u, 0u, 0x8300u);
    gt_libc_memset(game, self + 0x95B8u, 0u, 0x80u);
    reset_matching_key(game, self);
    const Ptr<Object_08B2F44C_base> high_fields = address_of(self->f10000);
    put8(game, high_fields - 0x69B8u, 0u);
    put(game, high_fields - 0x69C0u, 0u);
    put(game, high_fields - 0x69BCu, 0u);
}

// Sets the entry count (a1) of the object in a0: 1 to 5 clears the table at +0xB0 and stores it. Returns 0 for 6 or more, else 1.
GT_FUNCTION(0x08B2F550u, set_entry_count, Word, (Game &game, Ptr<Object_08B2F44C> self, u32 count)) {
    GT_FRAME(0x10u);
    if (signed_of(count) <= 0) {
        return 1u;
    }
    if (signed_of(count) >= 6) {
        return 0u;
    }
    gt_libc_memset(game, address_of(self->fB0), 0u, 0x848u);
    self->entry_count = count;
    return 1u;
}

// Lists the keys of the source of object a0 into the 0x98-byte records at a1 (at most a2); wants_names_word asks for names, t0 drops keys
// missing from the object's 16-entry table. Returns the number of records, or -1 on failure or when the limit is reached.
GT_FUNCTION(0x08B2FC48u, get_member_list, Word, (Game &game, Ptr<Object_08B2F44C> self, Ptr<Object_08B2FC48_1> records, u32 limit, u32 wants_names_word, u32 only_known_word)) {
    const u32 wants_names = wants_names_word & 0xFFu;
    const u32 only_known = only_known_word & 0xFFu;
    GT_FRAME(0x180u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u8, local_4, 4u);
    const u32 source = self->matching_id;
    if (signed_of(source) < 0) {
        return 0u;
    }
    const u32 list = frame.at(0x84u);
    local_0 = 0xC0u;
    if (platform::net_adhoc_matching_get_members(game, source, address_of(local_0), list) < 0 || limit == 0u) {
        return 0xFFFFFFFFu;
    }
    u32 index = 0u;
    for (Ptr<Object_08B2FC48_node> node = list; node != 0u; node = node->next) {
        if (index == limit) {
            return 0xFFFFFFFFu;
        }
        const Ptr<Object_08B2FC48_1> record = records + index * 0x98u;
        const Ptr<Object_08838DA8_1> key = address_of(node->key);
        gt_libc_memset(game, pointer_cast<u8>(record), 0u, 0x98u);
        record->key_low = unaligned_word(game, key);
        put8(game, record + 4u, key->fifth_key_byte);
        const u32 last_key_byte = key->sixth_key_byte;
        record->f8 = 0xFFFFFFFFu;
        put8(game, record + 5u, last_key_byte);
        const u32 key_high = record->key_high;
        const u32 key_low = record->key_low;
        for (u32 slot = 0u; slot != 16u; ++slot) {
            const u32 row = self + slot * 0x98u;
            if (word(game, row + 0x928u) == key_low && word(game, row + 0x92Cu) == key_high) {
                record->f8 = word(game, row + 0x930u);
                break;
            }
        }
        if (only_known != 0u && record->f8 == 0xFFFFFFFFu) continue;
        if (gt_libc_memcmp(game, key, self + 0xA0u, 6u) == 0u) record->matched = 1u;
        if (wants_names != 0u) {
            if (record->matched != 0u) {
                libc_strncpy(game, address_of(record->name), address_of(self->name_buffer), 0x80u);
            } else if (platform::net_adhocctl_get_name_by_addr(game, key, address_of(local_4)) >= 0) {
                libc_strncpy(game, address_of(record->name), &local_4, 0x80u);
            }
        }
        ++index;
    }
    return index;
}

// Destructor of the object in a0: clears the global at 0x08D69160, releases the block at +0x964C under the heap lock and
// ends in 0x08B28DC4 on the member at +0x8FC.
GT_FUNCTION(0x08B2FEB4u, func_08B2FEB4, Word, (Game &game, Ptr<Object_08B2F1EC> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDA720;
        g_event_matcher = 0u;
        const u32 heap = func_08B35214(game);
        gt_libc_page_heap_heap_lock(game, heap);
        free_memory_block_2(game, address_of(self->memory_block));
        clear_reserved_region(game, 0u);
        gt_libc_page_heap_heap_unlock(game, heap);
    }
    return LightMutex_delete_mutex(game, self + 0x8FCu);
}

// Passes the value at +0 of the object to platform::free_memory_block when it is positive, then clears it.
GT_FUNCTION(0x08B31918u, free_memory_block_3, Void, (Game &game, Ptr<Object_08B31918> object)) {
    GT_FRAME(0x10u);
    const u32 count = object->block;
    if (signed_of(count) > 0) {
        platform::free_memory_block(game, count);
        object->block = 0u;
    }
}

// When the virtuals +0x64 and +0x10 of the object (a0) both agree, fetches 16 bytes with platform::net_apctl_get_info(8) and copies them to a1
// if the size in a2 is at least 16. Returns 1 when copied, else 0.
GT_FUNCTION(0x08B31B3Cu, Class_08CDA730_get_ip_address, Word, (Game &game, Ptr<Object_08B31950> object, u32 destination, u32 size)) {
    GT_FRAME(0x90u);
    if (call_virtual(game, object, 0x64u, {object, destination, size}).v0 == 0u ||
        call_virtual(game, object, 0x10u, {object}).v0 == 0u ||
        platform::net_apctl_get_info(game, 8, frame.at(0u)) < 0 || size < 16u) {
        return 0u;
    }
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_unaligned(game, destination + offset, word(game, frame.at(offset)));
    }
    return 1u;
}

// When the virtuals +0x64 and +0x10 of the object (a0) both agree, selector a1 (1 or 2) fetches block 0xB or 0xC with
// platform::net_apctl_get_info and copies its 16 bytes to a2. Returns 1 when copied, else 0.
GT_FUNCTION(0x08B31E80u, Class_08CDA730_get_dns_address, Word, (Game &game, Ptr<Object_08B31950> object, u32 selector, u32 destination)) {
    GT_FRAME(0x90u);
    if (call_virtual(game, object, 0x64u, {object, selector, destination}).v0 == 0u ||
        call_virtual(game, object, 0x10u, {object, selector, 0u}).v0 == 0u ||
        (selector != 1u && selector != 2u)) {
        return 0u;
    }
    const u32 block = selector == 1u ? 0xBu : 0xCu;
    if (platform::net_apctl_get_info(game, block, frame.at(0u)) < 0) {
        return 0u;
    }
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_unaligned(game, destination + offset, word(game, frame.at(offset)));
    }
    return 1u;
}

// Runs platform::net_init once, remembered in the byte at 0x08D6916C. Returns 1 when done (now or before), 0 when the call failed.
GT_FUNCTION(0x08B321C8u, init_network_once, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_network_initialized == 0u) {
        if (platform::net_init(game, 0x40000u, 0x11u, 0u, 0x11u, 0u) < 0) {
            return 0u;
        }
        g_network_initialized = 1u;
    }
    return 1u;
}

// Unless the byte at 0x08D6916C is already set, runs 0x08B321C8(a0) between calls on the globals at 0x08D69124 and
// 0x08D69110. Returns 1 when set or successful, else 0.
GT_FUNCTION(0x08B32228u, Class_08CDA730_initialize_network_once, Word, (Game &game, Ptr<Object_08B31950> value)) {
    GT_FRAME(0x10u);
    if (g_network_initialized != 0u) return 1u;
    step_module_load(game, &g_network_module_entry_100);
    if (init_network_once(game) != 0u) {
        step_module_load(game, &g_network_module_entry_101);
        return 1u;
    }
    unload_module_2(game, &g_network_module_entry_100);
    return 0u;
}

} // namespace gt::game

