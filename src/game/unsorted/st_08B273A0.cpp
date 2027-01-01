// Structured rewrites of functions from 08B273A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Appends a halfword to the growable array at self: if the write cursor (+0x2C) is below the end
// (+0x24), stores value at it, advances the cursor by 2 and returns 1; otherwise returns 0.
GT_FUNCTION(0x08B273A0u, append_halfword, Word, (Game &game, Ptr<Object_08B272A0> self, u32 value)) {
    const Ptr<Object_08B28090_1> cursor = self->symbol_cursor;
    if (cursor < self->symbol_buffer_end) {
        cursor->index = value;
        self->symbol_cursor = cursor + 2u;
        return 1u;
    } else {
        return 0u;
    }
}

// For each of count 16-byte records at records (key halfword at +0xE), compares the key with the
// halfword at self+0x3C: a match increments the halfword at self+0x3E; otherwise 0x08B27684 runs,
// the key is stored at self+0x3C and, if zero, self+0x3E becomes 1; a non-zero key runs
// 0x08B27474 and 0x08B27444 with (self, key).
GT_FUNCTION(0x08B276BCu, encode_code_length_runs, Void, (Game &game, Ptr<Object_08B272A0> self, Ptr<Object_08B26C84> record, s32 count)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    for (s32 index = 0; index != count; ++index) {
        const u32 key = record->code_length;
        if (self->pending_length == key) {
            const u32 bumped = self->pending_count + 1u;
            self->pending_count = bumped;
        } else {
            flush_pending_run(game, self);
            self->pending_length = key;
            if (key == 0u) {
                self->pending_count = 1u;
            } else {
                func_08B27474(game, self, key);
                count_code_length_symbol(game, self, key);
            }
        }
        ++record;
    }
}

// Adler-32 update: seed packs A in the low half and B in the high half; adds each of count bytes at
// bytes to A then A to B, reducing each sum above 0xFFF0 by 65521. Returns (B << 16) | A.
GT_FUNCTION(0x08B27E80u, update_adler32, Word, (Game &game, u32 seed, u32 pointer, u32 count)) {
    u32 a = seed & 0xFFFFu;
    u32 b = seed >> 16;
    u32 index = 0u;
    while (index != count) {
        const u32 byte = *Ptr<u8>{pointer};
        ++index;
        ++pointer;
        a += byte;
        if (0xFFF0u < a) a += 0xFFFF000Fu;
        b += a;
        if (0xFFF0u < b) b += 0xFFFF000Fu;
    }
    return (b << 16) | a;
}

// Calls 0x08B34888(self), clears the bytes at self+0x28 and self+0x29, then tail-calls
// 0x08B34B24(self).
GT_FUNCTION(0x08B28D94u, clear_flags_locked, Void, (Game &game, Ptr<Object_08ACD404_1> self)) {
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, self);
        self->is_waiting = 0u;
        self->is_pending = 0u;
    }
    RecursiveLock_release(game, self);
}

// Walks the list at 0x08D773F4 (next at +0, item at +4) and calls each item's vtable slot 0x10
// with (item, self); returns the first item whose call is non-zero, or 0.
GT_FUNCTION(0x08B2B118u, find_accepting_listed_object, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B2B118_node> node = g_hook_list_head;
    if (node != 0u) {
        for (;;) {
            const u32 item = node->item;
            if (call_virtual(game, item, 0x10u, {item, self}).v0 != 0u) {
                return item;
            }
            node = node->next;
            if (node == 0u) break;
        }
    }
    return 0u;
}

// Walks the list at 0x08D773F4 (next at +0, item at +4) and calls each item's vtable slot 0x14
// with (item, self, argument); returns the first non-zero result, or 0.
GT_FUNCTION(0x08B2B37Cu, query_listed_objects, Word, (Game &game, u32 self, u32 extra)) {
    Ptr<Object_088A5450> result = 0u;
    GT_FRAME(0x10u);
    Ptr<Object_08B2B37C_node> node = g_hook_list_head;
    if (node != 0u) {
        for (;;) {
            const u32 item = node->item;
            if ((result = call_virtual(game, item, 0x14u, {item, self, extra}).v0) != 0u) return result;
            node = node->next;
            if (node == 0u) break;
        }
    }
    return 0u;
}

// Dispatches on phase: phase 1 with priority 0xFFFF tail-calls 0x08B28D34, phase 0 with priority
// 0xFFFF tail-calls 0x08B28BE0, both with 0x08D68CC8; otherwise returns 0xFFFF.
GT_FUNCTION(0x08B2B434u, init_or_destroy_static_lock_2, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) RecursiveLock_reset(game, &g_locked_counter_lock);
        return;
    }
    if (phase == 0u && priority == 0xFFFFu) func_08B28BE0(game);
}

// Binary search over 12-byte entries at 0x08D68DC0 (count word at 0x08D68D88) for key: returns
// mid when key >= entry[+4] and key < entry[+8], otherwise ~lo (-1 when empty).
GT_FUNCTION(0x08B2E13Cu, find_range_index, Word, (Game &game, u32 key)) {
    const Ptr<Object_08B2E13C_entry> table = &g_thread_stack_range_table;
    u32 hi = g_thread_stack_range_count->count;
    u32 lo = 0u;
    if (static_cast<s32>(hi) <= 0) {
        return 0xFFFFFFFFu;
    }
    for (;;) {
        const u32 mid = static_cast<u32>(static_cast<s32>(hi + lo) >> 1);
        const Ptr<Object_08B2E13C_entry> entry = table + mid * 12u;
        if (key < entry->f4) {
            hi = mid;
        } else {
            if (key < entry->f8) {
                return mid;
            }
            lo = mid + 1u;
        }
        if (!(static_cast<s32>(lo) < static_cast<s32>(hi))) break;
    }
    return ~lo;
}

} // namespace gt::game
