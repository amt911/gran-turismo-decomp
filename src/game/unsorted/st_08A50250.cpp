// Structured rewrites of functions from 08A50250 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Resets a0's +0x10 to its +8 and, with a key a1, walks the list at a0 + 0x14 (sentinel a0 + 0x18, payload at node + 0x10):
// the first payload whose first word 0x08B35FD8 compares equal to the key is stored at +0x10. Answers 1.
GT_FUNCTION(0x08A506B8u, func_08A506B8, Void, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x20u);
    put(game, self + 0x10u, word(game, self + 8u));
    if (key != 0u && word(game, self + 0x28u) != 0u) {
        const u32 sentinel = self + 0x18u;
        u32 node = word(game, self + 0x20u);
        while (node != sentinel) {
            const u32 item = word(game, node + 0x10u);
            const u32 match = gt_libc_strcmp(game, word(game, item), key);
            if (match == 0u) {
                put(game, self + 0x10u, item);
                break;
            }
            node = func_08B5F16C(game, node);
        }
    }
}

// Shuts down the global object at word(0x08CF68E8): releases its +0x6C, closes ids 0x8002 and 2, then tail-calls 0x08B58874(0x6D).
GT_FUNCTION(0x08A50CB0u, func_08A50CB0, Void, (Game &game)) {
    const u32 global = word(game, 0x08CF68E8u);
    Frame frame(game, 0x10u);
    const u32 resource = word(game, global + 0x6Cu);
    if (resource != 0u) func_08B56940(game);
    func_08B54FB8(game, 0x8002u);
    func_08B54FB8(game, 2u);
    frame.close();
    func_08B58874(game, 0x6Du);
}

// Answers 0xFFFF, or with priority a1 0xFFFF tail-calls 0x08B28DCC (phase a0 = 1) or 0x08B28DC4 (phase 0) on 0x08CF6D34.
GT_FUNCTION(0x08A50F70u, func_08A50F70, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08B28DCC(game, 0x08CF6D34u);
        return 0xFFFFu;
    }
    if (phase != 0u) return 0xFFFFu;
    if (priority == 0xFFFFu) return func_08B28DC4(game, 0x08CF6D34u);
    return 0xFFFFu;
}

