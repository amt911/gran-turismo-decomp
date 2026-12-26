// Functions from 08B34000 on, in address order.
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// --- 0x08B34060: the same for the state at 0x08D69274, plus a registration call -----------------------------------------------
GT_FUNCTION(0x08B34060u, func_08B34060, Void, (Game &game)) {
    Frame frame(game, 0x20u);
    const s32 existing = static_cast<s32>(word(game, 0x08D69274u));
    if (existing > 0) return;
    const u32 created = func_08B2ECAC(game, 0x08CB54F0u, 0x08B34270u, 0u);
    put(game, frame.at(0u), created);
    put(game, 0x08D69274u, created);
    call_address(game, 0x08C7A820u, {0x08CB54FCu, 0x02415821u, frame.at(0u), 4u, 0u, 0u});
}

GT_FUNCTION(0x08B3412Cu, func_08B3412C, Word, (Game &game)) {
    return word(game, 0x08CE0DA0u);
}

// func_08ABB5AC with other constants:
GT_FUNCTION(0x08B34158u, func_08B34158, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    return func_08B2DC78(game, 0x08D69260u, 0x08B3419Cu, 0u);
}

// For events in bits 16-19: counts them under a lock and flips the sign of the flag's copy.
GT_FUNCTION(0x08B3419Cu, func_08B3419C, Void, (Game &game, u32 events)) {
    Frame frame(game, 0x20u);
    if ((events & 0xF0000u) == 0u) return;
    const u32 lock = frame.at(0x0u);
    func_08B34DA8(game, lock);
    func_08B34D40(game, lock);
    const u32 count = word(game, 0x08D69270u) + 1u;
    const u32 previous = word(game, 0x08CE0DA0u);
    put(game, 0x08D69270u, count);
    put(game, 0x08CE0DA0u, static_cast<s32>(previous) < 0 ? 0u - count : count);
    func_08B34D80(game, lock);
    func_08B34DA0(game);
}

// 0x08B3433C(out): zeroes out[0..0xC], asks func_08C7A820(0x08CB5504, 0x02425818, &{out+4, 0, 0, 0, 0}, 4, 0, 0)
// (with word(frame+0) pointing at frame+4) and, when it answers 0, copies frame +4, +8, +0x10, +0x14 into
// out +0, +4, +8, +0xC. v0 = the call's answer.
GT_FUNCTION(0x08B3433Cu, func_08B3433C, Word, (Game &game, u32 out)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put(game, out + 8u, 0u);
    put(game, out + 0xCu, 0u);
    put(game, frame.at(0u), frame.at(4u));
    for (u32 offset = 4u; offset <= 0x14u; offset += 4u) put(game, frame.at(offset), 0u);
    if ((result = call_address(game, 0x08C7A820u, {0x08CB5504u, 0x02425818u, frame.at(0u), 4u, 0u, 0u}).v0) != 0u) return result;
    put(game, out + 4u, word(game, frame.at(8u)));
    put(game, out, word(game, frame.at(4u)));
    put(game, out + 0xCu, word(game, frame.at(0x14u)));
    put(game, out + 8u, word(game, frame.at(0x10u)));
    return result;
}

// func_08B344B0 with other constants:
GT_FUNCTION(0x08B34490u, func_08B34490, Word, (Game &game, u32 self)) {
    put(game, self + 0x24u, 0u);
    put(game, self + 0x20u, 0u);
    return call_address(game, 0x08C7AAB0u, {self, 0x08C93B48u, 0x200u, 0u, 0u}).v0;
}

// func_08B344B0(this): this[0x24] = this[0x20] = 0 and the import sceKernelCreateLwMutex(this, D_08C93B48, 0x200, 0, 0) as the tail call (its results are the stub's).
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
GT_FUNCTION(0x08B344B0u, func_08B344B0, Word, (Game &game, u32 self)) {
    put(game, self + 0x24u, 0u);
    put(game, self + 0x20u, 0u);
    return call_address(game, 0x08C7AAB0u, {self, 0x08C93B48u, 0x200u, 0u, 0u}).v0;
}

