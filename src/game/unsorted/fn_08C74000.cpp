// Functions from 08C74000 on, in address order.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C74240u, func_08C74240, Void, (Game &game, Ptr<Object_08C74240> self, u32 value)) {
    self->f0 = value;
}

// Copy of the range a1..a2 into a0, with the one-byte case inline.
GT_FUNCTION(0x08C74248u, func_08C74248, Word, (Game &game, Ptr<Object_0880D054_2> out, Ptr<u8> first, u32 end)) {
    const u32 length = end - first;
    if (length != 1u) {
        return gt_libc_memcpy(game, out, first, length);
    }
    const u8 byte = *first;
    const u32 result = byte;
    out->buffer[0u] = byte;
    return result;
}

// func_08C74248 with other constants:
GT_FUNCTION(0x08C7426Cu, func_08C7426C, Word, (Game &game, Ptr<Object_0880D054_2> out, Ptr<u8> first, u32 end)) {
    const u32 length = end - first;
    if (length != 1u) {
        return gt_libc_memcpy(game, out, first, length);
    }
    const u8 byte = *first;
    const u32 result = byte;
    out->buffer[0u] = byte;
    return result;
}

GT_FUNCTION(0x08C74290u, func_08C74290, Word, (Game &game, Ptr<Object_0880D054_2> out, Ptr<u8> first, u32 end)) {
    const u32 length = end - first;
    if (length != 1u) {
        return gt_libc_memcpy(game, out, first, length);
    }
    const u8 byte = *first;
    const u32 result = byte;
    out->buffer[0u] = byte;
    return result;
}

GT_FUNCTION(0x08C742B4u, func_08C742B4, Word, (Game &game, Ptr<Object_0880D054_2> out, Ptr<u8> first, u32 end)) {
    const u32 length = end - first;
    if (length != 1u) {
        return gt_libc_memcpy(game, out, first, length);
    }
    const u8 byte = *first;
    const u32 result = byte;
    out->buffer[0u] = byte;
    return result;
}

GT_FUNCTION(0x08C74360u, func_08C74360, Void, (Game &game, Ptr<Object_08C74360> self, u32 value)) {
    self->f0 = value;
}

GT_FUNCTION(0x08C74368u, func_08C74368, Word, (Game &, u32 first)) {
    return first;
}

// Sets the vtable pointer.
GT_FUNCTION(0x08C74370u, func_08C74370, Word, (Game &game, Ptr<u32> destination)) {
    *destination = table_shared_empty_string;
    return table_shared_empty_string;
}

// Sets the vtable pointer.
GT_FUNCTION(0x08C74384u, func_08C74384, Word, (Game &game, Ptr<u32> destination)) {
    *destination = table_shared_empty_string;
    return table_shared_empty_string;
}

GT_FUNCTION(0x08C74884u, func_08C74884, Void, (Game &game, u32 ptr)) {
    operator_delete(game, ptr);
}

// --- the length/byte step of a string replace (0x08C74B68) ---------------------------------------------------------------
// replace_with_gap(self = a0, position = a1, count = a2, inserted = a3): the new length is length + inserted - count; when the
// capacity is short or the word -4 of the data is positive, func_08C74398(new length, capacity, frame) reallocates and the
// head [0, position) and the tail [position + count, ..) (one byte inline, else gt_libc_memcpy) move into the new block;
// otherwise, with inserted equal to count the tail already sits right, else it moves by (inserted - count) bytes
// (gt_libc_memmove). The old rep is released (empty rep 0x08D77498) and the new length and the terminator byte at
// 0x08CDBE28 are stored. v0 = data + new length.
GT_FUNCTION(0x08C74B68u, replace_with_gap, Word, (Game &game, Ptr<Object_08C74B68> self, u32 position, u32 count, u32 inserted)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0880D054_2> data = self->f0;
    const u32 length = word(game, data - 0xCu);
    const u32 capacity = word(game, data - 8u);
    const u32 new_length = length + inserted - count;
    const u32 tail = (length - position) - count;
    u32 result;
    if (capacity < new_length || signed_of(word(game, data - 4u)) > 0) {
        const Ptr<Object_08C74B68_block> block = func_08C74398(game, new_length, capacity);
        // The asm loads self's data word again after each call (the callees may write it), so every use below reads it
        // at the same point the asm does; the value is the one the caller had unless a callee changed it.
        if (position != 0u) {
            if (position == 1u) block->buffer.buffer[0u] = self->f0->buffer[0u];
            else gt_libc_memcpy(game, address_of(block->buffer), address_of(self->f0->buffer[0u]), position);
        }
        const Ptr<Object_0880D054_2> text = self->f0;
        if (tail != 0u) {
            if (tail == 1u) put8(game, block + 0xCu + position + inserted, u8_at(game, text + position + count));
            else gt_libc_memcpy(game, block + 0xCu + position + inserted, text + position + count, tail);
        }
        const Ptr<Object_0880D054_2> old_text = self->f0;
        const u32 old_rep = old_text - 0xCu;
        if (old_rep != &g_empty_string_rep) {
            if (signed_of(exchange_and_add(game, old_text - 4u, 0xFFFFFFFFu)) <= 0) {
                func_08C74884(game, old_rep);
            }
        }
        self->f0 = address_of(block->buffer);
        put(game, block + 0xCu - 4u, 0u);
        put(game, block + 0xCu - 0xCu, new_length);
        put8(game, block + 0xCu + new_length, g_text_terminator);
        result = block + 0xCu;
    } else {
        if (tail != 0u && inserted != count) {
            if (tail == 1u) put8(game, data + position + inserted, u8_at(game, data + position + count));
            else gt_libc_memmove(game, data + position + inserted, data + position + count, tail);
        }
        const Ptr<Object_0880D054_2> text = self->f0;  // reloaded after the copy, as the asm does
        put(game, text - 4u, 0u);
        put(game, text - 0xCu, new_length);
        put8(game, text + new_length, g_text_terminator);
        result = text;
    }
    // Every exit passes the `lui $v1, 0x4D` before the fill byte (the asm's last write to v1): v1 = 0x08CDBE28 - 0x7E28.
    return result + new_length;
}

