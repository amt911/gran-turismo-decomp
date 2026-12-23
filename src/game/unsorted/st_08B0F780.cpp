// Structured rewrites of functions from 08B0F780 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Builds a temporary 0x100-byte object, finds through it the entry for `key`, fills three of its fields and runs it.
// Answers minus the entry's +0xA8 when that is set, else its +0xB8, or -1 without an entry. Arguments: key, +0x98, +0x9C, +0x7C.
void func_08B0F780(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 field_98 = argument(ctx, 1);
    const u32 field_9C = argument(ctx, 2);
    const u32 field_7C = argument(ctx, 3);
    GuestFrame frame(ctx, 0x120u);
    const u32 scope = frame.at(0u);
    call(rt, ctx, 0x08B0E0CCu, {scope, field_98, field_9C, field_7C});
    const u32 entry = call(rt, ctx, 0x08B0EA48u, {scope, key});
    u32 result = 0xFFFFFFFFu;
    if (entry != 0u) {
        put(rt, entry + 0x7Cu, field_7C);
        put(rt, entry + 0x98u, field_98);
        put(rt, entry + 0x9Cu, field_9C);
        call(rt, ctx, 0x08B0DE3Cu, {entry});
        const u32 error = word(rt, entry + 0xA8u);
        result = word(rt, entry + 0xB8u);
        if (error != 0u) result = 0u - error;
        call(rt, ctx, 0x08B0EA58u, {entry});
    }
    call(rt, ctx, 0x08B0DDF0u, {scope});
    give(ctx, result);
}

// Has 0x08B0F264 fill a 60-byte structure (from the caller's a1-a3, a zeroed 16-byte block and the low byte of t0) and
// copies it to `destination` (a0), which it answers.
void func_08B0F920(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 flags = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const u32 zeroed = frame.at(0u);
    const u32 result = frame.at(0x10u);
    put(rt, zeroed, 0u);
    put(rt, zeroed + 4u, 0u);
    put(rt, zeroed + 8u, 0u);
    put(rt, zeroed + 0xCu, 0u);
    call(rt, ctx, 0x08B0F264u,
         {result, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), zeroed, flags});
    copy_struct_120(rt, destination, result, 60u);
    give(ctx, destination);
}

// Calls the virtual method +0x34 of every object in the list at 0x08D47460, keeps the last non-zero answer at
// 0x08D47498 and clears the byte at 0x08D47495.
void func_08B106F0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    for (u32 node = word(rt, 0x08D47460u); node != 0u;) {
        const u32 object = word(rt, node);
        const u32 next = word(rt, node + 8u);
        const u32 answer = call_virtual(rt, ctx, object, 0x34u, {object, node});
        const u32 kept = word(rt, 0x08D47498u);
        put(rt, 0x08D47498u, answer != 0u ? answer : kept);
        node = next;
    }
    put8(rt, 0x08D47495u, 0u);
    give(ctx, 0x08D40000u);
}

// Opens what a request record (a1) asks for: the object at record+0x54 answers a handle (virtual +8), whose stream
// (+0x28) is created by 0x08B15490 from its source (+0x2C, else record+0xB8). Failures set the status record+0xA8.
void func_08B1094C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, record + 0x54u);
    u32 handle = 0u;
    if (owner != 0u) handle = call_virtual(rt, ctx, owner, 8u, {owner, record});
    if (handle == 0u) {
        put(rt, record + 0xA8u, 2u);
        give(ctx, 2u);
        return;
    }
    const u32 pending = word(rt, record + 0x7Cu);
    if (pending != 0u) {
        give(ctx, pending);
        return;
    }
    u32 source = word(rt, handle + 0x2Cu);
    if (source == 0u) {
        source = word(rt, record + 0xB8u);
        put(rt, handle + 0x2Cu, source);
    }
    const u32 existing = word(rt, handle + 0x28u);
    if (existing != 0u) {
        give(ctx, existing);
        return;
    }
    const u32 stream = call(rt, ctx, 0x08B15490u, {source, 1u});
    if (stream != 0u) {
        put(rt, handle + 0x28u, stream);
        put8(rt, handle + 0x30u, 1u);
        give(ctx, 1u);
    } else {
        put(rt, record + 0xA8u, 3u);
        give(ctx, 3u);
    }
}