GT_FUNCTION(0x08B344D0u, func_08B344D0, Word, (Game &game, u32 a0)) {
    return call_address(game, 0x08C7AA38u, {a0}).v0;
}

GT_FUNCTION(0x08B344D8u, func_08B344D8, Word, (Game &game, u32 a0)) {
    return call_address(game, 0x08C7AA38u, {a0}).v0;
}

// func_08B344EC(m) -> the nesting count: a recursive lock built on func_08B344E0 (heap_lock) with the owner (func_08B2E0B0()) in +0x20
// and the count in +0x24; the owner is set when the count becomes 1.
// Branches the routes do not take (checked against the asm by hand): a nested lock (count != 1: the owner is not stored).
GT_FUNCTION(0x08B344ECu, func_08B344EC, Word, (Game &game, u32 m)) {
    Frame frame(game, 0x10u);
    const u32 owner = func_08B2E0B0(game);
    (void)gt_libc_page_heap_heap_lock(game, m);
    const u32 count = word(game, m + 36u) + 1u;
    put(game, m + 36u, count);
    if (count == 1u) {
        put(game, m + 32u, owner);
    }
    return count;
}

// func_08B3453C(x) -> whether the import 0x08C7A890(x, 1) answered something other than the two error codes -0x7FFDFE35 and -0x7FFDFE3C.
GT_FUNCTION(0x08B3453Cu, func_08B3453C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 result = call_address(game, 0x08C7A890u, {a0, 1u}).v0;
    const bool is_error = result + 0x7FFDFE3Cu == 0u || result + 0x7FFDFE35u == 0u;
    return is_error ? 0u : 1u;
}

// func_08B34584(m): the matching unlock: count - 1 stored, func_08B3457C (heap_unlock) on m, and func_08B2E0A4(owner) (tail call) when it reaches 0.
// Branches the routes do not take (checked against the asm by hand): a nested unlock (count != 0: returns without the tail call).
GT_FUNCTION(0x08B34584u, func_08B34584, Word, (Game &game, u32 m)) {
    u32 result = 0u;
    const u32 owner = word(game, m + 32u);
    const u32 count = word(game, m + 36u) - 1u;
    put(game, m + 36u, count);
    {
        Frame frame(game, 0x10u);
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, m));
    }
    if (count != 0u) return result;
    return func_08B2E0A4(game, owner);
}

GT_FUNCTION(0x08B345D8u, func_08B345D8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 r1 = func_08B2E0B0(game);
    const u32 r2 = func_08B3453C(game, self);
    if (r2 == 0u) {
        func_08B2E0A4(game, r1);
    } else {
        const u32 count = word(game, self + 0x24u) + 1u;
        put(game, self + 0x24u, count);
        if (count == 1u) put(game, self + 0x20u, r1);
    }
    return r2;
}

// func_08B3467C with other constants:
GT_FUNCTION(0x08B3464Cu, func_08B3464C, Word, (Game &game, u32 self)) {
    put(game, self + 36u, 0xFFFFFFFFu);
    for (u32 offset = 0; offset <= 20u; offset += 4u) put(game, self + offset, 0u);
    put(game, self + 24u, 0xFFFFFFFFu);
    put(game, self + 28u, 0xFFFFFFFFu);
    put(game, self + 32u, 0u);
    return 0xFFFFFFFFu;
}

// func_08B3467C(this): resets a record: words +0..+0x14 and +0x20 to 0, +0x18, +0x1C and +0x24 to -1.
GT_FUNCTION(0x08B3467Cu, func_08B3467C, Word, (Game &game, u32 self)) {
    put(game, self + 36u, 0xFFFFFFFFu);
    for (u32 offset = 0; offset <= 20u; offset += 4u) put(game, self + offset, 0u);
    put(game, self + 24u, 0xFFFFFFFFu);
    put(game, self + 28u, 0xFFFFFFFFu);
    put(game, self + 32u, 0u);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B346ACu, func_08B346AC, Void, (Game &)) {
}

GT_FUNCTION(0x08B346B4u, func_08B346B4, Void, (Game &)) {
}

// tail_a1_one rows
GT_FUNCTION(0x08B34880u, func_08B34880, Void, (Game &game, u32 a0)) {
    func_08B34748(game, a0, 1u);
}

