// Structured rewrites of functions from 08B087C0 on, in address order (each was a register-style body before; same address, same behaviour).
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
static bool try_lock_118(Runtime &rt, u32 lock) {
    if (word(rt, lock) != 0u) return false;
    put(rt, lock, 1u);
    return true;
}
// Releases a try-lock word, but only if it still holds exactly 1.
static void unlock_118(Runtime &rt, u32 lock) {
    if (word(rt, lock) == 1u) put(rt, lock, 0u);
}

} // namespace

} // namespace st_08B087C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B087C0;

// Calls the virtual at +0xD4 of self, stores the pair (a1, a2) in the first of 16 empty 8-byte slots (the slot is empty when the
// word at self+0x2C+8n is 0), then tail calls the virtual at +0xD8.
GT_FUNCTION(0x08B087C0u, func_08B087C0, Void, (Game &game, u32 self, u32 first, u32 second)) {
    u32 examined = 0u;
    {
        Frame frame(game, 0x10u);
        call_virtual(game, self, 0xD4u, {self, first, second});
        for (u32 index = 0u; index < 16u; ++index) {
            examined = self + 0x2Cu + index * 8u;
            if (word(game, examined) == 0u) {
                put(game, examined, first);
                put(game, examined + 4u, second);
                break;
            }
        }
    }
    const u32 table = word(game, self);
    call_address(game, word(game, table + 0xD8u), {self, examined, 16u});
}

// Sets the byte at +0x39 of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
GT_FUNCTION(0x08B08DECu, func_08B08DEC, Void, (Game &game, u32 handle, u32 value)) {
    if (!try_lock_118(game, word(game, handle) + 0x1A8u)) return;
    put8(game, word(game, handle) + 0x39u, value);
    unlock_118(game, word(game, handle) + 0x1A8u);
}

// Sets the byte at +0x3A of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
GT_FUNCTION(0x08B08E50u, func_08B08E50, Word, (Game &game, u32 handle, u32 value)) {
    if (!try_lock_118(game, word(game, handle) + 0x1A8u)) return 1u;
    put8(game, word(game, handle) + 0x3Au, value);
    unlock_118(game, word(game, handle) + 0x1A8u);
    return 1u;
}

// Sets the word at +4 of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
GT_FUNCTION(0x08B08F1Cu, func_08B08F1C, Void, (Game &game, u32 handle, u32 value)) {
    if (!try_lock_118(game, word(game, handle) + 0x1A8u)) return;
    put(game, word(game, handle) + 4u, value);
    unlock_118(game, word(game, handle) + 0x1A8u);
}

// Sets the word at +0 of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
GT_FUNCTION(0x08B08F80u, func_08B08F80, Word, (Game &game, u32 handle, u32 value)) {
    if (!try_lock_118(game, word(game, handle) + 0x1A8u)) return 1u;
    put(game, word(game, handle), value);
    unlock_118(game, word(game, handle) + 0x1A8u);
    return 1u;
}

// Sets the word at +0xC of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
GT_FUNCTION(0x08B09178u, func_08B09178, Word, (Game &game, u32 handle, u32 value)) {
    if (!try_lock_118(game, word(game, handle) + 0x1A8u)) return 1u;
    put(game, word(game, handle) + 0xCu, value);
    unlock_118(game, word(game, handle) + 0x1A8u);
    return 1u;
}

// When the word at 0x08D47348 is set: builds a buffer from (a0, a1) on the stack and passes a request describing it to
// 0x08B09538.
GT_FUNCTION(0x08B09FA0u, func_08B09FA0, Word, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x60u);
    const u32 buffer = frame.at(0x20u);
    if (word(game, 0x08D47348u) == 0u) return 0x08D40000u;
    func_08B09F98(game, buffer);
    func_08B09B5C(game, first, second, buffer);
    const u32 request = frame.at(0u);
    put(game, request, 3u);
    put(game, request + 0x10u, 0xFFFFFFFFu);
    put(game, request + 0x14u, buffer);
    put(game, request + 0x18u, 0x28u);
    put(game, request + 4u, 0u);
    put(game, request + 8u, 0u);
    put(game, request + 0xCu, 0xFFFFFFFFu);
    put(game, request + 0x1Cu, 0u);
    return func_08B09538(game, request);
}

