// Structured rewrites of functions from 088F8BAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F8BAC {

using namespace gt::game::structured;

// Asks the two objects of each of the four slots of self (virtual +0x24) and returns how many answered yes; the first
// `limit` of them are stored in the array `out`, when there is one. A set bit of the mask at self + 0x2C skips a slot.
void func_088F8BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                        {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    put(rt, frame.at(0x0u), argument(ctx, 2));
    put(rt, frame.at(0x4u), self + 0x2Cu);
    u32 count = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 mask = word(rt, frame.at(0x4u));
        if ((word(rt, mask + (index >> 5) * 4u) >> (index & 31u)) & 1u) continue;
        u32 destination = out + count * 4u;
        for (u32 side = 0u; side != 2u; ++side) {
            const u32 object = word(rt, self + index * 8u + 4u + side * 4u);
            if (object == 0u || call_virtual(rt, ctx, object, 0x24u, {object}) == 0u) continue;
            const s32 limit = s32_at(rt, frame.at(0x0u));
            if (out != 0u && signed_of(count) < limit) put(rt, destination, object);
            ++count;
            destination += 4u;
        }
    }
    give(ctx, count);
}

// Collects into the array `out` (at most `limit`) the objects of the four slots of self that accept `subject` (virtual
// +0x28); returns how many. A set bit of the mask at self + 0x2C skips a slot.
void func_088F8EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 subject = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                        {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    put(rt, frame.at(0x0u), argument(ctx, 2));
    put(rt, frame.at(0x4u), argument(ctx, 3));
    put(rt, frame.at(0x8u), self + 0x2Cu);
    u32 count = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 mask = word(rt, frame.at(0x8u));
        if ((word(rt, mask + (index >> 5) * 4u) >> (index & 31u)) & 1u) continue;
        u32 destination = word(rt, frame.at(0x0u)) + count * 4u;
        for (u32 side = 0u; side != 2u; ++side) {
            const u32 object = word(rt, self + index * 8u + 4u + side * 4u);
            if (object == 0u || call_virtual(rt, ctx, object, 0x28u, {object, subject}) == 0u) continue;
            const s32 limit = s32_at(rt, frame.at(0x4u));
            if (signed_of(count) >= limit) continue;
            put(rt, destination, object);
            ++count;
            destination += 4u;
        }
    }
    give(ctx, count);
}

// Copies the two words at `from` (any alignment) to self + 0x24 and self + 0x28, one after the other; v0 = from + 8.
void func_088F9420(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 from = argument(ctx, 1);
    const u32 first = unaligned_word(rt, from);
    put_unaligned(rt, self + 0x24u, first);
    const u32 second = unaligned_word(rt, from + 4u);
    put_unaligned(rt, self + 0x28u, second);
    give(ctx, from + 8u);
}

} // namespace st_088F8BAC
} // namespace gt::game

GT_DECOMP(0x088F8BACu, gt::game::st_088F8BAC::func_088F8BAC, gt::ReturnKind::Word);
GT_DECOMP(0x088F8EE8u, gt::game::st_088F8BAC::func_088F8EE8, gt::ReturnKind::Word);
GT_DECOMP(0x088F9420u, gt::game::st_088F8BAC::func_088F9420, gt::ReturnKind::Word);
