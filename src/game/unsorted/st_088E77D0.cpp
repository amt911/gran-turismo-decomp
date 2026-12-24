// Structured rewrites of functions from 088E77D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E77D0 {

using namespace gt::game::structured;

// When word(self + 0x10) equals wanted (a1): sets self+0x14 = 0xB4, calls 0x08917E80(owner->+0x5C8, 0xB, 2, 0) and
// 0x088DA788(owner, word(self + 0x10)), records a delta in a table and tail-calls the virtual +0x78 of word(self + 8)
// with (a1 = index, a2 = delta, a3 = 0). Else returns word(self + 0x10).
void func_088E77D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    u32 next;
    u32 difference;
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, self + 0x10u) != wanted) {
            give(ctx, word(rt, self + 0x10u));
            return;
        }
        put(rt, self + 0x14u, 0xB4u);
        const u32 owner = word(rt, self);
        call(rt, ctx, 0x08917E80u, {word(rt, owner + 0x5C8u), 0xBu, 2u, 0u});
        const u32 found = call(rt, ctx, 0x088DA788u, {word(rt, self), word(rt, self + 0x10u)});
        const u32 slot_index = word(rt, self + 0x1Cu);
        const u32 slot = self + 4u * slot_index;
        const u32 mark = word(rt, found + 0x74u);
        difference = mark - word(rt, self + 0x24u);
        put(rt, self + 0x28u, difference);
        put(rt, slot + 0x30u, difference);
        put(rt, self + 0x1Cu, slot_index + 1u);
        put(rt, self + 0x24u, word(rt, found + 0x74u));
        put8(rt, word(rt, word(rt, self) + 0x618u), 0u);
        next = word(rt, self + 8u);
        difference = word(rt, self + 0x28u);
    }
    const u32 table = word(rt, next);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x78u), {next, index, difference, 0u});
}

// Increments the signed counter at self+0x53C modulo 32; returns the new value.
void func_088ECAA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 next = s32_at(rt, self + 0x53Cu) + 1;
    const u32 count = static_cast<u32>(next % 32);
    put(rt, self + 0x53Cu, count);
    give(ctx, count);
}

} // namespace st_088E77D0
} // namespace gt::game

GT_DECOMP(0x088E77D0u, gt::game::st_088E77D0::func_088E77D0, gt::ReturnKind::Word);
GT_DECOMP(0x088ECAA4u, gt::game::st_088E77D0::func_088ECAA4, gt::ReturnKind::Word);
