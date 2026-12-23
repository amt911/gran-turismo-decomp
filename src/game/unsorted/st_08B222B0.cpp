// Structured rewrites of functions from 08B222B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B222B0 {

using namespace gt::game::structured;

// (self, first, second): constructs self: stores first at +0x2C and second at +0x30, builds the sub-objects at +4, +0x34 and +0x40,
// sets the vtable at +0x5C/+0x60 and clears +0x64..+0x6C; a non-zero second is then handed to 0x08B221B4(second, self).
void func_08B222B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    u32 child;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD9538u);
        call(rt, ctx, 0x08B28DCCu, {self + 4u, first});
        put(rt, self + 0x2Cu, first);
        put(rt, self + 0x30u, second);
        call(rt, ctx, 0x08C4FB18u, {self + 0x34u, self});
        call(rt, ctx, 0x08C4FB30u, {self + 0x40u});
        child = word(rt, self + 0x30u);
        put(rt, self + 0x60u, 0x08D68B7Cu);
        put(rt, self + 0x5Cu, 0x08D68B7Cu);
        put(rt, self + 0x64u, 0u);
        put(rt, self + 0x68u, 0u);
        put(rt, self + 0x6Cu, 0u);
    }
    give(ctx, 0x08D68B7Cu);
    if (child != 0u) tail_call(ctx, 0x08B221B4u, {child, self});
}

// (self): calls 0x08B219B0(self), then sets the vtable 0x08CD95C0 and clears the words at +4 and +8.
void func_08B22C04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B219B0u, {self});
    put(rt, self, 0x08CD95C0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 4u, 0u);
    give(ctx, 0x08CD95C0u);
}

// (text): text is a string object (data at +0, size at +8). Scans backwards from the last byte for '/', zeroes it and
// tail-calls 0x08B1CB80(text, slash address); without a slash the second argument is size - 1.
void func_08B238C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 begin = word(rt, text);
    const u32 end = begin + word(rt, text + 8u);
    if (begin == end) {
        give(ctx, end);
        tail_call(ctx, 0x08B1CB80u, {text, argument(ctx, 1), argument(ctx, 2), begin});
        return;
    }
    const u32 last = end - 1u;
    const s32 last_byte = s8_at(rt, last);
    give(ctx, 0x2Fu);
    if (last_byte == 0x2F) {
        put8(rt, last, 0u);
        tail_call(ctx, 0x08B1CB80u, {text, last, last, begin});
        return;
    }
    const u32 count = last - begin;
    u32 cursor = last;
    for (u32 steps = 0u; steps != count; ++steps) {
        --cursor;
        if (s8_at(rt, cursor) == 0x2F) {
            put8(rt, cursor, 0u);
            tail_call(ctx, 0x08B1CB80u, {text, cursor, cursor, count});
            return;
        }
    }
    tail_call(ctx, 0x08B1CB80u, {text, count, cursor - 1u, count});
}

// Bit-stream writer (writer, value, count): stores the low `count` bits of value (count = signed byte; 0 writes nothing and
// returns 1) at the bit position byte(writer+0x84) of the pointer word(writer+0x80). Returns 0 when the stream end
// word(writer+0x78) is reached, otherwise saves position and pointer and returns 1.
void func_08B278A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 writer = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const s32 count = static_cast<s8>(argument(ctx, 2) & 0xFFu);
    if (count == 0) {
        give(ctx, 1u);
        return;
    }
    u32 pointer = word(rt, writer + 0x80u);
    s32 position = s8_at(rt, writer + 0x84u);
    const u32 current = u8_at(rt, pointer);
    const u32 end = word(rt, writer + 0x78u);
    const u32 masked = value & ((1u << (static_cast<u32>(count) & 31u)) - 1u);
    const u32 below = current & ((1u << (static_cast<u32>(position) & 31u)) - 1u);
    const u32 shifted = masked << (static_cast<u32>(position) & 31u);
    if (pointer == end) {
        give(ctx, 0u);
        return;
    }
    const s32 room = static_cast<s8>(8u - static_cast<u32>(position));
    put8(rt, pointer, below | shifted);
    if (room >= count) {
        const s32 next = static_cast<s8>(count + position);
        pointer += static_cast<u32>(next >> 3);
        position = next & 7;
    } else {
        s32 remaining = static_cast<s8>(count - room);
        position = remaining & 7;
        u32 data = shifted;
        do {
            const u32 next_pointer = pointer + 1u;
            remaining = static_cast<s8>(remaining - 8);
            data >>= 8;
            if (end < next_pointer) {
                give(ctx, 0u);
                return;
            }
            put8(rt, next_pointer, data);
            pointer = next_pointer;
        } while (remaining > 0);
        if (remaining == 0) {
            const u32 after = pointer + 1u;
            if (end < after) {
                give(ctx, 0u);
                return;
            }
            pointer = after;
        }
    }
    put8(rt, writer + 0x84u, static_cast<u32>(position));
    put(rt, writer + 0x80u, pointer);
    give(ctx, 1u);
}

// (self, limit): the smaller (unsigned) of limit and word(self+0x60), which counts as 0xFFFF unless it is in [1, 0xFFFE].
void func_08B28068(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 limit = argument(ctx, 1);
    u32 value = word(rt, self + 0x60u);
    if (0xFFFDu < value - 1u) value = 0xFFFFu;
    give(ctx, limit < value ? limit : value);
}

// (self): calls 0x08B2B118(self); if it returns a non-null object, tail-calls the object's vtable slot 0x18 with
// (object, self), otherwise returns null.
void func_08B2B188(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B2B118u, {self});
    }
    if (object == 0u) return;
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x18u), {object, self});
}

} // namespace st_08B222B0
} // namespace gt::game

GT_DECOMP(0x08B222B0u, gt::game::st_08B222B0::func_08B222B0, gt::ReturnKind::Word);
GT_DECOMP(0x08B22C04u, gt::game::st_08B222B0::func_08B22C04, gt::ReturnKind::Word);
GT_DECOMP(0x08B238C0u, gt::game::st_08B222B0::func_08B238C0, gt::ReturnKind::Word);
GT_DECOMP(0x08B278A0u, gt::game::st_08B222B0::func_08B278A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B28068u, gt::game::st_08B222B0::func_08B28068, gt::ReturnKind::Word);
GT_DECOMP(0x08B2B188u, gt::game::st_08B222B0::func_08B2B188, gt::ReturnKind::Word);
