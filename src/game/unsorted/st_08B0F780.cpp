// Structured rewrites of functions from 08B0F780 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0F780 {

using namespace gt::game::structured;

namespace {

// Copies `bytes` bytes (a multiple of 4) the way the compiler copies a structure: blocks of 16 read whole and then
// written, and the words left over likewise.
static void copy_struct_120(Runtime &rt, u32 to, u32 from, u32 bytes) {
    for (u32 done = 0u; done < bytes;) {
        const u32 count = bytes - done >= 16u ? 4u : (bytes - done) / 4u;
        u32 block[4] = {};
        for (u32 i = 0u; i < count; ++i) block[i] = word(rt, from + done + i * 4u);
        for (u32 i = 0u; i < count; ++i) put(rt, to + done + i * 4u, block[i]);
        done += count * 4u;
    }
}

} // namespace

// Under the lock at 0x08D47468, finds the first object of the list at 0x08D47460 whose virtual +0x1C accepts `value`
// (a0) and answers what its virtual +0x28 gives, or 0 when none does.
void func_08B11258(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B34888u, {0x08D47468u});
    u32 found = 0u;
    for (u32 node = word(rt, 0x08D47460u); node != 0u; node = word(rt, node + 8u)) {
        const u32 object = word(rt, node);
        if (call_virtual(rt, ctx, object, 0x1Cu, {object, value}) != 0u) {
            found = call_virtual(rt, ctx, object, 0x28u, {object});
            break;
        }
    }
    call(rt, ctx, 0x08B34B24u, {0x08D47468u});
    give(ctx, found);
}

// Static constructor / destructor of the globals around 0x08D474C0-0x08D477F0: a0 = 1 constructs, 0 destroys, both
// only when a1 (the priority) is 0xFFFF.
void func_08B12490(Runtime &rt, AllegrexContext &ctx) {
    const u32 construct = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    u32 last = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 1u);
        if (construct == 1u) {
            give(ctx, 0xFFFFu);
            if (priority == 0xFFFFu) {
                call(rt, ctx, 0x08B28DCCu, {0x08D477F0u});
                call(rt, ctx, 0x08C4C9DCu, {0x08D477D4u, 0x08D47554u, 0x280u, 0x14u});
                call(rt, ctx, 0x08B84C34u, {0x08D47540u, 0x08CB4B60u, 0x08D47500u});
                last = 0x08B84C84u;
            }
        } else if (construct == 0u) {
            give(ctx, 0xFFFFu);
            if (priority == 0xFFFFu) {
                call(rt, ctx, 0x08B84D4Cu, {0x08D474C0u});
                call(rt, ctx, 0x08B84D5Cu, {0x08D47540u});
                call(rt, ctx, 0x08C4C920u, {0x08D477D4u});
                last = 0x08B28DC4u;
            }
        }
    }
    if (last == 0x08B84C84u) {
        tail_call(ctx, last, {0x08D474C0u, 0x08CB4B74u, 0x40u});
    } else if (last != 0u) {
        tail_call(ctx, last, {0x08D477F0u});
    }
}

// Seek in a stream (a1) that is a window of a file: a2 = origin (0 start, 1 current, 2 end), t0 = offset. Answers the new
// position (64-bit), or -1 with the error code at stream+4. A failed seek is retried once after 0x08B1297C(a0, stream).
void func_08B12ABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    const u32 origin = argument(ctx, 2);
    const u32 offset = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, stream + 0xCu) != 0u) {
        put(rt, stream + 4u, 2u);
        give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
        return;
    }
    // +0 descriptor, +4 start in the file, +8 position, +0xC bytes left
    const u32 window = word(rt, stream + 0x10u);
    const u32 current = word(rt, window + 8u);
    const u32 end = current + word(rt, window + 0xCu);
    u32 target = 0u;
    if (origin == 0u || origin == 1u || origin == 2u) {
        target = origin == 1u ? current + offset : origin == 2u ? end + offset : offset;
        if (signed_of(target) < 0 || end < target) {
            put(rt, stream + 4u, 15u);
            give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
            return;
        }
    }
    u32 reached = 0u;
    bool done = false;
    if (s32_at(rt, window + 0x10u) > 0) {
        const u32 start = word(rt, window + 4u);
        reached = call(rt, ctx, 0x08B33B30u, {word(rt, window), argument(ctx, 1), target + start, 0u, 0u});
        done = signed_of(given_high(ctx)) >= 0;
        if (!done) call(rt, ctx, 0x08B1297Cu, {owner, stream});
    }
    if (!done) {
        const u32 start = word(rt, window + 4u);
        reached = call(rt, ctx, 0x08B33B30u, {word(rt, window), argument(ctx, 1), target + start, 0u, 0u});
        if (signed_of(given_high(ctx)) < 0) {
            const u32 error = call(rt, ctx, 0x08B1830Cu, {reached});
            put(rt, stream + 4u, error);
            give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
            return;
        }
    }
    const u32 position = reached - word(rt, window + 4u);
    put(rt, window + 0xCu, end - position);
    put(rt, window + 8u, position);
    give_pair(ctx, position, 0u);
}

} // namespace st_08B0F780
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B0F780;

