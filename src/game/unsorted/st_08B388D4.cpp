// Structured rewrites of functions from 08B388D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B388D4 {

using namespace gt::game::structured;

// Calls 0x08B3A3D0(table 0x08CB5584, a0) and returns 0xE.
void func_08B388D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B3A3D0u, {0x08CB5584u, value});
    give(ctx, 0xEu);
}

// Parses a value through 0x08B38A84/0x08B38A14 into the out-word at a1, cleared along with a2 first; returns 5 for a
// closing 0x7D token, 0xE otherwise.
void func_08B38B40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out_a = argument(ctx, 1);
    const u32 out_b = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out_a, 0u);
    put(rt, out_b, 0u);
    if (call(rt, ctx, 0x08B38A84u, {self}) == 0u) {
        give(ctx, 0xEu);
        return;
    }
    const u32 token = call(rt, ctx, 0x08B38A14u, {self});
    if (token == 0xFFFFFFFFu) {
        give(ctx, 0xEu);
        return;
    }
    if (token == 0x2Cu) {
        if (call(rt, ctx, 0x08B38A84u, {self}) == 0u) {
            give(ctx, 0xEu);
            return;
        }
    } else {
        const u32 value = word(rt, out_a);
        call(rt, ctx, 0x08B388FCu, {self, value, out_b});
    }
    const u32 kind = call(rt, ctx, 0x08B38A14u, {self});
    if (kind == 0xFFFFFFFFu) {
        give(ctx, 0xEu);
        return;
    }
    give(ctx, kind == 0x7Du ? 5u : 0xEu);
}

// Initialises the object at a0: writes vtables 0x08CDA928 then 0x08CDA8E8, table 0x08CDA908, zero fields; +0x10 takes
// the word at a1+4 (retained when non-null). Returns 0x08CDA8E8.
void func_08B39424(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    put(rt, self, 0x08CDA928u);
    put(rt, self + 4u, 0u);
    put16(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0x08CDA8F8u);
    const u32 member = word(rt, source + 4u);
    put(rt, self + 0x10u, member);
    if (member != 0u) retain_block(rt, ctx, member);
    put(rt, self + 0xCu, 0x08CDA8E8u);
    put(rt, self + 0x14u, 0x08CDA908u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0x08CDA908u);
    put(rt, self + 0x20u, 0u);
    give(ctx, 0x08CDA8E8u);
}

// Same initialisation as 0x08B39424 for the object at a0: vtables 0x08CDA928 then 0x08CDA8E8, table 0x08CDA908, zero
// fields; +0x10 takes the word at a1+4 (retained when non-null). Returns 0x08CDA8E8.
void func_08B39484(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    put(rt, self, 0x08CDA928u);
    put(rt, self + 4u, 0u);
    put16(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0x08CDA8F8u);
    const u32 member = word(rt, source + 4u);
    put(rt, self + 0x10u, member);
    if (member != 0u) retain_block(rt, ctx, member);
    put(rt, self + 0xCu, 0x08CDA8E8u);
    put(rt, self + 0x14u, 0x08CDA908u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0x08CDA908u);
    put(rt, self + 0x20u, 0u);
    give(ctx, 0x08CDA8E8u);
}

// Copies the argument registers a1-t3 into a block on the frame (sp+0x24), stores the block address at sp, and forwards
// to 0x08B3A6AC(a0, block).
void func_08B3A3D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 block = frame.at(0x24u);
    put(rt, block, argument(ctx, 1));
    put(rt, block + 4u, argument(ctx, 2));
    put(rt, block + 8u, argument(ctx, 3));
    put(rt, block + 0xCu, argument(ctx, 4));
    put(rt, block + 0x10u, argument(ctx, 5));
    put(rt, block + 0x14u, argument(ctx, 6));
    put(rt, block + 0x18u, argument(ctx, 7));
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08B3A6ACu, {first, block});
}

// Aligns the range {start, length} at a1 to multiples of step a2 into out a0: a step below 2 copies the range; otherwise
// out = {start rounded up, remaining length rounded down to step}. Returns out.
void func_08B3A410(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 range = argument(ctx, 1);
    const u32 step = argument(ctx, 2);
    if (step < 2u) {
        const u32 length = word(rt, range + 4u);
        const u32 start = word(rt, range);
        put(rt, out + 4u, length);
        put(rt, out, start);
    } else {
        const u32 start = word(rt, range);
        const u32 length = word(rt, range + 4u);
        const u32 aligned = step * ((step + start - 1u) / step);
        const u32 skipped = aligned - start;
        u32 left = length - skipped;
        if (length < skipped) left = 0u;
        put(rt, out, aligned);
        left = step * (left / step);
        put(rt, out + 4u, left);
    }
    give(ctx, out);
}

// If self+0x28 holds a pointer, calls 0x08B7E89C(word(self+0x2C), word(self+0x20), pointer) and clears the slot. Returns 0.
void func_08B3E06C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 pointer = word(rt, self + 0x28u);
    if (pointer != 0u) {
        call(rt, ctx, 0x08B7E89Cu, {word(rt, self + 0x2Cu), word(rt, self + 0x20u), pointer});
        put(rt, self + 0x28u, 0u);
    }
    give(ctx, 0u);
}

