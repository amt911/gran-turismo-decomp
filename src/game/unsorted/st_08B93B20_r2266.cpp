// Structured rewrites of functions from 08B93B20 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B93B20_r2266 {

using namespace gt::game::structured;

// Allocates a block for `length` characters (argument 0) with room for `capacity` (argument 1): grows to at least double,
// rounds large blocks up to whole pages, and stores the length at block+4. Calls 0x08B5ADDC when length exceeds the maximum.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    u32 length = argument(ctx, 0);
    u32 capacity = argument(ctx, 1);
    const u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    bool threw = false;
    if (max_length < length) {
        // The call throws. Should it return, only the a1 it leaves is known: the capacity from here on.
        capacity = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F670u, capacity, max_length}).a1;
        threw = true;
    }
    if (!threw && capacity < length && length < capacity * 2u) length = capacity * 2u;
    const u32 size = length + 0x1Du;
    u32 request = length + 0xDu;
    bool clamped = false;
    if (size >= 0x1001u && capacity < length) {
        length += 0x1000u - (size & 0xFFFu);
        request = length + 0xDu;
        if (!threw && max_length < length) {
            length = max_length;
            request = 0x40000009u;
            clamped = true;
        }
    }
    u32 block = 0u;
    give(ctx, clamped ? 0x40000000u : 0u);
    if (request != 0u) {
        // After the throwing call the argument registers are left as they stand.
        block = threw ? call(rt, ctx, 0x08B35DA0u) : call(rt, ctx, 0x08B35DA0u, {request});
    }
    put(rt, block + 4u, length);
}

// Assigns the `count` bytes at `begin` to the string at `self`. A source outside its buffer, or a buffer whose word at -4 is
// positive, is handed to 0x08B94540; otherwise the bytes are copied in place and self is returned.
void func_08B945C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 begin = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    u32 passed_length;
    {
        const u32 data = word(rt, self);
        GuestFrame frame(ctx, 0x10u);
        const u32 length = word(rt, data - 0xCu);
        if (0x3FFFFFFCu < count) {
            // The call throws. Should it return, only the a1 it leaves is known; a2 is left as it stands.
            begin = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F6DCu}).a1;
            passed_length = argument(ctx, 2);
            give(ctx, 1u);
        } else {
            const bool outside = begin < data || data + length < begin;
            if (!outside && s32_at(rt, data - 4u) <= 0) {
                const u32 offset = begin - data;
                u32 target = data;
                if (offset >= count) {
                    if (count == 1u) {
                        put8(rt, data, u8_at(rt, begin));
                    } else {
                        call(rt, ctx, guest::memcpy, {data, begin, count});
                    }
                    target = word(rt, self);
                } else if (offset != 0u) {
                    if (count == 1u) {
                        put8(rt, data, u8_at(rt, begin));
                    } else {
                        call(rt, ctx, guest::memmove, {data, begin, count});
                    }
                    target = word(rt, self);
                }
                put(rt, target - 4u, 0u);
                put(rt, target - 0xCu, count);
                put8(rt, target + count, u8_at(rt, 0x08CBF760u));
                give(ctx, self);
                return;
            }
            passed_length = length;
            give(ctx, outside ? 1u : word(rt, data - 4u));
        }
    }
    tail_call(ctx, 0x08B94540u, {self, 0u, passed_length, begin, count});
}

// Appends `count` characters at `chars` to the string (argument 0; length at text-0xC, capacity -8, shares -4), making room
// first when it is too small or shared. `chars` may point into the string itself. Returns the string.
void func_08B952A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    u32 chars = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count != 0u) {
        u32 text = word(rt, string);
        u32 length = word(rt, text - 0xCu);
        u32 capacity;
        bool threw = false;
        if (0x3FFFFFFCu - length < count) {
            // The call throws. Should it return, the original goes on with the v0, v1 and a1 it leaves.
            length = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F710u, length, count}).a1;
            capacity = given(ctx);
            text = given_high(ctx);
            threw = true;
        } else {
            capacity = word(rt, text - 8u);
        }
        const u32 total = count + length;
        if (capacity < total || s32_at(rt, text - 4u) > 0) {
            const bool outside = chars < text || text + length < chars;
            const u32 offset = chars - text;
            if (threw) {
                call(rt, ctx, 0x08B951FCu, {string});  // a1 is left as it stands
            } else {
                call(rt, ctx, 0x08B951FCu, {string, total});
            }
            text = word(rt, string);
            if (!outside) chars = text + offset;
        }
        const u32 end = text + word(rt, text - 0xCu);
        if (count == 1u) {
            put8(rt, end, u8_at(rt, chars));
        } else {
            call(rt, ctx, 0x08B79A88u, {end, chars, count});
        }
        text = word(rt, string);
        put(rt, text - 4u, 0u);
        put(rt, text - 0xCu, total);
        put8(rt, text + total, u8_at(rt, 0x08CBF760u));
    }
    give(ctx, string);
}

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
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        put(rt, frame.at(8u), size);
        u32 new_bytes = 0xFFFFFFFCu;
        u32 buffer = 0u;
        if (0x3FFFFFFFu - size < count) {
            // The call throws. Should it return, the sizes are unknown: taken as overflowed, a0 left as it stands.
            call(rt, ctx, 0x08B5ADDCu, {0x08CA0570u, position, size, begin, count});
            buffer = call(rt, ctx, 0x08B35DA0u);
            begin = word(rt, vector);
        } else {
            const u32 grow = size < count ? word(rt, frame.at(0x10u)) : word(rt, frame.at(8u));
            const u32 capacity = size + grow;
            const bool overflow = capacity < size;
            if (!overflow) new_bytes = capacity * 4u;
            if (overflow || capacity != 0u) {
                buffer = call(rt, ctx, 0x08B35DA0u, {new_bytes});
                begin = word(rt, vector);
            }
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
    u32 passed_source = source;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 data = word(rt, self);
        u32 length = word(rt, data - 0xCu);
        bool threw = false;
        if (length < position) {
            call(rt, ctx, 0x08B5AEDCu, {0x08CA09E0u, position, source, count});
            length = given_high(ctx);
            threw = true;
        }
        const bool too_long = 0x3FFFFFFCu - length < count;
        status = source < data ? 1u : 0u;
        if (too_long) {
            give_pair(ctx, status, length);
            call(rt, ctx, 0x08B5ADDCu, {0x08CA09E0u, position, source, count});
            status = given(ctx);
            length = given_high(ctx);
            threw = true;
        }
        if (threw) {
            // Should a throwing call return, the source register is lost: a3 is left as it stands.
            passed_source = argument(ctx, 3);
            if (status == 0u) status = 1u;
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
    tail_call(ctx, 0x08B94540u, {self, position, 0u, passed_source, count});
}

} // namespace st_08B93B20_r2266
} // namespace gt::game

GT_DECOMP(0x08B93B20u, gt::game::st_08B93B20_r2266::func_08B93B20, gt::ReturnKind::Word);
GT_DECOMP(0x08B945C4u, gt::game::st_08B93B20_r2266::func_08B945C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B952A8u, gt::game::st_08B93B20_r2266::func_08B952A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BA5470u, gt::game::st_08B93B20_r2266::func_08BA5470, gt::ReturnKind::Word);
GT_DECOMP(0x08BAFD74u, gt::game::st_08B93B20_r2266::func_08BAFD74, gt::ReturnKind::Word);
