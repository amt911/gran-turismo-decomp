// Functions from 08B34000 on, in address order.
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/machine.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

// --- 0x08B34060: the same for the state at 0x08D69274, plus a registration call -----------------------------------------------
GT_FUNCTION(0x08B34060u, register_memory_stick_callback_once, Void, (Game &game)) {
    GT_FRAME(0x20u);
    const s32 existing = static_cast<s32>(g_memory_stick_callback_handle);
    if (existing > 0) return;
    const u32 created = create_callback_on_owner_thread(game, text_08CB54F0, 0x08B34270u, 0u);
    put(game, frame.at(0u), created);
    g_memory_stick_callback_handle = created;
    platform::devctl(game, text_08CB54FC, 0x02415821u, frame.at(0u), 4, 0u, 0);
}

GT_FUNCTION(0x08B3412Cu, func_08B3412C, Word, (Game &game)) {
    return g_08CE0DA0;
}

// run_static_initializer_2 with other constants:
GT_FUNCTION(0x08B34158u, register_static_power_listener, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    return register_power_listener(game, &g_power_listener_object, 0x08B3419Cu, 0u);
}

// For events in bits 16-19: counts them under a lock and flips the sign of the flag's copy.
GT_FUNCTION(0x08B3419Cu, handle_power_event_2, Void, (Game &game, u32 events)) {
    GT_FRAME(0x20u);
    if ((events & 0xF0000u) == 0u) return;
    GT_LOCAL(Object_08B2C2C8, lock, 0u);
    func_08B34DA8(game, &lock);
    enter_critical_section(game, &lock);
    const u32 count = g_power_mode_event_count + 1u;
    const u32 previous = g_08CE0DA0;
    g_power_mode_event_count = count;
    g_08CE0DA0 = static_cast<s32>(previous) < 0 ? 0u - count : count;
    leave_critical_section(game, &lock);
    func_08B34DA0(game);
}

// 0x08B3433C(out): zeroes out[0..0xC], asks func_08C7A820(0x08CB5504, 0x02425818, &{out+4, 0, 0, 0, 0}, 4, 0, 0)
// (with word(frame+0) pointing at frame+4) and, when it answers 0, copies frame +4, +8, +0x10, +0x14 into
// out +0, +4, +8, +0xC. v0 = the call's answer.
GT_FUNCTION(0x08B3433Cu, get_memory_stick_capacity, Word, (Game &game, Ptr<Object_08B3433C> out)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    out->fC = 0u;
    put(game, frame.at(0u), frame.at(4u));
    for (u32 offset = 4u; offset <= 0x14u; offset += 4u) put(game, frame.at(offset), 0u);
    if ((result = static_cast<u32>(platform::devctl(game, text_08CB5504, 0x02425818u, frame.at(0u), 4, 0u, 0))) != 0u) return result;
    out->f4 = word(game, frame.at(8u));
    out->f0 = word(game, frame.at(4u));
    out->fC = word(game, frame.at(0x14u));
    out->f8 = word(game, frame.at(0x10u));
    return result;
}

// create_mutex_3 with other constants:
GT_FUNCTION(0x08B34490u, create_mutex_2, Word, (Game &game, Ptr<Object_08B34490> self)) {
    self->f24 = 0u;
    self->f20 = 0u;
    return platform::create_lw_mutex(game, self, data_mutex_name, 0x200u, 0, 0u);
}

// create_mutex_3(this): this[0x24] = this[0x20] = 0 and the import sceKernelCreateLwMutex(this, D_08C93B48, 0x200, 0, 0) as the tail call (its results are the stub's).
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
GT_FUNCTION(0x08B344B0u, create_mutex_3, Word, (Game &game, Ptr<Object_08ACD7F4_1> self)) {
    self->f24 = 0u;
    self->f20 = 0u;
    return platform::create_lw_mutex(game, self, data_mutex_name, 0x200u, 0, 0u);
}

GT_FUNCTION(0x08B344D0u, func_08B344D0, Word, (Game &game, u32 mutex)) {
    return platform::delete_lw_mutex(game, mutex);
}

GT_FUNCTION(0x08B344D8u, func_08B344D8, Word, (Game &game, u32 mutex)) {
    return platform::delete_lw_mutex(game, mutex);
}

// lock_recursive_mutex(m) -> the nesting count: a recursive lock built on gt_libc_page_heap_heap_lock (heap_lock) with the owner (raise_thread_priority()) in +0x20
// and the count in +0x24; the owner is set when the count becomes 1.
// Branches the routes do not take (checked against the asm by hand): a nested lock (count != 1: the owner is not stored).
GT_FUNCTION(0x08B344ECu, lock_recursive_mutex, Word, (Game &game, Ptr<Object_08B344EC> m)) {
    GT_FRAME(0x10u);
    const u32 owner = raise_thread_priority(game);
    (void)gt_libc_page_heap_heap_lock(game, m);
    const u32 count = m->recursion_count + 1u;
    m->recursion_count = count;
    if (count == 1u) {
        m->owner = owner;
    }
    return count;
}