// Hands out a0's buffer in chunks: copies a2 bytes through 0x08B79A88 from the list at self+0x20 (offset self+0x28,
// length self+0x24), advancing the buffer; when a chunk fills the list, calls self->vtable[0x14] and stops on a negative
// answer. Returns a2 when done.
void func_08B3E1A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 cursor = argument(ctx, 1);
    const u32 total = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (total == 0u) {
        give(ctx, total);
        return;
    }
    u32 remaining = total;
    for (;;) {
        const u32 offset = word(rt, self + 0x28u);
        const u32 room = word(rt, self + 0x24u) - offset;
        u32 amount = remaining;
        if (static_cast<s32>(room) < static_cast<s32>(remaining)) {
            amount = room;
            remaining -= room;
        } else {
            remaining = 0u;
        }
        call(rt, ctx, 0x08B79A88u, {word(rt, self + 0x20u) + offset, cursor, amount});
        const u32 advanced = word(rt, self + 0x28u) + amount;
        const u32 length = word(rt, self + 0x24u);
        cursor += amount;
        put(rt, self + 0x28u, advanced);
        if (advanced == length) {
            if (static_cast<s32>(call_virtual(rt, ctx, self, 0x14u, {self})) < 0) return;
        }
        if (remaining == 0u) break;
    }
    give(ctx, total);
}

// True when a0+4 and a0+0xC are both non-zero.
void func_08B3E6E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    if (word(rt, self + 4u) == 0u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, self + 0xCu) != 0u ? 1u : 0u);
}

// Pointer to element a1 (of 0x18-byte stride) of the array at a0, or null when a1 >= 0x20.
void func_08B3EBD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    give(ctx, index >= 0x20u ? 0u : base + index * 0x18u);
}

// Clears the record at a0 in the asm's order, sets a0+0x24 = 4 and a0+0x2C = a1, then tail-calls 0x08B3EBFC(a0, a1,
// a0+0x10, a0+0x20).
void func_08B3F710(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    put(rt, object + 0x10u, 0u);
    put8(rt, object + 0x20u, 0u);
    put(rt, object + 0x1Cu, 0u);
    put8(rt, object + 0x23u, 0u);
    put(rt, object + 0x14u, 0u);
    put(rt, object + 0x18u, 0u);
    put8(rt, object + 0x21u, 0u);
    put8(rt, object + 0x22u, 0u);
    put(rt, object + 0x24u, 4u);
    put(rt, object + 0x2Cu, second);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x28u, 0u);
    tail_call(ctx, 0x08B3EBFCu, {object, second, object + 0x10u, object + 0x20u});
}

// Clears the record at a0 in the asm's order, sets a0+0x24 = 4 and a0+0x2C = a1, then tail-calls 0x08B3EBFC(a0, a1,
// a0+0x10, a0+0x20).
void func_08B3F75C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    put(rt, object + 0x10u, 0u);
    put8(rt, object + 0x20u, 0u);
    put(rt, object + 0x1Cu, 0u);
    put8(rt, object + 0x23u, 0u);
    put(rt, object + 0x14u, 0u);
    put(rt, object + 0x18u, 0u);
    put8(rt, object + 0x21u, 0u);
    put8(rt, object + 0x22u, 0u);
    put(rt, object + 0x24u, 4u);
    put(rt, object + 0x2Cu, second);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x28u, 0u);
    tail_call(ctx, 0x08B3EBFCu, {object, second, object + 0x10u, object + 0x20u});
}

} // namespace st_08B388D4
} // namespace gt::game

GT_DECOMP(0x08B388D4u, gt::game::st_08B388D4::func_08B388D4, gt::ReturnKind::Word);
GT_DECOMP(0x08B38B40u, gt::game::st_08B388D4::func_08B38B40, gt::ReturnKind::Word);
GT_DECOMP(0x08B39424u, gt::game::st_08B388D4::func_08B39424, gt::ReturnKind::Word);
GT_DECOMP(0x08B39484u, gt::game::st_08B388D4::func_08B39484, gt::ReturnKind::Word);
GT_DECOMP(0x08B3A3D0u, gt::game::st_08B388D4::func_08B3A3D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B3A410u, gt::game::st_08B388D4::func_08B3A410, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E06Cu, gt::game::st_08B388D4::func_08B3E06C, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E1A8u, gt::game::st_08B388D4::func_08B3E1A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E6E8u, gt::game::st_08B388D4::func_08B3E6E8, gt::ReturnKind::Word);
GT_DECOMP(0x08B3EBD0u, gt::game::st_08B388D4::func_08B3EBD0, gt::ReturnKind::Word);
GT_DECOMP(0x08B3F710u, gt::game::st_08B388D4::func_08B3F710, gt::ReturnKind::Word);
GT_DECOMP(0x08B3F75Cu, gt::game::st_08B388D4::func_08B3F75C, gt::ReturnKind::Word);
