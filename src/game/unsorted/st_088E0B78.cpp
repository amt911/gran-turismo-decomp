// Structured rewrites of functions from 088E0B78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E0B78 {

using namespace gt::game::structured;

// self = object, value = a1: when +0x5D0 or +0x5D4 is zero, locks and unlocks +0x5E8 and re-reads +0x5D4; then
// tail-calls 0x088F9E38(word at +0x5D4, value) with that word also in v0.
void func_088E0B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 member = self + 0x5E8u;
    u32 target = word(rt, self + 0x5D4u);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 0x5D0u) == 0u || target == 0u) {
        (void)call(rt, ctx, 0x08B344E0u, {member});
        (void)call(rt, ctx, 0x08B3457Cu, {member});
        target = word(rt, self + 0x5D4u);
    }
    give(ctx, target);
    tail_call(ctx, 0x088F9E38u, {target, value});
}

// self = object, value = a1, a2 passed on: when +0x5D0 or +0x5D4 is zero, locks and unlocks +0x5E8 and re-reads +0x5D4;
// then tail-calls 0x088F9C80(word at +0x5D4, value, a2).
void func_088E0BE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 member = self + 0x5E8u;
    u32 target = word(rt, self + 0x5D4u);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 0x5D0u) == 0u || target == 0u) {
        (void)call(rt, ctx, 0x08B344E0u, {member});
        (void)call(rt, ctx, 0x08B3457Cu, {member});
        target = word(rt, self + 0x5D4u);
    }
    tail_call(ctx, 0x088F9C80u, {target, value, third});
}

} // namespace st_088E0B78
} // namespace gt::game

GT_DECOMP(0x088E0B78u, gt::game::st_088E0B78::func_088E0B78, gt::ReturnKind::Word);
GT_DECOMP(0x088E0BE4u, gt::game::st_088E0B78::func_088E0BE4, gt::ReturnKind::Word);
