// Structured rewrites of functions from 08B945C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B945C4_r2280 {

using namespace gt::game::structured;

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
        u32 length = word(rt, data - 0xCu);
        if (0x3FFFFFFCu < count) {
            // The call throws. Should it return, only the a1 it leaves is known; a2 is left as it stands.
            begin = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F6DCu}).a1;
            passed_length = argument(ctx, 2);
            give(ctx, 1u);
        } else {
            if (begin < data) {
                passed_length = length;
                give(ctx, 1u);
                tail_call(ctx, 0x08B94540u, {self, 0u, passed_length, begin, count});
                return;
            }
            if (data + length < begin) {
                passed_length = length;
                give(ctx, 1u);
                tail_call(ctx, 0x08B94540u, {self, 0u, passed_length, begin, count});
                return;
            }
            const s32 shares = s32_at(rt, data - 4u);
            if (shares > 0) {
                passed_length = length;
                give(ctx, shares);
                tail_call(ctx, 0x08B94540u, {self, 0u, passed_length, begin, count});
                return;
            }
            const u32 offset = begin - data;
            if (offset < count) {
                if (offset == 0u) {
                    // Nothing to move; the buffer's own bytes stay.
                } else if (count == 1u) {
                    put8(rt, data, u8_at(rt, begin));
                } else {
                    call(rt, ctx, 0x08B79BACu, {data, begin, count});
                }
            } else {
                if (count == 1u) {
                    put8(rt, data, u8_at(rt, begin));
                } else {
                    call(rt, ctx, 0x08B79A88u, {data, begin, count});
                }
            }
            const u32 target = word(rt, self);
            put(rt, target - 4u, 0u);
            put(rt, target - 0xCu, count);
            put8(rt, target + count, u8_at(rt, 0x08CBF760u));
            give(ctx, self);
            return;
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
        if (0x3FFFFFFCu - length < count) {
            // The call throws. Should it return, the original goes on with the v0, v1 and a1 it leaves.
            length = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F710u, length, count}).a1;
            capacity = given(ctx);
            text = given_high(ctx);
        } else {
            capacity = word(rt, text - 8u);
        }
        const u32 total = count + length;
        if (capacity < total || s32_at(rt, text - 4u) > 0) {
            const bool outside = chars < text || text + length < chars;
            const u32 offset = chars - text;
            call(rt, ctx, 0x08B951FCu, {string, total});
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

// Replaces count bytes at position in the buffer *self with the bytes at source. Reports out-of-range cases through
// 0x08B5AEDC / 0x08B5ADDC(0x08CA09E0); tail-calls 0x08B94540(self, position, 0, source, count) when the source is outside
// the buffer or it is shared, else reallocates with 0x08B943A0(self, position, 0, count) and moves the bytes.
void func_08BAFD74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    u32 status = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 data = word(rt, self);
        u32 length = word(rt, data - 0xCu);
        if (length < position) {
            call(rt, ctx, 0x08B5AEDCu, {0x08CA09E0u, position, source, count});
        }
        if (0x3FFFFFFCu - length < count) {
            call(rt, ctx, 0x08B5ADDCu, {0x08CA09E0u, position, source, count});
        }
        if (source < data) {
            status = 1u;
            give(ctx, 1u);
        } else if (data + length < source) {
            status = 1u;
            give(ctx, 1u);
        } else {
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
    give(ctx, status);
    tail_call(ctx, 0x08B94540u, {self, position, 0u, source, count});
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

} // namespace st_08B945C4_r2280
} // namespace gt::game

GT_DECOMP(0x08B945C4u, gt::game::st_08B945C4_r2280::func_08B945C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B952A8u, gt::game::st_08B945C4_r2280::func_08B952A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BAFD74u, gt::game::st_08B945C4_r2280::func_08BAFD74, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA3E0u, gt::game::st_08B945C4_r2280::func_08BFA3E0, gt::ReturnKind::Word);
