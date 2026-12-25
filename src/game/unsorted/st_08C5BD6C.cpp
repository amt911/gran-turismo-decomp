// Structured rewrites of functions from 08C5BD6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C5BD6C {

using namespace gt::game::structured;

// Object setup: vtable 0x08CDB800 at +0, flag (a2 != 0) at +4, a1 at +8; then base constructor 0x08B60C98(object, 0, 0).
void func_08C5D538(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 2) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    put(rt, object + 8u, argument(ctx, 1));
    put(rt, object + 4u, flag);
    put(rt, object, 0x08CDB800u);
    call(rt, ctx, 0x08B60C98u, {object, 0u, 0u});
}

// Same object setup as 08C5D538: vtable 0x08CDB800, flag (a2 != 0) at +4, a1 at +8, then 0x08B60C98(object, 0, 0).
void func_08C5D598(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 2) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    put(rt, object + 8u, argument(ctx, 1));
    put(rt, object + 4u, flag);
    put(rt, object, 0x08CDB800u);
    call(rt, ctx, 0x08B60C98u, {object, 0u, 0u});
}

} // namespace st_08C5BD6C
} // namespace gt::game

GT_DECOMP(0x08C5D538u, gt::game::st_08C5BD6C::func_08C5D538, gt::ReturnKind::Word);
GT_DECOMP(0x08C5D598u, gt::game::st_08C5BD6C::func_08C5D598, gt::ReturnKind::Word);
