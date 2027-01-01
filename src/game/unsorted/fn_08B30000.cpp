// Functions from 08B30000 on, in address order.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/controls.hpp"
#include "gt/platform/dialogs.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/network.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

// 0x08B301C4 (a0 = an object with a state byte at +4, a lock at +0x8FC and a handle at +0x12A8): stop_adhoc_matching(a0)
// first; with the byte at +4 set, the raise_thread_priority / func_08B35214 / gt_libc_page_heap_heap_lock lock sequence, func_08C7AE88,
// allocate_memory_block(0x1800, 1) stored at 0x08D69164, gt_libc_page_heap_heap_unlock, and func_08B2E0A4 — which takes the *older*
// answer, the delay slot's `move s1, v0` runs before func_08B35214 (the trap this body keeps). Then the lock at
// +0x8FC, func_08B2F548(a0), the handle -1, and the byte at +4 and the word at +0x14 cleared. Ends in a tail call
// of gt_libc_page_heap_heap_unlock(lock).
GT_FUNCTION(0x08B301C4u, terminate_adhoc_matching, Word, (Game &game, Ptr<Object_08B2F44C> self)) {
    {
        GT_FRAME(0x20u);
        stop_adhoc_matching(game, self);
        if (self->is_initialized != 0u) {
            const u32 previous = raise_thread_priority(game);
            const u32 thread = func_08B35214(game);
            gt_libc_page_heap_heap_lock(game, thread);
            platform::net_adhoc_matching_term(game);
            g_adhoc_matching_block->block = allocate_memory_block(game, 0x1800u, 1u);
            gt_libc_page_heap_heap_unlock(game, thread);
            func_08B2E0A4(game, previous);
        }
        gt_libc_page_heap_heap_lock(game, self + 0x8FCu);
        func_08B2F548(game, self);
        self->member_slots[14u].f88 = 0xFFFFFFFFu;
        self->is_initialized = 0u;
        self->callback = 0u;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0x8FCu));
}

// 0x08B19FEC: j 0x08B19FB0; lw self, 0x0(self)
// 0x08B2E2B8: j platform::delay_thread; nop  (platform::delay_thread is a `.sceStub.text` entry: ThreadManForUser import
// 0xCEADEB47, `sceKernelDelayThread` in `recomp/generated/generated_registry.cpp`; the tail call hands the host HLE
// implementation the caller's self unchanged, as the original does)
// 0x08B2EFF0: j 0x08B599E0; addiu self, zero, 0x1
// 0x08B3027C: j 0x08B301C4; nop
GT_FUNCTION(0x08B3027Cu, func_08B3027C, Word, (Game &game, Ptr<Object_08B2F44C> self)) {
    return terminate_adhoc_matching(game, self);
}

// Under the lock at object+0x8FC, opens on the object the resource described by the configuration block (its kind at +0 is 0, 1 or 2)
// and starts it. Returns 1 when 0x08B2F550 accepted the count at config+8, else 0.
GT_FUNCTION(0x08B30284u, start_adhoc_matching, Word, (Game &game, Ptr<Object_08B2F44C> object, Ptr<Object_08B30284_1> config)) {
    Frame frame(game, 0x50u);
    const u32 lock = object + 0x8FCu;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 loaded = [&]() -> u32 {
        if (signed_of(object->matching_id) >= 0) {
            terminate_adhoc_matching(game, object);
            if (signed_of(object->matching_id) >= 0) return 0u;
        }
        if (object->is_initialized == 0u) {
            const u32 size = config->f24 + config->f10;
            if (init_adhoc_matching(game, object, size) == 0u) return 0u;
        }
        reset_matching_key(game, object);
        const u32 kind = config->kind;
        u32 mode = 0u;
        u32 handler = 0u;
        if (kind == 1u) {
            mode = 1u;
            handler = 0x08B315F4u;
            object->is_enabled = 1u;
        } else if (kind == 2u) {
            object->is_enabled = 1u;
            handler = on_equal_matching_event_address;
            mode = 3u;
        } else if (kind == 0u) {
            handler = on_client_matching_event_address;
            mode = 2u;
            object->is_enabled = 0u;
        } else {
            return 0u;
        }
        put(game, frame.at(0u), handler);
        const s32 handle = platform::net_adhoc_matching_create(game, mode, config->f4, config->fC, config->f10, config->f14, config->f18, config->f1C, config->f20);
        if (handle < 0) return 0u;
        s32 first = config->f2C;
        s32 second = config->f34;
        if (first < 0xC00) first = signed_of(static_cast<u32>(first) + 0xC00u);
        if (second == 0) second = 0xC00;
        const u64 base = func_08B2E05C(game);
        const u32 bytes = config->kilobytes * 1000u;
        object->matching_id = handle;
        const u32 base_low = static_cast<u32>(base);
        const u32 end_low = base_low + bytes;
        const u32 bytes_sign = static_cast<u32>(signed_of(bytes) >> 31);
        const u32 carry = end_low < base_low ? 1u : 0u;
        const u32 end_high = static_cast<u32>(base >> 32) + bytes_sign + carry;
        object->member_slots[14u].f90 = end_low;
        object->member_slots[14u].f94 = end_high;
        const u32 previous = raise_thread_priority(game);
        const u32 heap = func_08B35214(game);
        gt_libc_page_heap_heap_lock(game, heap);
        const Ptr<Object_08B2F1B4> block_slot = address_of(object->block_slot);
        const u32 old_block = block_slot->block;
        put(game, frame.at(0x10u), 0u);
        platform::get_memory_block_address(game, old_block, frame.at(0x10u));
        free_memory_block_2(game, block_slot);
        const s32 started = platform::net_adhoc_matching_start(game, object->matching_id, config->f28, first, config->f30, second, config->f38, config->f3C);
        if (started < 0) {
            const u32 block = allocate_memory_block(game, 0x4C00u, 0u);
            block_slot->block = block;
        } else {
            func_08B35220(game, word(game, frame.at(0x10u)), 0x4C00u);
        }
        gt_libc_page_heap_heap_unlock(game, heap);
        func_08B2E0A4(game, previous);
        if (started >= 0) {
            if (config->kind == 1u) {
                const u32 key_low = word(game, object + 0xA0u);
                const u32 key_high = word(game, object + 0xA4u);
                object->member_slots[14u].f88 = 0u;
                put(game, object + 0x928u, key_low);
                put(game, object + 0x92Cu, key_high);
                put(game, object + 0x930u, 0u);
            } else {
                object->member_slots[14u].f88 = 0xFFFFFFFFu;
            }
            if (set_entry_count(game, object, config->entry_count) != 0u) {
                object->f7 = config->f40;
                object->send_count = config->f4;
                if (config->kind == 1u) notify_event_with_buffer(game, object);
                return 1u;
            }
        }
        stop_adhoc_matching(game, object);
        return 0u;
    }();
    gt_libc_page_heap_heap_unlock(game, lock);
    return loaded;
}