// Loads a sprite strip (a0 = object, a1 = file name): opens the file through the import helpers (0x08C7AC70/0x08C7AC78/
// 0x08C7AC90/0x08C7ACA0/0x08C7ACB8) under the heap lock 0x08CF6D34, reads the descriptor, derives the byte geometry
// (width, height, bounds at +8..+0xB and the box at +0x14), allocates the strip (+0xC), its row table (+0x10) and flags
// (+0x28) and starts the worker (0x08B2E7DC) stored at +0x2C. v0 is the last call's (the failed allocation's or the
// start call's).
GT_FUNCTION(0x08A511E0u, func_08A511E0, Void, (Game &game, u32 self, u32 source)) {
    constexpr u32 kLock = 0x08CF6D34u;
    constexpr u32 kName = 0x08CAF38Cu;
    constexpr u32 kWorkerEntry = 0x08A5176Cu;
    Frame frame(game, 0x1F0u);
    const u32 status = frame.at(0u);
    const u32 descriptor = frame.at(0x14u);

    gt_libc_memset(game, descriptor, 0u, 0xA8u);
    gt_libc_page_heap_heap_lock(game, kLock);
    if (word(game, 0x08D69524u) == 0xBu) {
        const u32 made = call_address(game, 0x08C7AC90u, {source, kName, 0u, status}).v0;
        put(game, self, made);
        if (word(game, status) != 0u) put(game, self, 0u);
    }
    if (word(game, self) == 0u) {
        put16(game, frame.at(0x2Eu), 1u);
        put16(game, frame.at(0x28u), 0u);
        put16(game, frame.at(0x2Au), 0u);
        const u32 found = call_address(game, 0x08C7AC70u, {source, descriptor, status}).v0;
        if (word(game, status) != 0u) {
            gt_libc_page_heap_heap_unlock(game, kLock);
            return;
        }
        const u32 opened = call_address(game, 0x08C7ACA0u, {source, found, 0u, status}).v0;
        put(game, self, opened);
        if (word(game, status) != 0u) {
            gt_libc_page_heap_heap_unlock(game, kLock);
            return;
        }
    }
    put16(game, frame.at(0x2Eu), 3u);
    put16(game, frame.at(0x28u), 0u);
    put16(game, frame.at(0x2Au), 0u);
    const u32 found = call_address(game, 0x08C7AC70u, {source, descriptor, status}).v0;
    if (word(game, status) != 0u) {
        gt_libc_page_heap_heap_unlock(game, kLock);
        return;
    }
    const u32 opened = call_address(game, 0x08C7ACA0u, {source, found, 0u, status}).v0;
    put(game, self + 4u, opened);
    if (word(game, status) != 0u) {
        gt_libc_page_heap_heap_unlock(game, kLock);
        return;
    }
    u32 handle = word(game, self);
    if (handle == 0u) handle = opened;
    if (handle != 0u) {
        const u32 read = call_address(game, 0x08C7AC78u, {handle, frame.at(0xBCu)}).v0;
        put(game, status, read);
        if (read != 0u) {
            gt_libc_page_heap_heap_unlock(game, kLock);
            return;
        }
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
    const u32 configured = call_address(game, 0x08C7ACB8u, {source, 5u}).v0;
    put(game, status, configured);
    if (configured != 0u) return;

    const float left = float_at(game, frame.at(0xECu));
    const float top = -float_at(game, frame.at(0xF0u));
    const u32 height = u16_at(game, frame.at(0x10Eu));
    const u32 width = u16_at(game, frame.at(0x10Cu));
    const u32 left_word = static_cast<u32>(trunc_word(left));
    const u32 top_word = static_cast<u32>(trunc_word(top));
    const u32 right = left_word + 1u;
    const u32 below = top_word + 1u;
    put8(game, self + 9u, height);
    put8(game, self + 8u, width);
    put8(game, self + 0xAu, right);
    put8(game, self + 0xBu, below);
    put8(game, self + 0x15u, height - below);
    const u32 width_byte = u8_at(game, self + 8u);
    put8(game, self + 0x14u, 0u);
    put8(game, self + 0x16u, width_byte);
    const u32 height_byte = u8_at(game, self + 9u);
    put16(game, self + 0x18u, word(game, frame.at(0xDCu)));
    put8(game, self + 0x17u, height_byte);
    put16(game, self + 0x1Au, 0u);

    u32 stride = u8_at(game, self + 8u);
    if ((stride & 3u) != 0u) {
        do {
            stride = (stride + 1u) & 0xFFu;
        } while ((stride & 3u) != 0u);
        put8(game, self + 8u, stride);
    }
    const u32 rows = u8_at(game, self + 9u);
    const u32 lines = u16_at(game, self + 0x1Cu);
    const u32 row_bytes = ((stride >> 1) * rows + 0xFu) & 0xFFF0u;
    put16(game, self + 0x1Eu, row_bytes);
    const u32 strip = static_cast<u32>(gt_libc_memalign(game, 0x10u, row_bytes * lines));
    put(game, self + 0xCu, strip);
    if (strip == 0u) return;

    const u32 table = static_cast<u32>(gt_libc_memalign(game, 0x10u, u16_at(game, self + 0x1Cu) * 2u));
    put(game, self + 0x10u, table);
    if (table == 0u) return;
    gt_libc_memset(game, table, 0u, u16_at(game, self + 0x1Cu) * 2u);

    const u32 count = u16_at(game, self + 0x1Cu);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, count - 1u);
    const u32 flags = static_cast<u32>(gt_libc_memalign(game, 0x10u, count));
    put(game, self + 0x28u, flags);
    if (flags == 0u) return;
    gt_libc_memset(game, flags, 1u, u16_at(game, self + 0x1Cu));

    put(game, frame.at(0x08u), 0x4000u);
    put(game, frame.at(0x0Cu), kWorkerEntry);
    put(game, frame.at(0x10u), self);
    put(game, frame.at(0x04u), 0u);
    const u32 priority_class = func_08B2E314(game, 1u, 0u);
    const u32 priority = func_08B2E134(game, priority_class);
    const u32 worker = func_08B2E7DC(game, frame.at(0x0Cu), frame.at(0x04u), priority);
    put(game, self + 0x2Cu, worker);
    func_08B2E214(game, worker);
}

