// Structured rewrites of functions from 0889A968 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889A968 {

using namespace gt::game::structured;

// Applies a source's texture and colour words to the draw state this->field_0: 08899E34 gates it, then 08899AB0 sets the texture,
// +0x74 gets source+44, 0889A5BC(x) runs, and by the flags the texture words (+0xB74 / +0xB84) and colour words (+0xB68, b at +0xB70) are set.
void func_0889A968(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 x = argument(ctx, 2);
    const u32 b = argument(ctx, 3) & 0xFFu;
    const u32 use_texture = argument(ctx, 4) & 0xFFu;
    const u32 set_texture = argument(ctx, 5) & 0xFFu;
    const u32 set_colour = argument(ctx, 6) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x08899E34u, {self}) == 0u) return;
    call(rt, ctx, 0x08899AB0u, {word(rt, self), word(rt, source + 0x20u)});
    put(rt, word(rt, self) + 0x74u, word(rt, source + 0x2Cu));
    call(rt, ctx, 0x0889A5BCu, {word(rt, self), x});
    if (use_texture != 0u && set_texture != 0u) {
        call(rt, ctx, 0x08AF1DC8u, {word(rt, source + 4u), word(rt, self) + 0xB74u, 0x800u});
        put(rt, word(rt, self) + 0xB84u, word(rt, source + 0xCu));
    } else {
        put(rt, word(rt, self) + 0xB84u, 0u);
    }
    if (set_colour == 0u) return;
    call(rt, ctx, 0x08AF1DC8u, {word(rt, source + 4u), word(rt, self) + 0xB68u, 0x10u});
    put8(rt, word(rt, self) + 0xB70u, b);
    if (use_texture != 0u) return;
    tail_call(ctx, 0x08AF1DC8u, {word(rt, source + 0xCu), word(rt, self) + 0xB68u, 8u});
}

} // namespace st_0889A968
} // namespace gt::game

GT_DECOMP(0x0889A968u, gt::game::st_0889A968::func_0889A968, gt::ReturnKind::Void);