// Builds a temporary 0x100-byte object, finds through it the entry for `key`, fills three of its fields and runs it.
// Answers minus the entry's +0xA8 when that is set, else its +0xB8, or -1 without an entry. Arguments: key, +0x98, +0x9C, +0x7C.
GT_FUNCTION(0x08B0F780u, func_08B0F780, Word, (Game &game, u32 key, u32 field_98, u32 field_9C, u32 field_7C)) {
    Frame frame(game, 0x120u);
    const u32 scope = frame.at(0u);
    func_08B0E0CC(game, scope);
    const u32 entry = func_08B0EA48(game, scope, key);
    u32 result = 0xFFFFFFFFu;
    if (entry != 0u) {
        put(game, entry + 0x7Cu, field_7C);
        put(game, entry + 0x98u, field_98);
        put(game, entry + 0x9Cu, field_9C);
        func_08B0DE3C(game, entry);
        const u32 error = word(game, entry + 0xA8u);
        result = word(game, entry + 0xB8u);
        if (error != 0u) result = 0u - error;
        func_08B0EA58(game, entry);
    }
    func_08B0DDF0(game, scope);
    return result;
}

// Has 0x08B0F264 fill a 60-byte structure (from the caller's a1-a3, a zeroed 16-byte block and the low byte of t0) and
// copies it to `destination` (a0), which it answers.
GT_FUNCTION(0x08B0F920u, func_08B0F920, Void, (Game &game, u32 destination, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const u32 flags = a4 & 0xFFu;
    Frame frame(game, 0x60u);
    const u32 zeroed = frame.at(0u);
    const u32 result = frame.at(0x10u);
    put(game, zeroed, 0u);
    put(game, zeroed + 4u, 0u);
    put(game, zeroed + 8u, 0u);
    put(game, zeroed + 0xCu, 0u);
    func_08B0F264(game, result, a1, a2, a3, zeroed, flags);
    copy_struct_120(game, destination, result, 60u);
}

// Calls the virtual method +0x34 of every object in the list at 0x08D47460, keeps the last non-zero answer at
// 0x08D47498 and clears the byte at 0x08D47495.
GT_FUNCTION(0x08B106F0u, func_08B106F0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    for (u32 node = word(game, 0x08D47460u); node != 0u;) {
        const u32 object = word(game, node);
        const u32 next = word(game, node + 8u);
        const u32 answer = call_virtual(game, object, 0x34u, {object, node}).v0;
        const u32 kept = word(game, 0x08D47498u);
        put(game, 0x08D47498u, answer != 0u ? answer : kept);
        node = next;
    }
    put8(game, 0x08D47495u, 0u);
    return 0x08D40000u;
}

// Opens what a request record (a1) asks for: the object at record+0x54 answers a handle (virtual +8), whose stream
// (+0x28) is created by 0x08B15490 from its source (+0x2C, else record+0xB8). Failures set the status record+0xA8.
GT_FUNCTION(0x08B1094Cu, func_08B1094C, Word, (Game &game, u32, u32 record)) {
    Frame frame(game, 0x10u);
    const u32 owner = word(game, record + 0x54u);
    u32 handle = 0u;
    if (owner != 0u) handle = call_virtual(game, owner, 8u, {owner, record}).v0;
    if (handle == 0u) {
        put(game, record + 0xA8u, 2u);
        return 2u;
    }
    const u32 pending = word(game, record + 0x7Cu);
    if (pending != 0u) {
        return pending;
    }
    u32 source = word(game, handle + 0x2Cu);
    if (source == 0u) {
        source = word(game, record + 0xB8u);
        put(game, handle + 0x2Cu, source);
    }
    const u32 existing = word(game, handle + 0x28u);
    if (existing != 0u) {
        return existing;
    }
    const u32 stream = func_08B15490(game, source, 1u);
    if (stream != 0u) {
        put(game, handle + 0x28u, stream);
        put8(game, handle + 0x30u, 1u);
        return 1u;
    } else {
        put(game, record + 0xA8u, 3u);
        return 3u;
    }
}

// Under the lock at 0x08D47468, asks every object of the list at 0x08D47460 for a 64-bit value (virtual +0x24). With
// `selector` (a0) zero answers the greatest one; else the first non-zero one whose virtual +0x1C accepts the selector.
GT_FUNCTION(0x08B11148u, func_08B11148, DoubleWord, (Game &game, u32 selector)) {
    Frame frame(game, 0x30u);
    func_08B34888(game, 0x08D47468u);
    u32 best_low = 0u;
    u32 best_high = 0u;
    for (u32 node = word(game, 0x08D47460u); node != 0u; node = word(game, node + 8u)) {
        const u32 object = word(game, node);
        const GuestResult both = call_virtual(game, object, 0x24u, {object});
        const u32 low = both.v0;
        const u32 high = both.v1;
        if (selector != 0u) {
            if (call_virtual(game, object, 0x1Cu, {object, selector}).v0 != 0u && (low | high) != 0u) {
                best_low = low;
                best_high = high;
                break;
            }
        } else if (best_high < high || (best_high == high && best_low < low)) {
            best_low = low;
            best_high = high;
        }
    }
    func_08B34B24(game, 0x08D47468u);
    return pair(best_low, best_high);
}

// Binary search of a name table (a1) for the string a2 of length a3, table bytes folded through 0x08C92BC0. Answers the
// entry, or on a miss 0, or (bit 0 of the table header) the entry before the insertion point.
GT_FUNCTION(0x08B130D4u, func_08B130D4, Word, (Game &game, u32, u32 table, u32 text, u32 length)) {
    Frame frame(game, 0x40u);
    const u32 fold = 0x08C92BC0u;
    const u32 header_high = u8_at(game, fold + u8_at(game, table + 1u));
    const u32 header = u8_at(game, fold + u8_at(game, table)) | header_high << 8;
    u32 high = bit_field(header, 1, 11);
    if (high == 0u) {
        return 0u;
    }
    u32 low = 0u;
    do {
        const u32 middle = (high + low) >> 1;
        const u32 entry = func_08B13038(game, table, middle);
        put(game, frame.at(0u), entry + 1u);
        // 0x08B12268 reads the entry's length and moves the cursor past it
        const u32 entry_length = func_08B12268(game, frame.at(0u));
        const u32 common = length < entry_length ? length : entry_length;
        u32 difference = 0u;
        if (common != 0u) {
            u32 cursor = word(game, frame.at(0u));
            for (u32 i = 0u; i < common; ++i) {
                const u32 byte = u8_at(game, text + i);
                const u32 entry_byte = u8_at(game, fold + u8_at(game, cursor));
                cursor += 1u;
                put(game, frame.at(0u), cursor);
                difference = byte - entry_byte;
                if (difference != 0u) break;
            }
        }
        if (difference == 0u) {
            difference = length - entry_length;
            if (difference == 0u) {
                return entry;
            }
        }
        if (signed_of(difference) >= 0) {
            low = middle + 1u;
        } else {
            high = middle;
        }
    } while (low < high);
    u32 result = 0u;
    if (low != 0u && (header & 1u) != 0u) result = func_08B13038(game, table, low - 1u);
    return result;
}

// Stores 0x08B14724(self, index, slot) in *slot. When positive, calls 0x08B11F8C(self, self+0x12C, index * 64); otherwise,
// or if that fails, calls it with self+0xAC and *(self+0x254) + index * 64. (a0 = self, a1 = index, a2 = slot)
GT_FUNCTION(0x08B147E0u, func_08B147E0, Word, (Game &game, u32 self, u32 index, u32 slot)) {
    u32 result = 0u;
    const u32 offset = index * 64u;
    {
        Frame frame(game, 0x10u);
        const u32 found = func_08B14724(game, self); result = found;
        put(game, slot, found);
        if (signed_of(found) > 0 && signed_of((result = func_08B11F8C(game, self, self + 0x12Cu, offset))) >= 0) return result;
    }
    return func_08B11F8C(game, self, self + 0xACu, word(game, self + 0x254u) + offset);
}

// Serves a request (a1) on `self` (a0): looks up the record of the request's file (virtual +0xA0), copies it into the
// file object, and queues a new cell for it at request+0x10. Answers 0x08B147E0's result, or -1 if the file is busy.
GT_FUNCTION(0x08B14864u, func_08B14864, Word, (Game &game, u32 self, u32 request)) {
    Frame frame(game, 0xB0u);
    const u32 file = word(game, request + 8u);
    if (word(game, file + 0x7Cu) != 0u) {
        return 0xFFFFFFFFu;
    }
    const u32 found = frame.at(0x50u);
    const u32 record = frame.at(8u);
    const u32 slot = frame.at(0u);
    call_virtual(game, self, 0xA0u, {found, self, file});
    copy_struct_120(game, record, found, 64u);
    copy_struct_120(game, file + 0xA8u, record, 60u);
    if (word(game, file + 0xA8u) != 0u) {
        return 0xFFFFFFFFu;
    }
    const u32 index = word(game, record + 0x3Cu);
    const u32 field_C0 = word(game, file + 0xC0u);
    put(game, slot, 0xFFFFFFFFu);
    const u32 result = func_08B147E0(game, self, index, slot);
    if (signed_of(result) < 0) {
        put(game, request + 4u, 9u);
        return result;
    }
    func_08B1065C(game, self, request);
    gt_libc_page_heap_heap_lock(game, 0x08D477F0u);
    const u32 cell = func_08B2B7D8(game, 0x08D477D4u);
    gt_libc_page_heap_heap_unlock(game, 0x08D477F0u);
    put(game, cell, result);
    u32 offset = index * 64u;
    if (s32_at(game, slot) < 0) offset += word(game, self + 0x254u);
    put(game, cell + 4u, offset);
    put(game, cell + 0xCu, field_C0);
    put(game, cell + 8u, 0u);
    put(game, cell + 0x10u, word(game, slot));
    put(game, request + 0x10u, cell);
    return result;
}

// Seeks the file of a stream (a1): a2 = origin, t0:t1 = 64-bit offset. Answers the 64-bit result of 0x08B33B30 (the
// error code goes to stream+4 when negative), or -1 with code 2 when stream+0xC is set.
GT_FUNCTION(0x08B15408u, func_08B15408, DoubleWord, (Game &game, u32, u32 stream, u32 origin, u32, u32 offset_low, u32 offset_high)) {
    u64 both = 0u;
    Frame frame(game, 0x10u);
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (word(game, stream + 0xCu) != 0u) {
        put(game, stream + 4u, 2u);
    } else {
        low = static_cast<u32>(both = func_08B33B30(game, word(game, stream + 0x10u), stream, offset_low, offset_high, origin));
        high = static_cast<u32>(both >> 32);
        if (signed_of(high) < 0) {
            const u32 error = func_08B1830C(game, low);
            put(game, stream + 4u, error);
        }
    }
    return pair(low, high);
}

} // namespace gt::game

GT_DECOMP(0x08B11258u, gt::game::st_08B0F780::func_08B11258, gt::ReturnKind::Word);
GT_DECOMP(0x08B12490u, gt::game::st_08B0F780::func_08B12490, gt::ReturnKind::Word);
GT_DECOMP(0x08B12ABCu, gt::game::st_08B0F780::func_08B12ABC, gt::ReturnKind::Word);
