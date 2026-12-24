// Structured rewrites of functions from 088A9464 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A9464 {

using namespace gt::game::structured;

// Answers the object at +0x10 of a0, or the constant 0x08C89CDC when there is none; with an object, tail-calls
// 0x088A6088 with the object in a0 and its default string in v0.
void func_088A9464(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0x10u);
    if (object == 0u) {
        give(ctx, 0x08C89CDCu);
        return;
    }
    tail_call(ctx, 0x088A6088u, {object});
}

// Forwards to the object at +0xC of a0 through 0x0893A808 when there is one, with 1 in v0; with no object it just
// answers 1.
void func_088A9504(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0xCu);
    if (object == 0u) {
        give(ctx, 1u);
        return;
    }
    tail_call(ctx, 0x0893A808u, {object});
}

// Runs 0x0896275C on *self and then tail-calls 0x0896275C on *self + 0x10.
void func_088AA698(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0896275Cu, {word(rt, self)});
    const u32 second = word(rt, self) + 0x10u;
    tail_call(ctx, 0x0896275Cu, {second});
}

// Releases the object at a0: locks a0 + 0x20 (0x08B344E0), drops the shared references in its slots +0x50 and +0x58
// (each cleared first), clears the byte at +0x2DC, and tail-calls 0x08B3457C with a0 + 0x20.
void func_088AAF00(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 inner = object + 0x20u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {inner});
    const u32 first = word(rt, object + 0x50u);
    put(rt, object + 0x4Cu, 0u);
    put(rt, object + 0x50u, 0u);
    if (first != 0u) release_block(rt, ctx, first);
    const u32 second = word(rt, object + 0x58u);
    put(rt, object + 0x54u, 0u);
    put(rt, object + 0x58u, 0u);
    if (second != 0u) release_block(rt, ctx, second);
    put8(rt, object + 0x2DCu, 0u);
    tail_call(ctx, 0x08B3457Cu, {inner});
}

// Tail-calls 0x088AB45C with a0 = word(a0 + 0x10) + a1 * 0x428 (a1 * 0x400 + a1 * 0x40 + a1 * 0x28).
void func_088AF2F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 base = word(rt, object + 0x10u);
    tail_call(ctx, 0x088AB45Cu, {base + (index << 6) + (index << 10)});
}

// Sets up a list head in a0 (a null pair at +0/+4, empty links at +0xC..+0x1C, the loop head at +0x14) and tail-calls
// 0x08B28D34 on a0 + 0x20.
void func_088B07B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 link = self + 0xCu;
    give(ctx, self);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, link);
    put(rt, self + 0x18u, link);
    put(rt, self + 0x1Cu, 0u);
    tail_call(ctx, 0x08B28D34u, {self + 0x20u});
}

// Same list-head setup as 0x088B07B8 and the same tail call on a0 + 0x20.
void func_088B07E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 link = self + 0xCu;
    give(ctx, self);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, link);
    put(rt, self + 0x18u, link);
    put(rt, self + 0x1Cu, 0u);
    tail_call(ctx, 0x08B28D34u, {self + 0x20u});
}

} // namespace st_088A9464
} // namespace gt::game

GT_DECOMP(0x088A9464u, gt::game::st_088A9464::func_088A9464, gt::ReturnKind::Word);
GT_DECOMP(0x088A9504u, gt::game::st_088A9464::func_088A9504, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x088AA698u, gt::game::st_088A9464::func_088AA698, gt::ReturnKind::Word);
GT_DECOMP(0x088AAF00u, gt::game::st_088A9464::func_088AAF00, gt::ReturnKind::Word);
GT_DECOMP(0x088AF2F8u, gt::game::st_088A9464::func_088AF2F8, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x088B07B8u, gt::game::st_088A9464::func_088B07B8, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x088B07E8u, gt::game::st_088A9464::func_088B07E8, gt::ReturnKind::Word);