// Pumps the strip's ring (a0): under the heap lock it walks from word(a0 + 0x24) down to the next entry, and for each
// pending entry calls 0x08C7ACB0 on the handle then 0x08C7ACA8 on the row descriptor, marking it done and stepping the
// cursor back; after the walk it unlocks, calls 0x08B28C44(a0 + 0x30) and repeats until byte +0x5C is set. Answers that byte.
GT_FUNCTION(0x08A5159Cu, func_08A5159C, Word, (Game &game, u32 self)) {
    constexpr u32 kLock = 0x08CF6D34u;
    Frame frame(game, 0x80u);
    put8(game, self + 0x5Cu, 0u);
    u32 done = 0u;
    do {
        gt_libc_page_heap_heap_lock(game, kLock);
        const u32 start = word(game, self + 0x24u);
        const u32 count = u16_at(game, self + 0x1Cu);
        u32 stop = start + 1u;
        if (stop >= count) stop -= count;
        u32 current = start;
        for (;;) {
            const u32 flags = u8_at(game, word(game, self + 0x28u) + current);
            if (((flags ^ 1u) & 1u) != 0u) {
                const u32 entry = u16_at(game, word(game, self + 0x10u) + current * 2u);
                if (entry != 0u) {
                    u32 object = word(game, self);
                    if (((flags >> 1) & 3u) == 3u) {
                        const u32 other = word(game, self + 4u);
                        if (other != 0u) object = other;
                    }
                    if (object != 0u) {
                        call_address(game, 0x08C7ACB0u, {object, entry, frame.at(0x18u)});
                        const u32 record = word(game, self + 0xCu) + current * u16_at(game, self + 0x1Eu);
                        const u32 middle = u8_at(game, self + 9u);
                        const u32 first = u8_at(game, self + 8u);
                        const u32 last = u8_at(game, self + 0xBu);
                        const u32 shifted = word(game, frame.at(0x20u)) << 6;
                        const u32 adjustment = (middle - word(game, frame.at(0x24u)) - last) << 6;
                        put16(game, frame.at(0x10u), first >> 1);
                        put(game, frame.at(0x14u), record);
                        put16(game, frame.at(0xCu), first & 0xFFu);
                        put16(game, frame.at(0xEu), middle & 0xFFu);
                        put(game, frame.at(4u), shifted);
                        put(game, frame.at(8u), adjustment);
                        put(game, frame.at(0u), 0u);
                        put16(game, frame.at(0x12u), 0u);
                        call_address(game, 0x08C7ACA8u, {object, u16_at(game, word(game, self + 0x10u) + current * 2u), frame.at(0u), 0u, 0u, first, middle, shifted});
                    }
                    const u32 mark = word(game, self + 0x28u) + current;
                    put8(game, mark, u8_at(game, mark) | 1u);
                    if (word(game, self + 0x24u) != 0u) put(game, self + 0x24u, current - 1u);
                    else put(game, self + 0x24u, u16_at(game, self + 0x1Cu) - 1u);
                }
            }
            if (stop == current) break;
            current = current != 0u ? current - 1u : u16_at(game, self + 0x1Cu) - 1u;
        }
        gt_libc_page_heap_heap_unlock(game, kLock);
        func_08B28C44(game, self + 0x30u);
        done = u8_at(game, self + 0x5Cu);
    } while (done == 0u);
    return done;
}

