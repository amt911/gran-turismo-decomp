// Structured rewrites of functions from 08B8543C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8543C {

using namespace gt::game::structured;

// Allocates a string block for `wanted` characters over an `old` capacity: doubles old when wanted exceeds it, rounds
// page-size blocks to a page, calls 0x08A5BC20(size + 0xD, 4) and stores the capacity at +4; answers the block.
void func_08B8543C(Runtime &rt, AllegrexContext &ctx) {
    u32 wanted = argument(ctx, 0);
    u32 old = argument(ctx, 1);
    u32 limit = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    u32 capacity = wanted;
    if (wanted > limit) {
        const u32 reported = call_full(rt, ctx, 0x08B5ADDCu, {0x08C97B8Cu, old, limit}).a1;  // length error
        wanted = argument(ctx, 0);  // the original goes on with the registers as the callee leaves them
        old = reported;
        limit = argument(ctx, 2);
    }
    u32 padded = capacity + 0x1Du;
    if (old < wanted) {
        const u32 doubled = old << 1;
        if (wanted < doubled) capacity = doubled;
        padded = capacity + 0x1Du;
    }
    u32 size = capacity + 0xDu;
    if (padded >= 0x1001u && old < capacity) {
        capacity += 0x1000u - (padded & 0xFFFu);
        size = capacity + 0xDu;
        if (limit < capacity) {
            capacity = limit;
            size = 0x40000009u;
        }
    }
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u, limit});
    put(rt, block + 4u, capacity);
}

// basic_string::resize(self, size, fill): tail-calls 0x08B86598(self, size - length, fill) to grow,
// 0x08B8634C(self, size, length - size, 0) to cut, and does nothing (v0 = 0) when the length already is size.
void func_08B86674(Runtime &rt, AllegrexContext &ctx) {
    u32 self = argument(ctx, 0);
    u32 size = argument(ctx, 1);
    u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    u32 length;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved(rt, ctx, frame, {{31u, 0x0u}});
        length = word(rt, word(rt, self) - 0xCu);
        if (size > 0x3FFFFFFCu) {
            const u32 reported = call_full(rt, ctx, 0x08B5ADDCu, {0x08C97C18u, size, length, argument(ctx, 3), fill}).a1;  // length error
            self = argument(ctx, 0);  // the original goes on with the registers as the callee leaves them
            size = reported;
            length = argument(ctx, 2);
            fill = argument(ctx, 4);
        }
    }
    give(ctx, 0u);  // the `size < length` test
    if (length < size) {
        tail_call(ctx, 0x08B86598u, {self, size - length, fill});
    } else if (size < length) {
        tail_call(ctx, 0x08B8634Cu, {self, size, length - size, 0u});
    }
}

// Replaces count bytes at position in the buffer *self with the bytes at source. Reports out-of-range cases through
// 0x08B5AEDC / 0x08B5ADDC(0x08CA09E0); tail-calls 0x08B94540(self, position, 0, source, count) when the source is outside
// the buffer or it is shared, else reallocates with 0x08B943A0(self, position, 0, count) and moves the bytes.
void func_08BAFD74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    u32 status;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 data = word(rt, self);
        u32 length = word(rt, data - 0xCu);
        if (length < position) {
            call(rt, ctx, 0x08B5AEDCu, {0x08CA09E0u, position, source, count});
            length = given_high(ctx);
        }
        const bool too_long = 0x3FFFFFFCu - length < count;
        status = source < data ? 1u : 0u;
        if (too_long) {
            give_pair(ctx, status, length);
            call(rt, ctx, 0x08B5ADDCu, {0x08CA09E0u, position, source, count});
            status = given(ctx);
            length = given_high(ctx);
        }
        if (status == 0u) {
            status = data + length < source ? 1u : 0u;
            if (status == 0u) {
                status = word(rt, data - 4u);
                if (signed_of(status) <= 0) {
                    const u32 distance = source - data;
                    call(rt, ctx, 0x08B943A0u, {self, position, 0u, count, source});
                    const u32 new_data = word(rt, self);
                    const u32 new_source = new_data + distance;
                    const u32 end = new_source + count;
                    const u32 destination = new_data + position;
                    if (destination >= end) {
                        if (count == 1u) put8(rt, destination, u8_at(rt, new_source));
                        else call(rt, ctx, 0x08B79A88u, {destination, new_source, count});
                    } else if (new_source >= destination) {
                        if (count == 1u) put8(rt, destination, u8_at(rt, end));
                        else call(rt, ctx, 0x08B79A88u, {destination, end, count});
                    } else {
                        const u32 offset = destination - new_source;
                        if (offset == 1u) put8(rt, destination, u8_at(rt, new_source));
                        else call(rt, ctx, 0x08B79A88u, {destination, new_source, offset});
                        const u32 rest = count - offset;
                        if (rest == 1u) put8(rt, destination + offset, u8_at(rt, destination + count));
                        else call(rt, ctx, 0x08B79A88u, {destination + offset, destination + count, rest});
                    }
                    give(ctx, self);
                    return;
                }
            }
        }
    }
    give(ctx, status);
    tail_call(ctx, 0x08B94540u, {self, position, 0u, source, count});
}