// A read/write request at the 64-bit offset: with the caller's direct byte (entry sp +0) it goes to 0x08B30538; otherwise 0x08B2F704 is
// asked first, then a message built on the stack is sent on the handle at self+0xC and the offset noted in the first free of 16 slots at
// self+0x95B8. The caller's word at entry sp +4 points to a byte set when the send answers 0x80410818 and `flag` is clear.
GT_FUNCTION(0x08B30660u, send_matching_data, Word, (Game &game, Ptr<Object_08B2F44C> self, u32, u32 low, u32 high, Ptr<u8> data, u32 size, u32 extra, u32 flag_word)) {
    VariableFrame frame(game, 0x60u);
    const Frame slots(game, 0u);  // the fixed frame again, as the type that the saved registers take
    const SavedAndReloaded saved(
        game, slots,
        {{30u, 0x4Cu}, {22u, 0x48u}, {21u, 0x44u}, {20u, 0x40u}, {19u, 0x3Cu}, {18u, 0x38u}, {31u, 0x50u}, {17u, 0x34u}, {16u, 0x30u}});
    u32 flag = flag_word & 0xFFu;
    const u32 handle = self->matching_id;
    const Ptr<u8> done = word(game, frame.at(0x64u));
    put(game, frame.at(0x18u), extra);
    put(game, frame.at(0x10u), low);
    put(game, frame.at(0x14u), high);
    const u32 direct = u8_at(game, frame.at(0x60u));
    if (signed_of(handle) < 0) return 0u;
    u32 second = 0u;
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    if ((low & 1u) != 0u) {
        second = 0xFFFFFFFFu;
        put(game, frame.at(8u), 0xFFFFFFFFu);
        put(game, frame.at(0xCu), 0xFFFFFFFFu);
        put(game, frame.at(0x10u), low & ~1u);
        put(game, frame.at(0x14u), high);
    } else if (self->is_enabled == 0u) {
        const u32 next_low = word(game, self + 0xA8u);
        const u32 next_high = self->mac_address.fC;
        put(game, frame.at(8u), low);
        put(game, frame.at(0xCu), high);
        put(game, frame.at(0x10u), next_low);
        put(game, frame.at(0x14u), next_high);
    }
    const u32 position = word(game, frame.at(0x10u));
    const bool fits = signed_of(size) < 0x401;
    VisibleRegisters visible(game);
    visible.set(0u, position);
    visible.set(2u, self);
    visible.set(3u, flag);
    visible.set(4u, size);
    visible.set(5u, data);
    visible.set(6u, done);
    visible.set(8u, frame.at(0u));
    if (direct != 0u) {
        if (!fits) return 0u;
        return queue_data_in_free_slot(game, self, second, position, word(game, frame.at(0x14u)), data, size, word(game, frame.at(0x18u)));
    }
    const u32 position_high = word(game, frame.at(0x14u));
    if (flag != 0u) flag = fits ? 1u : 0u;
    visible.set(1u, position_high);
    visible.set(3u, flag);
    // 0x08B2F704 reads its arguments from the registers
    if (call_address(game, 0x08B2F704u, {self, second, position, position_high}).v0 != 0u) {
        if (flag == 0u) return 0u;
        return queue_data_in_free_slot(game, self, later_argument(game, 1u), position, position_high, data, size, word(game, frame.at(0x18u)));
    }
    const u32 mode = word(game, frame.at(0x18u));
    const Ptr<Object_08B30660_message> message = frame.alloca_bytes(size, 0x2Au, 4u);  // from here on the callees run below the message
    const u32 key_low = word(game, frame.at(8u));
    message->mode = mode;
    const u32 key_high = word(game, frame.at(0xCu));
    message->f4 = key_low;
    message->f8 = key_high;
    const u32 length = size + 0xCu;
    visible.set(1u, length);
    put(game, frame.at(0u), word(game, frame.at(0x10u)));
    put16(game, frame.at(4u), u16_at(game, frame.at(0x14u)));
    gt_libc_memcpy(game, address_of(message->fC), data, size);
    const GuestResult sent = call_address(game, platform::stub::net_adhoc_matching_send_data, {self->matching_id, frame.at(0u), length, message});
    if (signed_of(sent.v0) < 0) {
        if (sent.v0 != 0x80410818u) return 0u;
        if (flag != 0u) {
            return queue_data_in_free_slot(game, self, sent.a1, word(game, frame.at(0x10u)), word(game, frame.at(0x14u)), data, size, word(game, frame.at(0x18u)));
        }
        if (done != 0u) *done = 1u;
        return 0u;
    }
    if (flag != 0u) gt_libc_page_heap_heap_lock(game, self + 0x8FCu);
    for (u32 index = 0u; index != 0x10u; ++index) {
        const Ptr<Object_08B30660_slot> slot = address_of(self->slots[index]);
        if ((slot->key_low | slot->key_high) != 0u) continue;
        const u32 noted_low = word(game, frame.at(0x10u));
        const u32 noted_high = word(game, frame.at(0x14u));
        slot->key_low = noted_low;
        slot->key_high = noted_high;
        break;
    }
    if (flag != 0u) gt_libc_page_heap_heap_unlock(game, self + 0x8FCu);
    return 1u;
}

