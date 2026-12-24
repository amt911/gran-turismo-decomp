// Structured rewrites of functions from 08B7564C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7564C_r2231 {

using namespace gt::game::structured;

// Runs rounds of 0x08B7394C / 0x08B75204 on the target (a1) until the round's mode or the optional callback ends it.
// a0 = source. Returns 2 on failure or a callback answer other than 7 or 8; otherwise 0x08B77B04(target).
void func_08B7564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x9F0u);
    u32 mode;
    for (;;) {
        const u32 failed = call(rt, ctx, 0x08B7394Cu, {target, frame.at(0u)});
        mode = word(rt, target + 0x4D0u) != word(rt, source + 0x10u) ? 0u : 4u;
        if (failed != 0u) {
            give(ctx, 2u);
            return;
        }
        const u32 callback = word(rt, frame.at(0x9B0u));
        if (callback != 0u) {
            const u32 answer = call_pointer(rt, ctx, callback,
                                            {1u, mode | 2u, word(rt, source), word(rt, source + 4u), source, target});
            if (answer != 7u && answer != 8u) {
                give(ctx, 2u);
                return;
            }
        }
        if (mode != 0u) break;
        call(rt, ctx, 0x08B75204u, {target, frame.at(0u)});
    }
    call(rt, ctx, 0x08B77B04u, {target});
}

// Walks the list at reent+0x148 (reent from 0x08B79E68): each block has a count at +4, handlers at +8+4i, their argument
// words at +0x88+4i and a bitmask at +0x108. Handlers run from last to first, with (status, word) when their bit is set,
// else with no argument of their own. Then 0x08B77654(status), and on into 0x08B77E28 should that return.
void func_08B77D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 status = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 reent = call(rt, ctx, 0x08B79E68u);
    for (u32 block = word(rt, reent + 0x148u); block != 0u; block = word(rt, block)) {
        const s32 count = signed_of(word(rt, block + 4u));
        const s32 last = count - 1;
        if (last < 0) continue;
        const u32 arguments = block + 0x88u;
        u32 slot = block + 8u + static_cast<u32>(last) * 4u;
        u32 argument_slot = arguments + static_cast<u32>(last) * 4u;
        s32 bit = signed_of(1u << (static_cast<u32>(last) & 31u));
        for (s32 done = 0; done != count; ++done) {
            const u32 handler = word(rt, slot);
            if ((word(rt, arguments + 0x80u) & static_cast<u32>(bit)) != 0u) {
                call_pointer(rt, ctx, handler, {status, word(rt, argument_slot)});
            } else {
                call_pointer(rt, ctx, handler);
            }
            bit >>= 1;
            slot -= 4u;
            argument_slot -= 4u;
        }
    }
    call(rt, ctx, 0x08B77654u, {status});
    call(rt, ctx, 0x08B77E28u);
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

} // namespace st_08B7564C_r2231
} // namespace gt::game

GT_DECOMP(0x08B7564Cu, gt::game::st_08B7564C_r2231::func_08B7564C, gt::ReturnKind::Word);
GT_DECOMP(0x08B77D5Cu, gt::game::st_08B7564C_r2231::func_08B77D5C, gt::ReturnKind::Void);
GT_DECOMP(0x08B945C4u, gt::game::st_08B7564C_r2231::func_08B945C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B952A8u, gt::game::st_08B7564C_r2231::func_08B952A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BA5470u, gt::game::st_08B7564C_r2231::func_08BA5470, gt::ReturnKind::Word);
GT_DECOMP(0x08BAFD74u, gt::game::st_08B7564C_r2231::func_08BAFD74, gt::ReturnKind::Word);
