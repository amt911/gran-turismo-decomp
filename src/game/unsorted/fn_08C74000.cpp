// Functions from 08C74000 on, in address order.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C74240u, func_08C74240, Void, (Game &game, u32 self, u32 value)) {
    put(game, self, value);
}

// Copy of the range a1..a2 into a0, with the one-byte case inline.
GT_FUNCTION(0x08C74248u, func_08C74248, Word, (Game &game, u32 out, u32 first, u32 a2)) {
    u32 result = 0u;
    const u32 length = a2 - first;
    if (length != 1u) {
        return gt_libc_memcpy(game, out, first, length);
    }
    const u8 byte = u8_at(game, first);
    result = byte;
    put8(game, out, byte);
    return result;
}

// func_08C74248 with other constants:
GT_FUNCTION(0x08C7426Cu, func_08C7426C, Word, (Game &game, u32 out, u32 first, u32 a2)) {
    u32 result = 0u;
    const u32 length = a2 - first;
    if (length != 1u) {
        return gt_libc_memcpy(game, out, first, length);
    }
    const u8 byte = u8_at(game, first);
    result = byte;
    put8(game, out, byte);
    return result;
}

GT_FUNCTION(0x08C74290u, func_08C74290, Word, (Game &game, u32 out, u32 first, u32 a2)) {
    u32 result = 0u;
    const u32 length = a2 - first;
    if (length != 1u) {
        return gt_libc_memcpy(game, out, first, length);
    }
    const u8 byte = u8_at(game, first);
    result = byte;
    put8(game, out, byte);
    return result;
}

GT_FUNCTION(0x08C742B4u, func_08C742B4, Word, (Game &game, u32 out, u32 first, u32 a2)) {
    u32 result = 0u;
    const u32 length = a2 - first;
    if (length != 1u) {
        return gt_libc_memcpy(game, out, first, length);
    }
    const u8 byte = u8_at(game, first);
    result = byte;
    put8(game, out, byte);
    return result;
}

GT_FUNCTION(0x08C74360u, func_08C74360, Void, (Game &game, u32 self, u32 value)) {
    put(game, self, value);
}

GT_FUNCTION(0x08C74368u, func_08C74368, Word, (Game &, u32 first)) {
    return first;
}

// Sets the vtable pointer.
GT_FUNCTION(0x08C74370u, func_08C74370, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08D774A4u);
    return 0x08D774A4u;
}

// Sets the vtable pointer.
GT_FUNCTION(0x08C74384u, func_08C74384, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08D774A4u);
    return 0x08D774A4u;
}

GT_FUNCTION(0x08C74884u, func_08C74884, Void, (Game &game, u32 a0)) {
    func_08B64654(game, a0);
}

// --- the length/byte step of a string replace (0x08C74B68) ---------------------------------------------------------------
// func_08C74B68(self = a0, position = a1, count = a2, inserted = a3): the new length is length + inserted - count; when the
// capacity is short or the word -4 of the data is positive, func_08C74398(new length, capacity, frame) reallocates and the
// head [0, position) and the tail [position + count, ..) (one byte inline, else func_08B79A88) move into the new block;
// otherwise, with inserted equal to count the tail already sits right, else it moves by (inserted - count) bytes
// (func_08B79BAC). The old rep is released (empty rep 0x08D77498) and the new length and the terminator byte at
// 0x08CDBE28 are stored. v0 = data + new length.
GT_FUNCTION(0x08C74B68u, func_08C74B68, Word, (Game &game, u32 self, u32 position, u32 count, u32 inserted)) {
    Frame frame(game, 0x30u);
    const u32 data = word(game, self);
    const u32 length = word(game, data - 0xCu);
    const u32 capacity = word(game, data - 8u);
    const u32 new_length = length + inserted - count;
    const u32 tail = (length - position) - count;
    u32 result;
    if (capacity < new_length || signed_of(word(game, data - 4u)) > 0) {
        const u32 block = func_08C74398(game, new_length, capacity);
        // The asm loads self's data word again after each call (the callees may write it), so every use below reads it
        // at the same point the asm does; the value is the one the caller had unless a callee changed it.
        if (position != 0u) {
            if (position == 1u) put8(game, block + 0xCu, u8_at(game, word(game, self)));
            else gt_libc_memcpy(game, block + 0xCu, word(game, self), position);
        }
        const u32 text = word(game, self);
        if (tail != 0u) {
            if (tail == 1u) put8(game, block + 0xCu + position + inserted, u8_at(game, text + position + count));
            else gt_libc_memcpy(game, block + 0xCu + position + inserted, text + position + count, tail);
        }
        const u32 old_text = word(game, self);
        const u32 old_rep = old_text - 0xCu;
        if (old_rep != 0x08D77498u) {
            if (signed_of(func_08B60804(game, old_text - 4u, 0xFFFFFFFFu)) <= 0) {
                func_08C74884(game, old_rep);
            }
        }
        put(game, self, block + 0xCu);
        put(game, block + 0xCu - 4u, 0u);
        put(game, block + 0xCu - 0xCu, new_length);
        put8(game, block + 0xCu + new_length, u8_at(game, 0x08CDBE28u));
        result = block + 0xCu;
    } else {
        if (tail != 0u && inserted != count) {
            if (tail == 1u) put8(game, data + position + inserted, u8_at(game, data + position + count));
            else gt_libc_memmove(game, data + position + inserted, data + position + count, tail);
        }
        const u32 text = word(game, self);  // reloaded after the copy, as the asm does
        put(game, text - 4u, 0u);
        put(game, text - 0xCu, new_length);
        put8(game, text + new_length, u8_at(game, 0x08CDBE28u));
        result = text;
    }
    // Every exit passes the `lui $v1, 0x4D` before the fill byte (the asm's last write to v1): v1 = 0x08CDBE28 - 0x7E28.
    return result + new_length;
}