// tail_a1_zero rows
GT_FUNCTION(0x08B34888u, func_08B34888, Void, (Game &game, u32 a0)) {
    func_08B34748(game, a0, 0u);
}

// 0x08B3498C: 0x08B34890(caller's a0, 1) — the delay slot sets a1.
GT_FUNCTION(0x08B3498Cu, func_08B3498C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08B34890(game, a0, 1u);
}

// Releases one owned lock on `self`; `handover` (low byte) allows handing it to the next owner. Returns the lock result in both words.
GT_FUNCTION(0x08B349C4u, func_08B349C4, DoubleWord, (Game &game, u32 self, u32 handover)) {
    const u32 handover_flag = handover & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 thread = func_08B2E6DC(game);
    const u32 lock = call_address(game, 0x08C7A888u, {}).v0;
    u32 count = word(game, self + 0x20u);
    u32 waiters = 0u;
    u32 released = 0xFFFFFFFFu;
    u32 failed = 0u;
    if (count == 0u || thread != word(game, self + 0x18u)) {
        failed = 1u;
    } else {
        count -= 1u;
        put(game, self + 0x20u, count);
        if (count == 0u) {
            waiters = word(game, self + 0x10u);
            put(game, self + 0x18u, 0xFFFFFFFFu);
            put(game, self + 0x10u, 0u);
            put(game, self + 0x14u, 0u);
            if (waiters == 0u) {
                waiters = word(game, self);
                put(game, self + 4u, 0u);
                put(game, self, 0u);
            }
        }
        if (handover_flag != 0u && count == word(game, self + 0x24u)) {
            released = word(game, self + 0x1Cu);
            put(game, self + 0x24u, 0xFFFFFFFFu);
            put(game, self + 0x1Cu, 0xFFFFFFFFu);
        }
    }
    call_address(game, 0x08C7A8A8u, {lock});
    if (failed != 0u) return pair(1u, 1u);
    u32 result = 1u;
    if (waiters != 0u) {
        const u32 first_handle = func_08B2E0B0(game);
        for (;;) {
            const u32 owner_thread = word(game, waiters + 4u);
            const u32 next = word(game, waiters);
            if (thread == owner_thread) {
                result = 0u;
            } else {
                call_address(game, 0x08C7A990u, {owner_thread});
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

GT_FUNCTION(0x08B34B1Cu, func_08B34B1C, Word, (Game &game, u32 a0)) {
    return static_cast<u32>(func_08B349C4(game, a0, 1u));
}

GT_FUNCTION(0x08B34B24u, func_08B34B24, DoubleWord, (Game &game, u32 a0)) {
    return func_08B349C4(game, a0, 0u);
}

// func_08B34C1C(this): between func_08B2E6DC and the import stub func_08C7A888 (whose result is handed to the stub func_08C7A8A8 by the final tail call):
// when this[8] is non-zero and func_08B2E6DC's result equals this[6], the node n = this[2] (if any) is unlinked from the first list (this[2] = n[0],
// this[3] = 0 when that is null), n[0] = 0, and linked at the end of the second one: the old tail this[5] (this[4] when it is null) points to n and
// this[5] = n. v0 at the tail call is the last word the original loaded (the stub for func_08C7A8A8 does not set it), so it is reproduced per path.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): this[8] == 0 (the beqz lands on the epilogue, v0 = 0), the
// thread id differing from this[6] (the bnel lands on the epilogue with v0 = this[6]), this[2] == 0 (the beql lands there too, v0 = this[6]), the node
// being the last one (the delay slot of the bnez stores n[0] = 0 into this[2] either way, then this[3] = 0), and this[5] == 0 (the beql's delay slot
// stores the node in this[4]; v0 = this[5] = 0). The routes only take non-zero this[8], equal ids, a node with a successor and a non-empty tail.
GT_FUNCTION(0x08B34C1Cu, func_08B34C1C, Void, (Game &game, u32 self)) {
    const Frame original_frame(game, 0x10u);
    const u32 thread = func_08B2E6DC(game);
    const u32 flags = call_address(game, 0x08C7A888u, {}).v0;
    // v0 at the tail call is whatever the last load left (the import stub does not set it): the word +0x20 (0 on that path), then +0x18, then the tail.
    u32 v0 = word(game, self + 0x20u);
    if (v0 != 0u) {
        v0 = word(game, self + 0x18u);
        if (thread == v0) {
            const u32 node = word(game, self + 8u);
            if (node != 0u) {
                const u32 next = word(game, node);
                put(game, self + 8u, next);
                if (next == 0u) put(game, self + 12u, 0u);
                put(game, node, 0u);
                v0 = word(game, self + 0x14u);
                if (v0 == 0u) put(game, self + 0x10u, node);
                else put(game, v0, node);
                put(game, self + 0x14u, node);
            }
        }
    }
    call_address(game, 0x08C7A8A8u, {flags});
}

// func_08B34CA0(queue): interrupts are suspended (import sceKernelCpuSuspendIntr, flags kept). When the word queue[8] is set and the current thread func_08B2E6DC() is the owner queue[6]:
// the words queue[2] (head) and queue[3] (tail) are cleared; a non-null head is linked after the last node queue[5] (queue[4] = head when there was none) and queue[5] = the old tail.
// The interrupts resume with a tail call to sceKernelCpuResumeIntr(flags).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the word +0x20 being zero (v0 = 0 to the tail call), a current thread different from the owner at +0x18 (v0 = that word) and a non-null last-node pointer +0x14 (the head stored through it: put(last, head)); the routes always find it null and store the head to +0x10.
GT_FUNCTION(0x08B34CA0u, func_08B34CA0, Void, (Game &game, u32 queue)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 flags;
    {
        Frame frame(game, 0x10u);
        const u32 current = func_08B2E6DC(game);
        flags = call_address(game, 0x08C7A888u, {}).v0;
        // v0 at the tail call is whatever the last load left (the import stub does not set it): the word +0x20, then +0x18, then +0x14.
        answer = word(game, queue + 0x20u);
        if (answer != 0u) {
            answer_2 = word(game, queue + 0x18u);
            if (current == answer_2) {
                const u32 head = word(game, queue + 8u);
                const u32 tail = word(game, queue + 0xCu);
                put(game, queue + 8u, 0u);
                put(game, queue + 0xCu, 0u);
                if (head != 0u) {
                    const u32 last = word(game, queue + 0x14u);
                    if (last == 0u) put(game, queue + 0x10u, head);
                    else put(game, last, head);
                    put(game, queue + 0x14u, tail);
                }
            }
        }
    }
    call_address(game, 0x08C7A8A8u, {flags});
}

GT_FUNCTION(0x08B34D18u, func_08B34D18, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0u, 0u);
}

GT_FUNCTION(0x08B34D24u, func_08B34D24, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0u, 0u);
}

GT_FUNCTION(0x08B34D30u, func_08B34D30, Void, (Game &)) {
}

GT_FUNCTION(0x08B34D38u, func_08B34D38, Void, (Game &)) {
}

// func_08B34D40(count*) -> the count after incrementing it under suspended interrupts; the first increment also records the
// interrupt state in +4.
GT_FUNCTION(0x08B34D40u, func_08B34D40, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 state = call_address(game, 0x08C7A888u, {self}).v0;
    const u32 count = word(game, self) + 1u;
    put(game, self, count);
    if (count == 1u) put(game, self + 4u, state);
}

// func_08B34D80(count*): decrements it; when it reaches 0, resumes the interrupt state saved in +4 (tail call).
GT_FUNCTION(0x08B34D80u, func_08B34D80, Void, (Game &game, u32 self)) {
    const u32 count = word(game, self) - 1u;
    put(game, self, count);
    if (count != 0u) return;
    call_address(game, 0x08C7A8A8u, {word(game, self + 4u)});
}

GT_FUNCTION(0x08B34DA0u, func_08B34DA0, Void, (Game &)) {
}

GT_FUNCTION(0x08B34DA8u, func_08B34DA8, Void, (Game &game, u32 a0)) {
    func_08B34D24(game, a0);
}

GT_FUNCTION(0x08B34DB8u, func_08B34DB8, Void, (Game &game, u32 a0)) {
    func_08B34D24(game, a0);
}

// func_08B34DC0() -> whether the import 0x08C7AC58() answers nonzero.
GT_FUNCTION(0x08B34DC0u, func_08B34DC0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return call_address(game, 0x08C7AC58u, {}).v0 != 0u ? 1u : 0u;
}

// 08B35184: walks the global list at 0x08D69408; each node's array gets 08C7A938 per element, then the node's own call.
// v0 is the last callee's answer, or the high half of the list address when the list is empty.
GT_FUNCTION(0x08B35184u, func_08B35184, Word, (Game &game)) {
    constexpr u32 kHead = 0x08D69408u;
    u32 result = 0x08D70000u;
    {
        Frame frame(game, 0x20u);
        u32 node = word(game, kHead);
        if (node != 0u) {
            do {
                const u32 next = word(game, node + 4u);
                if (word(game, node + 0xCu) != 0u) {
                    u32 entry = node + 0x10u;
                    u32 k = 0u;
                    do {
                        const u32 element = word(game, entry);
                        ++k;
                        entry += 0xCu;
                        result = call_address(game, 0x08C7A938u, {word(game, element + 0xCu)}).v0;
                    } while (k < word(game, node + 0xCu));
                }
                result = call_address(game, 0x08C7A938u, {word(game, node + 8u)}).v0;
                node = next;
            } while (node != 0u);
        }
    }
    return result;
}

GT_FUNCTION(0x08B35214u, func_08B35214, Word, (Game &)) {
    return 0x08D69278u;
}

GT_FUNCTION(0x08B35220u, func_08B35220, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, 0x08D694C4u, a0);
    put(game, 0x08D694C0u, a1);
}

GT_FUNCTION(0x08B35238u, func_08B35238, Void, (Game &game, u32 a0)) {
    if (a0 != 0u) return;
    put(game, 0x08D694C4u, 0u);
    put(game, 0x08D694C0u, 0u);
}

// func_08B35418(): v0 = func_08C7A948() - 0x2800, or 0 when that value is below 0x2800 (unsigned).
GT_FUNCTION(0x08B35418u, func_08B35418, Word, (Game &game)) {
    const Frame original_frame(game, 0x10u);
    const u32 now = call_address(game, 0x08C7A948u, {}).v0;
    return now < 0x2800u ? 0u : now - 0x2800u;
}

// 0x08B3027C: j 0x08B301C4; nop
// 0x08B35444: j 0x08C7A928; nop  (0x08C7A928 is a `.sceStub.text` entry: SysMemUserForUser import 0xF919F628;
// a0-a3 go to the host HLE implementation unchanged)
GT_FUNCTION(0x08B35444u, func_08B35444, Word, (Game &game)) {
    return call_address(game, 0x08C7A928u, {}).v0;
}

GT_FUNCTION(0x08B3544Cu, func_08B3544C, Word, (Game &)) {
    return 0u;
}

// Clears the ten words of the object; returns it.
GT_FUNCTION(0x08B35454u, func_08B35454, Void, (Game &game, u32 self)) {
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

GT_FUNCTION(0x08B354A4u, func_08B354A4, Void, (Game &game, u32, u32 a1)) {
    gt_libc_free(game, a1);
}

// Returns a 0x28-byte structure built by the callee.
GT_FUNCTION(0x08B354ACu, func_08B354AC, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x40u);
    func_08B35454(game, frame.at(0x0u));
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
    put(game, out + 0x24u, high);
    put(game, out + 0x20u, low);
    return out;
}

GT_FUNCTION(0x08B35520u, func_08B35520, Void, (Game &)) {
}

GT_FUNCTION(0x08B35528u, func_08B35528, Void, (Game &)) {
}

// Forwards to 08B35840 with the size rounded up to 4 KiB.
GT_FUNCTION(0x08B35D84u, func_08B35D84, Word, (Game &game, u32 a0)) {
    const u32 size = (a0 + 0xFFFu) & ~0xFFFu;
    return static_cast<u32>(gt_libc_memalign(game, 0x1000u, size));
}

// Passes on the difference between a callee result and a0.
GT_FUNCTION(0x08B35DB4u, func_08B35DB4, Word, (Game &game, u32 base)) {
    u32 distance = 0u;
    {
        Frame frame(game, 0x10u);
        distance = func_08B35418(game) - base;
    }
    return static_cast<u32>(gt_libc_malloc(game, distance));
}

GT_FUNCTION(0x08B35E30u, func_08B35E30, Word, (Game &game, u32 first, u32 second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    return gt_libc_calloc(game, second, third);
}

GT_FUNCTION(0x08B35EB8u, func_08B35EB8, Word, (Game &game, u32 first, u32 second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    return gt_libc_realloc(game, second, third);
}

GT_FUNCTION(0x08B36220u, func_08B36220, Void, (Game &game, u32 a0)) {
    gt_libc_free(game, a0);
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
    return 0x08C93BA4u;
}

GT_FUNCTION(0x08B36278u, func_08B36278, Word, (Game &game)) {
    return word(game, 0x08D694CCu);
}

GT_FUNCTION(0x08B36284u, func_08B36284, Word, (Game &game)) {
    return word(game, 0x08D694C8u);
}

GT_FUNCTION(0x08B362A4u, func_08B362A4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CDA878u);
    put(game, a0 + 28u, 0u);
    return 0x08CDA878u;
}

GT_FUNCTION(0x08B362C8u, func_08B362C8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CDA878u);
    return 0x08CDA878u;
}

GT_FUNCTION(0x08B362D8u, func_08B362D8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA878u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B362E8u, func_08B362E8, Word, (Game &, u32, u32, u32 a2)) {
    return a2;
}

// func_08A9E8D8 with other constants:
GT_FUNCTION(0x08B36348u, func_08B36348, Word, (Game &game, u32 self)) {
    const u32 value = word(game, self + 0x8u);
    put(game, self + 0x4u, value);
    return 0u;
}

// jal 0x08B36290(this, a1), then +0x20 = a1 and the vtable 0x08CDA898 at +0; v0 = the vtable.
GT_FUNCTION(0x08B372D4u, func_08B372D4, Word, (Game &game, u32 self, u32 arg)) {
    {
        Frame frame(game, 0x10u);
        gt_libc_sink_init(game, self);
    }
    put(game, self + 0x20u, arg);
    put(game, self, 0x08CDA898u);
    return 0x08CDA898u;
}

GT_FUNCTION(0x08B37354u, func_08B37354, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA898u);
    return gt_libc_sink_destroy(game, self);
}

