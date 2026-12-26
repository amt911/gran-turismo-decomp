// Structured rewrites of functions from 08B388D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B388D4 {

using namespace gt::game::structured;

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

} // namespace st_08B388D4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B388D4;

// Calls 0x08B3A3D0(table 0x08CB5584, a0) and returns 0xE.
GT_FUNCTION(0x08B388D4u, func_08B388D4, Word, (Game &game, u32 value)) {
    Frame frame(game, 0x10u);
    func_08B3A3D0(game, 0x08CB5584u, value);
    return 0xEu;
}

// Aligns the range {start, length} at a1 to multiples of step a2 into out a0: a step below 2 copies the range; otherwise
// out = {start rounded up, remaining length rounded down to step}. Returns out.
GT_FUNCTION(0x08B3A410u, func_08B3A410, Void, (Game &game, u32 out, u32 range, u32 step)) {
    if (step < 2u) {
        const u32 length = word(game, range + 4u);
        const u32 start = word(game, range);
        put(game, out + 4u, length);
        put(game, out, start);
    } else {
        const u32 start = word(game, range);
        const u32 length = word(game, range + 4u);
        const u32 aligned = step * ((step + start - 1u) / step);
        const u32 skipped = aligned - start;
        u32 left = length - skipped;
        if (length < skipped) left = 0u;
        put(game, out, aligned);
        left = step * (left / step);
        put(game, out + 4u, left);
    }
}

// If self+0x28 holds a pointer, calls 0x08B7E89C(word(self+0x2C), word(self+0x20), pointer) and clears the slot. Returns 0.
GT_FUNCTION(0x08B3E06Cu, func_08B3E06C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 pointer = word(game, self + 0x28u);
    if (pointer != 0u) {
        func_08B7E89C(game, word(game, self + 0x2Cu), word(game, self + 0x20u), pointer);
        put(game, self + 0x28u, 0u);
    }
    return 0u;
}

// Hands out a0's buffer in chunks: copies a2 bytes through 0x08B79A88 from the list at self+0x20 (offset self+0x28,
// length self+0x24), advancing the buffer; when a chunk fills the list, calls self->vtable[0x14] and stops on a negative
// answer. Returns a2 when done.
GT_FUNCTION(0x08B3E1A8u, func_08B3E1A8, Word, (Game &game, u32 self, u32 cursor, u32 total)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    if (total == 0u) {
        return total;
    }
    u32 remaining = total;
    for (;;) {
        const u32 offset = word(game, self + 0x28u);
        const u32 room = word(game, self + 0x24u) - offset;
        u32 amount = remaining;
        if (static_cast<s32>(room) < static_cast<s32>(remaining)) {
            amount = room;
            remaining -= room;
        } else {
            remaining = 0u;
        }
        gt_libc_memcpy(game, word(game, self + 0x20u) + offset, cursor, amount);
        const u32 advanced = word(game, self + 0x28u) + amount;
        const u32 length = word(game, self + 0x24u);
        cursor += amount;
        put(game, self + 0x28u, advanced);
        if (advanced == length) {
            if (static_cast<s32>((result = call_virtual(game, self, 0x14u, {self}).v0)) < 0) return result;
        }
        if (remaining == 0u) break;
    }
    return total;
}

// True when a0+4 and a0+0xC are both non-zero.
GT_FUNCTION(0x08B3E6E8u, func_08B3E6E8, Word, (Game &game, u32 self)) {
    if (word(game, self + 4u) == 0u) {
        return 0u;
    }
    return word(game, self + 0xCu) != 0u ? 1u : 0u;
}

// Pointer to element a1 (of 0x18-byte stride) of the array at a0, or null when a1 >= 0x20.
GT_FUNCTION(0x08B3EBD0u, func_08B3EBD0, Word, (Game &, u32 base, u32 index)) {
    return index >= 0x20u ? 0u : base + index * 0x18u;
}

// Clears the record at a0 in the asm's order, sets a0+0x24 = 4 and a0+0x2C = a1, then tail-calls 0x08B3EBFC(a0, a1,
// a0+0x10, a0+0x20).
GT_FUNCTION(0x08B3F710u, func_08B3F710, Word, (Game &game, u32 object, u32 second)) {
    put(game, object + 0x10u, 0u);
    put8(game, object + 0x20u, 0u);
    put(game, object + 0x1Cu, 0u);
    put8(game, object + 0x23u, 0u);
    put(game, object + 0x14u, 0u);
    put(game, object + 0x18u, 0u);
    put8(game, object + 0x21u, 0u);
    put8(game, object + 0x22u, 0u);
    put(game, object + 0x24u, 4u);
    put(game, object + 0x2Cu, second);
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    put(game, object + 8u, 0u);
    put(game, object + 0xCu, 0u);
    put(game, object + 0x28u, 0u);
    return func_08B3EBFC(game, object);
}

// Clears the record at a0 in the asm's order, sets a0+0x24 = 4 and a0+0x2C = a1, then tail-calls 0x08B3EBFC(a0, a1,
// a0+0x10, a0+0x20).
GT_FUNCTION(0x08B3F75Cu, func_08B3F75C, Void, (Game &game, u32 object, u32 second)) {
    put(game, object + 0x10u, 0u);
    put8(game, object + 0x20u, 0u);
    put(game, object + 0x1Cu, 0u);
    put8(game, object + 0x23u, 0u);
    put(game, object + 0x14u, 0u);
    put(game, object + 0x18u, 0u);
    put8(game, object + 0x21u, 0u);
    put8(game, object + 0x22u, 0u);
    put(game, object + 0x24u, 4u);
    put(game, object + 0x2Cu, second);
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    put(game, object + 8u, 0u);
    put(game, object + 0xCu, 0u);
    put(game, object + 0x28u, 0u);
    func_08B3EBFC(game, object);
}

} // namespace gt::game

GT_DECOMP(0x08B3A3D0u, gt::game::st_08B388D4::func_08B3A3D0, gt::ReturnKind::Word);