GT_FUNCTION(0x08C74EE4u, func_08C74EE4, Word, (Game &game, u32 self, u32 second)) {
    u32 length;
    {
        Frame frame(game, 0x10u);
        length = gt_libc_strlen(game, second);
    }
    return func_08C74DD8(game, self, second, length);
}

// Measures the record at a1 with 0x08B35F60, then tail-calls 0x08C74DD8(a0, a1, that length).
GT_FUNCTION(0x08C74F6Cu, func_08C74F6C, Word, (Game &game, u32 self, u32 second)) {
    u32 length;
    {
        Frame frame(game, 0x10u);
        length = gt_libc_strlen(game, second);
    }
    return func_08C74DD8(game, self, second, length);
}

// 0x08C7506C: the replace with a signed-byte source length (see relative_tail_with_signed_length), through 0x08C74FAC.
GT_FUNCTION(0x08C7506Cu, func_08C7506C, Word, (Game &game, u32 a0, u32 position, u32 count, u32 a3, u32 a4)) {
    const u32 data = word(game, a0);
    const s32 length = static_cast<s8>(a4 & 0xFFu);
    return func_08C74FAC(game, a0, position - data, count - position, a3, static_cast<u32>(length));
}

// 0x08C750C0 (a0 = a pointer to a buffer pointer, a1 = an end pointer, a2 = a signed byte): 0x08C74FAC(object, end - base,
// 0, 1, byte), then -1 goes to *(base - 4) and v0 = base + (end - base).
GT_FUNCTION(0x08C750C0u, func_08C750C0, Word, (Game &game, u32 self, u32 end, u32 a2)) {
    const u32 extra = static_cast<u32>(static_cast<s8>((a2)));
    Frame frame(game, 0x10u);
    const u32 base = word(game, self);
    const u32 count = end - base;
    func_08C74FAC(game, self, count, 0u, 1u, extra);
    const u32 pointer = word(game, self);
    put(game, pointer - 4u, 0xFFFFFFFFu);
    return pointer + count;
}

GT_FUNCTION(0x08C751C8u, func_08C751C8, Word, (Game &game, u32 holder, u32 position, u32 a2)) {
    u32 length = a2 - position; Frame frame(game, 0x10u);
    const u32 base = word(game, holder);
    const u32 offset = position - base;
    func_08C74B68(game, holder, offset, length, 0u);
    const u32 refreshed = word(game, holder);
    put(game, refreshed - 4u, 0xFFFFFFFFu);
    return refreshed + offset;
}

GT_FUNCTION(0x08C75218u, func_08C75218, Word, (Game &game, u32 holder, u32 position)) {
    Frame frame(game, 0x10u);
    const u32 base = word(game, holder);
    const u32 offset = position - base;
    func_08C74B68(game, holder, offset, 1u, 0u);
    const u32 refreshed = word(game, holder);
    put(game, refreshed - 4u, 0xFFFFFFFFu);
    return refreshed + offset;
}

