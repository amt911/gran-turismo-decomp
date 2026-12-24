// Structured rewrites of functions from 08B945C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B945C4 {

using namespace gt::game::structured;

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
    }
    tail_call(ctx, 0x08B94540u, {self, 0u, word(rt, data - 0xCu), begin, count});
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
            call(rt, ctx, guest::memcpy, {end, chars, count});
        }
        text = word(rt, string);
        put(rt, text - 4u, 0u);
        put(rt, text - 0xCu, total);
        put8(rt, text + total, u8_at(rt, 0x08CBF760u));
    }
    give(ctx, string);
}

// Allocates a 0x400-byte object (0x08B62344) with vtable 0x08CBFF58 and copies the 0x3FC bytes at `source` (a2) to
// its +4; stores it at *slot (a1) and, when an old object was there, tail-calls its vtable +4 with it.
void func_08B9C078(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 old = 0u;
    u32 method = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x400u});
        put(rt, block, 0x08CBFF58u);
        const u32 copy = block + 4u;
        for (u32 offset = 0u; offset < 0x3F0u; offset += 16u) {
            // Four words are read before any is written: the two ranges may overlap.
            const u32 first = word(rt, source + offset);
            const u32 second = word(rt, source + offset + 4u);
            const u32 third = word(rt, source + offset + 8u);
            const u32 fourth = word(rt, source + offset + 0xCu);
            put(rt, copy + offset, first);
            put(rt, copy + offset + 4u, second);
            put(rt, copy + offset + 8u, third);
            put(rt, copy + offset + 0xCu, fourth);
        }
        const u32 middle = word(rt, source + 0x3F4u);
        const u32 last = word(rt, source + 0x3F8u);
        const u32 head = word(rt, source + 0x3F0u);
        put(rt, copy + 0x3F4u, middle);
        put(rt, copy + 0x3F8u, last);
        put(rt, copy + 0x3F0u, head);
        old = word(rt, slot);
        put(rt, slot, block);
        if (old == 0u) {
            give(ctx, last);
            return;
        }
        const u32 table = word(rt, old);
        give(ctx, table);
        method = word(rt, table + 4u);
    }
    tail_call(ctx, method, {old});
}

// Loop test of a byte fill of [a0, a1): while not at the end, loads the word at a2 into v0 and goes on at 0x08BB88F4,
// which stores it; when at the end v0 is left alone.
void func_08BB88FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    if (begin != end) {
        give(ctx, word(rt, source));
        tail_call(ctx, 0x08BB88F4u, {begin, end, source});
    }
}

} // namespace st_08B945C4
} // namespace gt::game

GT_DECOMP(0x08B945C4u, gt::game::st_08B945C4::func_08B945C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B952A8u, gt::game::st_08B945C4::func_08B952A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B9C078u, gt::game::st_08B945C4::func_08B9C078, gt::ReturnKind::Word);
GT_DECOMP(0x08BB88FCu, gt::game::st_08B945C4::func_08BB88FC, gt::ReturnKind::Word);
