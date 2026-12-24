// Structured rewrites of functions from 08B087C0 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Calls the virtual at +0xD4 of self, stores the pair (a1, a2) in the first of 16 empty 8-byte slots (the slot is empty when the
// word at self+0x2C+8n is 0), then tail calls the virtual at +0xD8.
void func_08B087C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    u32 examined = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, self, 0xD4u, {self, first, second});
        for (u32 index = 0u; index < 16u; ++index) {
            examined = self + 0x2Cu + index * 8u;
            if (word(rt, examined) == 0u) {
                put(rt, examined, first);
                put(rt, examined + 4u, second);
                break;
            }
        }
    }
    const u32 table = word(rt, self);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0xD8u), {self, examined, 16u});
}

// Sets the byte at +0x39 of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
void func_08B08DEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    give(ctx, 1u);
    if (!try_lock_118(rt, word(rt, handle) + 0x1A8u)) return;
    put8(rt, word(rt, handle) + 0x39u, value);
    unlock_118(rt, word(rt, handle) + 0x1A8u);
}

// Sets the byte at +0x3A of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
void func_08B08E50(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    give(ctx, 1u);
    if (!try_lock_118(rt, word(rt, handle) + 0x1A8u)) return;
    put8(rt, word(rt, handle) + 0x3Au, value);
    unlock_118(rt, word(rt, handle) + 0x1A8u);
}

// Sets the word at +4 of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
void func_08B08F1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    give(ctx, 1u);
    if (!try_lock_118(rt, word(rt, handle) + 0x1A8u)) return;
    put(rt, word(rt, handle) + 4u, value);
    unlock_118(rt, word(rt, handle) + 0x1A8u);
}

// Sets the word at +0 of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
void func_08B08F80(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    give(ctx, 1u);
    if (!try_lock_118(rt, word(rt, handle) + 0x1A8u)) return;
    put(rt, word(rt, handle), value);
    unlock_118(rt, word(rt, handle) + 0x1A8u);
}

// Sets the word at +0xC of the object behind the handle a0 to a1, under the try-lock at +0x1A8; does nothing if it is held.
void func_08B09178(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    give(ctx, 1u);
    if (!try_lock_118(rt, word(rt, handle) + 0x1A8u)) return;
    put(rt, word(rt, handle) + 0xCu, value);
    unlock_118(rt, word(rt, handle) + 0x1A8u);
}

// When the word at 0x08D47348 is set: builds a buffer from (a0, a1) on the stack and passes a request describing it to
// 0x08B09538.
void func_08B09FA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 buffer = frame.at(0x20u);
    give(ctx, 0x08D40000u);
    if (word(rt, 0x08D47348u) == 0u) return;
    call(rt, ctx, 0x08B09F98u, {buffer, second});
    call(rt, ctx, 0x08B09B5Cu, {first, second, buffer});
    const u32 request = frame.at(0u);
    put(rt, request, 3u);
    put(rt, request + 0x10u, 0xFFFFFFFFu);
    put(rt, request + 0x14u, buffer);
    put(rt, request + 0x18u, 0x28u);
    put(rt, request + 4u, 0u);
    put(rt, request + 8u, 0u);
    put(rt, request + 0xCu, 0xFFFFFFFFu);
    put(rt, request + 0x1Cu, 0u);
    give(ctx, 0x28u);
    call(rt, ctx, 0x08B09538u, {request});
}

// Under the lock at 0x08D473E8, asks the object at (*self)+0x110 about a kind a1 (0 = the default kind at 0x08CE0A24): kind 2
// answers whether virtual +0x9C is non-null, kind 5 returns virtual +0x9C if virtual +0x18 says 5, anything else 0.
void func_08B0A83C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 kind = argument(ctx, 1);
    const u32 mutex = 0x08D473E8u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {mutex});
    if (kind == 0u) kind = word(rt, 0x08CE0A24u);
    const u32 object = word(rt, word(rt, self) + 0x110u);
    u32 result = 0u;
    if (object != 0u) {
        if (kind == 2u) {
            if (call_virtual(rt, ctx, object, 0x9Cu, {object}) != 0u) result = 1u;
        } else if (kind == 5u) {
            if (call_virtual(rt, ctx, object, 0x18u, {object}) == kind) {
                result = call_virtual(rt, ctx, object, 0x9Cu, {object});
            }
        }
    }
    call(rt, ctx, guest::heap_unlock, {mutex});
    give(ctx, result);
}