// Under the lock at 0x08D473E8, asks the object at (*self)+0x110 about a kind a1 (0 = the default kind at 0x08CE0A24): kind 2
// answers whether virtual +0x9C is non-null, kind 5 returns virtual +0x9C if virtual +0x18 says 5, anything else 0.
GT_FUNCTION(0x08B0A83Cu, func_08B0A83C, Word, (Game &game, u32 self, u32 kind)) {
    const u32 mutex = 0x08D473E8u;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, mutex);
    if (kind == 0u) kind = word(game, 0x08CE0A24u);
    const u32 object = word(game, word(game, self) + 0x110u);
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
GT_FUNCTION(0x08B0A910u, func_08B0A910, Word, (Game &game, u32 ring, u32 item)) {
    const u32 mutex = ring + 0x48u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, mutex);
        if (item != 0u) {
            const u32 head = word(game, ring);
            const u32 tail = word(game, ring + 4u);
            const u32 next = (head + 1u) % 16u;
            const u32 slot = ring + head * 4u;
            put(game, slot + 8u, item);
            put(game, ring, next);
            if (next == tail) put(game, ring + 4u, (next + 1u) % 16u);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
}

// Binary searches the byte-swapped table at self+0x20 (count at +0xC, 16-byte entries) for the key a1; on a hit frees the
// entry's block (+4) and stores a2 at +4 and a3 at +8, byte-swapped. Returns 1 when found, else 0.
GT_FUNCTION(0x08B0B448u, func_08B0B448, Word, (Game &game, u32 self, u32 key, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    const u32 count = __builtin_bswap32(word(game, self + 0xCu));
    const u32 entry = gt_libc_bsearch(game, key, self + 0x20u, count, 0x10u, 0x08B0B870u);
    if (entry == 0u) {
        return 0u;
    }
    gt_libc_free(game, __builtin_bswap32(word(game, entry + 4u)));
    put(game, entry + 8u, __builtin_bswap32(second));
    put(game, entry + 4u, __builtin_bswap32(first));
    return 1u;
}

// For each entry of the byte-swapped table at a0+0x20 (count at +0xC) with no size at +0xC: moves the word at +4 to +0xC and
// puts at +4 a new block from 0x08B2B4D8(16, size at +8 rounded up to 16).
GT_FUNCTION(0x08B0B508u, func_08B0B508, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 entry = self + 0x20u;
    u32 stored_count = word(game, self + 0xCu);
    for (s32 index = 0; index < signed_of(__builtin_bswap32(stored_count)); ++index, entry += 0x10u) {
        if (word(game, entry + 0xCu) != 0u) continue;
        const u32 data = word(game, entry + 4u);
        const u32 size = (__builtin_bswap32(word(game, entry + 8u)) + 0xFu) & ~0xFu;
        put(game, entry + 0xCu, data);
        const u32 block = func_08B2B4D8(game, 0x10u, size);
        put(game, entry + 4u, __builtin_bswap32(block));
        stored_count = word(game, self + 0xCu);
    }
}

// The reverse of 0x08B0B508: for each entry with a non-zero word at +0xC, frees the block at +4, moves the word at +0xC back
// to +4 and clears +0xC.
GT_FUNCTION(0x08B0B59Cu, func_08B0B59C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    u32 entry = self + 0x20u;
    u32 stored_count = word(game, self + 0xCu);
    for (s32 index = 0; index < signed_of(__builtin_bswap32(stored_count)); ++index, entry += 0x10u) {
        if (word(game, entry + 0xCu) == 0u) continue;
        gt_libc_free(game, __builtin_bswap32(word(game, entry + 4u)));
        const u32 data = word(game, entry + 0xCu);
        put(game, entry + 0xCu, 0u);
        put(game, entry + 4u, data);
        stored_count = word(game, self + 0xCu);
    }
}

} // namespace gt::game