// Rounds offset (a1) up to the alignment the object (a0) reports through its virtual +0x124.
GT_FUNCTION(0x08A527E8u, func_08A527E8, Word, (Game &game, u32 self, u32 offset)) {
    Frame frame(game, 0x10u);
    const u32 align = call_virtual(game, self, 0x124u, {self}).v0;
    const u32 mask = align - 1u;
    return (offset + mask) & ~mask;
}

// Compares the 4 bytes at a0 + 0x38 with the text a2 through 0x08C1D1AC(a0 + 0x38, a2): answers 1 when the 4 bytes at
// a0 + 0x3C differ from its result.
GT_FUNCTION(0x08A5356Cu, func_08A5356C, Word, (Game &game, u32 self, u32, u32 other)) {
    Frame frame(game, 0x10u);
    const u32 result = func_08C1D1AC(game, self + 0x38u, other);
    return (self + 0x3Cu) ^ result ? 1u : 0u;
}

// Sets up the object (a0): formats a text into frame +4 (0x08B85EB8), passes it to the object's virtual +0x108, drops the
// text, stores a new weak handle at +0x38, installs three handlers and copies the pairs at 0x08C8E9C0 / 0x08C8E9B8 into
// 0x08C1DCAC(object, 0x08CAF5B4, ...). v0 is the last call's.
GT_FUNCTION(0x08A53D4Cu, func_08A53D4C, Word, (Game &game, u32 object)) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    Frame frame(game, 0x30u);
    const u32 text = frame.at(4u);
    const u32 virtual_call = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, text, 0x08CAF5A0u, frame.at(1u));
    call_pointer(game, virtual_call, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != kEmptyString) {
        const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) func_08B8542C(game, header);
    }
    const u32 handle = func_08A5261C(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08A54FA4u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08A53C58u);
    func_08B87108(game, object, 0x08CAF5ACu, 0x08A53814u);
    put(game, frame.at(0x10u), word(game, 0x08C8E9C0u));
    put(game, frame.at(0x14u), word(game, 0x08C8E9C4u));
    put(game, frame.at(8u), word(game, 0x08C8E9B8u));
    put(game, frame.at(0xCu), word(game, 0x08C8E9BCu));
    return func_08C1DCAC(game, object, 0x08CAF5B4u, frame.at(0x10u), frame.at(8u));
}

// Builds and installs an entry for every node of the list at a0 + 0x44 (sentinel a0 + 0x3C): the object at node + 0x14
// gives the key word(object + 0x10) + word(a1 + 0x1C), or + word(word(a1 + 0x18) + 0xC) when that is zero; 0x08A57B54
// builds the entry on the frame, 0x08A56974 takes it and 0x08A5B9EC destroys it. After the walk v0 is the sentinel
// the last 0x08B5F16C answered (the end pointer); an empty list returns with v0 untouched.
GT_FUNCTION(0x08A54718u, func_08A54718, Void, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x40u);
    const u32 end = self + 0x3Cu;
    u32 node = word(game, self + 0x44u);
    if (node == end) return;
    do {
        const u32 object = word(game, node + 0x14u);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 base = word(game, object + 0x10u);
        u32 key;
        if (word(game, holder + 0x1Cu) != 0u) {
            key = word(game, holder + 0x1Cu) + base;
        } else {
            const u32 table = word(game, holder + 0x18u);
            if (table == 0u) gt_core_null_object_check(game);
            key = word(game, table + 0xCu) + base;
        }
        const u32 entry_object = word(game, node + 0x14u);
        if (entry_object == 0u) gt_core_null_object_check(game);
        func_08A57B54(game, frame.at(0u), entry_object + 0xCu, holder + 0x18u, key);
        const u32 built = word(game, frame.at(0u));
        if (built == 0u) gt_core_null_object_check(game);
        func_08A56974(game, built);
        gt_core_holder_destroy(game, frame.at(0u));
        node = func_08B5F16C(game, node);
    } while (node != end);
}

} // namespace gt::game