// try_lock_mutex(x) -> whether the import platform::try_lock_lw_mutex(x, 1) answered something other than the two error codes -0x7FFDFE35 and -0x7FFDFE3C.
GT_FUNCTION(0x08B3453Cu, try_lock_mutex, Word, (Game &game, u32 mutex)) {
    GT_FRAME(0x10u);
    const u32 result = platform::try_lock_lw_mutex(game, mutex, 1);
    const bool is_error = result + 0x7FFDFE3Cu == 0u || result + 0x7FFDFE35u == 0u;
    return is_error ? 0u : 1u;
}

// unlock_mutex_2(m): the matching unlock: count - 1 stored, gt_libc_page_heap_heap_unlock (heap_unlock) on m, and func_08B2E0A4(owner) (tail call) when it reaches 0.
// Branches the routes do not take (checked against the asm by hand): a nested unlock (count != 0: returns without the tail call).
GT_FUNCTION(0x08B34584u, unlock_mutex_2, Word, (Game &game, Ptr<Object_08B34584> m)) {
    u32 result = 0u;
    const u32 owner = m->owner;
    const u32 count = m->recursion_count - 1u;
    m->recursion_count = count;
    {
        GT_FRAME(0x10u);
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, m));
    }
    if (count != 0u) return result;
    return func_08B2E0A4(game, owner);
}

GT_FUNCTION(0x08B345D8u, try_lock_recursive_mutex, Word, (Game &game, Ptr<Object_08B345D8> self)) {
    GT_FRAME(0x10u);
    const u32 previous_priority = raise_thread_priority(game);
    const u32 locked = try_lock_mutex(game, self);
    if (locked == 0u) {
        func_08B2E0A4(game, previous_priority);
    } else {
        const u32 count = self->recursion_count + 1u;
        self->recursion_count = count;
        if (count == 1u) self->previous_priority = previous_priority;
    }
    return locked;
}

// reset_recursive_lock_record with other constants:
GT_FUNCTION(0x08B3464Cu, reset_record, Word, (Game &game, Ptr<Object_08B3464C> self)) {
    self->f24 = 0xFFFFFFFFu;
    for (u32 offset = 0; offset <= 20u; offset += 4u) put(game, self + offset, 0u);
    self->f18 = 0xFFFFFFFFu;
    self->f1C = 0xFFFFFFFFu;
    self->f20 = 0u;
    return 0xFFFFFFFFu;
}

// reset_recursive_lock_record(this): resets a record: words +0..+0x14 and +0x20 to 0, +0x18, +0x1C and +0x24 to -1.
GT_FUNCTION(0x08B3467Cu, reset_recursive_lock_record, Word, (Game &game, Ptr<Object_08ACD404_1> self)) {
    self->handover_count = 0xFFFFFFFFu;
    for (u32 offset = 0; offset <= 20u; offset += 4u) put(game, self + offset, 0u);
    self->owner_thread = 0xFFFFFFFFu;
    self->id = 0xFFFFFFFFu;
    self->depth = 0u;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B346ACu, func_08B346AC, Void, (Game &)) {
}

GT_FUNCTION(0x08B346B4u, func_08B346B4, Void, (Game &)) {
}

// tail_a1_one rows
GT_FUNCTION(0x08B34880u, func_08B34880, Void, (Game &game, Ptr<Object_08ACD404_1> lock)) {
    acquire_recursive_lock_with_flag(game, lock, 1u);
}

// tail_a1_zero rows
GT_FUNCTION(0x08B34888u, RecursiveLock_acquire, Void, (Game &game, Ptr<Object_08ACD404_1> lock)) {
    acquire_recursive_lock_with_flag(game, lock, 0u);
}

// 0x08B3498C: 0x08B34890(caller's object, 1) — the delay slot sets a1.
GT_FUNCTION(0x08B3498Cu, try_acquire_with_flag, Word, (Game &game, Ptr<Object_08B34890> object)) {
    GT_FRAME(0x10u);
    return try_acquire(game, object, 1u);
}