GT_FUNCTION(0x08B37364u, func_08B37364, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA898u);
    return gt_libc_sink_destroy(game, self);
}

GT_FUNCTION(0x08B37374u, func_08B37374, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA898u);
    {
        Frame frame(game, 0x10u);
        gt_libc_sink_destroy(game, self);
    }
    func_08B64654(game, self);
}

// 0x08B3744C: base constructor, then a2 at +0x24, the vtable at +0 and a1 at +0x20; v0 = the vtable.
GT_FUNCTION(0x08B3744Cu, func_08B3744C, Word, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    gt_libc_sink_init(game, self);
    put(game, self + 0x24u, second);
    put(game, self, 0x08CDA8B8u);
    put(game, self + 0x20u, first);
    return 0x08CDA8B8u;
}

GT_FUNCTION(0x08B374ECu, func_08B374EC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA8B8u);
    return gt_libc_sink_destroy(game, self);
}

GT_FUNCTION(0x08B374FCu, func_08B374FC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA8B8u);
    return gt_libc_sink_destroy(game, self);
}

GT_FUNCTION(0x08B3750Cu, func_08B3750C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA8B8u);
    {
        Frame frame(game, 0x10u);
        gt_libc_sink_destroy(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B376F4u, func_08B376F4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA8D8u);
    for (const u32 offset : {0xCu, 4u, 8u}) put(game, self + offset, 0u);
    return 0x08CDA8D8u;
}

