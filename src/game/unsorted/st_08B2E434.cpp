// Structured rewrites of functions from 08B2E434 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a 0x6C-byte record on the stack (header 0x6C at sp+0, handle from platform::get_thread_id, filled by platform::refer_thread_status),
// inserts it as a 12-byte row {handle, sp+0x30, sp+0x34 + sp+0x30} at the position ~0x08B2E13C(sp+0x30) in the
// table at 0x08D68DC0 (count at 0x08D68D88), shifting the later rows up, and notifies platform::cpu_resume_intr(s1).
GT_FUNCTION(0x08B2E434u, register_thread_stack_range, Void, (Game &game)) {
    GT_FRAME(0x80u);
    const u32 record = frame.at(0u);
    const u32 first_key = frame.at(0x30u);
    const u32 second_key = frame.at(0x34u);
    gt_libc_memset(game, record, 0u, 0x6Cu);
    put(game, record, 0x6Cu);
    const u32 handle = platform::get_thread_id(game);
    platform::refer_thread_status(game, handle, record);
    const u32 other = platform::cpu_suspend_intr(game);
    const u32 position = ~find_range_index(game, word(game, first_key));
    const u32 count = g_thread_stack_range_count->count;
    if (signed_of(position) < signed_of(count)) {
        for (u32 i = count; signed_of(position) < signed_of(i); --i) {
            const Ptr<Object_08B2E434_from> from = &g_thread_stack_range_table + (i - 1u) * 12u;
            from->fC = from->f0;
            from->f10 = from->f4;
            from->f14 = from->f8;
        }
    }
    const Ptr<Object_08B2E434_row> row = &g_thread_stack_range_table + position * 12u;
    const u32 second = word(game, first_key);
    const u32 third = word(game, second_key);
    row->end = third + second;
    g_thread_stack_range_count->count = count + 1u;
    row->handle = handle;
    row->f4 = second;
    platform::cpu_resume_intr(game, other);
}

// When a0 == 1 and a1 == 0xFFFF, calls 0x08B2EE10 three times with (string, 2, slot) for 0x08D69124/0x100,
// 0x08D69110/0x101 and tail-calls it for 0x08D690FC/0x102; otherwise returns immediately.
GT_FUNCTION(0x08B2ECF0u, init_static_module_entries, Word, (Game &game, u32 mode, u32 priority)) {
    if (mode != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    {
        GT_FRAME(0x10u);
        init_module_entry(game, &g_network_module_entry_100, 2u, 0x100u);
        init_module_entry(game, &g_network_module_entry_101, 2u, 0x101u);
    }
    return init_module_entry(game, &g_network_module_entry_102, 2u, 0x102u);
}

// Under the lock at self+0x8FC, builds a 0x18-byte descriptor on the stack (0xE, 0, 0, 0, 4, self+0x12A8) and
// calls the callback at self+0x14 with it and self+0x18 when that pointer is set, then unlocks.
GT_FUNCTION(0x08B2F690u, notify_event_with_buffer, Void, (Game &game, Ptr<Object_08B2F44C> self)) {
    const u32 lock = self + 0x8FCu;
    GT_FRAME(0x30u);
    const u32 descriptor = frame.at(0u);
    put(game, frame.at(0x14u), self + 0x12A8u);
    put(game, descriptor, 0xEu);
    put(game, frame.at(0x10u), 4u);
    put(game, descriptor + 4u, 0u);
    put(game, descriptor + 8u, 0u);
    put(game, descriptor + 0xCu, 0u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 callback = self->callback;
    if (callback != 0u) call_pointer(game, callback, {descriptor, self->callback_arg});
    gt_libc_page_heap_heap_unlock(game, lock);
}

// When the byte at self+5 is set, calls 0x08B2F44C(self) and sets the byte at self+6; v0 is 1 on the call path.
GT_FUNCTION(0x08B2FE7Cu, reset_key_if_active, Word, (Game &game, Ptr<Object_08B2F44C> self)) {
    GT_FRAME(0x10u);
    const u32 flag = self->is_enabled;
    u32 result = flag;
    if (flag != 0u) {
        reset_matching_key(game, self);
        result = 1u;
        self->f6 = 1u;
    }
    return result;
}

} // namespace gt::game
