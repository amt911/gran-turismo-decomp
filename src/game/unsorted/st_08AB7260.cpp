// Structured rewrites of functions from 08AB7260 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB7260 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters are at `text`; frees it on the last one (the empty string is kept).
static void release_string_r169(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {header + 8u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

} // namespace

} // namespace st_08AB7260
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AB7260;

// Compares the string at self + 0x14 with the one 0x08AB7004 gives for self, and formats a message into `output`:
// 0x08CB428C with both strings when they differ, 0x08CB42A0 with one when they are equal.
GT_FUNCTION(0x08AB7260u, func_08AB7260, Void, (Game &game, u32 self, u32 output)) {
    Frame frame(game, 0x40u);
    func_08AB7004(game, frame.at(0xCu), self);
    const u32 current = word(game, self + 0x14u);
    const u32 other = word(game, frame.at(0xCu));
    const u32 current_length = word(game, current - 0xCu);
    put(game, frame.at(0x10u), current_length);
    const u32 other_length = word(game, other - 0xCu);
    put(game, frame.at(0x14u), other_length);
    const u32 shorter = other_length < current_length ? other_length : current_length;
    u32 difference = current_length - other_length;
    const u32 compared = gt_libc_memcmp(game, current, other, shorter);
    if (compared != 0u) difference = compared;
    release_string_r169(game.rt, game.ctx, other, frame.at(2u));
    if (difference != 0u) {
        func_08AB6F7C(game, frame.at(8u), self);
        const u32 value = word(game, self + 0x14u);
        func_08A767EC(game, output, 0x08CB428Cu, word(game, frame.at(8u)), value);
        release_string_r169(game.rt, game.ctx, word(game, frame.at(8u)), frame.at(1u));
    } else {
        func_08AB6F7C(game, frame.at(4u), self);
        func_08A767EC(game, output, 0x08CB42A0u, word(game, frame.at(4u)));
        release_string_r169(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));
    }
}

// (record, object): when object is non-null and its +0xA8 is zero, resets the record's byte +0xC, copies object's +0xC8
// and +0xB8 into record+4/+8, calls 0x08ABB984(record, 0) and sets byte +0xD (v0 = 1); then tail-calls the handler at
// record+0x1C with the word at record+0x20 and object.
GT_FUNCTION(0x08AB91D8u, func_08AB91D8, Void, (Game &game, u32 record, u32 object)) {
    {
        Frame frame(game, 0x10u);
        if (object != 0u) {
            const u32 busy = word(game, object + 0xA8u);
            if (busy == 0u) {
                const u32 first = word(game, object + 0xC8u);
                const u32 second = word(game, object + 0xB8u);
                put8(game, record + 0xCu, 0u);
                put(game, record + 4u, first);
                put(game, record + 8u, second);
                func_08ABB984(game, record, 0u);
                put8(game, record + 0xDu, 1u);
            }
        }
    }
    const u32 handler = word(game, record + 0x1Cu);
    if (handler != 0u) call_address(game, handler, {word(game, record + 0x20u), object});
}

// (container): drains the container's work list (node at +0x44, lock at +0x14) while byte +0x4C is set: takes a node off
// (clearing +0x48 when empty), runs its virtual +0x38 hook, 0x08ABA914(node) and the node's +0x14 callback with its
// +0x18 link; returns 0 once the flag is clear.
GT_FUNCTION(0x08ABAC94u, func_08ABAC94, Word, (Game &game, u32 container)) {
    Frame frame(game, 0x20u);
    const u32 base = container + 0x14u;
    while (u8_at(game, container + 0x4Cu) != 0u) {
        func_08B28C44(game, base);
        for (;;) {
            func_08B34888(game, base);
            const u32 node = word(game, container + 0x44u);
            if (node != 0u) {
                const u32 next = word(game, node + 4u);
                put(game, container + 0x44u, next);
                if (next == 0u) put(game, container + 0x48u, 0u);
            }
            func_08B34B24(game, base);
            if (node == 0u) break;
            const u32 map = word(game, node + 8u);
            const u32 holder = word(game, map);
            call_virtual(game, holder, 0x38u, {holder, map});
            func_08B34888(game, base);
            const u32 callback = word(game, node + 0x14u);
            const u32 link = word(game, node + 0x18u);
            func_08ABA914(game, node);
            func_08B34B24(game, base);
            if (callback != 0u) call_pointer(game, callback, {link});
        }
    }
    return 0u;  // the cleared running byte
}

// Runs the deferred work of the list at self (a0) + 0x20: clears a 0x20-byte scratch matrix, sets up a scratch object
// at sp+8 (0x08C3C4E0), then while the list has a pending entry copies it through the lock into the matrix, drops it
// from the list and processes the scratch object; then drains the deferred callbacks stored at sp+0 and returns
// 0x08C3C518(scratch).
GT_FUNCTION(0x08ABD44Cu, func_08ABD44C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x60u);
    const u32 matrix = frame.at(0x24u);
    for (u32 i = 0u; i < 0x20u; i += 4u) put(game, matrix + i, 0u);
    const u32 scratch = frame.at(8u);
    func_08C3C4E0(game, scratch, matrix, 4u);
    const u32 list = self + 0x20u;
    if (word(game, list + 0xCu) != 0u) {
        const u32 lock = self + 0x3Cu;
        do {
            put(game, frame.at(0u), 0u);
            put(game, frame.at(4u), 0u);
            gt_libc_page_heap_heap_lock(game, lock);
            const u32 first = word(game, list + 0x10u);
            const u32 left = word(game, list + 8u);
            const u32 right = word(game, list + 0x14u);
            gt_libc_memcpy(game, frame.at(0u), left * right + first, right);
            func_08B24A60(game, list, 1u);
            gt_libc_page_heap_heap_unlock(game, lock);
            const u32 low = word(game, frame.at(0x18u));
            const u32 high = word(game, frame.at(0x1Cu));
            const u32 value = word(game, frame.at(0xCu));
            gt_libc_memcpy(game, value * high + low, frame.at(0u), high);
            func_08B24A8C(game, scratch, 1u);
        } while (word(game, list + 0xCu) != 0u);
    }
    while (word(game, frame.at(0x14u)) != 0u) {
        const u32 low = word(game, frame.at(0x18u));
        const u32 high = word(game, frame.at(0x1Cu));
        const u32 value = word(game, frame.at(0x10u));
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0u);
        gt_libc_memcpy(game, frame.at(0u), value * high + low, high);
        func_08B24A60(game, scratch, 1u);
        const u32 callback = word(game, frame.at(0u));
        if (callback != 0u) call_pointer(game, callback, {word(game, frame.at(4u))});
    }
    return func_08C3C518(game, scratch);
}

