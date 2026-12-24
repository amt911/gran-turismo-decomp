// Structured rewrites of functions from 08B8BF44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8BF44 {

using namespace gt::game::structured;

namespace {

// The original keeps a value in s0 across the calls of these functions; the callees read the caller's s-registers.
static u32 &kept_register_r2243(AllegrexContext &ctx) { return ctx.gpr[16]; }

} // namespace

// Introsort loop over 24-byte elements {word, word, vector at +8} compared by their vectors (0x08B8A72C):
// [first, last) with depth limit (a2). Fewer than 17 elements returns 1; at depth 0 falls back to heap sort 0x08B8BC08;
// otherwise copies the median of first/middle/last to a frame element, partitions with 0x08B8B4A4, frees the copy, recurses
// on the upper part and loops on the lower one.
void func_08B8BF44(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    u32 last = argument(ctx, 1);
    const u32 limit = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const auto count_between = [](u32 high, u32 low) {
        return static_cast<u32>(signed_of(high - low) >> 3) * 0xAAAAAAABu;
    };
    u32 count = count_between(last, first);
    put(rt, frame.at(0x24u), limit);  // the original keeps the limit in this slot for the loop
    put(rt, frame.at(0x20u), first);
    if (signed_of(count) < 17) {
        give(ctx, 1u);  // the failed `count < 17` test
        return;
    }
    u32 &kept = kept_register_r2243(ctx);
    if (limit == 0u) {
        give(ctx, last);  // the delay slot of the jump to the heap sort passes last in a1 and leaves it in v0
        call(rt, ctx, 0x08B8BC08u, {first, last, last, kept});
        return;
    }
    const Saved saved(rt, ctx, frame, {{16u, 0x30u}});
    put(rt, frame.at(0x28u), first + 8u);  // first element's vector, kept in this slot
    const auto less = [&](u32 left, u32 right) {
        return call(rt, ctx, 0x08B8A72Cu, {word(rt, left + 8u), word(rt, left + 0xCu), word(rt, right + 8u), word(rt, right + 0xCu)}) != 0u;
    };
    u32 depth = limit;
    u32 iterations = 0u;
    for (;;) {
        const u32 half = static_cast<u32>(signed_of(count + (count >> 31)) >> 1);
        const u32 middle = first + half * 24u;
        const u32 tail = last - 0x18u;
        --depth;
        u32 pivot;
        if (less(first, middle)) {
            if (less(middle, tail)) pivot = middle;
            else if (less(first, tail)) pivot = tail;
            else pivot = first;
        } else {
            if (less(first, tail)) pivot = first;
            else if (less(middle, tail)) pivot = tail;
            else pivot = middle;
        }
        const u32 pivot_copy = frame.at(8u);
        put(rt, pivot_copy + 4u, word(rt, pivot + 4u));
        put(rt, pivot_copy, word(rt, pivot));
        const u32 bytes = (word(rt, pivot + 0xCu) - word(rt, pivot + 8u)) & ~1u;
        put(rt, frame.at(0x14u), 0u);
        put(rt, frame.at(0x10u), 0u);
        put(rt, frame.at(0x18u), 0u);
        const u32 block = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        const u32 capacity = block + bytes;
        put(rt, frame.at(0x10u), block);
        put(rt, frame.at(0x14u), block);
        put(rt, frame.at(0x18u), capacity);
        const u32 end = call(rt, ctx, 0x08B8A654u, {word(rt, pivot + 8u), word(rt, pivot + 0xCu), block, frame.at(1u)});
        put(rt, frame.at(0x14u), end);
        const u32 split = call(rt, ctx, 0x08B8B4A4u, {first, last, pivot_copy, capacity});
        call(rt, ctx, 0x08B8A644u, {word(rt, frame.at(0x10u)), word(rt, frame.at(0x14u)), frame.at(0u)});
        const u32 begin = word(rt, frame.at(0x10u));
        if (begin != 0u) {
            const u32 size = static_cast<u32>(signed_of(word(rt, frame.at(0x18u)) - begin) >> 1) * 2u;
            call(rt, ctx, 0x08A5BC54u, {begin, size, 4u});
        }
        kept = split;
        call(rt, ctx, 0x08B8BF44u, {split, last, depth, split});
        count = count_between(split, first);
        last = split;
        if (signed_of(count) < 17) {
            give(ctx, count);
            break;
        }
        ++iterations;
        if (word(rt, frame.at(0x24u)) == iterations) {
            call(rt, ctx, 0x08B8BC08u, {first, last, last, split});
            break;
        }
    }
    kept = word(rt, frame.at(0x30u));
}

// Allocates a block for `length` characters (argument 0) with room for `old_capacity` (argument 1): grows to at least double,
// rounds large blocks up to whole pages, and stores the capacity at block+4. Throws via 0x08B5ADDC when length exceeds the maximum.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    u32 length = argument(ctx, 0);
    const u32 old_capacity = argument(ctx, 1);
    constexpr u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (max_length < length) {
        constexpr u32 message = 0x08C9F670u;
        // The callee throws. If it returned, the original goes on with a1 and a0 as they were left: a1 untouched (the
        // original capacity), a0 the message, and length stays the original request.
        call_full(rt, ctx, 0x08B5ADDCu, {message, old_capacity, max_length, length});
    }
    if (old_capacity < length && length < old_capacity * 2u) length = old_capacity * 2u;
    u32 size = length + 0x1Du;
    u32 request = length + 0xDu;
    if (size >= 0x1001u && old_capacity < length) {
        length += 0x1000u - (size & 0xFFFu);
        size = length + 0x1Du;
        request = length + 0xDu;
        if (max_length < length) {
            length = max_length;
            request = 0x40000009u;
        }
    }
    if (request == 0u) {
        give(ctx, 0u);
    } else {
        const u32 block = call(rt, ctx, 0x08B35DA0u, {request, old_capacity, max_length, length});
        put(rt, block + 4u, length);
    }
}

// Assigns the `count` bytes at `begin` to the string at `self`. A source outside its buffer, or a buffer whose word at -4 is
// positive, is handed to 0x08B94540; otherwise the bytes are copied in place and self is returned.
void func_08B945C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 begin = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    u32 data = word(rt, self);
    {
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
        return;
    }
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

} // namespace st_08B8BF44
} // namespace gt::game

GT_DECOMP(0x08B8BF44u, gt::game::st_08B8BF44::func_08B8BF44, gt::ReturnKind::Word);
GT_DECOMP(0x08B93B20u, gt::game::st_08B8BF44::func_08B93B20, gt::ReturnKind::Word);
GT_DECOMP(0x08B945C4u, gt::game::st_08B8BF44::func_08B945C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B952A8u, gt::game::st_08B8BF44::func_08B952A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BA5470u, gt::game::st_08B8BF44::func_08BA5470, gt::ReturnKind::Word);
