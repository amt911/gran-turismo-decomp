// Structured rewrites of functions from 0886A804 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886A804 {

using namespace gt::game::structured;

// Resets the object's table at +0x4240, reinitializes its part at +0x4238 and +0x4210, then tail-calls 0x08875138(self + 8).
void func_0886A804(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        call(rt, ctx, 0x0886BFC0u, {self + 0x4238u});
        give(ctx, 0x08CBF6E8u);
        put(rt, self + 0x4240u, 0x08CBF6E8u);
        call(rt, ctx, 0x0886D88Cu, {self + 0x4238u});
        call(rt, ctx, 0x08B28DC4u, {self + 0x4210u});
    }
    tail_call(ctx, 0x08875138u, {self + 8u}, {});
}

} // namespace st_0886A804
} // namespace gt::game

GT_DECOMP(0x0886A804u, gt::game::st_0886A804::func_0886A804, gt::ReturnKind::Word);