// 0x08B31328 (a0 = the object, a1 = a 6-byte record): the record's word at +0 and its bytes at +4 and +5 are packed into the frame; for each
// of the object's entries (count at +0x8F8) 0x08B2F948 gives the entry, its text is copied to frame + 0x28 by 0x08B79A88 when its word at +4
// is set, and 0x08B30660 is called with the packed record. Returns 0 when the loop ran, else the packed word.
GT_FUNCTION(0x08B31328u, send_shared_objects_to_address, Void, (Game &game, Ptr<Object_08B2F44C> object, Ptr<u8> record)) {
    GT_FRAME(0x150u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_0880D054_2, local_28, 0x28u);
    u32 packed = 0u;
    for (u32 i = 0u; i < 4u; ++i) packed |= static_cast<u32>(record[i]) << (i * 8u);
    const u32 byte5 = record[5u];
    const u32 byte4 = record[4u];
    u32 count = object->entry_count;
    put(game, frame.at(0x14u), 0u);
    local_10 = packed;
    put8(game, frame.at(0x14u), byte4);
    put8(game, frame.at(0x15u), byte5);
    if (static_cast<s32>(count) <= 0) return;
    u32 index = 0u;
    bool more = true;
    while (more) {
        const Ptr<Object_08B31328_entry> entry = func_08B2F948(game, object, index);
        const u32 has_text = entry->has_text;
        ++index;
        if (has_text != 0u) {
            put(game, frame.at(0x18u), entry->f0);
            put(game, frame.at(0x1Cu), entry->has_text);
            const u32 high = entry->fA4;
            const u32 low = entry->low;
            put(game, frame.at(0x24u), high);
            put(game, frame.at(0x20u), low);
            gt_libc_memcpy(game, &local_28, address_of(entry->text), entry->has_text);
            const Ptr<Object_08B31328_length> length = word(game, frame.at(0x1Cu));
            const u32 first = local_10;
            const u32 second = word(game, frame.at(0x14u));
            local_0 = 1u;
            local_4 = 0u;
            send_matching_data(game, object, entry + 0xA8u, first, second, frame.at(0x18u), length + 0x10u, 3u, 1u);
            count = object->entry_count;
        }
        more = static_cast<s32>(index) < static_cast<s32>(count);
    }
}

// stArray_fill_class with other constants:
GT_FUNCTION(0x08B315F4u, func_08B315F4, Word, (Game &game, u32, u32 selector, Ptr<Object_08B2F5D0_1> first, u32 second, Ptr<Object_08B30A6C_4> third)) {
    return handle_matching_event(game, g_event_matcher, selector, first, second, third);
}

