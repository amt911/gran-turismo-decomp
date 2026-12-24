// Structured rewrites of functions from 088DFF0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DFF0C {

using namespace gt::game::structured;

// Under the lock at self + 0x5E8: 0 unless entry = 0x088FE5B4(self->+0x14, key) and the words at +0x5D0 and +0x5D4 are
// all set; then 0x088F9CE4(self->+0x5D4, entry, key, a2, a3, t0, t1, 1). Returns that result.
void func_088E0984(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    const u32 fifth = argument(ctx, 4);
    const u32 sixth = argument(ctx, 5);
    const u32 lock = self + 0x5E8u;
    GuestFrame frame(ctx, 0x30u);
    (void)call(rt, ctx, 0x08B344E0u, {lock});
    u32 result = 0u;
    const u32 entry = call(rt, ctx, 0x088FE5B4u, {word(rt, self + 0x14u), key});
    if (entry != 0u && word(rt, self + 0x5D0u) != 0u && word(rt, self + 0x5D4u) != 0u) {
        result = call(rt, ctx, 0x088F9CE4u,
                      {word(rt, self + 0x5D4u), entry, key, third, fourth, fifth, sixth, 1u});
    }
    (void)call(rt, ctx, 0x08B3457Cu, {lock});
    give(ctx, result);
}

// object = a0: when +0x5D0 and +0x5D4 are both set, locks +0x5E8, runs 0x088F9F00(word at +0x5D4), then tail-calls
// 0x08B3457C(+0x5E8); otherwise returns 0 with the first zero word in v0.
void func_088E0C50(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = argument(ctx, 0);
    const u32 first = word(rt, object + 0x5D0u);
    if (first == 0u) {
        give(ctx, first);
        return;
    }
    const u32 second = word(rt, object + 0x5D4u);
    if (second == 0u) {
        give(ctx, second);
        return;
    }
    const u32 part = object + 0x5E8u;
    (void)call(rt, ctx, 0x08B344E0u, {part});
    (void)call(rt, ctx, 0x088F9F00u, {word(rt, object + 0x5D4u)});
    tail_call(ctx, 0x08B3457Cu, {part});
}

} // namespace st_088DFF0C
} // namespace gt::game

GT_DECOMP(0x088E0984u, gt::game::st_088DFF0C::func_088E0984, gt::ReturnKind::Word);
GT_DECOMP(0x088E0C50u, gt::game::st_088DFF0C::func_088E0C50, gt::ReturnKind::Word);