// Reserves room for a1 words in the vector a0 {begin, end, capacity end}: more than 0x3FFFFFFF reports through 0x08B5ADDC;
// when the capacity is smaller it moves the elements to a new block, destroys and frees the old one and stores the new pointers.
void func_08C219C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x3FFFFFFFu < count) {
        // Should the report return, the count is what it left in a1.
        count = call_full(rt, ctx, 0x08B5ADDCu, {0x08CB02C0u}).a1;
    }
    const u32 limit = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(limit - begin) >> 2);
    give(ctx, capacity < count ? 1u : 0u);
    if (!(capacity < count)) return;
    const u32 end = word(rt, vector + 4u);
    const u32 bytes = count * 4u;
    const u32 size_words = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 fresh = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    call(rt, ctx, 0x08B856F4u, {begin, end, fresh, frame.at(0x0u)});
    call(rt, ctx, 0x08B856B0u, {word(rt, vector), word(rt, vector + 4u), frame.at(0x1u)});
    const u32 old = word(rt, vector);
    const u32 old_words = static_cast<u32>(signed_of(word(rt, vector + 8u) - old) >> 2);
    if (old != 0u) call(rt, ctx, 0x08A5BC54u, {old, old_words * 4u, 4u});
    const u32 new_end = fresh + size_words * 4u;
    put(rt, vector + 8u, fresh + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, fresh);
    give(ctx, new_end);
}

// vector<char>::insert(vector, position, pointer to the byte): vector is {begin, end, capacity end}. With room the tail
// moves up by one in place; without it the buffer is doubled, copied around the new byte and the old one freed.
void func_08C24AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        u32 old_end = 0u;
        if (end != 0u) {
            put8(rt, end, u8_at(rt, end - 1u));
            end = word(rt, vector + 4u);
            old_end = end;
        }
        put(rt, vector + 4u, end + 1u);
        const u32 count = old_end - 1u - position;
        const u32 byte = u8_at(rt, source);
        call(rt, ctx, guest::memmove, {old_end - count, position, count});
        put8(rt, position, byte);
        return;
    }
    u32 size = end - word(rt, vector);
    if (size == 0xFFFFFFFFu) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB09FCu});
        size = argument(ctx, 0);  // the original goes on with whatever the callee left in that register
    }
    u32 bytes = 1u;
    if (size != 0u) {
        bytes = size << 1;
        if (bytes < size) bytes = 0xFFFFFFFFu;
    }
    const u32 buffer = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 gap = call(rt, ctx, 0x08C24A38u, {word(rt, vector), position, buffer, frame.at(2u)});
    if (gap != 0u) put8(rt, gap, u8_at(rt, source));
    const u32 new_end = call(rt, ctx, 0x08C24A38u, {position, word(rt, vector + 4u), gap + 1u, frame.at(1u)});
    call(rt, ctx, 0x08C24A18u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(rt, vector);
    const u32 old_capacity_end = word(rt, vector + 8u);
    if (old_buffer != 0u) call(rt, ctx, 0x08A5BC54u, {old_buffer, old_capacity_end - old_buffer, 4u});
    give(ctx, buffer + bytes);
    put(rt, vector + 8u, buffer + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, buffer);
}

// (a0 = this, a1 = a signed byte): the object at +0x7C holds a 256-byte table at +0x1D and a flag at +0x1C (0 empty, 1 built,
// 2 mismatch). An empty table is filled 0..255, built by the virtual at +0x1C, compared with guest::memcmp, then the virtual
// at +0x18 is called with the byte; a built one reads the table entry. Without an object it calls 0x08B5A9FC.
void func_08C5477C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x110u);
    const u32 object = word(rt, self + 0x7Cu);
    if (object == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {self, byte});
        call(rt, ctx, 0x08C54880u);  // the original runs on into the next function
        return;
    }
    if (s8_at(rt, object + 0x1Cu) != 0) {
        give(ctx, static_cast<u32>(static_cast<s32>(s8_at(rt, object + 0x1Du + (byte & 0xFFu)))));
        return;
    }
    for (u32 i = 0u; i != 0x100u; ++i) put8(rt, frame.at(0u) + i, i);
    const u32 table = object + 0x1Du;
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, frame.at(0u), frame.at(0x100u), table});
    put8(rt, object + 0x1Cu, 1u);
    const u32 mismatch = call(rt, ctx, guest::memcmp, {frame.at(0u), table, 0x100u});
    if (mismatch != 0u) put8(rt, object + 0x1Cu, 2u);
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, byte});
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s8>(given(ctx)))));
}

} // namespace st_08B8543C
} // namespace gt::game

GT_DECOMP(0x08B8543Cu, gt::game::st_08B8543C::func_08B8543C, gt::ReturnKind::Word);
GT_DECOMP(0x08B86674u, gt::game::st_08B8543C::func_08B86674, gt::ReturnKind::Word);
GT_DECOMP(0x08BAFD74u, gt::game::st_08B8543C::func_08BAFD74, gt::ReturnKind::Word);
GT_DECOMP(0x08C219C4u, gt::game::st_08B8543C::func_08C219C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C24AECu, gt::game::st_08B8543C::func_08C24AEC, gt::ReturnKind::Word);
GT_DECOMP(0x08C5477Cu, gt::game::st_08B8543C::func_08C5477C, gt::ReturnKind::Word);