// Releases one owned lock on `self`; `handover` (low byte) allows handing it to the next owner. Returns the lock result in both words.
GT_FUNCTION(0x08B349C4u, release_recursive_lock_with_handover, DoubleWord, (Game &game, Ptr<Object_08ACD404_1> self, u32 handover)) {
    const u32 handover_flag = handover & 0xFFu;
    GT_FRAME(0x20u);
    const u32 thread = get_current_thread_id_2(game);
    const u32 lock = platform::cpu_suspend_intr(game);
    u32 count = self->depth;
    Ptr<Object_08B34748_answer> waiters = 0u;
    u32 released = 0xFFFFFFFFu;
    u32 failed = 0u;
    if (count == 0u || thread != self->owner_thread) {
        failed = 1u;
    } else {
        count -= 1u;
        self->depth = count;
        if (count == 0u) {
            waiters = self->first_node;
            self->owner_thread = 0xFFFFFFFFu;
            self->first_node = 0u;
            self->last_node = 0u;
            if (waiters == 0u) {
                waiters = self->waiters;
                self->f4 = 0u;
                self->waiters = 0u;
            }
        }
        if (handover_flag != 0u && count == self->handover_count) {
            released = self->id;
            self->handover_count = 0xFFFFFFFFu;
            self->id = 0xFFFFFFFFu;
        }
    }
    platform::cpu_resume_intr(game, lock);
    if (failed != 0u) return pair(1u, 1u);
    u32 result = 1u;
    if (waiters != 0u) {
        const u32 first_handle = raise_thread_priority(game);
        for (;;) {
            const u32 owner_thread = waiters->owner_thread;
            const Ptr<Object_08B34748_answer> next = waiters->next;
            if (thread == owner_thread) {
                result = 0u;
            } else {
                platform::wakeup_thread(game, owner_thread);
            }
            waiters = next;
            if (next == 0u) break;
        }
        if (released == 0xFFFFFFFFu) released = first_handle;
    }
    if (released != 0xFFFFFFFFu) {
        call_address(game, 0x08B2E0A4u, {released});
    }
    return pair(result, result);
}

GT_FUNCTION(0x08B34B1Cu, func_08B34B1C, Word, (Game &game, Ptr<Object_08ACD404_1> self)) {
    return static_cast<u32>(release_recursive_lock_with_handover(game, self, 1u));
}

GT_FUNCTION(0x08B34B24u, RecursiveLock_release, DoubleWord, (Game &game, Ptr<Object_08ACD404_1> self)) {
    return release_recursive_lock_with_handover(game, self, 0u);
}

// pulse_first_waiter(this): between get_current_thread_id_2 and the import stub func_08C7A888 (whose result is handed to the stub func_08C7A8A8 by the final tail call):
// when this[8] is non-zero and get_current_thread_id_2's result equals this[6], the node n = this[2] (if any) is unlinked from the first list (this[2] = n[0],
// this[3] = 0 when that is null), n[0] = 0, and linked at the end of the second one: the old tail this[5] (this[4] when it is null) points to n and
// this[5] = n. last_loaded at the tail call is the last word the original loaded (the stub for func_08C7A8A8 does not set it), so it is reproduced per path.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): this[8] == 0 (the beqz lands on the epilogue, last_loaded = 0), the
// thread id differing from this[6] (the bnel lands on the epilogue with last_loaded = this[6]), this[2] == 0 (the beql lands there too, last_loaded = this[6]), the node
// being the last one (the delay slot of the bnez stores n[0] = 0 into this[2] either way, then this[3] = 0), and this[5] == 0 (the beql's delay slot
// stores the node in this[4]; last_loaded = this[5] = 0). The routes only take non-zero this[8], equal ids, a node with a successor and a non-empty tail.
GT_FUNCTION(0x08B34C1Cu, pulse_first_waiter, Void, (Game &game, Ptr<Object_08ACD404_1> self)) {
    GT_FRAME(0x10u);
    const u32 thread = get_current_thread_id_2(game);
    const u32 flags = platform::cpu_suspend_intr(game);
    // last_loaded at the tail call is whatever the last load left (the import stub does not set it): the word +0x20 (0 on that path), then +0x18, then the tail.
    Ptr<Object_08B34748_answer> last_loaded = self->depth;
    if (last_loaded != 0u) {
        last_loaded = self->owner_thread;
        if (thread == last_loaded) {
            const Ptr<Object_08B34748_answer> node = self->head;
            if (node != 0u) {
                const Ptr<Object_08B34748_answer> next = node->next;
                self->head = next;
                if (next == 0u) self->tail = 0u;
                node->next = 0u;
                last_loaded = self->last_node;
                if (last_loaded == 0u) self->first_node = node;
                else last_loaded->next = node;
                self->last_node = node;
            }
        }
    }
    platform::cpu_resume_intr(game, flags);
}

