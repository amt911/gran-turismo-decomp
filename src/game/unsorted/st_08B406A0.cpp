// Structured rewrites of functions from 08B406A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDA.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With the object at self+0xB0 and a negative state at self+0xC0, clears byte +0xB8 and asks the object's virtual +0x44 for
// a new state: a non-negative one is stored at +0xC0 (bytes +0xBA and +0xB6 cleared, v0 = 1), a negative one sets +0xB8
// (v0 = 0). v0 = 0 when there is no object or the state is not negative.
GT_FUNCTION(0x08B406A0u, Class_08CDA9A0_start_pending_request, Word, (Game &game, Ptr<Object_08B08450> self, u32 a1)) {
    GT_FRAME(0x10u);
    u32 accepted = 0u;
    const Ptr<Object_08B46270> object = self->owner;
    if (object != 0u && signed_of(self->request_id) < 0) {
        self->flags[2u] = 0u;
        const s32 state = signed_of(call_virtual(game, object, 0x44u, {object, a1, 1u}).v0);
        if (state < 0) {
            self->flags[2u] = 1u;
        } else {
            accepted = 1u;
            self->request_id = static_cast<u32>(state);
            self->flags[4u] = 0u;
            self->flags[0u] = 0u;
        }
    }
    return accepted;
}

// Looks `key` (a1) up in the table at self+0x154 under the lock at self+0x12C and returns the answer sign-extended from 16 bits.
GT_FUNCTION(0x08B407B0u, Class_08CDA9A0_add_entry_under_lock, Word, (Game &game, Ptr<Object_08B08450> self, Ptr<Object_08B3E744_1> key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->mutex);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 found = add_entry_to_free_slot(game, self + 0x154u, key);
    gt_libc_page_heap_heap_unlock(game, lock);
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(found)));
}

// Dispatch step: with `mode` at least 4 and a handler in the object at +0x24, calls it with fields of `record`.
GT_FUNCTION(0x08B40BA8u, forward_record_to_handler, Void, (Game &game, Ptr<Object_08B40BA8> self, u32, u32, Ptr<Object_08B40BA8_3> record, u32 mode, u32 extra_first, u32 extra_second, u32 extra_third)) {
    if (mode < 4u) return;
    const u32 handler = self->handler;
    if (handler == 0u) return;
    const u32 handler_argument = self->handler_argument;
    const Ptr<Object_08B40BA8_pair> pair = address_of(record->pair);
    const u32 high_half = pair->high_half;
    const u32 first_word = record->fC;
    const u32 low_half = record->pair.f0;
    call_address(game, handler, {first_word, low_half, record + 0x14u, high_half, handler_argument, extra_first, extra_second, extra_third});
}

// With t0 (mode) == 12, looks up the halfword at record+0xA in self+0x8DC; when an object comes back, marks its byte +4,
// calls 0x08B402AC on self and tail-calls the word at self+0x14 (a0 = that halfword, a1 = word(self+0x18)) when set.
// Otherwise returns v0 = 12 (the 0x08B3EE8C result when it ran and found nothing).
GT_FUNCTION(0x08B40D54u, mark_entry_and_notify, Void, (Game &game, Ptr<Object_08B08450> self, u32, u32, Ptr<Object_08B40D54_3> record, u32 mode)) {
    GT_FRAME(0x10u);
    if (mode != 0xCu) return;
    const Ptr<Object_08B40D54_object> object = func_08B3EE8C(game, address_of(self->slot_map), record->fA);
    if (object == 0u) return;
    object->f4 = 1u;
    update_cached_byte(game, self);
    const u32 target = self->f14;
    if (target == 0u) return;
    frame.close();
    call_address(game, target, {u32(record->fA), self->f18});
}

// With t0 (mode) == 0xC, searches the table at object+0x454 for the record's halfword +8 (clearing the frame flag byte +0xA
// when the found entry's +0x16 halfword is nonzero), then calls 0x08B3F098(object+0x8DC, a1, t2, t3) and, when it answers
// nonzero, passes that to 0x08B40950(object, answer, 0x2715, frame, 0xC, 1). Returns 0xC for any other mode and the
// 0x08B3F098 result (v0 = 0) when it is zero. After a scan, a1 of that call is the index where the scan stopped, not the caller's a1.
GT_FUNCTION(0x08B4173Cu, reply_for_requested_element, Void,
            (Game &game, Ptr<Object_08B08450> object, u32 id, u32, Ptr<Object_08B4173C_3> record, u32 mode, u32, u32 selector, u32 replacement)) {
    GT_FRAME(0x20u);
    if (mode != 0xCu) {
        return;
    }
    const Ptr<Object_08B4173C_table> table = address_of(object->table);
    const u32 key = static_cast<u32>(record->f8);
    const u32 count = table->slot_count;
    put(game, frame.at(8u), 0u);
    put8(game, frame.at(0xAu), 1u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put16(game, frame.at(8u), key);
    u32 passed = id;
    if (count != 0u) {
        u32 index = 0u;
        for (; index != count; ++index) {
            if (table->used_flags[index] == 0u) continue;
            if (table->wanted_values[index] != key) continue;
            const Ptr<Object_08B4173C_slot> slot = table->entries[index];
            if (slot == 0u) break;
            const Ptr<Object_08B4173C_entry> entry = slot->f0;
            if (entry == 0u) break;
            if (entry->f16 != 0) put8(game, frame.at(0xAu), 0u);
            break;
        }
        passed = index;
    }
    const Ptr<Object_08B42618_1> found = find_element_by_word_pair(game, address_of(object->slot_map), passed, selector, replacement);
    if (found == 0u) {
        return;
    }
    send_to_entry(game, object, pointer_cast<Object_08B40950_1>(found), 0x2715u, frame.at(0u), 0xCu, 1u);
}

// Calls 0x08B41AF4(self, -1), clears byte +0xB9 of self and returns 1.
GT_FUNCTION(0x08B420D0u, Class_08CDA9A0_remove_all_entries, Word, (Game &game, Ptr<Object_08B08450> self)) {
    GT_FRAME(0x10u);
    remove_entry_by_id(game, self, 0xFFFFFFFFu);
    self->flags[3u] = 0u;
    return 1u;
}

// Sets the vtable at self to 0x08CDA9A0, runs the three teardown steps (0x08B404C8(self), 0x08B28DC4(self+0x12C),
// 0x08B2C3BC(self+0xCC), 0x08B08420(self)) and tail-calls 0x08B64654(self).
GT_FUNCTION(0x08B42310u, Class_08CDA9A0_destroy_and_free, Void, (Game &game, Ptr<Object_08B08450> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_088EAB7C_vtable>(methods_08CDA9A0);
        release_held_members_3(game, self);
        LightMutex_delete_mutex(game, self + 0x12Cu);
        Class_08CDA710_destroy(game, address_of(self->allocator));
        func_08B08420(game, pointer_cast<Object_08B08420>(self));
    }
    operator_delete(game, self);
}

// Fills a 0x30-byte frame block with 0x08B3FF44 (a2 masked to 16 bits) and passes it to the virtual +0x34 of self.
GT_FUNCTION(0x08B425D8u, Class_08CDA9A0_build_block_and_dispatch, Word, (Game &game, Ptr<Object_08B08450> self, u32 arg_a1, u32 arg_a2)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    func_08B3FF44(game, &local_0, arg_a1, arg_a2 & 0xFFFFu);
    return call_virtual(game, self, 0x34u, {self, address_of(local_0)}).v0;
}

} // namespace gt::game