// Pushes the item a1 (if not null) into the 16-entry ring at a0 (head +0, tail +4, entries +8) under the lock at +0x48; a full
// ring drops its oldest entry by advancing the tail.
void func_08B0A910(Runtime &rt, AllegrexContext &ctx) {
    const u32 ring = argument(ctx, 0);
    const u32 item = argument(ctx, 1);
    const u32 mutex = ring + 0x48u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {mutex});
        if (item != 0u) {
            const u32 head = word(rt, ring);
            const u32 tail = word(rt, ring + 4u);
            const u32 next = (head + 1u) % 16u;
            const u32 slot = ring + head * 4u;
            put(rt, slot + 8u, item);
            put(rt, ring, next);
            if (next == tail) put(rt, ring + 4u, (next + 1u) % 16u);
            give(ctx, slot);
        }
    }
    tail_call(ctx, guest::heap_unlock, {mutex});
}

// Binary searches the byte-swapped table at self+0x20 (count at +0xC, 16-byte entries) for the key a1; on a hit frees the
// entry's block (+4) and stores a2 at +4 and a3 at +8, byte-swapped. Returns 1 when found, else 0.
void func_08B0B448(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = __builtin_bswap32(word(rt, self + 0xCu));
    const u32 entry = call(rt, ctx, guest::bsearch, {key, self + 0x20u, count, 0x10u, 0x08B0B870u});
    if (entry == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::free, {__builtin_bswap32(word(rt, entry + 4u))});
    put(rt, entry + 8u, __builtin_bswap32(second));
    put(rt, entry + 4u, __builtin_bswap32(first));
    give(ctx, 1u);
}

// For each entry of the byte-swapped table at a0+0x20 (count at +0xC) with no size at +0xC: moves the word at +4 to +0xC and
// puts at +4 a new block from 0x08B2B4D8(16, size at +8 rounded up to 16).
void func_08B0B508(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 entry = self + 0x20u;
    u32 stored_count = word(rt, self + 0xCu);
    for (s32 index = 0; index < signed_of(__builtin_bswap32(stored_count)); ++index, entry += 0x10u) {
        if (word(rt, entry + 0xCu) != 0u) continue;
        const u32 data = word(rt, entry + 4u);
        const u32 size = (__builtin_bswap32(word(rt, entry + 8u)) + 0xFu) & ~0xFu;
        put(rt, entry + 0xCu, data);
        const u32 block = call(rt, ctx, 0x08B2B4D8u, {0x10u, size});
        put(rt, entry + 4u, __builtin_bswap32(block));
        stored_count = word(rt, self + 0xCu);
    }
    give(ctx, 0u);
}

// The reverse of 0x08B0B508: for each entry with a non-zero word at +0xC, frees the block at +4, moves the word at +0xC back
// to +4 and clears +0xC.
void func_08B0B59C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 entry = self + 0x20u;
    u32 stored_count = word(rt, self + 0xCu);
    for (s32 index = 0; index < signed_of(__builtin_bswap32(stored_count)); ++index, entry += 0x10u) {
        if (word(rt, entry + 0xCu) == 0u) continue;
        call(rt, ctx, guest::free, {__builtin_bswap32(word(rt, entry + 4u))});
        const u32 data = word(rt, entry + 0xCu);
        put(rt, entry + 0xCu, 0u);
        put(rt, entry + 4u, data);
        stored_count = word(rt, self + 0xCu);
    }
    give(ctx, 0u);
}

} // namespace st_08B087C0
} // namespace gt::game

GT_DECOMP(0x08B087C0u, gt::game::st_08B087C0::func_08B087C0, gt::ReturnKind::Word);
GT_DECOMP(0x08B08DECu, gt::game::st_08B087C0::func_08B08DEC, gt::ReturnKind::Word);
GT_DECOMP(0x08B08E50u, gt::game::st_08B087C0::func_08B08E50, gt::ReturnKind::Word);
GT_DECOMP(0x08B08F1Cu, gt::game::st_08B087C0::func_08B08F1C, gt::ReturnKind::Word);
GT_DECOMP(0x08B08F80u, gt::game::st_08B087C0::func_08B08F80, gt::ReturnKind::Word);
GT_DECOMP(0x08B09178u, gt::game::st_08B087C0::func_08B09178, gt::ReturnKind::Word);
GT_DECOMP(0x08B09FA0u, gt::game::st_08B087C0::func_08B09FA0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A83Cu, gt::game::st_08B087C0::func_08B0A83C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A910u, gt::game::st_08B087C0::func_08B0A910, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B448u, gt::game::st_08B087C0::func_08B0B448, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B508u, gt::game::st_08B087C0::func_08B0B508, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B59Cu, gt::game::st_08B087C0::func_08B0B59C, gt::ReturnKind::Word);