GT_FUNCTION(0x08C74EE4u, assign_c_string_2, Word, (Game &game, u32 self, Ptr<u8> second)) {
    u32 length;
    {
        GT_FRAME(0x10u);
        length = gt_libc_strlen(game, second);
    }
    return assign_characters(game, self, second, length);
}

// Measures the record at a1 with 0x08B35F60, then tail-calls 0x08C74DD8(a0, a1, that length).
GT_FUNCTION(0x08C74F6Cu, assign_c_string_3, Word, (Game &game, u32 self, Ptr<u8> second)) {
    u32 length;
    {
        GT_FRAME(0x10u);
        length = gt_libc_strlen(game, second);
    }
    return assign_characters(game, self, second, length);
}

// 0x08C7506C: the replace with a signed-byte source length (see relative_tail_with_signed_length), through 0x08C74FAC.
GT_FUNCTION(0x08C7506Cu, func_08C7506C, Word, (Game &game, Ptr<Object_08C7506C> self, u32 position, u32 count, u32 source, u32 source_length)) {
    const u32 data = self->f0;
    const s32 signed_length = static_cast<s8>(source_length & 0xFFu);
    return func_08C74FAC(game, self, position - data, count - position, source, static_cast<u32>(signed_length));
}

// 0x08C750C0 (a0 = a pointer to a buffer pointer, a1 = an end pointer, fill_byte = a signed byte): 0x08C74FAC(object, end - base,
// 0, 1, byte), then -1 goes to *(base - 4) and v0 = base + (end - base).
GT_FUNCTION(0x08C750C0u, insert_character, Word, (Game &game, Ptr<Object_08C750C0> self, u32 end, u32 fill_byte)) {
    const u32 extra = static_cast<u32>(static_cast<s8>((fill_byte)));
    GT_FRAME(0x10u);
    const u32 base = self->base;
    const u32 count = end - base;
    func_08C74FAC(game, self, count, 0u, 1u, extra);
    const u32 pointer = self->base;
    put(game, pointer - 4u, 0xFFFFFFFFu);
    return pointer + count;
}

GT_FUNCTION(0x08C751C8u, erase_string_range_2, Word, (Game &game, Ptr<Object_08C751C8> holder, u32 position, u32 end)) {
    u32 length = end - position; GT_FRAME(0x10u);
    const u32 base = holder->base;
    const u32 offset = position - base;
    replace_with_gap(game, pointer_cast<Object_08C74B68>(holder), offset, length, 0u);
    const u32 refreshed = holder->base;
    put(game, refreshed - 4u, 0xFFFFFFFFu);
    return refreshed + offset;
}

GT_FUNCTION(0x08C75218u, erase_string_char, Word, (Game &game, Ptr<Object_08C75218> holder, u32 position)) {
    GT_FRAME(0x10u);
    const u32 base = holder->base;
    const u32 offset = position - base;
    replace_with_gap(game, pointer_cast<Object_08C74B68>(holder), offset, 1u, 0u);
    const u32 refreshed = holder->base;
    put(game, refreshed - 4u, 0xFFFFFFFFu);
    return refreshed + offset;
}

