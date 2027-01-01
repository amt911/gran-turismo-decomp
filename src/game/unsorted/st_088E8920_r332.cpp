// Structured rewrites of functions from 088E8920 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Whether the object (a0) may act: marked (+0x2B4), state 1 (+4), then either (+0x1C is 1) no mirror (+0x2E4) or one
// with byte +3 set, or (otherwise) byte +0x10 set; finally force (force_word) or byte +0x2B7 clear.
GT_FUNCTION(0x088E8920u, can_act, Word, (Game &game, Ptr<Object_088E7E94> self, u32 force_word)) {
    const u32 force = force_word & 0xFFu;
    if (self->pending_flag == 0u || self->entry_type != 1u) {
        return 0u;
    }
    if (self->is_player == 1u) {
        const Ptr<Object_088E82AC_mirror> mirror = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
        if (mirror != 0u && mirror->f3 == 0u) {
            return 0u;
        }
    } else if (self->is_loaded == 0u) {
        return 0u;
    }
    if (force != 0u || self->effective_flag == 0u) {
        return 1u;
    }
    return 0u;
}

// Sets the mode (a1) at +8 of `self` (a0); when +0x1C is clear and the record at +0x2E4 exists with self +4 == 1, also
// the record's word at +0x38. Modes 4 and 5 set the byte at +0x2A2.
GT_FUNCTION(0x088E8A44u, set_mode, Void, (Game &game, Ptr<Object_088E7E94> self, u32 mode)) {
    const bool marks = mode - 4u < 2u;
    if (self->is_player == 0u) {
        const Ptr<Object_088E82AC_mirror> record = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
        if (record != 0u && self->entry_type == 1u) record->mode = mode;
    }
    self->mode = mode;
    if (marks) {
        self->mode_flag = 1u;
    }
}

// If word(self + 0xC) is nonzero, calls its virtual +0x30, then virtual +0x38 returning a float quad copied to the
// stack; calls 0x088D1858(self + 0x30, quad, a1, a2, a3, t0) and 0x088D05BC(self + 0x200, a3, t0).
GT_FUNCTION(0x088E8DE0u, update_progress_from_object, Void, (Game &game, Ptr<Object_088E7E94> self, Ptr<Object_088D1858_2> arg1, Ptr<Object_08898918_1> arg2, Ptr<Object_08865F04_2> arg3, u32 arg4)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Vector4, local_0, 0u);
    const Ptr<Object_088A3710> member = self->linked_object;
    if (member == 0u) {
        return;
    }
    call_virtual(game, member, 0x30u, {member, 0u});
    const Ptr<Object_088A3710> again = self->linked_object;
    const Ptr<Vector4> quad = call_virtual(game, again, 0x38u, {again}).v0;
    local_0.x = quad->x;
    local_0.y = quad->y;
    local_0.z = quad->z;
    local_0.w = quad->w;
    update_progress_from_position(game, address_of(self->track_progress), &local_0, arg1, arg2, arg3, arg4);
    update_maximum_value_records(game, address_of(self->max_records), arg3, arg4);
}

// Returns -1 when word(self + 0x548) is -1. Otherwise calls virtual +0x18 with the stack words (0, 1), records the 64-bit
// result at self + 0x4D8 when the flag at +0x4C8 is 0 (setting it to 3), then calls virtual +0xF4 of word(self + 0x538).
GT_FUNCTION(0x088ED4BCu, send_time_request, Word, (Game &game, Ptr<Object_088ED4BC> self)) {
    GT_FRAME(0x20u);
    const u32 state = self->state;
    if (state == 0xFFFFFFFFu) {
        return 0xFFFFFFFFu;
    }
    put(game, frame.at(4u), 1u);
    put(game, frame.at(0u), 0u);
    const GuestResult both = call_virtual(game, self, 0x18u, {self, 0u});
    const u32 low = both.v0;
    const u32 high = both.v1;
    const Ptr<Object_088ED4BC_entry> entry = address_of(self->entry);
    if (self->entry.f8 == 0u) {
        entry->low = low;
        entry->high = high;
        entry->f4 = 0u;
        self->entry.f8 = 3u;
    }
    const u32 object = self->f538;
    return call_virtual(game, object, 0xF4u, {object, 2u, state, 6u, frame.at(0u), 8u}).v0;
}

// Steps the countdown at self+0x518: when the new count is below 4 (signed), 0x088ECF3C and 0x088ECFB0 get it modulo 4; an
// odd count tail-calls 0x088EDEB4. At zero it runs the pending callbacks and resets the count to 0x3C.
GT_FUNCTION(0x088EE010u, tick_countdown_and_send, Word, (Game &game, Ptr<Object_088ECF3C> self)) {
    u32 left = 0u;
    {
        GT_FRAME(0x10u);
        const u32 counter = self->counter;
        if (counter == 0u) {
            const u32 mutex = self + 0x1C8u;
            const u32 pending = self->pending_value;
            if (pending != 0xFFFFFFFFu && pending == self->f54C) {
                const u32 selector = self->selector;
                if (selector != 0u) {
                    call_virtual(game, self, 0x64u, {self, self->f120, selector});
                }
            }
            gt_libc_page_heap_heap_lock(game, mutex);
            if (self->f528 != 0u) {
                call_virtual(game, self, 0x74u, {self, 0xFFFFFFFFu});
                self->f528 = 0u;
            }
            if (self->f529 != 0u) {
                const u32 handler = self->handler;
                if (handler != 0u) {
                    call_pointer(game, handler, {static_cast<u32>(self->f178), self->f1F4});
                }
                self->f529 = 0u;
            }
            gt_libc_page_heap_heap_unlock(game, mutex);
            self->counter = 0x3Cu;
            return 0x3Cu;
        }
        left = counter - 1u;
        self->counter = left;
        if (signed_of(left) < 4) {
            process_flagged_index(game, self, static_cast<u32>(signed_of(left) % 4));
            service_current_slot(game, self, static_cast<u32>(signed_of(self->counter) % 4));
        }
        const u32 odd = self->counter & 1u;
        if (odd == 0u) return odd;
    }
    if (signed_of(left) < 4) {
        return send_pending_packets_2(game, self);
    } else {
        return send_pending_packets_2(game, self);
    }
}

// Appends the 16-bit value a1 to the ring at word(self + 0x11C), under the lock at self + 0xC4, unless the ring is
// closed (byte +0x1A) or the next write index (+0x19, modulo 4) equals the byte +0x18; then tail-calls the unlock.
GT_FUNCTION(0x088EE154u, push_ring_value, Word, (Game &game, Ptr<Object_088EC56C_2> self, u32 value)) {
    const u32 lock = self + 0xC4u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088ECA38_kept_v1> present = self->ring;
        if (present == 0u) {
            return present;
        }
        gt_libc_page_heap_heap_lock(game, lock);
        const Ptr<Object_088ECA38_kept_v1> ring = self->ring;
        const u32 closed = ring->closed;
        if (closed != 0u) {
        } else {
            const u32 index = ring->index;
            const u32 limit = ring->limit;
            const u32 next = (index + 1u) & 3u;
            if (next != limit) {
                ring->ring_values[index] = value;
                ring->index = next;
            }
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

} // namespace gt::game
