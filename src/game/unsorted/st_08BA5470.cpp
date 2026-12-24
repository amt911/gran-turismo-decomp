// Structured rewrites of functions from 08BA5470 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA5470 {

using namespace gt::game::structured;

// vector<4-byte item>::insert(position, count, *value); the vector is {begin, end, capacity end}. With room the tail moves up
// and the gap is filled; otherwise max(size, count) more items are allocated and the parts copied around the gap.
void func_08BA5470(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x10u), count);
    if (count == 0u) return;
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 end = word(rt, vector + 4u);
    if (static_cast<u32>(signed_of(capacity_end - end) >> 2) < count) {
        u32 begin = word(rt, vector);
        u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        put(rt, frame.at(8u), size);
        u32 fill = count;
        if (0x3FFFFFFFu - size < count) {
            call(rt, ctx, 0x08B5ADDCu, {0x08CA0570u, position, size, begin, count});
            size = argument(ctx, 2);
            begin = argument(ctx, 3);
            fill = argument(ctx, 4);
        }
        const u32 grow = size < fill ? word(rt, frame.at(0x10u)) : word(rt, frame.at(8u));
        const u32 capacity = size + grow;
        const bool overflow = capacity < size;
        const u32 new_bytes = overflow ? 0xFFFFFFFCu : capacity * 4u;
        u32 buffer = 0u;
        if (overflow || capacity != 0u) {
            buffer = call(rt, ctx, 0x08B35DA0u, {new_bytes});
            begin = word(rt, vector);
        }
        const u32 gap = call(rt, ctx, 0x08B9A594u, {begin, position, buffer, frame.at(3u)});
        call(rt, ctx, 0x08BA5290u, {gap, word(rt, frame.at(0x10u)), value, frame.at(2u)});
        const u32 old_end = word(rt, vector + 4u);
        const u32 new_end = call(rt, ctx, 0x08B9A594u, {position, old_end, word(rt, frame.at(0x10u)) * 4u + gap, frame.at(1u)});
        const u32 old_begin = word(rt, vector);
        call(rt, ctx, 0x08B9A574u, {old_begin, word(rt, vector + 4u), frame.at(0u)});
        const u32 old_buffer = word(rt, vector);
        const u32 new_capacity_end = buffer + new_bytes;
        if (old_buffer != 0u) {
            give(ctx, new_capacity_end);
            call(rt, ctx, guest::free, {old_buffer});
        }
        put(rt, vector + 8u, new_capacity_end);
        put(rt, vector + 4u, new_end);
        put(rt, vector, buffer);
        give(ctx, new_capacity_end);
        return;
    }
    const u32 value_word = word(rt, value);
    const u32 after = end - position;
    const u32 tail = static_cast<u32>(signed_of(after) >> 2);
    put(rt, frame.at(8u), value_word);
    give(ctx, after);
    if (count < tail) {
        call(rt, ctx, 0x08BA5264u, {end - count * 4u, end, end, frame.at(6u)});
        const u32 bytes = word(rt, frame.at(0x10u)) * 4u;
        const u32 old_end = word(rt, vector + 4u);
        const u32 moved = (end - bytes - position) & ~3u;
        put(rt, vector + 4u, old_end + bytes);
        give(ctx, bytes);
        call(rt, ctx, guest::memmove, {end - moved, position, moved});
        call(rt, ctx, 0x08BA5240u, {position, position + word(rt, frame.at(0x10u)) * 4u, frame.at(8u)});
    } else {
        call(rt, ctx, 0x08BA52E8u, {end, count - tail, frame.at(8u), frame.at(5u)});
        const u32 extra = (word(rt, frame.at(0x10u)) - tail) * 4u;
        const u32 gap_end = word(rt, vector + 4u) + extra;
        put(rt, vector + 4u, gap_end);
        give(ctx, extra);
        call(rt, ctx, 0x08BA52B8u, {position, end, gap_end, frame.at(4u)});
        put(rt, vector + 4u, word(rt, vector + 4u) + tail * 4u);
        give(ctx, tail * 4u);
        call(rt, ctx, 0x08BA5240u, {position, end, frame.at(8u)});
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
                        call(rt, ctx, 0x08B79A88u, {destination, new_source, count});
                    } else if (new_source >= destination) {
                        call(rt, ctx, 0x08B79A88u, {destination, end, count});
                    } else {
                        const u32 offset = destination - new_source;
                        call(rt, ctx, 0x08B79A88u, {destination, new_source, offset});
                        call(rt, ctx, 0x08B79A88u, {destination + offset, destination + count, count - offset});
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

} // namespace st_08BA5470
} // namespace gt::game

GT_DECOMP(0x08BA5470u, gt::game::st_08BA5470::func_08BA5470, gt::ReturnKind::Word);
GT_DECOMP(0x08BAFD74u, gt::game::st_08BA5470::func_08BAFD74, gt::ReturnKind::Word);
GT_DECOMP(0x08C24AECu, gt::game::st_08BA5470::func_08C24AEC, gt::ReturnKind::Word);