// Under the lock at 0x08D47468, asks every object of the list at 0x08D47460 for a 64-bit value (virtual +0x24). With
// `selector` (a0) zero answers the greatest one; else the first non-zero one whose virtual +0x1C accepts the selector.
void func_08B11148(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08B34888u, {0x08D47468u});
    u32 best_low = 0u;
    u32 best_high = 0u;
    for (u32 node = word(rt, 0x08D47460u); node != 0u; node = word(rt, node + 8u)) {
        const u32 object = word(rt, node);
        const u32 low = call_virtual(rt, ctx, object, 0x24u, {object});
        const u32 high = given_high(ctx);
        if (selector != 0u) {
            if (call_virtual(rt, ctx, object, 0x1Cu, {object, selector}) != 0u && (low | high) != 0u) {
                best_low = low;
                best_high = high;
                break;
            }
        } else if (best_high < high || (best_high == high && best_low < low)) {
            best_low = low;
            best_high = high;
        }
    }
    call(rt, ctx, 0x08B34B24u, {0x08D47468u});
    give_pair(ctx, best_low, best_high);
}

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

// Binary search of a name table (a1) for the string a2 of length a3, table bytes folded through 0x08C92BC0. Answers the
// entry, or on a miss 0, or (bit 0 of the table header) the entry before the insertion point.
void func_08B130D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 1);
    const u32 text = argument(ctx, 2);
    const u32 length = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 fold = 0x08C92BC0u;
    const u32 header_high = u8_at(rt, fold + u8_at(rt, table + 1u));
    const u32 header = u8_at(rt, fold + u8_at(rt, table)) | header_high << 8;
    u32 high = bit_field(header, 1, 11);
    if (high == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 low = 0u;
    do {
        const u32 middle = (high + low) >> 1;
        const u32 entry = call(rt, ctx, 0x08B13038u, {table, middle});
        put(rt, frame.at(0u), entry + 1u);
        // 0x08B12268 reads the entry's length and moves the cursor past it
        const u32 entry_length = call(rt, ctx, 0x08B12268u, {frame.at(0u)});
        const u32 common = length < entry_length ? length : entry_length;
        u32 difference = 0u;
        if (common != 0u) {
            u32 cursor = word(rt, frame.at(0u));
            for (u32 i = 0u; i < common; ++i) {
                const u32 byte = u8_at(rt, text + i);
                const u32 entry_byte = u8_at(rt, fold + u8_at(rt, cursor));
                cursor += 1u;
                put(rt, frame.at(0u), cursor);
                difference = byte - entry_byte;
                if (difference != 0u) break;
            }
        }
        if (difference == 0u) {
            difference = length - entry_length;
            if (difference == 0u) {
                give(ctx, entry);
                return;
            }
        }
        if (signed_of(difference) >= 0) {
            low = middle + 1u;
        } else {
            high = middle;
        }
    } while (low < high);
    u32 result = 0u;
    if (low != 0u && (header & 1u) != 0u) result = call(rt, ctx, 0x08B13038u, {table, low - 1u});
    give(ctx, result);
}

// Stores 0x08B14724(self, index, slot) in *slot. When positive, calls 0x08B11F8C(self, self+0x12C, index * 64); otherwise,
// or if that fails, calls it with self+0xAC and *(self+0x254) + index * 64. (a0 = self, a1 = index, a2 = slot)
void func_08B147E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 slot = argument(ctx, 2);
    const u32 offset = index * 64u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 found = call(rt, ctx, 0x08B14724u, {self, index, slot});
        put(rt, slot, found);
        if (signed_of(found) > 0 && signed_of(call(rt, ctx, 0x08B11F8Cu, {self, self + 0x12Cu, offset})) >= 0) return;
    }
    tail_call(ctx, 0x08B11F8Cu, {self, self + 0xACu, word(rt, self + 0x254u) + offset});
}