// move_pending_nodes_to_list(queue): interrupts are suspended (import sceKernelCpuSuspendIntr, flags kept). When the word queue[8] is set and the current thread get_current_thread_id_2() is the owner queue[6]:
// the words queue[2] (head) and queue[3] (tail) are cleared; a non-null head is linked after the last node queue[5] (queue[4] = head when there was none) and queue[5] = the old tail.
// The interrupts resume with a tail call to sceKernelCpuResumeIntr(flags).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the word +0x20 being zero (v0 = 0 to the tail call), a current thread different from the owner at +0x18 (v0 = that word) and a non-null last-node pointer +0x14 (the head stored through it: put(last, head)); the routes always find it null and store the head to +0x10.
GT_FUNCTION(0x08B34CA0u, move_pending_nodes_to_list, Void, (Game &game, Ptr<Object_08ACD404_1> queue)) {
    u32 flags;
    {
        GT_FRAME(0x10u);
        const u32 current = get_current_thread_id_2(game);
        flags = platform::cpu_suspend_intr(game);
        // v0 at the tail call is whatever the last load left (the import stub does not set it): the word +0x20, then +0x18, then +0x14.
        const Ptr<Object_08B34748_answer> answer = queue->depth;
        if (answer != 0u) {
            const Ptr<Object_08B34748_answer> answer_2 = queue->owner_thread;
            if (current == answer_2) {
                const Ptr<Object_08B34748_answer> head = queue->head;
                const Ptr<Object_08B34748_answer> tail = queue->tail;
                queue->head = 0u;
                queue->tail = 0u;
                if (head != 0u) {
                    const Ptr<Object_08B34748_answer> last = queue->last_node;
                    if (last == 0u) queue->first_node = head;
                    else last->next = head;
                    queue->last_node = tail;
                }
            }
        }
    }
    platform::cpu_resume_intr(game, flags);
}

