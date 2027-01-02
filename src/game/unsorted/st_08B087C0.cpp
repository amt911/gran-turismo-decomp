// Structured rewrites of functions from 08B087C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B087C0 {

using namespace gt::game::structured;

namespace {

// Takes a try-lock word (0 = free, 1 = held) with ll/sc; false when someone else holds it.
static bool try_lock_118(Game &game, u32 lock) {
    if (word(game, lock) != 0u) return false;
    put(game, lock, 1u);
    return true;
}
// Releases a try-lock word, but only if it still holds exactly 1.
static void unlock_118(Game &game, u32 lock) {
    if (word(game, lock) == 1u) put(game, lock, 0u);
}

} // namespace

} // namespace st_08B087C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B087C0;

// Calls the virtual at +0xD4 of self, stores the pair (a1, a2) in the first of 16 empty 8-byte slots (the slot is empty when the
// word at self+0x2C+8n is 0), then tail calls the virtual at +0xD8.
GT_FUNCTION(0x08B087C0u, add_handler, Void, (Game &game, Ptr<Object_08B08544> self, u32 first, Ptr<Object_088EB964> second)) {
    Ptr<Object_08B087C0_examined> examined = 0u;
    {
        GT_FRAME(0x10u);
        call_virtual(game, self, 0xD4u, {self, first, second});
        for (u32 index = 0u; index < 16u; ++index) {
            examined = address_of(self->handlers[index]);
            if (examined->f0 == 0u) {
                examined->f0 = first;
                examined->f4 = second;
                break;
            }
        }
    }
    const Ptr<Object_08B08544_vtable> table = self->method_table;
    call_address(game, table->callback, {self, examined, 16u});
}

// Sets the byte at +0x39 of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
GT_FUNCTION(0x08B08DECu, set_byte_if_unlocked, Void, (Game &game, Ptr<Object_08B089DC> handle, u32 value)) {
    if (!try_lock_118(game, handle->inner + 0x1A8u)) return;
    handle->inner->f39 = value;
    unlock_118(game, handle->inner + 0x1A8u);
}

// Sets the byte at +0x3A of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
GT_FUNCTION(0x08B08E50u, set_next_byte_if_unlocked, Word, (Game &game, Ptr<Object_08B08E50> handle, u32 value)) {
    if (!try_lock_118(game, handle->f0 + 0x1A8u)) return 1u;
    handle->f0->f3A = value;
    unlock_118(game, handle->f0 + 0x1A8u);
    return 1u;
}

// Sets the word at +4 of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
GT_FUNCTION(0x08B08F1Cu, set_second_word_if_unlocked, Void, (Game &game, Ptr<Object_08B089DC> handle, u32 value)) {
    if (!try_lock_118(game, handle->inner + 0x1A8u)) return;
    handle->inner->f4 = value;
    unlock_118(game, handle->inner + 0x1A8u);
}

// Sets the word at +0 of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
GT_FUNCTION(0x08B08F80u, set_first_word_if_unlocked, Word, (Game &game, Ptr<Object_08B08F80> handle, u32 value)) {
    if (!try_lock_118(game, handle->f0 + 0x1A8u)) return 1u;
    handle->f0->f0 = value;
    unlock_118(game, handle->f0 + 0x1A8u);
    return 1u;
}

// Sets the word at +0xC of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
GT_FUNCTION(0x08B09178u, set_fourth_word_if_unlocked, Word, (Game &game, Ptr<Object_08B09178> handle, u32 value)) {
    if (!try_lock_118(game, handle->f0 + 0x1A8u)) return 1u;
    handle->f0->fC = value;
    unlock_118(game, handle->f0 + 0x1A8u);
    return 1u;
}

// When the word at 0x08D47348 is set: builds a buffer from (a0, a1) on the stack and passes a request describing it to
// 0x08B09538.
GT_FUNCTION(0x08B09FA0u, send_record_request, Word, (Game &game, Ptr<Object_08B09B5C> first, u32 second)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_088D4768_1, buffer, 0x20u);
    if (g_08D47348 == 0u) return 0x08D40000u;
    func_08B09F98(game, &buffer);
    copy_record_if_key_matches(game, first, second, &buffer);
    const u32 request = frame.at(0u);
    put(game, request, 3u);
    put(game, request + 0x10u, 0xFFFFFFFFu);
    put(game, request + 0x14u, address_of(buffer));
    put(game, request + 0x18u, 0x28u);
    put(game, request + 4u, 0u);
    put(game, request + 8u, 0u);
    put(game, request + 0xCu, 0xFFFFFFFFu);
    put(game, request + 0x1Cu, 0u);
    return invoke_global_handler(game, request);
}