// Serves a request (a1) on `self` (a0): looks up the record of the request's file (virtual +0xA0), copies it into the
// file object, and queues a new cell for it at request+0x10. Answers 0x08B147E0's result, or -1 if the file is busy.
void func_08B14864(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 request = argument(ctx, 1);
    GuestFrame frame(ctx, 0xB0u);
    const u32 file = word(rt, request + 8u);
    if (word(rt, file + 0x7Cu) != 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 found = frame.at(0x50u);
    const u32 record = frame.at(8u);
    const u32 slot = frame.at(0u);
    call_virtual(rt, ctx, self, 0xA0u, {found, self, file});
    copy_struct_120(rt, record, found, 64u);
    copy_struct_120(rt, file + 0xA8u, record, 60u);
    if (word(rt, file + 0xA8u) != 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 index = word(rt, record + 0x3Cu);
    const u32 field_C0 = word(rt, file + 0xC0u);
    put(rt, slot, 0xFFFFFFFFu);
    const u32 result = call(rt, ctx, 0x08B147E0u, {self, index, slot});
    if (signed_of(result) < 0) {
        put(rt, request + 4u, 9u);
        give(ctx, result);
        return;
    }
    call(rt, ctx, 0x08B1065Cu, {self, request});
    call(rt, ctx, guest::heap_lock, {0x08D477F0u});
    const u32 cell = call(rt, ctx, 0x08B2B7D8u, {0x08D477D4u, 0u});
    call(rt, ctx, guest::heap_unlock, {0x08D477F0u});
    put(rt, cell, result);
    u32 offset = index * 64u;
    if (s32_at(rt, slot) < 0) offset += word(rt, self + 0x254u);
    put(rt, cell + 4u, offset);
    put(rt, cell + 0xCu, field_C0);
    put(rt, cell + 8u, 0u);
    put(rt, cell + 0x10u, word(rt, slot));
    put(rt, request + 0x10u, cell);
    give(ctx, result);
}

// Seeks the file of a stream (a1): a2 = origin, t0:t1 = 64-bit offset. Answers the 64-bit result of 0x08B33B30 (the
// error code goes to stream+4 when negative), or -1 with code 2 when stream+0xC is set.
void func_08B15408(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 1);
    const u32 origin = argument(ctx, 2);
    const u32 offset_low = argument(ctx, 4);
    const u32 offset_high = argument(ctx, 5);
    GuestFrame frame(ctx, 0x10u);
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (word(rt, stream + 0xCu) != 0u) {
        put(rt, stream + 4u, 2u);
    } else {
        low = call(rt, ctx, 0x08B33B30u, {word(rt, stream + 0x10u), stream, offset_low, offset_high, origin});
        high = given_high(ctx);
        if (signed_of(high) < 0) {
            const u32 error = call(rt, ctx, 0x08B1830Cu, {low});
            put(rt, stream + 4u, error);
        }
    }
    give_pair(ctx, low, high);
}

} // namespace st_08B0F780
} // namespace gt::game

GT_DECOMP(0x08B0F780u, gt::game::st_08B0F780::func_08B0F780, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F920u, gt::game::st_08B0F780::func_08B0F920, gt::ReturnKind::Word);
GT_DECOMP(0x08B106F0u, gt::game::st_08B0F780::func_08B106F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B1094Cu, gt::game::st_08B0F780::func_08B1094C, gt::ReturnKind::Word);
GT_DECOMP(0x08B11148u, gt::game::st_08B0F780::func_08B11148, gt::ReturnKind::Word);
GT_DECOMP(0x08B11258u, gt::game::st_08B0F780::func_08B11258, gt::ReturnKind::Word);
GT_DECOMP(0x08B12490u, gt::game::st_08B0F780::func_08B12490, gt::ReturnKind::Word);
GT_DECOMP(0x08B12ABCu, gt::game::st_08B0F780::func_08B12ABC, gt::ReturnKind::Word);
GT_DECOMP(0x08B130D4u, gt::game::st_08B0F780::func_08B130D4, gt::ReturnKind::Word);
GT_DECOMP(0x08B147E0u, gt::game::st_08B0F780::func_08B147E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B14864u, gt::game::st_08B0F780::func_08B14864, gt::ReturnKind::Word);
GT_DECOMP(0x08B15408u, gt::game::st_08B0F780::func_08B15408, gt::ReturnKind::DoubleWord);