GT_FUNCTION(0x08B37710u, func_08B37710, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA8D8u);
    for (const u32 offset : {0xCu, 4u, 8u}) put(game, self + offset, 0u);
}

// 0x08B3772C (a0 = the tree, a1 = a node, a2 = the state; v0 = the best size found): the node's children (the list from the word +0, each child's next link in +0xC,
// its object in +4, its node index in +8) are visited. The state word +0x14 (a running position) is saved first and put back after every child. The child object's
// virtual +8 gives its kind: 2 and 3 recurse into the node tree[+4] + index * 8; when that size beats the best so far (unsigned), the child's virtual +0x1C is asked for a
// table row of the state (word +0xC, 8 bytes a row) and the row word (+0 for kind 2, +4 for kind 3) takes the distance (state[+0x14] - state[+0]) when the
// row's value is below it. Any other kind asks the object's virtual +0x10(object, state) and, when that is nonzero, recurses and keeps the larger size.
// The best starts at the word +0x14 for a node whose byte +4 is nonzero, else 0.
GT_FUNCTION(0x08B3772Cu, func_08B3772C, Word, (Game &game, u32 tree, u32 node, u32 state)) {
    Frame frame(game, 0x20u);
    const u32 saved_position = word(game, state + 0x14u);
    u32 best = u8_at(game, node + 4u) != 0u ? saved_position : 0u;
    const auto virtual_call = [&](u32 object, u32 slot, std::initializer_list<u32> extra) {
        const u32 target = word(game, word(game, object) + slot);
        if (extra.size() == 0u) return call_pointer(game, target, {object}).v0;
        return call_pointer(game, target, {object, *extra.begin()}).v0;
    };
    const auto recurse = [&](u32 child) {
        const u32 sub_node = word(game, tree + 4u) + (word(game, child + 8u) << 3);
        return func_08B3772C(game, tree, sub_node, state);
    };
    // The kinds 2 and 3: recurse, and when the result beats `best` record the distance in the row's word at `column`.
    const auto account = [&](u32 child, u32 column) {
        const u32 size = recurse(child);
        if (!(best < size)) {
            put(game, state + 0x14u, saved_position);
            return;
        }
        const u32 object = word(game, child + 4u);
        const s32 distance = static_cast<s32>(word(game, state + 0x14u) - word(game, state));
        best = size;
        const u32 row = virtual_call(object, 0x1Cu, {});
        const u32 row_value = word(game, word(game, state + 0xCu) + (row << 3) + column);
        if (!(static_cast<s32>(row_value) < distance)) {
            put(game, state + 0x14u, saved_position);
            return;
        }
        const u32 row_again = virtual_call(word(game, child + 4u), 0x1Cu, {});
        put(game, word(game, state + 0xCu) + (row_again << 3) + column, static_cast<u32>(distance));
        put(game, state + 0x14u, saved_position);
    };
    for (u32 child = word(game, node); child != 0u; child = word(game, child + 0xCu)) {
        const u32 kind = virtual_call(word(game, child + 4u), 8u, {});
        if (kind == 2u) {
            account(child, 0u);
            continue;
        }
        const u32 kind_again = virtual_call(word(game, child + 4u), 8u, {});
        if (kind_again == 3u) {
            account(child, 4u);
            continue;
        }
        if (virtual_call(word(game, child + 4u), 0x10u, {state}) == 0u) {
            put(game, state + 0x14u, saved_position);
            continue;
        }
        const u32 size = recurse(child);
        if (best < size) best = size;
        put(game, state + 0x14u, saved_position);
    }
    return best;
}