// Under the lock at 0x08D473E8, asks the object at (*self)+0x110 about a kind a1 (0 = the default kind at 0x08CE0A24): kind 2
// answers whether virtual +0x9C is non-null, kind 5 returns virtual +0x9C if virtual +0x18 says 5, anything else 0.
GT_FUNCTION(0x08B0A83Cu, is_communicator_initialized, Word, (Game &game, Ptr<Object_08B0A83C> self, u32 kind)) {
    const u32 mutex = &g_session_mutex;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, mutex);
    if (kind == 0u) kind = g_default_parameter;
    const u32 object = self->owner->f110;
    u32 result = 0u;
    if (object != 0u) {
        if (kind == 2u) {
            if (call_virtual(game, object, 0x9Cu, {object}).v0 != 0u) result = 1u;
        } else if (kind == 5u) {
            if (call_virtual(game, object, 0x18u, {object}).v0 == kind) {
                result = call_virtual(game, object, 0x9Cu, {object}).v0;
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
    return result;
}

// Pushes the item a1 (if not null) into the 16-entry ring at a0 (head +0, tail +4, entries +8) under the lock at +0x48; a full
// ring drops its oldest entry by advancing the tail.
GT_FUNCTION(0x08B0A910u, push_ring_item, Word, (Game &game, Ptr<Object_08B0A910> ring, u32 item)) {
    const u32 mutex = ring + 0x48u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, mutex);
        if (item != 0u) {
            const u32 head = ring->head;
            const u32 tail = ring->f4;
            const u32 next = (head + 1u) % 16u;
            ring->items[head] = item;
            ring->head = next;
            if (next == tail) ring->f4 = (next + 1u) % 16u;
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
}

// Binary searches the byte-swapped table at self+0x20 (count at +0xC, 16-byte entries) for the key a1; on a hit frees the
// entry's block (+4) and stores a2 at +4 and a3 at +8, byte-swapped. Returns 1 when found, else 0.
GT_FUNCTION(0x08B0B448u, replace_entry_data, Word, (Game &game, Ptr<Object_08B0B448> self, u32 key, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    const u32 count = __builtin_bswap32(self->count);
    const Ptr<Object_08B0B448_entry> entry = gt_libc_bsearch(game, key, self + 0x20u, count, 0x10u, 0x08B0B870u);
    if (entry == 0u) {
        return 0u;
    }
    gt_libc_free(game, __builtin_bswap32(entry->f4));
    entry->f8 = __builtin_bswap32(second);
    entry->f4 = __builtin_bswap32(first);
    return 1u;
}

// For each entry of the byte-swapped table at a0+0x20 (count at +0xC) with no size at +0xC: moves the word at +4 to +0xC and
// puts at +4 a new block from 0x08B2B4D8(16, size at +8 rounded up to 16).
GT_FUNCTION(0x08B0B508u, allocate_entry_buffers, Void, (Game &game, Ptr<Object_08B0B1F8> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B0B1D8> entry = address_of(self->entry);
    u32 stored_count = self->header[3u];
    for (s32 index = 0; index < signed_of(__builtin_bswap32(stored_count)); ++index, ++entry) {
        if (entry->is_allocated != 0u) continue;
        const u32 data = entry->key;
        const u32 size = (__builtin_bswap32(entry->size) + 0xFu) & ~0xFu;
        entry->is_allocated = data;
        const u32 block = allocate_aligned_with_retry(game, 0x10u, size);
        entry->key = __builtin_bswap32(block);
        stored_count = self->header[3u];
    }
}

// The reverse of 0x08B0B508: for each entry with a non-zero word at +0xC, frees the block at +4, moves the word at +0xC back
// to +4 and clears +0xC.
GT_FUNCTION(0x08B0B59Cu, restore_entry_blocks, Void, (Game &game, Ptr<Object_08B0B1F8> self)) {
    GT_FRAME(0x20u);
    Ptr<Object_08B0B1D8> entry = address_of(self->entry);
    u32 stored_count = self->header[3u];
    for (s32 index = 0; index < signed_of(__builtin_bswap32(stored_count)); ++index, ++entry) {
        if (entry->is_allocated == 0u) continue;
        gt_libc_free(game, __builtin_bswap32(entry->key));
        const u32 data = entry->is_allocated;
        entry->is_allocated = 0u;
        entry->key = data;
        stored_count = self->header[3u];
    }
}

} // namespace gt::game
