// Structured rewrites of functions from 0890F838 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890F838 {

using namespace gt::game::structured;

// Calls 0x0890F664(a0, object, a3, a3), then 0x08AB8774(object, 0), then tail-calls 0x08AB8768(object) with f12 = 30.0f.
// object is a1; a0 and a3 are the caller's arguments.
void func_0890F838(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0890F664u, {argument(ctx, 0), object, argument(ctx, 3), argument(ctx, 3)});
        call(rt, ctx, 0x08AB8774u, {object, 0u});
    }
    tail_call(ctx, 0x08AB8768u, {object}, {30.0f});
}

} // namespace st_0890F838
} // namespace gt::game

GT_DECOMP(0x0890F838u, gt::game::st_0890F838::func_0890F838, gt::ReturnKind::Word);
