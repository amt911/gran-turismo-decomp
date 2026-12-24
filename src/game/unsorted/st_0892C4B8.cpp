// Structured rewrites of functions from 0892C4B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0892C4B8 {

using namespace gt::game::structured;

// Computes 0x0893656C(this, a, b) and 0x08936578(this, a, b) for a2/a3 and tail-calls 0x08936544(this, second, first, c) with c = t0.
void func_08936584(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 2);
    const u32 b = argument(ctx, 3);
    const u32 c = argument(ctx, 4);
    u32 first;
    u32 second;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame,
                          {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}});
        first = call(rt, ctx, 0x0893656Cu, {self, argument(ctx, 1), a, b});
        second = call(rt, ctx, 0x08936578u, {self, argument(ctx, 1), a, b});
    }
    tail_call(ctx, 0x08936544u, {self, second, first, c});
}

} // namespace st_0892C4B8
} // namespace gt::game

GT_DECOMP(0x08936584u, gt::game::st_0892C4B8::func_08936584, gt::ReturnKind::Word);
