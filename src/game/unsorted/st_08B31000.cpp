// Structured rewrites of functions from 08B31000 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sends a message from the object (a0): first_word (a1), data (a2) of length (a3, at most 0x100 and non-null when
// positive). Refuses (0) when the length is too big, the pointer is null with a positive length, or 0x08B2F5AC() is 0.
// Builds the 0x1A8-byte request at frame + 0x110 (0x08B36018), fills the header (first_word, length, the object's
// +0xA0/+0xA4 words, 0x80 bytes from object + 0x1C via 0x08B7C830, data at +0xA8), stamps it with the 64-bit
// 0x08B2E05C at +0xA0/+0xA4 and frame + 8/+0xC, sends {first_word, length, stamp, data} through 0x08B308FC
// (object, frame, length + 0x10, 3, 1, 0), then 0x08B2F950(object, request) and returns 1.
GT_FUNCTION(0x08B31000u, update_shared_object, Word, (Game &game, Ptr<Object_08B2F44C> object, u32 first_word, Ptr<u8> data, u32 length)) {
    GT_FRAME(0x2E0u);
    GT_LOCAL(Object_0880D054_2, local_10, 0x10u);
    if (length >= 0x101u) {
        return 0u;
    }
    const bool positive = signed_of(length) > 0;
    if (positive && data == 0u) {
        return 0u;
    }
    if (is_index_in_range(game, object, first_word) == 0u) {
        return 0u;
    }
    const u32 request = frame.at(0x110u);
    GT_LOCAL(Object_0880D054_2, payload, 0x1B8u);
    gt_libc_memset(game, request, 0u, 0x1A8u);
    put(game, request, first_word);
    if (positive && data != 0u) gt_libc_memcpy(game, &payload, data, length);
    put(game, frame.at(0x11Cu), word(game, object + 0xA4u));
    put(game, frame.at(0x114u), length);
    put(game, frame.at(0x118u), word(game, object + 0xA0u));
    libc_strncpy(game, frame.at(0x128u), address_of(object->name_buffer), 0x80u);
    const u64 stamp = func_08B2E05C(game);
    const u32 stamp_low = static_cast<u32>(stamp);
    const u32 stamp_high = static_cast<u32>(stamp >> 32);
    const u32 stored_length = word(game, frame.at(0x114u));
    const u32 stored_first = word(game, frame.at(0x110u));
    put(game, frame.at(0u), stored_first);
    put(game, frame.at(4u), stored_length);
    put(game, frame.at(8u), stamp_low);
    put(game, frame.at(0xCu), stamp_high);
    put(game, frame.at(0x1B0u), stamp_low);
    put(game, frame.at(0x1B4u), stamp_high);
    gt_libc_memcpy(game, &local_10, &payload.buffer[0], stored_length);
    const u32 total = word(game, frame.at(4u)) + 0x10u;
    if (send_data_to_entries(game, object, frame.at(0u), total, 3u, 1u, 0u) == 0u) {
        return 0u;
    }
    update_entry_data(game, object, request);
    return 1u;
}

// Asks the object self (a0) for virtual +0x64 then +0x10; when both are non-zero, platform::net_apctl_get_info(9, frame, 0) fills a
// 16-byte record and, if non-negative, the record is copied to a1 (4 unaligned words, may be unaligned). Returns 1
// when copied (v1 = record +4, a0 = record +0xC, a1 = record +8), else 0.
GT_FUNCTION(0x08B31C7Cu, Class_08CDA730_get_subnet_mask, Word, (Game &game, Ptr<Object_08B31950> self, u32 destination)) {
    GT_FRAME(0x90u);
    u32 result = 0u;
    if (call_virtual(game, self, 0x64u, {self}).v0 != 0u) {
        if (call_virtual(game, self, 0x10u, {self}).v0 != 0u) {
            if (platform::net_apctl_get_info(game, 9, frame.at(0u)) >= 0) {
                for (u32 index = 0u; index < 4u; ++index) {
                    put_unaligned(game, destination + 4u * index, word(game, frame.at(4u * index)));
                }
                result = 1u;
            }
        }
    }
    return result;
}

// The object's (a0) virtual +0x64 must answer non-zero. Then channel 0xD of platform::net_apctl_get_info fills the frame: its first
// word must be 1 (stored as a byte at a1; otherwise returns 1). Channel 0xE fills the frame again and its 0x80 bytes
// are copied to the block a2 (16-byte copies when a2 is 4-aligned, else bytes), then channel 0xF's first halfword
// goes to the word at t0. Returns 1 on success, 0 when a channel answers negative or +0x64 is zero.
GT_FUNCTION(0x08B31D40u, Class_08CDA730_get_proxy, Word, (Game &game, Ptr<Object_08B31950> object, Ptr<u8> flag_out, Ptr<u8> block, u32 a3, Ptr<u32> word_out)) {
    GT_FRAME(0x90u);
    if (call_virtual(game, object, 0x64u, {object, flag_out, block, a3}).v0 == 0u) {
        return 0u;
    }
    if (platform::net_apctl_get_info(game, 0xD, frame.at(0u)) < 0) {
        return 0u;
    }
    const u32 present = word(game, frame.at(0u)) == 1u ? 1u : 0u;
    *flag_out = present;
    if (present == 0u) {
        return 1u;
    }
    if (platform::net_apctl_get_info(game, 0xE, frame.at(0u)) < 0) {
        return 0u;
    }
    if ((block & 3u) == 0u) {
        for (u32 offset = 0u; offset != 0x80u; offset += 0x10u) {
            for (u32 i = 0u; i < 0x10u; i += 4u) put(game, block + offset + i, word(game, frame.at(offset + i)));
        }
    } else {
        for (u32 offset = 0u; offset != 0x80u; ++offset) block[offset] = u8_at(game, frame.at(offset));
    }
    if (platform::net_apctl_get_info(game, 0xF, frame.at(0u)) < 0) {
        return 0u;
    }
    *word_out = u16_at(game, frame.at(0u));
    return 1u;
}