// String insert: puts `count` characters from `source` at `position` of the string at `self` (data pointer at +0, length at data - 0xC,
// reference count at data - 4). The source may lie inside the string's own buffer. Returns the string.
GT_FUNCTION(0x08C752BCu, insert_characters, Word, (Game &game, Ptr<Object_08C752BC> self, u32 position, Ptr<u8> source, u32 count)) {
    {
        GT_FRAME(0x20u);
        const u32 data = self->f0;
        const u32 length = word(game, data - 0xCu);
        if (length < position) {
            // The reports are not expected to return, but the code falls through into a copy with the a0 and a1 they leave.
            throw_out_of_range(game, text_08CB58F0);
            throw_length_error(game, later_argument(game, 0u) + 0x18F0u);
            gt_libc_memcpy(game, later_argument(game, 0u), later_argument(game, 1u), count);
            return self;
        }
        if (0x3FFFFFFCu - length < count) {
            throw_length_error(game, text_08CB58F0);
            gt_libc_memcpy(game, later_argument(game, 0u), later_argument(game, 1u), count);
            return self;
        }
        const bool outside = source < data || data + length < source;
        if (!outside && s32_at(game, data - 4u) <= 0) {
            const u32 offset = source - data;
            replace_with_gap(game, pointer_cast<Object_08C74B68>(self), position, 0u, count);
            const u32 buffer = self->f0;
            const Ptr<u8> moved = buffer + offset;
            const Ptr<u8> moved_end = address_of(moved[count]);
            const Ptr<Object_0880D054_2> destination = buffer + position;
            if (destination >= moved_end) {
                // The source lies wholly before the gap.
                if (count != 1u) gt_libc_memcpy(game, destination, moved, count);
                else destination->buffer[0u] = *moved;
            } else if (moved < destination) {
                // The source straddles the gap: the part before it, then the part that moved past it.
                const u32 head = destination - moved;
                if (head != 1u) gt_libc_memcpy(game, destination, moved, head);
                else destination->buffer[0u] = *moved;
                const u32 rest = count - head;
                if (rest != 1u) gt_libc_memcpy(game, destination + head, address_of(destination->buffer[count]), rest);
                else destination->buffer[head] = destination->buffer[count];
            } else {
                // The source moved along with the tail: it now starts at moved_end.
                if (count != 1u) gt_libc_memcpy(game, destination, moved_end, count);
                else destination->buffer[0u] = *moved_end;
            }
            return self;
        }
    }
    // Outside source or shared buffer.
    return replace_string_range_3(game, pointer_cast<Object_08C74D38>(self), position, 0u, source, count);
}

// 0x08C75504: jumps to 0x08C752BC with the data that `holder` points to and, as the count, the word 0xC bytes before that data.
GT_FUNCTION(0x08C75504u, func_08C75504, Word, (Game &game, u32 self, u32 position, Ptr<Object_08C75504_2> holder)) {
    const Ptr<u8> source = holder->source;
    return insert_characters(game, self, position, source, word(game, source - 0xCu));
}

// 0x08C75524: with the word at a0 pointing at the 0x08D77498 descriptor (its -0xC header) nothing is done and v0 keeps the
// descriptor. Otherwise a positive count at the word's -4 starts 0x08C74B68(a0, 0, 0, 0), the word is reloaded and the count reset
// to -1; v0 ends -1 either way.
GT_FUNCTION(0x08C75524u, mark_string_unshareable_2, Word, (Game &game, Ptr<Object_08C75524> argument_value)) {
    GT_FRAME(0x10u);
    u32 object = argument_value->f0;
    const u32 value = object - 0xCu;
    if (value == &g_empty_string_rep) {
        return &g_empty_string_rep;
    }
    if (static_cast<s32>(word(game, object - 0x4u)) > 0) {
        replace_with_gap(game, pointer_cast<Object_08C74B68>(argument_value), 0u, 0u, 0u);
        object = argument_value->f0;
    }
    put(game, object - 0x4u, 0xFFFFFFFFu);
    return 0xFFFFFFFFu;
}

// Calls on unless the reference count before the data is negative.
GT_FUNCTION(0x08C75580u, make_string_unshareable_2, Word, (Game &game, Ptr<Object_08C75580> self)) {
    const u32 data = self->f0;
    const u32 references = word(game, data - 4u);
    if (static_cast<s32>(references) < 0) return data;
    return mark_string_unshareable_2(game, pointer_cast<Object_08C75524>(self));
}

// Stores at *a0 the sum table + word(table - 0xC), table = *a1; when the word before table is non-negative it first
// calls 0x08C75524(a1, table) and reloads table from *a1. Returns v0 = a0, v1 = the sum.
GT_FUNCTION(0x08C755A0u, get_end_iterator, Word, (Game &game, Ptr<Object_08C755A0> self, Ptr<Object_08C755A0_1> slot)) {
    GT_FRAME(0x10u);
    const u32 table = slot->table;
    u32 base = table;
    if (static_cast<s32>(word(game, table - 4u)) >= 0) {
        mark_string_unshareable_2(game, pointer_cast<Object_08C75524>(slot));
        base = slot->table;
    }
    const u32 total = base + word(game, base - 0xCu);
    self->total = total;
    return self;
}