// String insert: puts `count` characters from `source` at `position` of the string at `self` (data pointer at +0, length at data - 0xC,
// reference count at data - 4). The source may lie inside the string's own buffer. Returns the string.
GT_FUNCTION(0x08C752BCu, func_08C752BC, Word, (Game &game, u32 self, u32 position, u32 source, u32 count)) {
    {
        Frame frame(game, 0x20u);
        const u32 data = word(game, self);
        const u32 length = word(game, data - 0xCu);
        if (length < position) {
            // The reports are not expected to return, but the code falls through into a copy with the a0 and a1 they leave.
            func_08B5AEDC(game, 0x08CB58F0u);
            func_08B5ADDC(game, later_argument(game, 0u) + 0x18F0u);
            gt_libc_memcpy(game, later_argument(game, 0u), later_argument(game, 1u), count);
            return self;
        }
        if (0x3FFFFFFCu - length < count) {
            func_08B5ADDC(game, 0x08CB58F0u);
            gt_libc_memcpy(game, later_argument(game, 0u), later_argument(game, 1u), count);
            return self;
        }
        const bool outside = source < data || data + length < source;
        if (!outside && s32_at(game, data - 4u) <= 0) {
            const u32 offset = source - data;
            func_08C74B68(game, self, position, 0u, count);
            const u32 buffer = word(game, self);
            const u32 moved = buffer + offset;
            const u32 moved_end = moved + count;
            const u32 destination = buffer + position;
            if (destination >= moved_end) {
                // The source lies wholly before the gap.
                if (count != 1u) gt_libc_memcpy(game, destination, moved, count);
                else put8(game, destination, u8_at(game, moved));
            } else if (moved < destination) {
                // The source straddles the gap: the part before it, then the part that moved past it.
                const u32 head = destination - moved;
                if (head != 1u) gt_libc_memcpy(game, destination, moved, head);
                else put8(game, destination, u8_at(game, moved));
                const u32 rest = count - head;
                if (rest != 1u) gt_libc_memcpy(game, destination + head, destination + count, rest);
                else put8(game, destination + head, u8_at(game, destination + count));
            } else {
                // The source moved along with the tail: it now starts at moved_end.
                if (count != 1u) gt_libc_memcpy(game, destination, moved_end, count);
                else put8(game, destination, u8_at(game, moved_end));
            }
            return self;
        }
    }
    // Outside source or shared buffer.
    return func_08C74D38(game, self, position, 0u, source, count);
}

// 0x08C75504 (a2 = holder): a2 = *a2, a3 = *(a2 - 0xC); j 0x08C752BC — a0-a1 pass through, a2 is the unwrapped
// object and a3 the word before it (the load is the delay slot).
GT_FUNCTION(0x08C75504u, func_08C75504, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 object = word(game, a2);
    return func_08C752BC(game, a0, a1, object, word(game, object - 0xCu));
}

// 0x08C75524: with the word at a0 pointing at the 0x08D77498 descriptor (its -0xC header) nothing is done and v0 keeps the
// descriptor. Otherwise a positive count at the word's -4 starts 0x08C74B68(a0, 0, 0, 0), the word is reloaded and the count reset
// to -1; v0 ends -1 either way.
GT_FUNCTION(0x08C75524u, func_08C75524, Word, (Game &game, u32 argument_value)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    u32 object = word(game, argument_value);
    kept_v1 = object - 0xCu;
    if (kept_v1 == 0x08D77498u) {
        return 0x08D77498u;
    }
    if (static_cast<s32>(word(game, object - 0x4u)) > 0) {
        func_08C74B68(game, argument_value, 0u, 0u, 0u);
        object = word(game, argument_value);
    }
    put(game, object - 0x4u, 0xFFFFFFFFu);
    return 0xFFFFFFFFu;
}

// Calls on unless the reference count before the data is negative.
GT_FUNCTION(0x08C75580u, func_08C75580, Word, (Game &game, u32 self)) {
    const u32 data = word(game, self);
    const u32 references = word(game, data - 4u);
    if (static_cast<s32>(references) < 0) return data;
    return func_08C75524(game, self);
}

// Stores at *a0 the sum table + word(table - 0xC), table = *a1; when the word before table is non-negative it first
// calls 0x08C75524(a1, table) and reloads table from *a1. Returns v0 = a0, v1 = the sum.
GT_FUNCTION(0x08C755A0u, func_08C755A0, Word, (Game &game, u32 self, u32 slot)) {
    Frame frame(game, 0x10u);
    const u32 table = word(game, slot);
    u32 base = table;
    if (static_cast<s32>(word(game, table - 4u)) >= 0) {
        func_08C75524(game, slot);
        base = word(game, slot);
    }
    const u32 total = base + word(game, base - 0xCu);
    put(game, self, total);
    return self;
}

// 0x08C755F8: stores *a1 into *a0, first letting 0x08C75524(a1) refresh it when the word before *a1 is not negative; v0 is a0.
GT_FUNCTION(0x08C755F8u, func_08C755F8, Word, (Game &game, u32 destination, u32 source)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, source);
    {
        Frame frame(game, 0x10u);
        if (static_cast<s32>(word(game, kept_v1 - 0x4u)) >= 0) {
            func_08C75524(game, source);
            kept_v1 = word(game, source);
        }
    }
    put(game, destination, kept_v1);
    return destination;
}

// Returns object + word(object - 0xC), where object = word(self): 0x08C75524(self) runs first when the word at object - 4 is non-negative (and object is re-read).
GT_FUNCTION(0x08C75684u, func_08C75684, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 object = word(game, self);
    if (static_cast<s32>(word(game, object - 4u)) >= 0) {
        {
            func_08C75524(game, self);
        }
        object = word(game, self);
    }
    return object + word(game, object - 0xCu);
}