GT_FUNCTION(0x08B37AE0u, func_08B37AE0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA8D8u);
    {
        Frame frame(game, 0x10u);
        func_08B379E0(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B37B14u, func_08B37B14, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA8D8u);
    func_08B379E0(game, self);
}

GT_FUNCTION(0x08B37B24u, func_08B37B24, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA8D8u);
    func_08B379E0(game, self);
}

GT_FUNCTION(0x08B37B34u, func_08B37B34, Word, (Game &game, u32 a0)) {
    const u32 old = word(game, a0 + 0x10u);
    put(game, a0 + 0x10u, old + 1u);
    return old;
}

// 0x08B37E30 (a0 = vector of 16-byte records {data, length, flag byte, byte, word}, a1 = key {data, length}): the index of the first record
// whose bytes equal the key; when none does, appends a copy of the key (flag = the bit at bit-index a0+0xC of the key's data) and returns the new last index.
GT_FUNCTION(0x08B37E30u, func_08B37E30, Word, (Game &game, u32 vec, u32 key)) {
    Frame frame(game, 0x30u);
    const u32 header = vec + 0x14u; // s1: {begin, end, capacity end}
    const u32 key_length = word(game, key + 4u);
    const u32 begin = word(game, vec + 0x14u);
    u32 end = word(game, header + 4u); // s0
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    for (u32 i = 0; i < count; ++i) {
        const u32 record = (i << 4) + word(game, header);
        const u32 length = word(game, record + 4u);
        if (length != key_length) continue;
        if (static_cast<s32>(length) <= 0) {
            return i;
        }
        const u32 data = word(game, record);
        const u32 key_data = word(game, key);
        if (u8_at(game, data) != u8_at(game, key_data)) continue;
        u32 matched = 1u;
        bool equal = true;
        while (length != matched) {
            const bool same = u8_at(game, key_data + matched) == u8_at(game, data + matched);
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
    const s32 bit_index = static_cast<s32>(word(game, vec + 0xCu));
    const s32 byte_offset = (bit_index < 0 ? bit_index + 7 : bit_index) >> 3;
    const u32 sign = static_cast<u32>(bit_index >> 31) >> 29;
    const s32 bit = static_cast<s32>(((static_cast<u32>(bit_index) + sign) & 7u) - sign);
    const u32 bit_byte = u8_at(game, word(game, key) + static_cast<u32>(byte_offset));
    const u32 flag = (static_cast<u32>(static_cast<s32>(bit_byte) >> (bit & 31))) & 1u;
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), key_length);
    if (static_cast<s32>(key_length) > 0) {
        const u32 copy = static_cast<u32>(func_08B6461C(game, key_length));
        put(game, frame.at(0u), copy);
        if (static_cast<s32>(word(game, frame.at(4u))) > 0) {
            u32 k = 0;
            do {
                const u32 byte = u8_at(game, word(game, key) + k);
                put8(game, word(game, frame.at(0u)) + k, static_cast<u8>(byte));
                ++k;
            } while (static_cast<s32>(k) < static_cast<s32>(word(game, frame.at(4u))));
        }
        end = word(game, header + 4u);
    }
    put8(game, frame.at(8u), static_cast<u8>(flag));
    put8(game, frame.at(9u), 0u);
    put(game, frame.at(0xCu), 0u);
    if (end == word(game, header + 8u)) {
        func_08C5086C(game, header, end, frame.at(0u));
    } else {
        if (end != 0u) {
            put(game, end + 4u, 0u);
            const u32 length = word(game, frame.at(4u));
            put(game, end, 0u);
            put(game, end + 4u, length);
            if (static_cast<s32>(length) > 0) {
                const u32 block = static_cast<u32>(func_08B6461C(game, length));
                put(game, end, block);
                if (static_cast<s32>(word(game, end + 4u)) > 0) {
                    u32 k = 0;
                    do {
                        const u32 byte = u8_at(game, word(game, frame.at(0u)) + k);
                        put8(game, word(game, end) + k, static_cast<u8>(byte));
                        ++k;
                    } while (static_cast<s32>(k) < static_cast<s32>(word(game, end + 4u)));
                }
            } else {
                // the length store at s0+4 (delay slot of the blez) already happened above
            }
            const u32 flag_byte = u8_at(game, frame.at(8u));
            const u32 spare = word(game, frame.at(0xCu));
            put8(game, end + 8u, static_cast<u8>(flag_byte));
            put(game, end + 0xCu, spare);
            put8(game, end + 9u, static_cast<u8>(u8_at(game, frame.at(9u))));
            end = word(game, header + 4u);
        }
        end += 16u;
        put(game, header + 4u, end);
    }
    const u32 temp = word(game, frame.at(0u));
    if (temp != 0u) func_08B61FC0(game, temp);
    const u32 new_begin = word(game, header);
    const u32 new_end = word(game, header + 4u);
    return static_cast<u32>(static_cast<s32>(new_end - new_begin) >> 4) - 1u;
}

} // namespace gt::game