// 0x08C755F8: stores *a1 into *a0, first letting 0x08C75524(a1) refresh it when the word before *a1 is not negative; v0 is a0.
GT_FUNCTION(0x08C755F8u, get_begin_iterator, Word, (Game &game, Ptr<u32> destination, Ptr<Object_08C755F8_1> source)) {
    u32 value = source->f0;
    {
        GT_FRAME(0x10u);
        if (static_cast<s32>(word(game, value - 0x4u)) >= 0) {
            mark_string_unshareable_2(game, pointer_cast<Object_08C75524>(source));
            value = source->f0;
        }
    }
    *destination = value;
    return destination;
}

// Returns object + word(object - 0xC), where object = word(self): 0x08C75524(self) runs first when the word at object - 4 is non-negative (and object is re-read).
GT_FUNCTION(0x08C75684u, get_mutable_end, Word, (Game &game, Ptr<Object_08C75684> self)) {
    GT_FRAME(0x10u);
    u32 object = self->f0;
    if (static_cast<s32>(word(game, object - 4u)) >= 0) {
        {
            mark_string_unshareable_2(game, pointer_cast<Object_08C75524>(self));
        }
        object = self->f0;
    }
    return object + word(game, object - 0xCu);
}

// Copies 0x18-byte records (six words) from [self, a1) to the destination a2, record after record; a null destination
// skips the copy but still advances it. Returns the destination after the last record in v0 (a2 when self == a1).
// Let flag = word(self + 8). If flag < 0: tail-jump to 08C74458 with self, a1 unchanged and a2 = 0.
// Otherwise, unless self is the fixed object 0x08D77498, call 08B6085C(self + 8, 1). Returns self + 0xC in v0.
GT_FUNCTION(0x08C75770u, release_string_data_2, Void, (Game &game, Ptr<Object_08C75770> self)) {
    GT_FRAME(0x20u);
    {
        const u32 characters = self->characters;
        const u32 rep = characters - 0xCu;
        if (rep != &g_empty_string_rep) {
            if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
    }
}

GT_FUNCTION(0x08C757D8u, release_string_data_3, Void, (Game &game, Ptr<Object_08C757D8> self)) {
    GT_FRAME(0x20u);
    {
        const u32 characters = self->characters;
        const u32 rep = characters - 0xCu;
        if (rep != &g_empty_string_rep) {
            if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
    }
}

GT_FUNCTION(0x08C75AF0u, func_08C75AF0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C75A68(game, a0, a1, 0u);
}

GT_FUNCTION(0x08C75E60u, func_08C75E60, Word, (Game &game, u32 string, u32 a1)) {
    return append_string_object(game, string, a1);
}

// Tail call to 0x08C75EFC with the same arguments.
GT_FUNCTION(0x08C75FF0u, func_08C75FF0, Void, (Game &game, u32 self, u32 packed_colour)) {
    assign_string_object_2(game, self, packed_colour);
}

// 0x08C76214: the five-argument replace through 0x08C75FF8.
GT_FUNCTION(0x08C76214u, func_08C76214, Word, (Game &game, Ptr<Object_08C76214> self, u32 position, u32 count, u32 source, u32 source_length)) {
    const u32 data = self->f0;
    return replace_characters(game, pointer_cast<Object_08C75FF8>(self), position - data, count - position, source, source_length - source);
}

// 0x08C7623C: an identical body to 0x08C76214.
GT_FUNCTION(0x08C7623Cu, func_08C7623C, Word, (Game &game, Ptr<Object_08C7623C> self, u32 position, u32 count, u32 source, u32 source_length)) {
    const u32 data = self->f0;
    return replace_characters(game, pointer_cast<Object_08C75FF8>(self), position - data, count - position, source, source_length - source);
}

// 0x08C76264: the replace, in the data of the holder `self`, of the bytes from the address `position` up to the address `count` with those of `source`.
GT_FUNCTION(0x08C76264u, func_08C76264, Word, (Game &game, Ptr<Object_08C76264> self, u32 position, u32 count, u32 source, u32 source_length)) {
    const u32 data = self->f0;
    return replace_characters(game, pointer_cast<Object_08C75FF8>(self), position - data, count - position, source, source_length);
}

GT_FUNCTION(0x08C76274u, replace_with_c_string, Word, (Game &game, u32 first, u32 second, u32 third, u32 fourth)) {
    u32 extra;
    {
        GT_FRAME(0x20u);
        extra = gt_libc_strlen(game, fourth);
    }
    return replace_characters(game, first, second, third, fourth, extra);
}

// 0x08C765E8: a string range constructor: an empty range gives the shared empty representation + 0xC; otherwise
// 0x08C74398(length, 0) makes room, the bytes are copied (0x08B79A88 for more than one, a single byte store for one),
// the length goes at +0, zero at +8 and the terminator byte at 0x08CDBE28 after the last character; v0 = the characters.
GT_FUNCTION(0x08C765E8u, construct_string_storage_from_range, Word, (Game &game, Ptr<u8> begin, u32 end)) {
    GT_FRAME(0x20u);
    const u32 length = end - begin;
    if (begin == end) {
        return table_shared_empty_string;
    }
    const Ptr<Object_08C765E8_storage> storage = func_08C74398(game, length, 0u);
    const Ptr<Object_0880D054_2> chars = address_of(storage->chars);
    if (length == 1u) chars->buffer[0u] = *begin;
    else gt_libc_memcpy(game, chars, begin, length);
    storage->length = length;
    storage->f8 = 0u;
    chars->buffer[length] = g_text_terminator;
    return chars;
}

// Swaps the two intrusive-list nodes at *self and *object, clearing a negative reference count at each node's -4 word; v0 = the second node's -4 word.
GT_FUNCTION(0x08C766E8u, swap_string_data_2, Void, (Game &game, Ptr<Object_08C766E8> self, Ptr<Object_08C766E8_1> object)) {
    const u32 first = self->f0;
    if (static_cast<s32>(word(game, first - 4u)) < 0) put(game, first - 4u, 0u);
    const u32 second = object->f0;
    const u32 count = word(game, second - 4u);
    self->f0 = second;
    if (static_cast<s32>(count) < 0) put(game, second - 4u, 0u);
    object->f0 = first;
}

GT_FUNCTION(0x08C76A6Cu, call_on_member, Word, (Game &game, Ptr<Object_08C76A6C> self)) {
    const Ptr<u32> member_object = address_of(self->member_object);
    {
                     GT_FRAME(0x10u);
                     {
                         const u32 result = func_08B61534(game, member_object);
                         return result;
                     }
                 }
}

// Lazy initialisation of the object at a0: returns its byte at +0x80 when set, else its word at +0x78 when set;
// otherwise calls 0x08B6461C(word at +0x7C), stores the result at +0x78 and sets the byte at +0x80 to 1.
GT_FUNCTION(0x08C76AA4u, get_or_allocate_buffer, Word, (Game &game, Ptr<Object_08C53F94> self)) {
    GT_FRAME(0x10u);
    const u32 flag = self->f80;
    if (flag != 0u) {
        return flag;
    }
    const u32 pointer = self->buffer_pointer;
    if (pointer != 0u) {
        return pointer;
    }
    const u32 result = static_cast<u32>(operator_new_array(game, self->buffer_size));
    self->f80 = 1u;
    self->buffer_pointer = result;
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
// a0 = this. word(+0x10) < word(+0x14) (unsigned) asks the vtable slot 0x34 with a1 = -1 and remembers (succeeded) whether the
// answer was not -1; otherwise succeeded = 1. A zero byte at +0x82 returns succeeded. The object at +0x90 (null -> 0x08B5A9FC) is
// asked with slot 0x18; a non-zero answer returns succeeded, succeeded = 0 returns 0. Otherwise the loop calls the host's slot 0xC with
// (host, this+0x48, sp+4, sp+0x84, sp) and reads a status: 2 (or an incomplete 0x08B617A8 copy into this+0x24) clears succeeded
// and ends, 0 ends, 1 keeps going while the copy moved something and succeeded is set, anything above 2 breaks out to the same
// tail. The tail with succeeded set asks the vtable slot 0x34 again and returns 1 (answer != -1) or 0, else 0.
GT_FUNCTION(0x08C76B7Cu, terminate_output, Word, (Game &game, Ptr<Object_08C76AFC> self)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(u32, local_0, 0u);
    u32 succeeded = 1u;
    if (self->f10 < self->f14) {
        succeeded = 0u;
        if (call_pointer(game, self->method_table->f34, {self, 0xFFFFFFFFu}).v0 != 0xFFFFFFFFu) succeeded = 1u;
    }
    if (self->f82 == 0u) {
        return succeeded;
    }
    const Ptr<Object_08C76B7C_current> host = self->host;
    if (host == 0u) {
        throw_bad_cast(game);
        return 0u;  // never reached
    }
    if (call_pointer(game, host->method_table->f18, {host}).v0 != 0u) {
        return succeeded;
    }
    if (succeeded == 0u) {
        return 0u;
    }
    const u32 destination = self + 0x48u;
    const u32 buffer = frame.at(4u);
    const u32 source = frame.at(0x84u);
    for (;;) {
        const Ptr<Object_08C76B7C_current> current = self->host;
        const u32 status = call_pointer(game, current->method_table->fC, {current, destination, buffer, source, address_of(local_0)}).v0;
        if (status > 2u) break;
        if (status == 2u) {
            succeeded = 0u;
            break;
        }
        const s32 count = static_cast<s32>(local_0 - buffer);
        if (count > 0 && write_to_stream_3(game, address_of(self->stream), buffer, static_cast<u32>(count)) !=
                             static_cast<u32>(count)) {
            succeeded = 0u;
            break;
        }
        if (status != 1u) break;
        if (count <= 0) break;
        if (succeeded == 0u) break;
    }
    if (succeeded == 0u) {
        return 0u;
    }
    if (call_pointer(game, self->method_table->f34, {self, 0xFFFFFFFFu}).v0 != 0xFFFFFFFFu) {
        return 1u;
    }
    return 0u;
}

// 0x08C76D1C: when a0's word at +0x10 is below the one at +0x14 the object's vtable entry at +0x34 is called with
// (a0, -1) and -1 is returned when it returns -1 (0 otherwise); without that condition the function returns 0 at once.
GT_FUNCTION(0x08C76D1Cu, Filebuf_sync, Word, (Game &game, Ptr<Object_08C76D1C> object)) {
    GT_FRAME(0x10u);
    if (object->next >= object->f14) {
        low_word_before(game, 0u); return 0u;
    }
    const u32 result = call_pointer(game, object->method_table->f34, {object, 0xFFFFFFFFu}).v0;
    return result == 0xFFFFFFFFu ? 0xFFFFFFFFu : 0u;
}

// Sets up the one-character buffer of a stream once.
GT_FUNCTION(0x08C76D70u, create_putback_buffer, Void, (Game &game, Ptr<Object_08C76D70> self)) {
    const u32 done = self->done;
    if (done != 0u) return;
    const u32 first = self->f8;
    const u32 end = self->fC;
    self->done = 0x1u;
    self->f84 = first;
    self->f88 = end;
    self->f8 = self + 0x83u;
    self->fC = self + 0x84u;
    self->putback_buffer = self + 0x83u;
}

// Commits the pending position, if the pending flag is set.
GT_FUNCTION(0x08C76DB0u, destroy_putback_buffer, Word, (Game &game, Ptr<Object_08C76DB0> self)) {
    const u32 pending = self->pending;
    u32 result = pending;
    if (pending != 0u) {
        const u32 current = self->current;
        const u32 start = self->start;
        const u32 base = self->base;
        const u32 limit = self->saved_limit;
        const u32 source = self->source;
        result = ((current ^ start) != 0u ? 1u : 0u) + base;
        self->start = source;
        self->current = result;
        self->limit = limit;
        self->pending = 0u;
        self->base = result;
    }
    return result;
}

// Rewinds a stream window: start/current/end from the base at +0x78, and the loop bounds.
GT_FUNCTION(0x08C76DF8u, set_stream_buffer_window, Void, (Game &game, Ptr<Object_08C76DF8> self, s32 length)) {
    const u32 flags = self->flags;
    const bool looping = (flags & 0x10u) != 0u;
    u32 base = 0u;
    if ((flags & 0x8u) != 0u && length > 0) {
        base = self->base;
        self->limit = base + static_cast<u32>(length);
        self->f4 = base;
        self->f8 = base;
    } else {
        base = self->base;
        self->f4 = base;
        self->f8 = base;
        self->limit = base;
    }
    if (looping && length == 0) {
        const u32 size = self->size;
        if (size >= 2u) {
            self->last = base + size - 1u;
            self->f14 = base;
            self->f10 = base;
            return;
        }
    }
    self->last = 0u;
    self->f14 = 0u;
    self->f10 = 0u;
}

// Puts a character back into the stream buffer `self` (-1: only steps back one); returns that character (0 when stepping back), or -1 on failure.
// At the start of the buffer it seeks back through the table; when the character differs, it switches to the one-byte buffer at +0x83.
GT_FUNCTION(0x08C76E74u, Filebuf_pbackfail, Word, (Game &game, Ptr<Object_08C76E74> self, u32 character)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32[8], local_20, 0x20u);
    const Saved saved(game, frame, {{17u, 0x44u}, {16u, 0x40u}, {31u, 0x50u}, {19u, 0x4Cu}, {18u, 0x48u}});
    constexpr u32 failure = 0xFFFFFFFFu;
    if ((self->flags & 8u) == 0u || self->f82 != 0u) return failure;
    VisibleRegisters visible(game);
    visible.set(0u, self);
    visible.set(1u, character);
    const Ptr<u8> begin = self->f4;
    const Ptr<u8> position = self->position;
    const u32 pushback_active = self->pushback_active;
    visible.set(3u, pushback_active);
    u32 previous;
    if (begin < position) {
        self->position = position - 1u;
        previous = u8_at(game, position - 1u);
    } else {
        call_slot(game, self, 0x10u, {address_of(local_20[0]), self, failure, failure, 1u, 0x18u});
        // the seek result (eight words) is copied to the bottom of the frame before it is checked
        const u32 low = local_20[0];
        local_8 = local_20[2];
        visible.set(2u, failure);
        local_C = local_20[3];
        const u32 high = local_20[1];
        local_10 = local_20[4];
        local_14 = local_20[5];
        local_0 = low;
        local_18 = local_20[6];
        local_1C = local_20[7];
        local_4 = high;
        if (low == failure && high == failure) return failure;
        previous = call_virtual(game, self, 0x24u, {self}).v0;
        if (previous == failure) return failure;
    }
    if (character == failure) return 0u;
    if (character == previous) return character;
    if (pushback_active != 0u) return failure;
    if (self->pushback_active != 0u) {
        const Ptr<u8> target = self->position;
        self->f81 = 1u;
        *target = character;
        return character;
    }
    const Ptr<u8> read_position = self->position;
    const u32 saved_limit = self->limit;
    const Ptr<u8> buffer = address_of(self->buffer);
    self->f88 = saved_limit;
    self->read_position = read_position;
    self->limit = self + 0x84u;
    self->pushback_active = 1u;
    self->f4 = buffer;
    self->position = buffer;
    self->f81 = 1u;
    *buffer = character;
    return character;
}

// Writes one character to the output buffer object and hands the written part to its sink; -1 as the character only flushes.
// Returns -1 on failure (write mode off, failure byte set or the sink gave 0), else 0 for a flush and the character otherwise.
GT_FUNCTION(0x08C779C8u, Filebuf_overflow, Word, (Game &game, Ptr<Object_08C779C8> object, u32 character)) {
    const bool flush_only = character + 1u == 0u;
    const u32 failure = 0xFFFFFFFFu;
    const u32 result = flush_only ? 0u : character;
    GT_FRAME(0x20u);
    if ((object->flags & 0x10u) == 0u) return failure;
    if (object->f81 != 0u) return failure;
    const Ptr<Object_08C779C8_area> next = object->next;
    Ptr<Object_08C779C8_area> end = object->end;
    if (next < end) {
        if (!flush_only) {
            end->f0 = character;
            end = object->end + 1u;
            object->end = end;
            const Ptr<Object_08C779C8_area> start = object->next;
            if (func_08C773A4(game, object, start, end - start) == 0u) return failure;
        } else if (func_08C773A4(game, object, next, end - next) == 0u) {
            return failure;
        }
        const Ptr<Object_08C779C8_area> area = object->area;
        const u32 has_mode = object->flags & 0x10u;
        object->f4 = area;
        object->f8 = area;
        object->fC = area;
        if (has_mode != 0u) {
            const u32 size = object->size;
            if (size >= 2u) {
                object->last = area + size - 1u;
                object->end = area;
                object->next = area;
                return result;
            }
        }
        object->last = 0u;
        object->end = 0u;
        object->next = 0u;
        return result;
    }
    const u32 size = object->size;
    if (size < 2u) {
        put8(game, frame.at(0u), character);
        if (!flush_only && func_08C773A4(game, object, frame.at(0u), 1u) == 0u) return failure;
        object->f82 = 1u;
        return result;
    }
    const Ptr<Object_08C779C8_area> area = object->area;
    object->f82 = 1u;
    object->last = area + size - 1u;
    object->f4 = area;
    object->f8 = area;
    object->fC = area;
    object->end = area;
    object->next = area;
    if (!flush_only) {
        area->f0 = character;
        object->end = object->end + 1u;
    }
    return result;
}

// 0x08C77D1C (self, out, length): read up to `length` decompressed bytes into `out`, returning how many went there. A
// pending byte is handed out first, then the pending window is committed (the read pointers reset to the buffer base,
// the saved end restored). Either 0x08C7327C writes from the stream, or - with a short window, a filter object whose
// slot 0x18 answers, flag 0x8 set and block mode clear - the pending tail is copied out and 0x08B61718 fills the rest
// over the work block at +0x24, resetting the window when it runs out of input.
GT_FUNCTION(0x08C77D1Cu, Filebuf_xsgetn, Word, (Game &game, Ptr<Object_08C5457C> self, Ptr<u8> out, s32 length)) {
    GT_FRAME(0x20u);
    u32 total = 0u;
    if (self->f8C != 0u) {
        if (length > 0) {
            const Ptr<Object_0880D054_2> position = self->f8;
            if (position == self->read_base) {
                const u32 pending = position->buffer[0u];
                length -= 1;
                total = 1u;
                *out = pending;
                ++out;
                self->f8 = position + 1u;
            }
        }
        const u32 advanced =
            (self->f8 ^ self->read_base) != 0u ? 1u : 0u;
        const Ptr<Object_0880D054_2> committed = advanced + self->buffer_offset;
        self->read_base = self->buffer_base;
        self->f8 = committed;
        self->read_end = self->buffer_end;
        self->buffer_offset = committed;
        self->f8C = 0u;
    }
    const u32 window = self->buffer_size;
    const u32 limit = window < 2u ? 1u : window - 1u;
    bool through_reader = false;
    if (signed_of(limit) < length) {
        const Ptr<Object_08C77D1C_filter> filter = self->filter;
        if (filter == 0u) {
            // The asm's assert: it never returns to this function.
            throw_bad_cast(game);
            return 0u;  // never reached
        }
        const u32 flags_before = self->flags;
        if (call_virtual(game, filter, 0x18u, {filter}).v0 != 0u)
            through_reader = (flags_before & 8u) != 0u && self->f82 == 0u;
    }
    if (!through_reader) {
        return total + Streambuf_xsgetn(game, self, out, static_cast<u32>(length));
    }
    const u32 available = self->read_end - self->f8;
    if (available != 0u) {
        u32 chunk;
        if (available == 1u) {
            *out = self->f8->buffer[0u];
            chunk = 1u;
        } else {
            gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(out), address_of(self->f8->buffer[0u]), available);
            chunk = available;
        }
        out += chunk;
        length -= signed_of(available);
        total += available;
        self->f8 = self->f8 + chunk;
    }
    for (;;) {
        const u32 got = read_retrying_on_interrupt(game, address_of(self->file_handle), out, static_cast<u32>(length));
        if (got == 0xFFFFFFFFu) {
            throw_ios_failure(game, text_08CB5D6C);
            return 0u;  // never reached
        }
        if (got != 0u) {
            length -= signed_of(got);
            total += got;
            if (length == 0) break;
            out += got;
            continue;
        }
        if (length == 0) break;
        const Ptr<Object_0880D054_2> base = self->buffer_base;
        self->is_buffered = 0u;
        self->read_end = base;
        self->read_base = base;
        self->f8 = base;
        self->write_position = 0u;
        self->write_base = 0u;
        self->write_end = 0u;
        return total;
    }
    const u32 flags = self->flags;
    const Ptr<Object_0880D054_2> base = self->buffer_base;
    self->read_base = base;
    self->f8 = base;
    self->read_end = base;
    if ((flags & 0x10u) != 0u) {
        const u32 restart_window = self->buffer_size;
        if (restart_window >= 2u) {
            self->write_end = base + restart_window - 1u;
            self->write_position = base;
            self->write_base = base;
            self->is_buffered = 1u;
            return total;
        }
    }
    self->write_position = 0u;
    self->write_base = 0u;
    self->write_end = 0u;
    self->is_buffered = 1u;
    return total;
}

GT_FUNCTION(0x08C77F9Cu, Filebuf_xsputn, Word, (Game &game, Ptr<Object_08C5457C> self, Ptr<u8> text, u32 count)) {
    GT_FRAME(0x30u);

    const u32 converting = self->flags & 0x10u;
    const Ptr<Object_08C77D1C_filter> holder = self->filter;
    if (holder == 0u) {
        throw_bad_cast(game);
        return 0u;  // never reached
    }
    const u32 yes = call_pointer(game, holder->method_table->f18, {holder}).v0;
    bool buffered = (yes == 0u) || (converting == 0u);
    if (!buffered) buffered = self->is_buffered != 0u;
    if (!buffered) {
        const Ptr<Object_0880D054_2> pending_end = self->write_position;
        const u32 room_span = self->write_end - pending_end;
        GT_LOCAL(u32, limit_slot, 0u);
        GT_LOCAL(u32, room_slot, 4u);
        limit_slot = 0x400u;
        room_slot = room_span;
        if (self->f82 == 0u) {
            const u32 reserve = self->buffer_size;
            if (reserve >= 2u) room_slot = reserve - 1u;
        }
        const s32 room = static_cast<s32>(room_slot);
        const s32 limit = (room < 0x400) ? room : 0x400;
        if (static_cast<s32>(count) < limit) {
            buffered = true;
        } else {
            const Ptr<Object_0880D054_2> pending_start = self->write_base;
            const u32 pending = pending_end - pending_start;
            const u32 written = write_two_buffers(game, address_of(self->file_handle), pending_start, pending, text, count);
            const auto accepted = [&]() -> u32 {
                return (static_cast<s32>(pending) < static_cast<s32>(written)) ? written - pending : 0u;
            };
            if (written != count + pending) {
                return accepted();
            }
            const Ptr<Object_0880D054_2> base = self->buffer_base;
            self->read_base = base;
            self->f8 = base;
            self->read_end = base;
            if ((self->flags & 0x10u) != 0u && self->buffer_size >= 2u) {
                const u32 reserve = self->buffer_size;
                self->write_end = base + reserve - 1u;
                self->write_position = base;
                self->write_base = base;
            } else {
                self->write_position = 0u;
                self->write_base = 0u;
                self->write_end = 0u;
            }
            self->f82 = 1u;
            return accepted();
        }
    }
    return Streambuf_xsputn(game, self, text, count);
}

} // namespace gt::game