GT_FUNCTION(0x08B34D18u, func_08B34D18, Void, (Game &game, Ptr<Object_08B34D18> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08B34D24u, func_08B34D24, Void, (Game &game, Ptr<Object_08B34D24> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08B34D30u, func_08B34D30, Void, (Game &)) {
}

GT_FUNCTION(0x08B34D38u, func_08B34D38, Void, (Game &)) {
}

// enter_critical_section(count*) -> the count after incrementing it under suspended interrupts; the first increment also records the
// interrupt state in +4.
GT_FUNCTION(0x08B34D40u, enter_critical_section, Void, (Game &game, Ptr<Object_08B2C2C8> self)) {
    GT_FRAME(0x10u);
    const u32 state = platform::cpu_suspend_intr(game);
    const u32 count = self->count + 1u;
    self->count = count;
    if (count == 1u) self->interrupt_state = state;
}

// leave_critical_section(count*): decrements it; when it reaches 0, resumes the interrupt state saved in +4 (tail call).
GT_FUNCTION(0x08B34D80u, leave_critical_section, Void, (Game &game, Ptr<Object_08B2C2C8> self)) {
    const u32 count = self->count - 1u;
    self->count = count;
    if (count != 0u) return;
    platform::cpu_resume_intr(game, self->interrupt_state);
}

GT_FUNCTION(0x08B34DA0u, func_08B34DA0, Void, (Game &)) {
}

GT_FUNCTION(0x08B34DA8u, func_08B34DA8, Void, (Game &game, Ptr<Object_08B2C2C8> self)) {
    func_08B34D24(game, pointer_cast<Object_08B34D24>(self));
}

GT_FUNCTION(0x08B34DB8u, func_08B34DB8, Void, (Game &game, u32 self)) {
    func_08B34D24(game, self);
}

// is_headphone_connected() -> whether the import platform::hprm_is_headphone_exist() answers nonzero.
GT_FUNCTION(0x08B34DC0u, is_headphone_connected, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return platform::hprm_is_headphone_exist(game) != 0u ? 1u : 0u;
}

// 08B35184: walks the global list at 0x08D69408; each node's array gets 08C7A938 per element, then the node's own call.
// v0 is the last callee's answer, or the high half of the list address when the list is empty.
GT_FUNCTION(0x08B35184u, free_all_memory_blocks, Word, (Game &game)) {
    constexpr u32 kHead = &g_memory_block_list_head;
    u32 result = 0x08D70000u;
    {
        GT_FRAME(0x20u);
        Ptr<Object_08B35184_next> node = word(game, kHead);
        if (node != 0u) {
            do {
                const Ptr<Object_08B35184_next> next = node->next;
                if (node->fC != 0u) {
                    Ptr<Object_08B35184_entry> entry = address_of(node->entry);
                    u32 k = 0u;
                    do {
                        const Ptr<Object_08B35184_element> element = entry->element;
                        ++k;
                        ++entry;
                        result = platform::free_memory_block(game, element->memory_block);
                    } while (k < node->fC);
                }
                result = platform::free_memory_block(game, node->memory_block);
                node = next;
            } while (node != 0u);
        }
    }
    return result;
}

GT_FUNCTION(0x08B35214u, func_08B35214, Word, (Game &)) {
    return &g_08D69278;
}

GT_FUNCTION(0x08B35220u, func_08B35220, Void, (Game &game, u32 value, u32 a1)) {
    g_reserved_region_base = value;
    g_reserved_region_size = a1;
}

GT_FUNCTION(0x08B35238u, clear_reserved_region, Void, (Game &game, u32 skip_reset)) {
    if (skip_reset != 0u) return;
    g_reserved_region_base = 0u;
    g_reserved_region_size = 0u;
}

// get_available_memory_size(): v0 = func_08C7A948() - 0x2800, or 0 when that value is below 0x2800 (unsigned).
GT_FUNCTION(0x08B35418u, get_available_memory_size, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 now = platform::max_free_mem_size(game);
    return now < 0x2800u ? 0u : now - 0x2800u;
}

// 0x08B3027C: j 0x08B301C4; nop
// 0x08B35444: j platform::total_free_mem_size; nop  (platform::total_free_mem_size is a `.sceStub.text` entry: SysMemUserForUser import 0xF919F628;
// a0-a3 go to the host HLE implementation unchanged)
GT_FUNCTION(0x08B35444u, func_08B35444, Word, (Game &game)) {
    return platform::total_free_mem_size(game);
}

GT_FUNCTION(0x08B3544Cu, func_08B3544C, Word, (Game &)) {
    return 0u;
}

// Clears the ten words of the object; returns it.
GT_FUNCTION(0x08B35454u, clear_ten_words_2, Void, (Game &game, u32 self)) {
    for (u32 offset = 0x0u; offset < 0x28u; offset += 4u) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08B35484u, func_08B35484, Void, (Game &)) {
}

GT_FUNCTION(0x08B3548Cu, func_08B3548C, Void, (Game &)) {
}

GT_FUNCTION(0x08B35494u, func_08B35494, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B3549Cu, func_08B3549C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B354A4u, func_08B354A4, Void, (Game &game, u32, u32 ptr)) {
    gt_libc_free(game, ptr);
}

// Returns a 0x28-byte structure built by the callee.
GT_FUNCTION(0x08B354ACu, get_cleared_ten_words, Word, (Game &game, Ptr<Object_08B354AC> out)) {
    GT_FRAME(0x40u);
    clear_ten_words_2(game, frame.at(0x0u));
    for (u32 offset = 0u; offset < 0x20u; offset += 0x10u) {
        const u32 x = word(game, frame.at(offset));
        const u32 y = word(game, frame.at(offset + 0x4u));
        const u32 z = word(game, frame.at(offset + 0x8u));
        const u32 w = word(game, frame.at(offset + 0xCu));
        put(game, out + offset, x);
        put(game, out + offset + 0x4u, y);
        put(game, out + offset + 0x8u, z);
        put(game, out + offset + 0xCu, w);
    }
    const u32 high = word(game, frame.at(0x24u));
    const u32 low = word(game, frame.at(0x20u));
    out->high = high;
    out->low = low;
    return out;
}

GT_FUNCTION(0x08B35520u, func_08B35520, Void, (Game &)) {
}

GT_FUNCTION(0x08B35528u, func_08B35528, Void, (Game &)) {
}

// Forwards to 08B35840 with the size rounded up to 4 KiB.
GT_FUNCTION(0x08B35D84u, func_08B35D84, Word, (Game &game, u32 requested_size)) {
    const u32 size = (requested_size + 0xFFFu) & ~0xFFFu;
    return static_cast<u32>(gt_libc_memalign(game, 0x1000u, size));
}

// Passes on the difference between a callee result and a0.
GT_FUNCTION(0x08B35DB4u, allocate_all_but_reserve, Word, (Game &game, u32 base)) {
    u32 distance = 0u;
    {
        GT_FRAME(0x10u);
        distance = get_available_memory_size(game) - base;
    }
    return static_cast<u32>(gt_libc_malloc(game, distance));
}

GT_FUNCTION(0x08B35E30u, func_08B35E30, Word, (Game &game, Ptr<Object_08B35E30> first, u32 second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    return gt_libc_calloc(game, second, third);
}

GT_FUNCTION(0x08B35EB8u, func_08B35EB8, Word, (Game &game, u32 first, Ptr<u8> second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    return gt_libc_realloc(game, second, third);
}

GT_FUNCTION(0x08B36220u, func_08B36220, Void, (Game &game, u32 ptr)) {
    gt_libc_free(game, ptr);
}

GT_FUNCTION(0x08B36228u, func_08B36228, Void, (Game &)) {
}

GT_FUNCTION(0x08B36230u, func_08B36230, Void, (Game &)) {
}

GT_FUNCTION(0x08B36238u, func_08B36238, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B36240u, func_08B36240, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B36248u, func_08B36248, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B36250u, func_08B36250, Void, (Game &)) {
}

GT_FUNCTION(0x08B36258u, func_08B36258, Word, (Game &)) {
    return data_08C93BA4;
}

GT_FUNCTION(0x08B36278u, func_08B36278, Word, (Game &game)) {
    return g_08D694CC;
}

GT_FUNCTION(0x08B36284u, func_08B36284, Word, (Game &game)) {
    return g_08D694C8;
}

GT_FUNCTION(0x08B362A4u, func_08B362A4, Word, (Game &game, Ptr<Object_08B362A4> self)) {
    self->method_table = methods_08CDA878;
    self->f1C = 0u;
    return methods_08CDA878;
}

GT_FUNCTION(0x08B362C8u, Class_08CDA878_destroy, Word, (Game &game, Ptr<Object_08B362A4> self)) {
    self->method_table = methods_08CDA878;
    return methods_08CDA878;
}

GT_FUNCTION(0x08B362D8u, Class_08CDA878_destroy_and_free, Void, (Game &game, Ptr<Object_08B362A4> self)) {
    self->method_table = methods_08CDA878;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B362E8u, func_08B362E8, Word, (Game &, Ptr<Object_08B362A4>, Ptr<Object_08B362A4>, u32 returned_value)) {
    return returned_value;
}

// func_08A9E8D8 with other constants:
GT_FUNCTION(0x08B36348u, func_08B36348, Word, (Game &game, Ptr<Object_08B36348> self)) {
    const u32 value = self->f8;
    self->f4 = value;
    return 0u;
}

// jal 0x08B36290(this, a1), then +0x20 = a1 and the vtable 0x08CDA898 at +0; v0 = the vtable.
GT_FUNCTION(0x08B372D4u, Class_08CDA898_construct, Word, (Game &game, Ptr<Object_08B372D4> self, Ptr<Object_0880D054_2> arg)) {
    {
        GT_FRAME(0x10u);
        gt_libc_sink_init(game, pointer_cast<Object_08B36290>(self));
    }
    self->buffer = arg;
    self->method_table = methods_08CDA898;
    return methods_08CDA898;
}

GT_FUNCTION(0x08B37354u, func_08B37354, Word, (Game &game, Ptr<Object_08B372D4> self)) {
    self->method_table = methods_08CDA898;
    return gt_libc_sink_destroy(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B37364u, Class_08CDA898_destroy, Word, (Game &game, Ptr<Object_08B372D4> self)) {
    self->method_table = methods_08CDA898;
    return gt_libc_sink_destroy(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B37374u, Class_08CDA898_destroy_and_free, Void, (Game &game, Ptr<Object_08B372D4> self)) {
    self->method_table = methods_08CDA898;
    {
        GT_FRAME(0x10u);
        gt_libc_sink_destroy(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// 0x08B3744C: base constructor, then a2 at +0x24, the vtable at +0 and a1 at +0x20; v0 = the vtable.
GT_FUNCTION(0x08B3744Cu, Class_08CDA8B8_construct, Word, (Game &game, Ptr<Object_08B3744C> self, Ptr<Object_0880D054_2> first, u32 second)) {
    GT_FRAME(0x10u);
    gt_libc_sink_init(game, pointer_cast<Object_08B36290>(self));
    self->capacity = second;
    self->method_table = methods_08CDA8B8;
    self->buffer = first;
    return methods_08CDA8B8;
}

GT_FUNCTION(0x08B374ECu, func_08B374EC, Word, (Game &game, Ptr<Object_08B3744C> self)) {
    self->method_table = methods_08CDA8B8;
    return gt_libc_sink_destroy(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B374FCu, Class_08CDA8B8_destroy, Word, (Game &game, Ptr<Object_08B3744C> self)) {
    self->method_table = methods_08CDA8B8;
    return gt_libc_sink_destroy(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B3750Cu, Class_08CDA8B8_destroy_and_free, Void, (Game &game, Ptr<Object_08B3744C> self)) {
    self->method_table = methods_08CDA8B8;
    {
        GT_FRAME(0x10u);
        gt_libc_sink_destroy(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B376F4u, Class_08CDA8D8_construct, Word, (Game &game, Ptr<Object_08B376F4> self)) {
    self->method_table = methods_08CDA8D8;
    for (const u32 offset : {0xCu, 4u, 8u}) put(game, self + offset, 0u);
    return methods_08CDA8D8;
}

GT_FUNCTION(0x08B37710u, Class_08CDA8D8_construct_2, Void, (Game &game, Ptr<Object_08B376F4> self)) {
    self->method_table = methods_08CDA8D8;
    for (const u32 offset : {0xCu, 4u, 8u}) put(game, self + offset, 0u);
}

// 0x08B3772C (a0 = the tree, a1 = a node, a2 = the state; v0 = the best size found): the node's children (the list from the word +0, each child's next link in +0xC,
// its object in +4, its node index in +8) are visited. The state word +0x14 (a running position) is saved first and put back after every child. The child object's
// virtual +8 gives its kind: 2 and 3 recurse into the node tree[+4] + index * 8; when that size beats the best so far (unsigned), the child's virtual +0x1C is asked for a
// table row of the state (word +0xC, 8 bytes a row) and the row word (+0 for kind 2, +4 for kind 3) takes the distance (state[+0x14] - state[+0]) when the
// row's value is below it. Any other kind asks the object's virtual +0x10(object, state) and, when that is nonzero, recurses and keeps the larger size.
// The best starts at the word +0x14 for a node whose byte +4 is nonzero, else 0.
GT_FUNCTION(0x08B3772Cu, evaluate_tree_node_distances, Word, (Game &game, Ptr<Object_08B3772C> tree, Ptr<Object_08B3772C_1> node, Ptr<Object_08B3772C_2> state)) {
    GT_FRAME(0x20u);
    const u32 saved_position = state->saved_position;
    u32 best = node->f4 != 0u ? saved_position : 0u;
    const auto virtual_call = [&](Ptr<Object_08B3772C_object> object, u32 slot, std::initializer_list<u32> extra) {
        const u32 target = word(game, object->offset + slot);
        if (extra.size() == 0u) return call_pointer(game, target, {object}).v0;
        return call_pointer(game, target, {object, *extra.begin()}).v0;
    };
    const auto recurse = [&](Ptr<Object_08B3772C_child> child) {
        const Ptr<Object_08B3772C_1> sub_node = tree->entries + (child->node_index << 3);
        return evaluate_tree_node_distances(game, tree, sub_node, state);
    };
    // The kinds 2 and 3: recurse, and when the result beats `best` record the distance in the row's word at `column`.
    const auto account = [&](Ptr<Object_08B3772C_child> child, u32 column) {
        const u32 size = recurse(child);
        if (!(best < size)) {
            state->saved_position = saved_position;
            return;
        }
        const Ptr<Object_08B3772C_object> object = child->f4;
        const s32 distance = static_cast<s32>(state->saved_position - state->base);
        best = size;
        const u32 row = virtual_call(object, 0x1Cu, {});
        const u32 row_value = word(game, state->output + (row << 3) + column);
        if (!(static_cast<s32>(row_value) < distance)) {
            state->saved_position = saved_position;
            return;
        }
        const u32 row_again = virtual_call(child->f4, 0x1Cu, {});
        put(game, state->output + (row_again << 3) + column, static_cast<u32>(distance));
        state->saved_position = saved_position;
    };
    for (Ptr<Object_08B3772C_child> child = node->first_child; child != 0u; child = child->next) {
        const u32 kind = virtual_call(child->f4, 8u, {});
        if (kind == 2u) {
            account(child, 0u);
            continue;
        }
        const u32 kind_again = virtual_call(child->f4, 8u, {});
        if (kind_again == 3u) {
            account(child, 4u);
            continue;
        }
        if (virtual_call(child->f4, 0x10u, {state}) == 0u) {
            state->saved_position = saved_position;
            continue;
        }
        const u32 size = recurse(child);
        if (best < size) best = size;
        state->saved_position = saved_position;
    }
    return best;
}

GT_FUNCTION(0x08B37AE0u, Class_08CDA8D8_destroy_and_free, Void, (Game &game, Ptr<Object_08B376F4> self)) {
    self->method_table = methods_08CDA8D8;
    {
        GT_FRAME(0x10u);
        clear_hash_table(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B37B14u, Class_08CDA8D8_destroy, Void, (Game &game, Ptr<Object_08B376F4> self)) {
    self->method_table = methods_08CDA8D8;
    clear_hash_table(game, self);
}

GT_FUNCTION(0x08B37B24u, func_08B37B24, Void, (Game &game, Ptr<Object_08B376F4> self)) {
    self->method_table = methods_08CDA8D8;
    clear_hash_table(game, self);
}

GT_FUNCTION(0x08B37B34u, func_08B37B34, Word, (Game &game, Ptr<Object_08B37B34> builder)) {
    const u32 old = builder->count;
    builder->count = old + 1u;
    return old;
}

// 0x08B37E30 (a0 = vector of 16-byte records {data, length, flag byte, byte, word}, a1 = key {data, length}): the index of the first record
// whose bytes equal the key; when none does, appends a copy of the key (flag = the bit at bit-index a0+0xC of the key's data) and returns the new last index.
GT_FUNCTION(0x08B37E30u, find_or_add_string, Word, (Game &game, Ptr<Object_08B37B34> vec, Ptr<Object_08B37C24_1> key)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08C5086C> header = address_of(vec->list); // s1: {begin, end, capacity end}
    const u32 key_length = key->length;
    const Ptr<Object_08B37E30_begin> begin = pointer_cast<Object_08B37E30_begin>(vec->list.begin);
    Ptr<Object_08C5086C_1> end = pointer_cast<Object_08C5086C_1>(header->end); // s0
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    for (u32 i = 0; i < count; ++i) {
        const Ptr<Object_08C50744> record = (i << 4) + header->begin;
        const u32 length = record->length;
        if (length != key_length) continue;
        if (static_cast<s32>(length) <= 0) {
            return i;
        }
        const Ptr<u8> data = record->f0;
        const Ptr<u8> key_data = key->f0;
        if (*data != *key_data) continue;
        u32 matched = 1u;
        bool equal = true;
        while (length != matched) {
            const bool same = key_data[matched] == data[matched];
            ++matched;
            if (!same) {
                equal = false;
                break;
            }
        }
        if (equal) {
            return i;
        }
    }
    const s32 bit_index = static_cast<s32>(vec->string_bit_index);
    const s32 byte_offset = (bit_index < 0 ? bit_index + 7 : bit_index) >> 3;
    const u32 sign = static_cast<u32>(bit_index >> 31) >> 29;
    const s32 bit = static_cast<s32>(((static_cast<u32>(bit_index) + sign) & 7u) - sign);
    const u32 bit_byte = key->f0[byte_offset];
    const u32 flag = (static_cast<u32>(static_cast<s32>(bit_byte) >> (bit & 31))) & 1u;
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), key_length);
    if (static_cast<s32>(key_length) > 0) {
        const u32 copy = static_cast<u32>(operator_new_array(game, key_length));
        put(game, frame.at(0u), copy);
        if (static_cast<s32>(word(game, frame.at(4u))) > 0) {
            u32 k = 0;
            do {
                const u32 byte = key->f0[k];
                put8(game, word(game, frame.at(0u)) + k, static_cast<u8>(byte));
                ++k;
            } while (static_cast<s32>(k) < static_cast<s32>(word(game, frame.at(4u))));
        }
        end = pointer_cast<Object_08C5086C_1>(header->end);
    }
    put8(game, frame.at(8u), static_cast<u8>(flag));
    put8(game, frame.at(9u), 0u);
    put(game, frame.at(0xCu), 0u);
    if (end == header->capacity) {
        insert_text_record(game, header, end, frame.at(0u));
    } else {
        if (end != 0u) {
            end->f4 = 0u;
            const u32 length = word(game, frame.at(4u));
            end->old_text = 0u;
            end->f4 = length;
            if (static_cast<s32>(length) > 0) {
                const u32 block = static_cast<u32>(operator_new_array(game, length));
                end->old_text = block;
                if (static_cast<s32>(end->f4) > 0) {
                    u32 k = 0;
                    do {
                        const u32 byte = u8_at(game, word(game, frame.at(0u)) + k);
                        put8(game, end->old_text + k, static_cast<u8>(byte));
                        ++k;
                    } while (static_cast<s32>(k) < static_cast<s32>(end->f4));
                }
            } else {
                // the length store at s0+4 (delay slot of the blez) already happened above
            }
            const u32 flag_byte = u8_at(game, frame.at(8u));
            const u32 spare = word(game, frame.at(0xCu));
            end->f8 = static_cast<u8>(flag_byte);
            end->spare_value = spare;
            end->f9 = static_cast<u8>(u8_at(game, frame.at(9u)));
            end = pointer_cast<Object_08C5086C_1>(header->end);
        }
        ++end;
        header->end = pointer_cast<Object_08C50744_1>(end);
    }
    const u32 temp = word(game, frame.at(0u));
    if (temp != 0u) operator_delete_array(game, temp);
    const Ptr<Object_08C50744> new_begin = header->begin;
    const Ptr<Object_08C5086C_1> new_end = pointer_cast<Object_08C5086C_1>(header->end);
    return static_cast<u32>(static_cast<s32>(new_end - new_begin) >> 4) - 1u;
}

} // namespace gt::game