// For 0x20 slots at +0x12B0 (stride 0x418): lock a mutex, either poll the slot's descriptor or run
// a timed wait until done or ten failures, clearing the slot and unlocking each time.
GT_FUNCTION(0x08B31600u, send_pending_slots, Void, (Game &game, Ptr<Object_08B2F44C> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 mutex = self + 0x8FCu;
    u32 slot = self + 0x12B0u;
    for (u32 i = 0u; i < 0x20u; i += 1u, slot += 0x418u) {
        const Ptr<Object_08B31600_field> entry = slot + 8u;
        if (word(game, slot + 0x410u) == 0u) continue;
        if (func_08B2F704(game) != 0u) continue;
        const u32 low = word(game, slot + 0x8u);
        const u32 high = word(game, slot + 0xCu);
        const u32 data = slot + 0x10u;
        const Ptr<u8> size = word(game, slot + 0x410u);
        const u32 extra = word(game, slot + 0x414u);
        const u32 flag_address = frame.at(0x10u);
        local_4 = flag_address;
        put8(game, flag_address, 0u);
        local_0 = 0u;
        if (send_matching_data(game, self, 0u, low, high, data, size, extra, 0u) != 0u) {
            gt_libc_page_heap_heap_lock(game, mutex);
            entry->f0 = 0u;
            entry->f4 = 0u;
            gt_libc_memset(game, slot + 0x10u, 0u, 0x400u);
            entry->f408 = 0u;
            entry->f40C = 0u;
            entry->f410 = 0u;
            gt_libc_page_heap_heap_unlock(game, mutex);
        } else {
            gt_libc_page_heap_heap_lock(game, mutex);
            if (u8_at(game, frame.at(0x10u)) == 0u) {
                const u32 failures = word(game, slot + 0x418u) + 1u;
                put(game, slot + 0x418u, failures);
            }
            if (static_cast<s32>(word(game, slot + 0x418u)) >= 0xA) {
                entry->f0 = 0u;
                entry->f4 = 0u;
                gt_libc_memset(game, slot + 0x10u, 0u, 0x400u);
                entry->f408 = 0u;
                entry->f40C = 0u;
                entry->f410 = 0u;
            }
            gt_libc_page_heap_heap_unlock(game, mutex);
        }
    }
}

GT_FUNCTION(0x08B31950u, func_08B31950, Word, (Game &game, Ptr<Object_08B31950>, Ptr<u8> result_flag)) {
    *result_flag = 1u;
    return 1u;
}

// 0x08930844: 0x089306DC(1, 0); v0 = its result.
// 0x08A1C0FC: 0x08B2D584(), then v0 = 0.
// 0x08AE30C0 (a0 = object, a1 = second argument): 0x08ADA9A0(signed half at a0+0x1C, a1), then
// v0 = the unsigned byte at the record it answers.
// 0x08B31960: platform::wlan_get_switch_state(); the `xori v0, v0, 1; sltiu v0, v0, 1` pair answers v0 == 1.
GT_FUNCTION(0x08B31960u, Class_08CDA730_is_wlan_switch_on, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 answer = platform::wlan_get_switch_state(game);
    return answer == 1u ? 1u : 0u;
}

GT_FUNCTION(0x08B31984u, func_08B31984, Word, (Game &game)) {
    return g_network_mode;
}

GT_FUNCTION(0x08B31990u, func_08B31990, Word, (Game &game)) {
    constexpr u32 kNetMode = &g_network_mode; return word(game, kNetMode) == 2u ? 1u : 0u; }

// func_08B319A4 / func_08B31990() -> whether the global mode at 0x08D69168 is 1 / 2.
GT_FUNCTION(0x08B319A4u, func_08B319A4, Word, (Game &game)) {
    constexpr u32 kNetMode = &g_network_mode; return word(game, kNetMode) == 1u ? 1u : 0u; }

// func_08B319B8(this, flag): with flag, the 9 bytes +0xC.. cleared and libc_strncpy(this + 0xC, flag, 9) (tail call).
GT_FUNCTION(0x08B319B8u, func_08B319B8, Void, (Game &game, Ptr<Object_08B319B8> self, Ptr<u8> src)) {
    if (src == 0u) return;
    for (u32 k = 0u; k < 9u; ++k) self->fC[k] = 0u;
    libc_strncpy(game, address_of(self->fC[0u]), src, 9u);
}

// 0x08B319FC: an import status (platform::net_adhocctl_get_state(sp)) maps to 0 (anything but 0x80410B08 on failure, a zero word), 3 (0x80410B08)
// or from the word it filled: 1, 2, 4 for other nonzero values.
GT_FUNCTION(0x08B319FCu, get_adhoc_state, Word, (Game &game)) {
    GT_FRAME(0x20u);
    const s32 status = platform::net_adhocctl_get_state(game, frame.at(0u));
    u32 result = 0u;
    if (status < 0) {
        if (static_cast<u32>(status) == 0x80410B08u) result = 3u;
    } else {
        const u32 kind = word(game, frame.at(0u));
        if (kind == 1u) {
            result = 1u;
        } else if (kind == 2u) {
            result = 2u;
        } else if (kind != 0u) {
            result = 4u;
        }
    }
    return result;
}

// 0x08B32138 (a1 = the output): platform::net_adhocctl_get_parameter(sp) answers a status; a negative one leaves v0 = 0. Otherwise the word at
// sp goes to the output, the words at sp + 4 and sp + 8 to +4 and +8, the word at sp + 0x8C to +0xC and the two bytes
// at sp + 0x90 to +0x10 and +0x11 (the `lwl`/`lwr` and `swl`/`swr` pairs are aligned copies), and v0 = 1.
GT_FUNCTION(0x08B32138u, get_adhoc_parameters, Word, (Game &game, u32, Ptr<Object_08B32138_1> out)) {
    GT_FRAME(0xB0u);
    const s32 status = platform::net_adhocctl_get_parameter(game, frame.at(0u));
    if (status < 0) {
        return 0u;
    }
    const u32 first = frame.at(0u);
    const Ptr<Object_08B32138_second> second = first + 0x4u;
    const Ptr<Object_08B32138_out_second> out_second = address_of(out->f4);
    const Ptr<Object_08B32138_out_tail> out_tail = address_of(out->fC);
    out->f0 = word(game, first);
    out_second->f0 = second->f0;
    out_second->f4 = second->f4;
    out_tail->f0 = word(game, frame.at(0x8Cu));
    out_tail->f4 = u8_at(game, frame.at(0x90u));
    out_tail->f5 = u8_at(game, frame.at(0x91u));
    return 1u;
}

GT_FUNCTION(0x08B322C4u, func_08B322C4, Void, (Game &)) {
}

// Sets the status fields from the error code and the mode; answers 2.
GT_FUNCTION(0x08B32394u, set_status_from_error, Word, (Game &game, Ptr<Object_08B32394> self, u32 mode, u32 error)) {
    if (error != 0u) {
        if (error == 0x80410B03u) self->f4 = 0u;
        self->error_code = error;
        self->f4 = 0u;
    }
    if (mode == 3u) self->f4 = 2u;
    return 2u;
}

// func_08ACCDB4 with other constants:
GT_FUNCTION(0x08B323CCu, func_08B323CC, Word, (Game &game, u32 first, u32 second, Ptr<Object_08B32394> object)) {
    return set_status_from_error(game, object, first, second);
}

// 0x08B32598 (a0 = object): constructor — vtable 0x08CDA730, the base at 0x08B3252C, 0x08B31918(object + 0x18), vtable
// 0x08CDA7A8, then a tail call of 0x08B64654(object).
GT_FUNCTION(0x08B32598u, Class_08CDA730_destroy_and_free, Void, (Game &game, Ptr<Object_08B31950> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDA730;
        Class_08CDA730_shut_down_network(game, self);
        free_memory_block_3(game, address_of(self->adhoc_stack));
        self->method_table = methods_08CDA7A8;
    }
    operator_delete(game, self);
}

// 0x212 (0x08B327AC, a0 = object, a1 = a kind): a repeat of the kind recorded at 0x08D69168 answers 1 at once; otherwise
// 0x08B324CC runs and kind 0 takes 0x08B2DBF0 with the word at 0x08CE0C80, kind 1 / 2 ask 0x08B322CC / 0x08B3265C about
// the object (0 answers 0), anything else (and a positive answer) runs 0x08B2DC70, raises 0x08CE0C80 to the signed
// maximum with 0xDE as 0x08B2DBF0's argument and records the kind. v0 = 1 or 0.
GT_FUNCTION(0x08B327ACu, Class_08CDA730_switch_network_mode, Word, (Game &game, Ptr<Object_08B31950> self, u32 kind)) {
    GT_FRAME(0x10u);
    if (g_network_mode == kind) {
        return 1u;
    }
    terminate_by_network_state(game, self);
    u32 result = 1u;
    bool proceed = false;
    if (kind == 0u) {
        set_clock_frequency(game, g_network_clock_frequency);
    } else if (kind == 1u) {
        if (start_service_2(game) != 0u) {
            proceed = true;
        } else {
            result = 0u;
        }
    } else if (kind == 2u) {
        if (initialize_adhoc_network(game, self) == 0u) {
            result = 0u;
        } else {
            proceed = true;
        }
    } else {
        proceed = true;
    }
    if (proceed) {
        const s32 value = static_cast<s32>(func_08B2DC70(game));
        const s32 current = static_cast<s32>(g_network_clock_frequency);
        g_network_clock_frequency = static_cast<u32>(value < current ? current : value);
        set_clock_frequency(game, 0xDEu);
        g_network_mode = kind;
        result = 1u;
    }
    return result;
}

// 0x08B32880: vtable 0x08CDA730, zero words +4 and +8, block = allocate(0x2C00); bytes +0xC..+0x14 = 0; +0x18 = block; v0 = block.
GT_FUNCTION(0x08B32880u, Class_08CDA730_construct, Word, (Game &game, Ptr<Object_08B31950> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDA730;
    self->f4 = 0u;
    self->f8 = 0u;
    const u32 block = allocate_memory_block_2(game, 0x2C00u);
    for (u32 offset = 0xCu; offset <= 0x14u; ++offset) put8(game, self + offset, 0);
    self->adhoc_stack.block = block;
    return block;
}

// ---- 0x08B32950: self = a0; *self = 0x08CDA730; 0x08B3252C(self); 0x08B31918(self + 0x18); *self = 0x08CDA7A8;
// v0 = 0x08CDA7A8. ----
GT_FUNCTION(0x08B32950u, shut_down_network_and_free_memory, Word, (Game &game, Ptr<Object_08B32950> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDA730;
        Class_08CDA730_shut_down_network(game, pointer_cast<Object_08B31950>(self));
        free_memory_block_3(game, address_of(self->memory_block));
    }
    self->method_table = methods_08CDA7A8;
    return methods_08CDA7A8;
}

// ---- 0x08B32994: vtable 0x08CDA730; 0x08B3252C(this); 0x08B31918(this + 0x18); vtable 0x08CDA7A8; v0 = it. ----
GT_FUNCTION(0x08B32994u, Class_08CDA730_destroy, Word, (Game &game, Ptr<Object_08B31950> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDA730;
    Class_08CDA730_shut_down_network(game, self);
    free_memory_block_3(game, address_of(self->adhoc_stack));
    self->method_table = methods_08CDA7A8;
    return methods_08CDA7A8;
}

GT_FUNCTION(0x08B32A34u, func_08B32A34, Void, (Game &)) {
}

// Address of the static table for index 0, else null.
GT_FUNCTION(0x08B32A3Cu, func_08B32A3C, Word, (Game &, u32 index)) {
    return index != 0u ? 0u : (&g_static_object_slot_0).address;
}

// The global pointer for index 0, else null.
GT_FUNCTION(0x08B32A54u, func_08B32A54, Word, (Game &game, u32 index)) {
    return index != 0u ? 0u : g_08CE0C8C;
}

GT_FUNCTION(0x08B32A6Cu, func_08B32A6C, Void, (Game &)) {
}

// Type 0x48 has its own handler; the rest take the general one.
GT_FUNCTION(0x08B32A74u, copy_string_for_type_48, Word, (Game &game, u32 type, Ptr<u8> dst, u32 count)) {
    if (type == 0x48u) {
        return libc_strncpy(game, dst, text_08CB54B8, count);
    } else {
        return func_08B219A0(game, type, dst, count);
    }
}

GT_FUNCTION(0x08B32B08u, Class_08CDA820_destroy, Word, (Game &game, Ptr<Object_08B32A98> self)) {
    self->method_table = methods_08CDA820;
    return func_08B22D14(game, pointer_cast<Object_08B22C04>(self));
}

GT_FUNCTION(0x08B32B18u, func_08B32B18, Word, (Game &game, Ptr<Object_08B32A98> self)) {
    self->method_table = methods_08CDA820;
    return func_08B22D14(game, pointer_cast<Object_08B22C04>(self));
}

GT_FUNCTION(0x08B32B28u, Class_08CDA820_destroy_and_free, Void, (Game &game, Ptr<Object_08B32A98> self)) {
    self->method_table = methods_08CDA820;
    {
        GT_FRAME(0x10u);
        func_08B22D14(game, pointer_cast<Object_08B22C04>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B32D94u, func_08B32D94, Word, (Game &)) {
    return 0x08B32A74u;
}

GT_FUNCTION(0x08B32EF8u, Class_08CDA840_construct_2, Void, (Game &game, Ptr<Object_08B32EC4> self)) {
    {
        GT_FRAME(0x10u);
        func_08B219B0(game, address_of(self->method_table));
        self->method_table = methods_08CDA840;
    }
    func_08B34DA8(game, address_of(self->f4));
}

GT_FUNCTION(0x08B32F2Cu, func_08B32F2C, Word, (Game &game, Ptr<Object_08B32EC4> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDA840;
        func_08B34DA0(game);
    }
    return func_08B219C0(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B32F64u, Class_08CDA840_destroy, Word, (Game &game, Ptr<Object_08B32EC4> self)) {
    self->method_table = methods_08CDA840;
    {
        GT_FRAME(0x10u);
        func_08B34DA0(game);
    }
    return func_08B219C0(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B32F9Cu, Class_08CDA840_destroy_and_free, Void, (Game &game, Ptr<Object_08B32EC4> self)) {
    self->method_table = methods_08CDA840;
    {
        GT_FRAME(0x10u);
        func_08B34DA0(game);
        func_08B219C0(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// Class_08CDA840_build_id_request_packet(this, source) -> this: a request {3, 18, the 24-bit id +0xC} with the pair {2, byte
// +0x10, byte +0x11} built under source's lock (enter_critical_section / leave_critical_section on +0x4), then handed to
// build_packet(this, 0, &pair, &request, 0).
GT_FUNCTION(0x08B32FDCu, Class_08CDA840_build_id_request_packet, Word, (Game &game, Ptr<Object_08B32EC4> self, Ptr<Object_08B32FDC_1> source)) {
    GT_FRAME(0xC0u);
    (void)enter_critical_section(game, address_of(source->critical_section));
    const u32 id = source->id;
    const u32 a = source->f10;
    const u32 b = source->f11;
    put16(game, frame.at(38u), 2u);
    put16(game, frame.at(40u), static_cast<u16>(a));
    put16(game, frame.at(2u), 3u);
    put16(game, frame.at(42u), static_cast<u16>(b));
    put8(game, frame.at(4u), 18u);
    put8(game, frame.at(6u), static_cast<u8>(id >> 8));
    put8(game, frame.at(7u), static_cast<u8>(id >> 16));
    put8(game, frame.at(5u), static_cast<u8>(id));
    (void)leave_critical_section(game, address_of(source->critical_section));
    (void)build_packet(game, pointer_cast<Object_08B215B8>(self), 0u, frame.at(36u), frame.at(0u), 0u);
    return self;
}

GT_FUNCTION(0x08B330D4u, func_08B330D4, Void, (Game &game)) {
    update_word_pair_locked(game, pointer_cast<Object_08B33080>(&g_id_request_packet));
}

// Calls 0x08B34DA8 on a0, then clears the words at +0x14, +8, +0x10 and the byte at +0xC.
GT_FUNCTION(0x08B331B0u, reset_kind_one_state, Void, (Game &game, Ptr<Object_08B331B0> self)) {
    GT_FRAME(0x10u);
    {
        func_08B34DA8(game, address_of(self->f0));
    }
    self->f14 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
}

// 0x08B33218: platform::ctrl_set_sampling_mode(1) and platform::ctrl_set_sampling_cycle(0) run, then the one-time block at 0x08D691D8: when its word +8 is zero,
// the record {0x08B33534, &block} is built at sp, its byte +0xC is cleared, 0x08B2E314(3, 0), 0x08B2E134(answer) and
// 0x08B1BA54(&block, answer) run (the answer is kept at +8) and 0x08B2E214(answer) finishes.
GT_FUNCTION(0x08B33218u, start_controller_sampling_thread, Void, (Game &game)) {
    GT_FRAME(0x20u);
    platform::ctrl_set_sampling_mode(game, 1u);
    platform::ctrl_set_sampling_cycle(game, 0u);
    const Ptr<Object_08B33218_state> state = pointer_cast<Object_08B33218_state>(&g_controller_sampling_state);
    if (state->f8 != 0u) {
        // `lui $v0, hi(state)` runs before the bnez and nothing overwrites v0 on this path: v0 = 0x08D70000.
        return;
    }
    put(game, frame.at(0u), 0x08B33534u);
    state->fC = 0u;
    put(game, frame.at(4u), state);
    const u32 first = get_ranged_priority(game, 3u, 0u);
    const u32 second = func_08B2E134(game, first);
    const Ptr<u32> third = create_thread_record_without_params(game, frame.at(0u), second);
    state->f8 = third;
    func_08B2E214(game, third);
}

// 0x08B33294: when the word at 0x08D691D8 + 8 exists, flag +0xC, release it twice (the second call reads the slot
// again) and clear it. v0 = 0x00090000 on the empty path, the last call's result otherwise.
GT_FUNCTION(0x08B33294u, stop_and_delete_thread, Void, (Game &game)) {
      // the `lui v0` (relocated HI of 0x08D691D8, carry-adjusted for LO 0x91D8): the early exit answers with it
    const Ptr<u32> object = g_thread_object;
    GT_FRAME(0x10u);
    if (object == 0u) return;
    g_thread_stopped_flag = 1u;
    func_08B2E224(game, object);
    destroy_and_delete_thread(game, g_thread_object);
    g_thread_object = 0u;
}

// Controller polling loop: reads the pad, tracks the headphone-like bit and the analog stick until the stop flag is set.
GT_FUNCTION(0x08B333C8u, poll_controller_loop, Word, (Game &game, Ptr<Object_08B333C8> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 stopped = self->is_stopped;
    if (stopped != 0u) {
        return stopped;
    }
    const Ptr<Object_08B333C8_globals> globals = pointer_cast<Object_08B333C8_globals>(&g_controller_poll_globals);
    u32 last_bit = 1u;
    const u32 pad = frame.at(0x4u);
    u32 stop = 0u;
    do {
        const s32 read = platform::ctrl_read_buffer_positive(game, pad, 1u);
        if (read >= 0) {
            const u32 bit = u16_at(game, frame.at(0xAu)) & 1u;
            if (bit != last_bit) {
                last_bit = bit;
                if (bit == 0u) {
                    local_0 = 1u;
                    if (platform::utility_get_system_param_int(game, 9u, address_of(local_0)) == 0)
                        globals->f10 = local_0 < 1u ? 1u : 0u;
                }
            }
            enter_critical_section(game, pointer_cast<Object_08B2C2C8>(self));
            const u32 buttons = word(game, frame.at(0x8u));
            bool deflected = false;
            if ((buttons & 0x20000u) != 0u) {
                self->f10 = buttons & 0x30000u;
                self->f14 = 0x80u;
                self->f15 = 0x80u;
            } else {
                const u32 x = u8_at(game, frame.at(0xCu));
                const u32 y = u8_at(game, frame.at(0xDu));
                self->f10 = buttons;
                self->f14 = static_cast<u8>(x);
                self->f15 = static_cast<u8>(y);
                deflected = x < 0x40u || x >= 0xC0u || y < 0x40u || y >= 0xC0u;
            }
            leave_critical_section(game, pointer_cast<Object_08B2C2C8>(self));
            if (deflected) func_08B2DBE8(game);
        }
        func_08B330D4(game);
        stop = self->is_stopped;
    } while (stop == 0u);
    return stop;
}

GT_FUNCTION(0x08B33534u, func_08B33534, Word, (Game &game, Ptr<Object_08B333C8> self)) {
    return poll_controller_loop(game, self);
}

GT_FUNCTION(0x08B3353Cu, Class_08CDA860_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD9328_construct_2(game, self);
    *self = methods_08CDA860;
    return methods_08CDA860;
}

GT_FUNCTION(0x08B3356Cu, Class_08CDA860_construct_2, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD9328_construct_2(game, self);
    *self = methods_08CDA860;
}

GT_FUNCTION(0x08B3359Cu, func_08B3359C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDA860;
    return func_08B1A76C(game, self);
}

GT_FUNCTION(0x08B335ACu, Class_08CDA860_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDA860;
    return func_08B1A76C(game, self);
}

GT_FUNCTION(0x08B335BCu, Class_08CDA860_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDA860;
    {
        GT_FRAME(0x10u);
        func_08B1A76C(game, self);
    }
    operator_delete(game, self);
}

// Class_08CDA860_wait_until_umd_ready() -> 1: delay_briefly() while func_08C7B128(32) is non-zero.
GT_FUNCTION(0x08B335F0u, Class_08CDA860_wait_until_umd_ready, Word, (Game &game)) {
    GT_FRAME(0x10u);
    while (platform::umd_wait_drive_stat(game, 32u) != 0) (void)delay_briefly(game);
    return 1u;
}

GT_FUNCTION(0x08B33624u, notify_umd_listeners, Word, (Game &game, u32, u32 notified_value)) {
    GT_FRAME(0x10u);
    {
        const u32 value = notified_value;
        Ptr<Object_08B33624_node> node = g_umd_listeners;
        g_umd_notify_value = value;
        for (; node != 0u; node = node->next) {
            const Ptr<Object_08B33624_listener> listener = node->listener;
            const u32 handler = listener->handler;
            if (handler != 0u) call_pointer(game, handler, {value, listener->context});
        }
        return 0u;
    }
}

// --- 0x08B33688: creates a subsystem once (the handle sits at 0x08D69208) and starts it ---------------------------------------
GT_FUNCTION(0x08B33688u, register_umd_callback_once, Void, (Game &game)) {
    u32 created;
    {
        GT_FRAME(0x10u);
        const s32 existing = static_cast<s32>(g_umd_callback_handle);
        if (existing > 0) return;
        const u32 handle = platform::umd_get_drive_stat(game);
        g_umd_notify_value = handle;
        created = create_callback_on_owner_thread(game, text_08CB54DC, 0x08B33624u, 0u);
        g_umd_callback_handle = created;
    }
    platform::umd_register_callback(game, created);
}

// ---- 0x08B336F0: when the word at 0x08D69208 is positive, platform::umd_unregister_callback(it) and platform::delete_callback(it), then clear it. ----
GT_FUNCTION(0x08B336F0u, unregister_umd_callback, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 count = g_umd_callback_handle;
    if (static_cast<s32>(count) <= 0) {
        return;
    }
    platform::umd_unregister_callback(game, count);
    platform::delete_callback(game, g_umd_callback_handle);
    g_umd_callback_handle = 0u;
}

GT_FUNCTION(0x08B33730u, func_08B33730, Word, (Game &game)) {
    return g_umd_notify_value;
}

GT_FUNCTION(0x08B3377Cu, func_08B3377C, Void, (Game &game)) {
    const u32 answer = g_umd_drive_counter - 1u;
    g_umd_drive_counter = answer;
}

// 0x08B33790 (a0 = a parameter or zero): a guarded wait loop over platform::umd_check_medium(1) / platform::umd_wait_drive_stat(2) / platform::umd_activate(1,
// 0x08CB54E0) / platform::umd_wait_drive_stat(0x20) / platform::umd_get_disc_info(sp, 8) / platform::getstat(a0, sp+8) / platform::umd_replace_prohibit / platform::umd_wait_drive_stat(4), with the
// flag at 0x08D69210 and the counter at 0x08D6920C. A counter that was not 1 answers the relocated `lui`'s own value
// (0x08D70000); a missing a0 when the event bit 0x10 is set answers 0x10; the end of the loop answers 0.
GT_FUNCTION(0x08B33790u, activate_umd_drive, Void, (Game &game, Ptr<u8> argument_value)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 counter = g_umd_drive_counter + 1u;
    g_umd_drive_counter = counter;
    if (counter != 1u) {
        return;
    }
    for (;;) {
        if (platform::umd_check_medium(game) == 0 && platform::umd_wait_drive_stat(game, 2u) != 0) continue;
        if (g_umd_drive_is_ready == 0u) {
            if (platform::umd_activate(game, 1, text_08CB54E0) != 0) continue;
            g_umd_drive_is_ready = 1u;
        }
        if (platform::umd_wait_drive_stat(game, 0x20u) != 0) continue;
        local_0[0] = 8u;
        if (platform::umd_get_disc_info(game, address_of(local_0[0])) != 0) continue;
        if ((local_0[1] & 0x10u) != 0u) {
            if (argument_value == 0u) {
                return;
            }
            if (platform::getstat(game, argument_value, frame.at(8u)) == 0) {
                if (platform::umd_replace_prohibit(game) != 0) continue;
                return;
            }
        }
        if (platform::umd_wait_drive_stat(game, 4u) != 0) continue;
        return;
    }
}

// Looks a0 up in the table at 0x08D69220, whose length is the word at 0x08D6925C. v0 = -1 when the length is not positive or
// a0 is not found; 0 when a0 is the word at 0x08D6921C; otherwise the 1-based position of a0. v1 = the word at 0x08D6921C, or
// the address after the last entry read.
GT_FUNCTION(0x08B33898u, find_key_position, Word, (Game &game, u32 key)) {
    const u32 count = g_tracked_file_count;
    if (static_cast<s32>(count) <= 0) {
        return 0xFFFFFFFFu;
    }
    const u32 first = table_tracked_file_handles[0u];
    if (key == first) {
        return 0u;
    }
    u32 position = 0u;
    Ptr<u32> pointer = table_key_positions;
    for (;;) {
        position += 1u;
        if (position == count) {
            position = 0xFFFFFFFFu;
            break;
        }
        const u32 value = *pointer;
        ++pointer;
        if (value == key) break;
    }
    return position;
}

GT_FUNCTION(0x08B33948u, func_08B33948, Void, (Game &game)) {
    platform::umd_wait_drive_stat(game, 0x20u);
}

// 0x08B339FC (object = handle): 0x08B33950(object); non-zero answers with the UMD medium check import platform::umd_cancel_wait_drive_stat
// (sceUmdUser 0x6AF9B50A, no arguments), zero returns 0.
GT_FUNCTION(0x08B339FCu, cancel_drive_wait_if_removed, Word, (Game &game, u32 object)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = remove_table_entry(game, object);
    }
    if (result == 0u) {
        return 0u;
    }
    return platform::umd_cancel_wait_drive_stat(game);
}

// close_handle_with_retry(a0): remove_table_entry(a0), then func_08C7A840(a0) (an import) until it returns 0 or 0x80020323, calling delay_briefly() after each other result.
GT_FUNCTION(0x08B33A24u, close_handle_with_retry, Word, (Game &game, u32 handle)) {
    GT_FRAME(0x10u);
    (void)remove_table_entry(game, handle);
    u32 result;
    for (;;) {
        result = platform::close(game, handle);
        if (result == 0u || result == 0x80020323u) break;
        (void)delay_briefly(game);
    }
    return result;
}

GT_FUNCTION(0x08B33ACCu, run_if_handle_in_table, Void, (Game &game, u32 object)) {
    u32 answer = 0u;
    {
        GT_FRAME(0x10u);
        answer = is_handle_in_table(game, object);
    }
    if (answer == 0u) return;
    func_08B33948(game);
}

// open_tracked_file(path = a0, flags = a1, mode = a2): sceIoOpen (platform::open) with bookkeeping. `tracked` = compare_string_prefix(path, D_08CB54E8, 6) == 0 (the path starts with that 6-byte prefix). Each round: wait_until_not_busy(), func_08B33948() when tracked, the open. Untracked: a non-zero func_08B2DE00() turns the answer into 0x80020321 and ends; otherwise the answer is returned as it is. Tracked: a negative answer other than 0x8002012F starts another round, 0x8002012F ends; a non-negative one is appended, under the lock D_08D69214 (enter_critical_section / leave_critical_section), to the table D_08D6921C (count D_08D6925C) and returned.
// Branches the routes do not take (checked against the asm by hand): an untracked path (func_08B2DE00 and the answer 0x80020321), a negative handle (the retry round, and the end on 0x8002012F): every compared case is a tracked open that succeeds and is appended to the table.
GT_FUNCTION(0x08B33C0Cu, open_tracked_file, Word, (Game &game, Ptr<u8> path, u32 flags, u32 mode)) {
    GT_FRAME(0x30u);
    const bool tracked = compare_string_prefix(game, path, text_08CB54E8, 6u) == 0u;
    u32 handle;
    for (;;) {
        wait_until_not_busy(game);
        if (tracked) (void)func_08B33948(game);
        handle = platform::open(game, path, flags, mode);
        if (!tracked) {
            if (func_08B2DE00(game) != 0u) {
                handle = 0x80020321u;
                break;
            }
        }
        if (signed_of(handle) >= 0) {
            if (tracked) {
                enter_critical_section(game, &g_tracked_file_table_lock);
                const u32 count = g_tracked_file_count;
                table_tracked_file_handles[count] = handle;
                g_tracked_file_count = count + 1u;
                leave_critical_section(game, &g_tracked_file_table_lock);
            }
            break;
        }
        if (!tracked || handle == 0x8002012Fu) break;
    }
    return handle;
}

// 0x08B33D3C (a0 = destination, a1 = source, a2 = length): the 64-byte lines around the source range are written back (the
// partial first and last lines) or invalidated (the whole lines between), then the transfer platform::read is issued until it
// succeeds or the device is no longer busy. v0 = the transfer's status (0x80020321 when it was aborted).
GT_FUNCTION(0x08B33D3Cu, read_file_3, Word, (Game &game, u32 destination, u32 source, u32 length)) {
    GT_FRAME(0x20u);
    const u32 end = source + length;
    const u32 first_line = source & ~63u;
    const u32 inner_start = (source + 63u) & ~63u;
    const u32 inner_end = end & ~63u;
    const u32 outer_end = (end + 63u) & ~63u;
    if (first_line < inner_start) platform::dcache_writeback_invalidate_range(game, first_line, 0x40u);
    if (inner_start < inner_end) platform::dcache_invalidate_range(game, inner_start, inner_end - inner_start);
    if (inner_end < outer_end) platform::dcache_writeback_invalidate_range(game, inner_end, 0x40u);
    u32 status = 0u;
    for (;;) {
        wait_until_not_busy(game);
        run_if_handle_in_table(game, destination);
        status = platform::read(game, destination, source, length);
        const bool busy = is_handle_in_table(game, destination) != 0u;
        if (!busy && func_08B2DE00(game) != 0u) {
            status = (0x8002u << 16) | 0x321u;  // 0x80020321: lui + ori
            break;
        }
        if (static_cast<s32>(status) >= 0 || !busy) break;
    }
    return status;
}

} // namespace gt::game
