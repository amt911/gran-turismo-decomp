// Structured rewrites of functions from 08AD3D7C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD3D7C {

using namespace gt::game::structured;

// a0 = object: stores object at object+4; when the delta (object - old word at +4) is 0 returns the old word (in v0).
// Otherwise relocates +0x14 by delta when nonzero, calls 0x08AD3CFC for each of count(+0x10) entries at +0x14 + 0x30*i,
// relocates +0x1C by delta when nonzero, and calls 0x08AD3CDC for each pointer in the array at +0x1C (count +0x18) after moving it by delta.
void func_08AD3D7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 old = word(rt, object + 0x4u);
    const u32 delta = object - old;
    put(rt, object + 0x4u, object);  // the delay slot stores even when delta is 0
    if (delta == 0u) {
        give(ctx, old);  // v0 still holds the lw of +4
        return;
    }
    const u32 list = word(rt, object + 0x14u);
    if (list != 0u) put(rt, object + 0x14u, list + delta);
    const u32 count = word(rt, object + 0x10u);
    if (count != 0u) {
        for (u32 index = 0u; index < count; ++index) {
            const u32 entry = word(rt, object + 0x14u) + index * 0x30u;
            call(rt, ctx, 0x08AD3CFCu, {entry, delta});
        }
    }
    const u32 table = word(rt, object + 0x1Cu);
    if (table != 0u) put(rt, object + 0x1Cu, table + delta);
    const u32 entries = word(rt, object + 0x18u);
    if (entries == 0u) {
        give(ctx, entries);  // v0 keeps the lw of +0x18
        return;
    }
    for (u32 index = 0u; index < entries; ++index) {
        const u32 slot = word(rt, object + 0x1Cu) + index * 4u;
        const u32 pointer = word(rt, slot);
        if (pointer != 0u) put(rt, slot, pointer + delta);
        call(rt, ctx, 0x08AD3CDCu, {word(rt, word(rt, object + 0x1Cu) + index * 4u), delta});
    }
    give(ctx, 0u);  // the failed `index < entries` test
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

} // namespace st_08AD3D7C
} // namespace gt::game

GT_DECOMP(0x08AD3D7Cu, gt::game::st_08AD3D7C::func_08AD3D7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B945C4u, gt::game::st_08AD3D7C::func_08B945C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B952A8u, gt::game::st_08AD3D7C::func_08B952A8, gt::ReturnKind::Word);
