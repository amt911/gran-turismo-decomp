// Structured rewrites of functions from 08AC3570 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Takes the lock at +0x18C of `owner`; when the flag at +0x1B4 is set, calls 0x08AC2CDC(owner) and clears +0x1B5.
// Releases the lock through the tail call.
GT_FUNCTION(0x08AC37C8u, close_directory_locked, Void, (Game &game, Ptr<Object_08AC2D10> owner)) {
    const u32 lock = owner + 0x18Cu;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (owner->is_open != 0u) {
            close_directory_handle(game, pointer_cast<Object_08AC2CDC>(owner));
            owner->f1B5 = 0u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Under the lock at self+0x18C: when the byte at +0x1B4 is set, either 0x08AC37C8 refreshes the state or the word at +0
// being negative selects 0x08AC36E0(self, self+0x1B6), whose result is returned; otherwise 1. 0 when +0x1B4 is clear.
GT_FUNCTION(0x08AC381Cu, refresh_open_directory, Void, (Game &game, Ptr<Object_08AC2D10> self)) {
    const u32 lock = self + 0x18Cu;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    if (self->is_open != 0u) {
        if (self->f1B5 != 0u) {
            close_directory_locked(game, self);
            open_directory_2(game, self, self + 0x1B6u);
        } else if (signed_of(self->stream) < 0) {
            open_directory_2(game, self, self + 0x1B6u);
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Appends to `output` (limit `limit`) the name 0x08AC39B0 reads from this+0x9DC into the stack (under the lock at
// this+0xB68), when it ends with 0x08CB46FC and fits with the text at this+0xC12; returns 1 when it did, 0 otherwise.
GT_FUNCTION(0x08AC3A98u, get_suffixed_entry_path, Word, (Game &game, Ptr<Object_08AC30B4> self, u32 output, s32 limit)) {
    const u32 lock = self + 0xB68u;
    GT_FRAME(0x120u);
    if (signed_of(self->entry_index) < 0) {
        if (pick_next_entry_index(game, self) == 0u) {
            return 0u;
        }
    }
    gt_libc_page_heap_heap_lock(game, lock);
    if (get_entry_name(game, address_of(self->directory), self->entry_index, frame.at(0u), 0x100u) == 0u) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return 0u;
    }
    const u32 length = gt_libc_strlen(game, frame.at(0u));
    u32 result = 0u;
    if (signed_of(length) >= 5) {
        if (static_cast<u32>(libc_strcasecmp(game, frame.at(0u) + length - 4u, text_08CB46FC)) == 0u) {
            const u32 text = self + 0xC12u;
            const u32 total = length + gt_libc_strlen(game, text);
            if (signed_of(total) < limit) {
                libc_strcpy(game, output, text);
                append_c_string_at_end(game, output, frame.at(0u));
                result = 1u;
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// True when the signed byte `ch` is an ASCII letter or digit.
GT_FUNCTION(0x08AC447Cu, is_ascii_alphanumeric, Word, (Game &, u32 character)) {
    const u32 ch = static_cast<u32>(signed_of(character));
    const bool digit = ((ch - 0x30u) & 0xFFu) < 0xAu;
    const bool letter = ((ch - 0x41u) & 0xFFu) < 0x1Au;
    return letter || digit ? 1u : 0u;
}

// Under the lock at self+8: when the float at +0x25AC is zero the byte at +0x25B2 is cleared; the pending object at
// +0x25B8 is taken and cleared, and after the unlock released through 0x08B1B99C when it was set.
GT_FUNCTION(0x08AC5014u, release_pending_thread, Void, (Game &game, Ptr<Object_08AC4ED4> self)) {
    const u32 lock = self + 8u;
    u32 pending = 0u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (self->fade_rate == 0.0f) self->f25B2 = 0u;
        pending = self->pending_thread;
        self->pending_thread = 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
    }
    if (pending != 0u) destroy_and_delete_global_thread(game, pending);
}

// Resets `owner`: 0x08AC4ED4(owner), 0x08AC5014(owner), clears the words at +0 and +4, runs 0x08C3CC54(+0x25C0),
// 0x08AC64FC(+0x460) and 0x08B28BE0(+0x30), then tail-calls 0x08B28DC4(+8).
GT_FUNCTION(0x08AC653Cu, tear_down_pooled_object, Void, (Game &game, Ptr<Object_08AC4ED4> owner)) {
    {
        GT_FRAME(0x10u);
        start_fade_out(game, owner, 0.0f);
        release_pending_thread(game, owner);
        owner->f0 = 0u;
        owner->f4 = 0u;
        Class_08CD6708_destroy(game, address_of(owner->f25C0));
        Class_08CD6690_destroy(game, address_of(owner->f460));
        func_08B28BE0(game);
    }
    LightMutex_delete_mutex(game, owner + 8u);
}

// Resets the state block at `self`: initialises the sub-objects at +8, +0x30 and +0x460, clears the flags, timers
// and counters, sets the floats at +0x259C and +0x25A4 to 1.0f, builds the table at +0x5C (0x400 entries) and
// clears the pointer pair at +0 and +4.
GT_FUNCTION(0x08AC6658u, initialize_player_state, Void, (Game &game, Ptr<Object_08AC4E60> self)) {
    GT_FRAME(0x10u);
    LightMutex_create(game, address_of(self->lock));
    RecursiveLock_reset(game, address_of(self->lock.channel));
    Class_08CD6690_construct_2(game, address_of(self->f460));
    self->f25B1 = 0u;
    self->thread_started = 0u;
    self->f25A4 = 1.0f;
    self->f25B3 = 0u;
    self->f259C = 1.0f;
    self->f2598 = 0.0f;
    self->f25A0 = 0u;
    self->fade_scale = 0.0f;
    self->f25AC = 0u;
    self->f25B0 = 0u;
    self->f25B4 = 0u;
    self->thread_handle = 0u;
    self->f25BC = 0u;
    Class_08CD6708_construct(game, address_of(self->f25C0), self + 0x6A00u, 2u);
    self->f25E0 = 0xFFFFFFFFu;
    self->f25DC = 0u;
    self->f25E4 = 0u;
    gt_libc_memset(game, self + 0x5Cu, 0u, 0x400u);
    self->f4 = 0u;
    self->owner = 0u;
}

// Under the lock at self+8: sets the byte at +0x25B2, builds the frame block (0x2000, self, 0x08AC6414, 0) through
// 0x08B2E314(1, 0), feeds 0x08B2E134's answer into 0x08B1B92C(block+8, block, answer, 0) and stores the word at
// +0x25B8; unlocks.
GT_FUNCTION(0x08AC67B0u, start_thread_3, Void, (Game &game, Ptr<Object_08AC4E60> self)) {
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->lock);
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    gt_libc_page_heap_heap_lock(game, lock);
    self->thread_started = 1u;
    local_0[1] = 0x2000u;
    put(game, frame.at(0xCu), self);
    put(game, frame.at(8u), 0x08AC6414u);
    local_0[0] = 0u;
    const u32 created = get_ranged_priority(game, 1u, 0u);
    const u32 inner = func_08B2E134(game, created);
    const u32 handle = create_tagged_thread_record(game, frame.at(8u), address_of(local_0[0]), inner, 0u);
    self->thread_handle = handle;
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Releases the handle at +0x2C of `object` when it is valid (>= 0): locks, marks the field -1, calls platform::atrac_release_atrac_id on the
// handle and unlocks. Returns 1 either way.
GT_FUNCTION(0x08AC7140u, release_atrac_id, Void, (Game &game, Ptr<Object_08AC6FE0> object)) {
    GT_FRAME(0x10u);
    if (signed_of(object->stream_handle) >= 0) {
        gt_libc_page_heap_heap_lock(game, object);
        const u32 handle = object->stream_handle;
        object->stream_handle = 0xFFFFFFFFu;
        platform::atrac_release_atrac_id(game, handle);
        gt_libc_page_heap_heap_unlock(game, object);
    }
}

} // namespace gt::game
