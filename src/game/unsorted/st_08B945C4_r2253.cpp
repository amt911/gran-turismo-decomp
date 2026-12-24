// Structured rewrites of functions from 08B945C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B945C4_r2253 {

using namespace gt::game::structured;

// Assigns the `count` bytes at `begin` to the string at `self`. A source outside its buffer, or a buffer whose word at -4 is
// positive, is handed to 0x08B94540; otherwise the bytes are copied in place and self is returned.
void func_08B945C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 begin = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    u32 data = word(rt, self);
    GuestFrame frame(ctx, 0x10u);
    u32 length = word(rt, data - 0xCu);
    if (0x3FFFFFFCu < count) {
        // The call throws. Should it return, the original goes on with the a0, a1 and v1 it leaves.
        const u32 left_a1 = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F6DCu}).a1;
        data = argument(ctx, 0);
        begin = left_a1;
        length = given_high(ctx);
    }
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
    give(ctx, outside ? 1u : word(rt, data - 4u));
    // The failed test left v0 = 1; the tail target receives it, and a1 = 0 with a2 = length read from `data`.
    tail_call(ctx, 0x08B94540u, {self, 0u, length, begin, count});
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
        u32 added = count;
        u32 capacity;
        u32 target = string;
        if (0x3FFFFFFCu - length < count) {
            // The call throws. Should it return, the original goes on with whatever it left in v0, v1, a0, a1 and a2.
            const u32 left_a1 = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F710u, length, count}).a1;
            capacity = given(ctx);
            text = given_high(ctx);
            target = argument(ctx, 0);
            length = left_a1;
            added = argument(ctx, 2);
        } else {
            capacity = word(rt, text - 8u);
        }
        const u32 total = added + length;
        if (capacity < total || s32_at(rt, text - 4u) > 0) {
            if (chars < text || text + length < chars) {
                call(rt, ctx, 0x08B951FCu, {target, total});
                text = word(rt, string);
            } else {
                const u32 offset = chars - text;
                call(rt, ctx, 0x08B951FCu, {target, total});
                text = word(rt, string);
                chars = text + offset;
            }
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

// Merges the sorted 8-byte elements [first, middle) and [middle, last) (lengths len1, len2) using buffer: a half that fits is
// parked and merged (0x08BF9DBC / 0x08BF9C34), else both are cut, the middle rotated, the left side merged by recursion
// and the right side by going round again.
void func_08BFA3E0(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    u32 middle = argument(ctx, 1);
    u32 last = argument(ctx, 2);
    s32 len1 = signed_of(argument(ctx, 3));
    s32 len2 = signed_of(argument(ctx, 4));
    const u32 buffer = argument(ctx, 5);
    const u32 size = argument(ctx, 6);
    u32 extra = argument(ctx, 7);
    for (;;) {
        GuestFrame frame(ctx, 0x40u);
        put(rt, frame.at(4u), last);
        if (len2 < len1) {
            if (signed_of(size) >= len2) {
                u32 parked_end = buffer;
                const s32 count = signed_of(last - middle) >> 3;
                for (s32 i = 0; i < count; ++i, parked_end += 8u) {
                    const u32 low = word(rt, middle + i * 8u), high = word(rt, middle + i * 8u + 4u);
                    put(rt, parked_end, low);
                    put(rt, parked_end + 4u, high);
                }
                tail_call(ctx, 0x08BF9C34u, {first, middle, buffer, parked_end, word(rt, frame.at(4u)), buffer, size, extra});
                return;
            }
        } else if (signed_of(size) >= len1) {
            u32 parked_end = buffer;
            const s32 count = signed_of(middle - first) >> 3;
            for (s32 i = 0; i < count; ++i, parked_end += 8u) {
                const u32 low = word(rt, first + i * 8u), high = word(rt, first + i * 8u + 4u);
                put(rt, parked_end, low);
                put(rt, parked_end + 4u, high);
            }
            tail_call(ctx, 0x08BF9DBCu, {buffer, parked_end, middle, word(rt, frame.at(4u)), first, buffer, size, extra});
            return;
        }
        u32 first_cut;
        s32 left1, left2;
        if (len2 < len1) {
            left1 = len1 / 2;
            first_cut = first + left1 * 8u;
            const u32 found = call(rt, ctx, 0x08BFA370u, {middle, word(rt, frame.at(4u)), first_cut});
            put(rt, frame.at(0u), found);
            left2 = signed_of(found - middle) >> 3;
        } else {
            left2 = len2 / 2;
            const u32 cut = middle + left2 * 8u;
            put(rt, frame.at(0u), cut);
            first_cut = call(rt, ctx, 0x08BFA300u, {first, middle, cut});
            left1 = signed_of(first_cut - first) >> 3;
        }
        const u32 new_middle =
            call(rt, ctx, 0x08BFA134u,
                 {first_cut, middle, word(rt, frame.at(0u)), static_cast<u32>(len1 - left1), static_cast<u32>(left2), buffer, size});
        const u32 moved = call(rt, ctx, 0x08BFA3E0u,
                               {first, first_cut, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), buffer, size, new_middle});
        // The right side: the original jumps back to its own entry.
        first = moved;
        middle = word(rt, frame.at(0u));
        last = word(rt, frame.at(4u));
        len1 -= left1;
        len2 -= left2;
        extra = moved;
    }
}

// reserve(vector {begin, end, capacity end}, wanted) for 16-byte elements: moves them to new storage when the capacity
// is below `wanted`; more than 0x0FFFFFFF elements raises the length error 0x08B5ADDC. Returns 0 when nothing changed,
// else the new end pointer.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < wanted) {
        call_full(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu});
        wanted = argument(ctx, 1);  // the original goes on with a1 as the callee left it
    }
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    if (!(capacity < wanted)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 storage = 0u;
    u32 bytes = 0u;
    if (wanted != 0u) {
        bytes = wanted * 16u;
        storage = call(rt, ctx, 0x08B35DA0u, {bytes});
    }
    call(rt, ctx, 0x08C4F268u, {begin, end, storage, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C4F218u, {old_begin, old_end, frame.at(1u)});
    const u32 old_storage = word(rt, vector);
    if (old_storage != 0u) {
        give(ctx, size * 16u);
        call(rt, ctx, 0x08B35254u, {old_storage});
    }
    const u32 new_end = storage + size * 16u;
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, new_end);
}

} // namespace st_08B945C4_r2253
} // namespace gt::game

GT_DECOMP(0x08B945C4u, gt::game::st_08B945C4_r2253::func_08B945C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B952A8u, gt::game::st_08B945C4_r2253::func_08B952A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BA5470u, gt::game::st_08B945C4_r2253::func_08BA5470, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA3E0u, gt::game::st_08B945C4_r2253::func_08BFA3E0, gt::ReturnKind::Word);
GT_DECOMP(0x08C4F32Cu, gt::game::st_08B945C4_r2253::func_08C4F32C, gt::ReturnKind::Word);