// Advances the cursor at self+0xC98 from the count 0x08AC38AC(self+0x9DC) gives. Count <= 0: cursor = -1, returns 0.
// Otherwise the cursor becomes (old + 1) mod count (0 while the old one is negative) when +0xCA8 is clear, or the
// result of 0x08AC30B4(self, 0) (refreshing +0xC9C on change) when it is set. Returns 1.
GT_FUNCTION(0x08AC391Cu, func_08AC391C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const s32 count = signed_of(func_08AC38AC(game, self + 0x9DCu));
    if (count <= 0) {
        put(game, self + 0xC98u, 0xFFFFFFFFu);
        return 0u;
    }
    u32 cursor = 0u;
    if (u8_at(game, self + 0xCA8u) == 0u) {
        const s32 previous = s32_at(game, self + 0xC98u);
        if (previous >= 0) cursor = static_cast<u32>(signed_of(static_cast<u32>(previous) + 1u) % count);
    } else {
        const u32 known = word(game, self + 0xC9Cu);
        if (known != static_cast<u32>(count)) {
            put(game, self + 0xC9Cu, static_cast<u32>(count));
            put(game, self + 0xCA0u, 0u);
            put(game, self + 0xCA4u, 0u);
        }
        cursor = func_08AC30B4(game, self);
    }
    put(game, self + 0xC98u, cursor);
    return 1u;
}

// Decoder loop of an audio stream (a0 = the player) while its running byte +0x567 is set: it takes samples from the ring at
// +0x5BC (or clears a requested count) and copies them into 0x400-frame output blocks, ending each full or cut-short block.
GT_FUNCTION(0x08AC7A98u, func_08AC7A98, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    const u32 ring = self + 0x5BCu;
    const u32 samples = self + 0x20680u;
    const u32 lock = self + 0x8u;
    const u32 state = self + 0x578u;
    Frame frame(game, 0x40u);
    const u32 remaining_slot = frame.at(0x4u);
    const u32 channels = word(game, ring + 0x30u);
    u32 out = 0u;
    u32 filled = 0u;
    while (u8_at(game, self + 0x567u) != 0u) {
        const s32 request = s32_at(game, self + 0x5A4u);
        put(game, remaining_slot, 0u);
        if (request > 0) {
            const u32 chunk = request < 0x801 ? static_cast<u32>(request) : 0x800u;
            put(game, frame.at(0u), 0x800u);
            put(game, self + 0x5A4u, static_cast<u32>(request) - chunk);
            put(game, remaining_slot, chunk);
            gt_libc_memset(game, samples, 0u, chunk * 4u);
        } else {
            const u32 status = func_08AC7548(game, ring, samples, remaining_slot);
            if (status != 0u) {
                if (status == 2u) return status;
                func_08B2E2B8(game, 0x2710u);
                if ((result = func_08AC7508(game, ring)) != 0u) return result;
                continue;
            }
        }
        u32 total = 0u;
        while (word(game, remaining_slot) != 0u) {
            if (out == 0u) {
                for (;;) {
                    func_08B34888(game, lock);
                    if (word(game, state + 0x18u) == word(game, state + 0xCu)) {
                        put8(game, self + 0x594u, 1u);
                        func_08B34B2C(game, lock);
                    }
                    out = word(game, state + 0x10u) + word(game, state + 0x4u) * word(game, state + 0x14u);
                    func_08B34B24(game, lock);
                    if (u8_at(game, self + 0x567u) == 0u || out != 0u) break;
                }
                if (u8_at(game, self + 0x567u) == 0u) break;
            }
            const u32 remaining = word(game, remaining_slot);
            const u32 room = 0x400u - filled;
            put(game, frame.at(0x8u), room);
            const u32 count = room < remaining ? room : remaining;
            gt_libc_memcpy(game, out + filled * channels * 2u, samples + channels * total * 2u, channels * count * 2u);
            const u32 left = word(game, remaining_slot) - count;
            filled += count;
            total += count;
            put(game, remaining_slot, left);
            if (filled < 0x400u) {
                if (func_08AC7508(game, ring) == 0u) continue;
                gt_libc_memset(game, out + channels * filled * 2u, 0u, channels * (0x400u - filled) * 2u);
            }
            func_08B34888(game, lock);
            func_08B24A8C(game, state, 1u);
            func_08B34B24(game, lock);
            out = 0u;
            filled = 0u;
        }
        if ((result = func_08AC7508(game, ring)) != 0u) return result;
    }
    return 0u;  // the running byte
}

} // namespace gt::game