// Copies 0x18-byte records (six words) from [a0, a1) to the destination a2, record after record; a null destination
// skips the copy but still advances it. Returns the destination after the last record in v0 (a2 when a0 == a1).
// Let flag = word(a0 + 8). If flag < 0: tail-jump to 08C74458 with a0, a1 unchanged and a2 = 0.
// Otherwise, unless a0 is the fixed object 0x08D77498, call 08B6085C(a0 + 8, 1). Returns a0 + 0xC in v0.
GT_FUNCTION(0x08C75770u, func_08C75770, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 characters = word(game, a0);
        const u32 rep = characters - 0xCu;
        if (rep != 0x08D77498u) {
            if (static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
    }
}

GT_FUNCTION(0x08C757D8u, func_08C757D8, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 characters = word(game, a0);
        const u32 rep = characters - 0xCu;
        if (rep != 0x08D77498u) {
            if (static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
    }
}

GT_FUNCTION(0x08C75AF0u, func_08C75AF0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C75A68(game, a0, a1, 0u);
}

GT_FUNCTION(0x08C75E60u, func_08C75E60, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C75D90(game, a0, a1);
}

// Tail call to 0x08C75EFC with the same arguments.
GT_FUNCTION(0x08C75FF0u, func_08C75FF0, Void, (Game &game, u32 a0, u32 a1)) {
    func_08C75EFC(game, a0, a1);
}

// 0x08C76214: the five-argument replace through 0x08C75FF8.
GT_FUNCTION(0x08C76214u, func_08C76214, Word, (Game &game, u32 a0, u32 position, u32 count, u32 source, u32 source_length)) {
    const u32 data = word(game, a0);
    return func_08C75FF8(game, a0, position - data, count - position, source, source_length - source);
}

// 0x08C7623C: an identical body to 0x08C76214.
GT_FUNCTION(0x08C7623Cu, func_08C7623C, Word, (Game &game, u32 a0, u32 position, u32 count, u32 source, u32 source_length)) {
    const u32 data = word(game, a0);
    return func_08C75FF8(game, a0, position - data, count - position, source, source_length - source);
}

// 0x08C76264: the replace of count bytes at a1 (an address inside the data of the holder a0) with t0 bytes of a3.
GT_FUNCTION(0x08C76264u, func_08C76264, Word, (Game &game, u32 a0, u32 position, u32 count, u32 a3, u32 a4)) {
    const u32 data = word(game, a0);
    return func_08C75FF8(game, a0, position - data, count - position, a3, a4);
}

GT_FUNCTION(0x08C76274u, func_08C76274, Word, (Game &game, u32 first, u32 second, u32 third, u32 fourth)) {
    u32 extra;
    {
        Frame frame(game, 0x20u);
        extra = gt_libc_strlen(game, fourth);
    }
    return func_08C75FF8(game, first, second, third, fourth, extra);
}

// 0x08C765E8: a string range constructor: an empty range gives the shared empty representation + 0xC; otherwise
// 0x08C74398(length, 0) makes room, the bytes are copied (0x08B79A88 for more than one, a single byte store for one),
// the length goes at +0, zero at +8 and the terminator byte at 0x08CDBE28 after the last character; v0 = the characters.
GT_FUNCTION(0x08C765E8u, func_08C765E8, Word, (Game &game, u32 begin, u32 end)) {
    Frame frame(game, 0x20u);
    const u32 length = end - begin;
    if (begin == end) {
        return 0x08D77498u + 0xCu;
    }
    const u32 storage = func_08C74398(game, length, 0u);
    const u32 chars = storage + 0xCu;
    if (length == 1u) put8(game, chars, u8_at(game, begin));
    else gt_libc_memcpy(game, chars, begin, length);
    put(game, storage, length);
    put(game, storage + 8u, 0u);
    put8(game, chars + length, u8_at(game, 0x08CDBE28u));
    return chars;
}

// Swaps the two intrusive-list nodes at *a0 and *a1, clearing a negative reference count at each node's -4 word; v0 = the second node's -4 word.
GT_FUNCTION(0x08C766E8u, func_08C766E8, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 first = word(game, a0);
    if (static_cast<s32>(word(game, first - 4u)) < 0) put(game, first - 4u, 0u);
    const u32 second = word(game, a1);
    const u32 count = word(game, second - 4u);
    put(game, a0, second);
    if (static_cast<s32>(count) < 0) put(game, second - 4u, 0u);
    put(game, a1, first);
}

GT_FUNCTION(0x08C76A6Cu, func_08C76A6C, Word, (Game &game, u32 a0)) {
    const u32 next_a0 = a0 + (0x24u);
    {
                     Frame frame(game, 0x10u);
                     {
                         const u32 result = func_08B61534(game, next_a0);
                         return result;
                     }
                 }
}

// Lazy initialisation of the object at a0: returns its byte at +0x80 when set, else its word at +0x78 when set;
// otherwise calls 0x08B6461C(word at +0x7C), stores the result at +0x78 and sets the byte at +0x80 to 1.
GT_FUNCTION(0x08C76AA4u, func_08C76AA4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 flag = u8_at(game, self + 0x80u);
    if (flag != 0u) {
        return flag;
    }
    const u32 pointer = word(game, self + 0x78u);
    if (pointer != 0u) {
        return pointer;
    }
    const u32 result = static_cast<u32>(func_08B6461C(game, word(game, self + 0x7Cu)));
    put8(game, self + 0x80u, 1u);
    put(game, self + 0x78u, result);
    return result;
}

GT_FUNCTION(0x08C76B64u, func_08C76B64, Word, (Game &, u32 self)) {
    return self + 8u;
}

GT_FUNCTION(0x08C76B6Cu, func_08C76B6C, Word, (Game &, u32 self)) {
    return self + 4u;
}

GT_FUNCTION(0x08C76B74u, func_08C76B74, Word, (Game &, u32 self)) {
    return self + 12u;
}

// --- 0x08C76B7C: drain a queue into a host object, 2-word status protocol -----------------------------------------------
// a0 = this. word(+0x10) < word(+0x14) (unsigned) asks the vtable slot 0x34 with a1 = -1 and remembers (s2) whether the
// answer was not -1; otherwise s2 = 1. A zero byte at +0x82 returns s2. The object at +0x90 (null -> 0x08B5A9FC) is
// asked with slot 0x18; a non-zero answer returns s2, s2 = 0 returns 0. Otherwise the loop calls the host's slot 0xC with
// (host, this+0x48, sp+4, sp+0x84, sp) and reads a status: 2 (or an incomplete 0x08B617A8 copy into this+0x24) clears s2
// and ends, 0 ends, 1 keeps going while the copy moved something and s2 is set, anything above 2 breaks out to the same
// tail. The tail with s2 set asks the vtable slot 0x34 again and returns 1 (answer != -1) or 0, else 0.
GT_FUNCTION(0x08C76B7Cu, func_08C76B7C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0xC0u);
    u32 s2 = 1u;
    if (word(game, self + 0x10u) < word(game, self + 0x14u)) {
        s2 = 0u;
        if (call_pointer(game, word(game, word(game, self) + 0x34u), {self, 0xFFFFFFFFu}).v0 != 0xFFFFFFFFu) s2 = 1u;
    }
    if (u8_at(game, self + 0x82u) == 0u) {
        return s2;
    }
    const u32 host = word(game, self + 0x90u);
    if (host == 0u) {
        return static_cast<u32>(func_08B5A9FC(game));
    }
    if (call_pointer(game, word(game, word(game, host) + 0x18u), {host}).v0 != 0u) {
        return s2;
    }
    if (s2 == 0u) {
        return 0u;
    }
    const u32 destination = self + 0x48u;
    const u32 buffer = frame.at(4u);
    const u32 source = frame.at(0x84u);
    for (;;) {
        const u32 current = word(game, self + 0x90u);
        const u32 status = call_pointer(game, word(game, word(game, current) + 0xCu), {current, destination, buffer, source, frame.at(0u)}).v0;
        if (status > 2u) break;
        if (status == 2u) {
            s2 = 0u;
            break;
        }
        const s32 count = static_cast<s32>(word(game, frame.at(0u)) - buffer);
        if (count > 0 && func_08B617A8(game, self + 0x24u, buffer, static_cast<u32>(count)) !=
                             static_cast<u32>(count)) {
            s2 = 0u;
            break;
        }
        if (status != 1u) break;
        if (count <= 0) break;
        if (s2 == 0u) break;
    }
    if (s2 == 0u) {
        return 0u;
    }
    if (call_pointer(game, word(game, word(game, self) + 0x34u), {self, 0xFFFFFFFFu}).v0 != 0xFFFFFFFFu) {
        return 1u;
    }
    return 0u;
}

// 0x08C76D1C: when a0's word at +0x10 is below the one at +0x14 the object's vtable entry at +0x34 is called with
// (a0, -1) and -1 is returned when it returns -1 (0 otherwise); without that condition the function returns 0 at once.
GT_FUNCTION(0x08C76D1Cu, func_08C76D1C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    if (word(game, object + 0x10u) >= word(game, object + 0x14u)) {
        low_word_before(game, 0u); return 0u;
    }
    const u32 result = call_pointer(game, word(game, word(game, object) + 0x34u), {object, 0xFFFFFFFFu}).v0;
    return result == 0xFFFFFFFFu ? 0xFFFFFFFFu : 0u;
}

// Sets up the one-character buffer of a stream once.
GT_FUNCTION(0x08C76D70u, func_08C76D70, Void, (Game &game, u32 self)) {
    const u32 done = u8_at(game, self + 0x8Cu);
    if (done != 0u) return;
    const u32 first = word(game, self + 0x8u);
    const u32 end = word(game, self + 0xCu);
    put8(game, self + 0x8Cu, 0x1u);
    put(game, self + 0x84u, first);
    put(game, self + 0x88u, end);
    put(game, self + 0x8u, self + 0x83u);
    put(game, self + 0xCu, self + 0x84u);
    put(game, self + 0x4u, self + 0x83u);
}

// Commits the pending position, if the pending flag is set.
GT_FUNCTION(0x08C76DB0u, func_08C76DB0, Word, (Game &game, u32 self)) {
    const u32 pending = u8_at(game, self + 0x8Cu);
    u32 result = pending;
    if (pending != 0u) {
        const u32 current = word(game, self + 8u);
        const u32 start = word(game, self + 4u);
        const u32 base = word(game, self + 0x84u);
        const u32 limit = word(game, self + 0x88u);
        const u32 source = word(game, self + 0x78u);
        result = ((current ^ start) != 0u ? 1u : 0u) + base;
        put(game, self + 4u, source);
        put(game, self + 8u, result);
        put(game, self + 0xCu, limit);
        put8(game, self + 0x8Cu, 0u);
        put(game, self + 0x84u, result);
    }
    return result;
}

// Rewinds a stream window: start/current/end from the base at +0x78, and the loop bounds.
GT_FUNCTION(0x08C76DF8u, func_08C76DF8, Void, (Game &game, u32 self, s32 length)) {
    const u32 flags = word(game, self + 0x2Cu);
    const bool looping = (flags & 0x10u) != 0u;
    u32 base = 0u;
    if ((flags & 0x8u) != 0u && length > 0) {
        base = word(game, self + 0x78u);
        put(game, self + 0xCu, base + static_cast<u32>(length));
        put(game, self + 0x4u, base);
        put(game, self + 0x8u, base);
    } else {
        base = word(game, self + 0x78u);
        put(game, self + 0x4u, base);
        put(game, self + 0x8u, base);
        put(game, self + 0xCu, base);
    }
    if (looping && length == 0) {
        const u32 size = word(game, self + 0x7Cu);
        if (size >= 2u) {
            put(game, self + 0x18u, base + size - 1u);
            put(game, self + 0x14u, base);
            put(game, self + 0x10u, base);
            return;
        }
    }
    put(game, self + 0x18u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x10u, 0u);
}

// Puts a character back into the stream buffer `self` (-1: only steps back one); returns that character (0 when stepping back), or -1 on failure.
// At the start of the buffer it seeks back through the table; when the character differs, it switches to the one-byte buffer at +0x83.
GT_FUNCTION(0x08C76E74u, func_08C76E74, Word, (Game &game, u32 self, u32 character)) {
    Frame frame(game, 0x60u);
    const Saved saved(game, frame, {{17u, 0x44u}, {16u, 0x40u}, {31u, 0x50u}, {19u, 0x4Cu}, {18u, 0x48u}});
    constexpr u32 failure = 0xFFFFFFFFu;
    if ((word(game, self + 0x2Cu) & 8u) == 0u || u8_at(game, self + 0x82u) != 0u) return failure;
    VisibleRegisters visible(game);
    visible.set(0u, self);
    visible.set(1u, character);
    const u32 begin = word(game, self + 4u);
    const u32 position = word(game, self + 8u);
    const u32 pushback_active = u8_at(game, self + 0x8Cu);
    visible.set(3u, pushback_active);
    u32 previous;
    if (begin < position) {
        put(game, self + 8u, position - 1u);
        previous = u8_at(game, position - 1u);
    } else {
        call_slot(game, self, 0x10u, {frame.at(0x20u), self, failure, failure, 1u, 0x18u});
        // the seek result (eight words) is copied to the bottom of the frame before it is checked
        const u32 low = word(game, frame.at(0x20u));
        put(game, frame.at(0x8u), word(game, frame.at(0x28u)));
        visible.set(2u, failure);
        put(game, frame.at(0xCu), word(game, frame.at(0x2Cu)));
        const u32 high = word(game, frame.at(0x24u));
        put(game, frame.at(0x10u), word(game, frame.at(0x30u)));
        put(game, frame.at(0x14u), word(game, frame.at(0x34u)));
        put(game, frame.at(0x0u), low);
        put(game, frame.at(0x18u), word(game, frame.at(0x38u)));
        put(game, frame.at(0x1Cu), word(game, frame.at(0x3Cu)));
        put(game, frame.at(0x4u), high);
        if (low == failure && high == failure) return failure;
        previous = call_virtual(game, self, 0x24u, {self}).v0;
        if (previous == failure) return failure;
    }
    if (character == failure) return 0u;
    if (character == previous) return character;
    if (pushback_active != 0u) return failure;
    if (u8_at(game, self + 0x8Cu) != 0u) {
        const u32 target = word(game, self + 8u);
        put8(game, self + 0x81u, 1u);
        put8(game, target, character);
        return character;
    }
    const u32 read_position = word(game, self + 8u);
    const u32 saved_limit = word(game, self + 0xCu);
    const u32 buffer = self + 0x83u;
    put(game, self + 0x88u, saved_limit);
    put(game, self + 0x84u, read_position);
    put(game, self + 0xCu, self + 0x84u);
    put8(game, self + 0x8Cu, 1u);
    put(game, self + 4u, buffer);
    put(game, self + 8u, buffer);
    put8(game, self + 0x81u, 1u);
    put8(game, buffer, character);
    return character;
}

// Writes one character to the output buffer object and hands the written part to its sink; -1 as the character only flushes.
// Returns -1 on failure (write mode off, failure byte set or the sink gave 0), else 0 for a flush and the character otherwise.
GT_FUNCTION(0x08C779C8u, func_08C779C8, Word, (Game &game, u32 object, u32 character)) {
    const bool flush_only = character + 1u == 0u;
    const u32 failure = 0xFFFFFFFFu;
    const u32 result = flush_only ? 0u : character;
    Frame frame(game, 0x20u);
    if ((word(game, object + 0x2Cu) & 0x10u) == 0u) return failure;
    if (u8_at(game, object + 0x81u) != 0u) return failure;
    const u32 next = word(game, object + 0x10u);
    u32 end = word(game, object + 0x14u);
    if (next < end) {
        if (!flush_only) {
            put8(game, end, character);
            end = word(game, object + 0x14u) + 1u;
            put(game, object + 0x14u, end);
            const u32 start = word(game, object + 0x10u);
            if (func_08C773A4(game, object, start, end - start) == 0u) return failure;
        } else if (func_08C773A4(game, object, next, end - next) == 0u) {
            return failure;
        }
        const u32 area = word(game, object + 0x78u);
        const u32 has_mode = word(game, object + 0x2Cu) & 0x10u;
        put(game, object + 4u, area);
        put(game, object + 8u, area);
        put(game, object + 0xCu, area);
        if (has_mode != 0u) {
            const u32 size = word(game, object + 0x7Cu);
            if (size >= 2u) {
                put(game, object + 0x18u, area + size - 1u);
                put(game, object + 0x14u, area);
                put(game, object + 0x10u, area);
                return result;
            }
        }
        put(game, object + 0x18u, 0u);
        put(game, object + 0x14u, 0u);
        put(game, object + 0x10u, 0u);
        return result;
    }
    const u32 size = word(game, object + 0x7Cu);
    if (size < 2u) {
        put8(game, frame.at(0u), character);
        if (!flush_only && func_08C773A4(game, object, frame.at(0u), 1u) == 0u) return failure;
        put8(game, object + 0x82u, 1u);
        return result;
    }
    const u32 area = word(game, object + 0x78u);
    put8(game, object + 0x82u, 1u);
    put(game, object + 0x18u, area + size - 1u);
    put(game, object + 4u, area);
    put(game, object + 8u, area);
    put(game, object + 0xCu, area);
    put(game, object + 0x14u, area);
    put(game, object + 0x10u, area);
    if (!flush_only) {
        put8(game, area, character);
        put(game, object + 0x14u, word(game, object + 0x14u) + 1u);
    }
    return result;
}

// 0x08C77D1C (self, out, length): read up to `length` decompressed bytes into `out`, returning how many went there. A
// pending byte is handed out first, then the pending window is committed (the read pointers reset to the buffer base,
// the saved end restored). Either 0x08C7327C writes from the stream, or - with a short window, a filter object whose
// slot 0x18 answers, flag 0x8 set and block mode clear - the pending tail is copied out and 0x08B61718 fills the rest
// over the work block at +0x24, resetting the window when it runs out of input.
GT_FUNCTION(0x08C77D1Cu, func_08C77D1C, Word, (Game &game, u32 self, u32 out, s32 length)) {
    const Frame original_frame(game, 0x20u);
    u32 total = 0u;
    if (u8_at(game, self + 0x8Cu) != 0u) {
        if (length > 0) {
            const u32 position = word(game, self + 8u);
            if (position == word(game, self + 4u)) {
                const u32 pending = u8_at(game, position);
                length -= 1;
                total = 1u;
                put8(game, out, pending);
                out += 1u;
                put(game, self + 8u, position + 1u);
            }
        }
        const u32 advanced =
            (word(game, self + 8u) ^ word(game, self + 4u)) != 0u ? 1u : 0u;
        const u32 committed = advanced + word(game, self + 0x84u);
        put(game, self + 4u, word(game, self + 0x78u));
        put(game, self + 8u, committed);
        put(game, self + 0xCu, word(game, self + 0x88u));
        put(game, self + 0x84u, committed);
        put8(game, self + 0x8Cu, 0u);
    }
    const u32 window = word(game, self + 0x7Cu);
    const u32 limit = window < 2u ? 1u : window - 1u;
    bool through_reader = false;
    if (signed_of(limit) < length) {
        const u32 filter = word(game, self + 0x90u);
        if (filter == 0u) {
            // The asm's assert: it never returns to this function.
            return static_cast<u32>(func_08B5A9FC(game));
        }
        const u32 flags_before = word(game, self + 0x2Cu);
        if (call_virtual(game, filter, 0x18u, {filter}).v0 != 0u)
            through_reader = (flags_before & 8u) != 0u && u8_at(game, self + 0x82u) == 0u;
    }
    if (!through_reader) {
        return total + func_08C7327C(game, self, out, static_cast<u32>(length));
    }
    const u32 available = word(game, self + 0xCu) - word(game, self + 8u);
    if (available != 0u) {
        u32 chunk;
        if (available == 1u) {
            put8(game, out, u8_at(game, word(game, self + 8u)));
            chunk = 1u;
        } else {
            gt_libc_memcpy(game, out, word(game, self + 8u), available);
            chunk = available;
        }
        out += chunk;
        length -= signed_of(available);
        total += available;
        put(game, self + 8u, word(game, self + 8u) + chunk);
    }
    for (;;) {
        const u32 got = func_08B61718(game, self + 0x24u, out, static_cast<u32>(length));
        if (got == 0xFFFFFFFFu) {
            func_08B5AA30(game, 0x08CB5D6Cu);
            return static_cast<u32>(func_08B5A9FC(game));
        }
        if (got != 0u) {
            length -= signed_of(got);
            total += got;
            if (length == 0) break;
            out += got;
            continue;
        }
        if (length == 0) break;
        const u32 base = word(game, self + 0x78u);
        put8(game, self + 0x81u, 0u);
        put(game, self + 0xCu, base);
        put(game, self + 4u, base);
        put(game, self + 8u, base);
        put(game, self + 0x14u, 0u);
        put(game, self + 0x10u, 0u);
        put(game, self + 0x18u, 0u);
        return total;
    }
    const u32 flags = word(game, self + 0x2Cu);
    const u32 base = word(game, self + 0x78u);
    put(game, self + 4u, base);
    put(game, self + 8u, base);
    put(game, self + 0xCu, base);
    if ((flags & 0x10u) != 0u) {
        const u32 restart_window = word(game, self + 0x7Cu);
        if (restart_window >= 2u) {
            put(game, self + 0x18u, base + restart_window - 1u);
            put(game, self + 0x14u, base);
            put(game, self + 0x10u, base);
            put8(game, self + 0x81u, 1u);
            return total;
        }
    }
    put(game, self + 0x14u, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x18u, 0u);
    put8(game, self + 0x81u, 1u);
    return total;
}

GT_FUNCTION(0x08C77F9Cu, func_08C77F9C, Word, (Game &game, u32 self, u32 text, u32 count)) {
    Frame frame(game, 0x30u);

    const u32 converting = word(game, self + 0x2Cu) & 0x10u;
    const u32 holder = word(game, self + 0x90u);
    if (holder == 0u) {
        return static_cast<u32>(func_08B5A9FC(game));
    }
    const u32 yes = call_pointer(game, word(game, word(game, holder) + 0x18u), {holder}).v0;
    bool buffered = (yes == 0u) || (converting == 0u);
    if (!buffered) buffered = u8_at(game, self + 0x81u) != 0u;
    if (!buffered) {
        const u32 pending_end = word(game, self + 0x14u);
        const u32 room_span = word(game, self + 0x18u) - pending_end;
        const u32 limit_slot = frame.at(0u);
        const u32 room_slot = frame.at(4u);
        put(game, limit_slot, 0x400u);
        put(game, room_slot, room_span);
        if (u8_at(game, self + 0x82u) == 0u) {
            const u32 reserve = word(game, self + 0x7Cu);
            if (reserve >= 2u) put(game, room_slot, reserve - 1u);
        }
        const s32 room = static_cast<s32>(word(game, room_slot));
        const s32 limit = (room < 0x400) ? room : 0x400;
        if (static_cast<s32>(count) < limit) {
            buffered = true;
        } else {
            const u32 pending_start = word(game, self + 0x10u);
            const u32 pending = pending_end - pending_start;
            const u32 written = func_08B617E4(game, self + 0x24u, pending_start, pending, text, count);
            const auto accepted = [&]() -> u32 {
                return (static_cast<s32>(pending) < static_cast<s32>(written)) ? written - pending : 0u;
            };
            if (written != count + pending) {
                return accepted();
            }
            const u32 base = word(game, self + 0x78u);
            put(game, self + 4u, base);
            put(game, self + 8u, base);
            put(game, self + 0xCu, base);
            if ((word(game, self + 0x2Cu) & 0x10u) != 0u && word(game, self + 0x7Cu) >= 2u) {
                const u32 reserve = word(game, self + 0x7Cu);
                put(game, self + 0x18u, base + reserve - 1u);
                put(game, self + 0x14u, base);
                put(game, self + 0x10u, base);
            } else {
                put(game, self + 0x14u, 0u);
                put(game, self + 0x10u, 0u);
                put(game, self + 0x18u, 0u);
            }
            put8(game, self + 0x82u, 1u);
            return accepted();
        }
    }
    return func_08C73160(game, self, text, count);
}

} // namespace gt::game
