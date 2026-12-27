// Structured rewrites of functions from 08B0F780 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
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
    const Ptr<Object_08AC0248_1> entry = func_08B0EA48(game, scope, key);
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
GT_FUNCTION(0x08B0F920u, func_08B0F920, Void, (Game &game, u32 destination, u32 a1, Ptr<Object_08AC04B4_4> a2, u32 a3, u32 a4)) {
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
    for (Ptr<Object_08B106F0_next> node = word(game, 0x08D47460u); node != 0u;) {
        const u32 object = node->f0;
        const Ptr<Object_08B106F0_next> next = node->f8;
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
GT_FUNCTION(0x08B1094Cu, func_08B1094C, Word, (Game &game, u32, Ptr<Object_08B1094C_1> record)) {
    Frame frame(game, 0x10u);
    const u32 owner = record->f54;
    Ptr<Object_08B1094C_handle> handle = 0u;
    if (owner != 0u) handle = call_virtual(game, owner, 8u, {owner, record}).v0;
    if (handle == 0u) {
        record->fA8 = 2u;
        return 2u;
    }
    const u32 pending = record->f7C;
    if (pending != 0u) {
        return pending;
    }
    u32 source = handle->f2C;
    if (source == 0u) {
        source = record->fB8;
        handle->f2C = source;
    }
    const u32 existing = handle->f28;
    if (existing != 0u) {
        return existing;
    }
    const u32 stream = func_08B15490(game, source, 1u);
    if (stream != 0u) {
        handle->f28 = stream;
        handle->f30 = 1u;
        return 1u;
    } else {
        record->fA8 = 3u;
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
    for (Ptr<Object_08B11148_node> node = word(game, 0x08D47460u); node != 0u; node = node->f8) {
        const u32 object = node->f0;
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
GT_FUNCTION(0x08B130D4u, func_08B130D4, Word, (Game &game, Ptr<Object_08B0CE24>, Ptr<Object_08B1257C> table, Ptr<u8> text, u32 length)) {
    Frame frame(game, 0x40u);
    const u32 fold = 0x08C92BC0u;
    const u32 header_high = u8_at(game, fold + table->f1);
    const u32 header = u8_at(game, fold + table->f0) | header_high << 8;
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
            Ptr<u8> cursor = word(game, frame.at(0u));
            for (u32 i = 0u; i < common; ++i) {
                const u32 byte = text[i];
                const u32 entry_byte = u8_at(game, fold + *cursor);
                ++cursor;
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
GT_FUNCTION(0x08B147E0u, func_08B147E0, Word, (Game &game, Ptr<Object_08B0CE24> self, u32 index, Ptr<Object_08B147E0_2> slot)) {
    u32 result = 0u;
    const u32 offset = index * 64u;
    {
        Frame frame(game, 0x10u);
        const u32 found = func_08B14724(game, self); result = found;
        slot->f0 = found;
        if (signed_of(found) > 0 && signed_of((result = func_08B11F8C(game, self, address_of(self->f12C), offset))) >= 0) return result;
    }
    return func_08B11F8C(game, self, self + 0xACu, word(game, self + 0x254u) + offset);
}

// Serves a request (a1) on `self` (a0): looks up the record of the request's file (virtual +0xA0), copies it into the
// file object, and queues a new cell for it at request+0x10. Answers 0x08B147E0's result, or -1 if the file is busy.
GT_FUNCTION(0x08B14864u, func_08B14864, Word, (Game &game, Ptr<Object_08B0CE24> self, Ptr<Object_08B1065C_1> request)) {
    Frame frame(game, 0xB0u);
    const Ptr<Object_08B1065C_object> file = request->f8;
    if (file->f7C != 0u) {
        return 0xFFFFFFFFu;
    }
    const u32 found = frame.at(0x50u);
    const u32 record = frame.at(8u);
    const u32 slot = frame.at(0u);
    call_virtual(game, self, 0xA0u, {found, self, file});
    copy_struct_120(game, record, found, 64u);
    copy_struct_120(game, file + 0xA8u, record, 60u);
    if (file->fA8[0u] != 0u) {
        return 0xFFFFFFFFu;
    }
    const u32 index = word(game, record + 0x3Cu);
    const u32 field_C0 = file->fA8[6u];
    put(game, slot, 0xFFFFFFFFu);
    const u32 result = func_08B147E0(game, self, index, slot);
    if (signed_of(result) < 0) {
        request->f4 = 9u;
        return result;
    }
    func_08B1065C(game, self, request);
    gt_libc_page_heap_heap_lock(game, 0x08D477F0u);
    const Ptr<Object_08B14864_cell> cell = func_08B2B7D8(game, 0x08D477D4u);
    gt_libc_page_heap_heap_unlock(game, 0x08D477F0u);
    cell->f0 = result;
    u32 offset = index * 64u;
    if (s32_at(game, slot) < 0) offset += word(game, self + 0x254u);
    cell->f4 = offset;
    cell->fC = field_C0;
    cell->f8 = 0u;
    cell->f10 = word(game, slot);
    request->f10 = cell;
    return result;
}

// Seeks the file of a stream (a1): a2 = origin, t0:t1 = 64-bit offset. Answers the 64-bit result of 0x08B33B30 (the
// error code goes to stream+4 when negative), or -1 with code 2 when stream+0xC is set.
GT_FUNCTION(0x08B15408u, func_08B15408, DoubleWord, (Game &game, u32, Ptr<Object_08B15408_1> stream, u32 origin, u32, u32 offset_low, u32 offset_high)) {
    u64 both = 0u;
    Frame frame(game, 0x10u);
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (stream->fC != 0u) {
        stream->f4 = 2u;
    } else {
        low = static_cast<u32>(both = func_08B33B30(game, stream->f10, stream, offset_low, offset_high, origin));
        high = static_cast<u32>(both >> 32);
        if (signed_of(high) < 0) {
            const u32 error = func_08B1830C(game, low);
            stream->f4 = error;
        }
    }
    return pair(low, high);
}

} // namespace gt::game