// Under the lock from 0x08B35214(), allocates the 0x2C00-byte block from 0x08B318E4 into *out (a0) and stores it;
// unlocks, releases the holder from 0x08B2E0B0(out), and returns the platform::net_adhocctl_term() answer.
GT_FUNCTION(0x08B323E4u, terminate_adhocctl, Void, (Game &game, Ptr<Object_08B31918> out)) {
    GT_FRAME(0x20u);
    const u32 holder = raise_thread_priority(game);
    const u32 lock = func_08B35214(game);
    gt_libc_page_heap_heap_lock(game, lock);
    platform::net_adhocctl_term(game);
    const u32 block = allocate_memory_block_2(game, 0x2C00u);
    out->block = block;
    gt_libc_page_heap_heap_unlock(game, lock);
    func_08B2E0A4(game, holder);
}

// Initializes the object (a0): 0x08B321C8(self) must answer non-zero, 0x08B2EEB8(0x08D69110) and platform::net_adhoc_init()
// must not answer negative. Copies the 9-byte descriptor at self + 0xC into a frame record (8 bytes + byte at
// +0xC), creates a holder via 0x08B2E0B0(first_word, last_byte), takes the lock 0x08B35214(), locks it, resets
// self + 0x18 through 0x08B31918, allocates the 0x2C00-byte pool with platform::net_adhocctl_init(0x2C00, 0x11, frame) (negative
// answer: 0x08B318E4(0x2C00) stored at self + 0x18), unlocks and releases the holder. On allocation failure calls
// platform::net_adhoc_term and returns 0. Clears self + 4, registers 0x08B323CC(self) with platform::net_adhocctl_add_handler (negative answer: frees via
// 0x08B323E4(self + 0x18) and platform::net_adhoc_term and returns 0), stores the id at 0x08CE0C84 and returns 1.
GT_FUNCTION(0x08B3265Cu, initialize_adhoc_network, Word, (Game &game, Ptr<Object_08B31950> self)) {
    GT_FRAME(0x30u);
    if (init_network_once(game) == 0u) {
        return 0u;
    }
    step_module_load(game, &g_network_module_entry_101);
    if (platform::net_adhoc_init(game) < 0) {
        return 0u;
    }
    const Ptr<Object_08B3265C_descriptor> descriptor = address_of(self->descriptor);
    const u32 first_word = descriptor->f0;
    const u32 second_word = descriptor->f4;
    const u32 last_byte = descriptor->f8;
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(4u), first_word);
    put(game, frame.at(8u), second_word);
    put8(game, frame.at(0xCu), last_byte);
    const u32 holder = raise_thread_priority(game);
    const u32 lock = func_08B35214(game);
    gt_libc_page_heap_heap_lock(game, lock);
    free_memory_block_3(game, address_of(self->adhoc_stack));
    const s32 pool = platform::net_adhocctl_init(game, 0x2C00, 0x11, frame.at(0u));
    if (pool < 0) self->adhoc_stack.block = allocate_memory_block_2(game, 0x2C00u);
    gt_libc_page_heap_heap_unlock(game, lock);
    func_08B2E0A4(game, holder);
    if (pool < 0) {
        platform::net_adhoc_term(game);
        return 0u;
    }
    self->f4 = 0u;
    const s32 registered = platform::net_adhocctl_add_handler(game, 0x08B323CCu, self);
    if (registered < 0) {
        terminate_adhocctl(game, address_of(self->adhoc_stack));
        platform::net_adhoc_term(game);
        return 0u;
    }
    g_adhoc_handle = static_cast<u32>(registered);
    return 1u;
}

// Phase/priority dispatch on the table at 0x08D69170: phase 1 with priority 0xFFFF tail-calls 0x08B328E8,
// phase 0 with priority 0xFFFF tail-calls 0x08B32994; otherwise returns 0xFFFF.
GT_FUNCTION(0x08B329D8u, construct_or_destroy_static_object, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) {
            return Class_08CDA730_construct_2(game, &g_network_manager);
        }
        return 0xFFFFu;
    }
    if (phase != 0u) return 0xFFFFu;
    if (priority == 0xFFFFu) {
        return Class_08CDA730_destroy(game, &g_network_manager);
    }
    return 0xFFFFu;
}

// Calls 0x08B332DC into a 2-word block on the stack, then 0x08B34D40(self + 4). Its block words go to self + 0x10
// (second) and self + 0xC (first), then 0x08B34D80(self + 4).
GT_FUNCTION(0x08B33080u, update_word_pair_locked, Void, (Game &game, Ptr<Object_08B33080> self)) {
    const u32 sub = self + 4u;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B332DC, local_0, 0u);
    get_locked_word_pair(game, &local_0);
    enter_critical_section(game, sub);
    const u32 first = local_0.low;
    const u32 second = local_0.high;
    self->f10 = second;
    self->fC = first;
    leave_critical_section(game, sub);
}

} // namespace gt::game
