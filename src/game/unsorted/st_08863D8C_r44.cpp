// Structured rewrites of functions from 08863D8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08863D8C_r44 {

using namespace gt::game::structured;

namespace {

// The counted pair at `slot` (data) / `slot + 4` (count): data stored, the new count retained, the replaced one released, count stored.
static void counted_assign_r44(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 data, u32 counted) {
    put(rt, slot, data);
    if (counted == word(rt, slot + 4u)) return;
    retain_block(rt, ctx, counted);
    release_block(rt, ctx, word(rt, slot + 4u));
    put(rt, slot + 4u, counted);
}

// The original keeps `value` in s0 while it calls, and what its callees leave in guest memory depends on it.
struct HeldInS0_r44 {
    AllegrexContext &context;
    const u32 before;
    HeldInS0_r44(AllegrexContext &ctx, u32 value) : context(ctx), before(ctx.gpr[16]) { context.gpr[16] = value; }
    ~HeldInS0_r44() { context.gpr[16] = before; }
};

} // namespace

// (self): constructor: builds the sub-objects at +0x28, +0x74, +0x80 and +0x90, sets the vtable word at +0x1A0, reserves 8 words
// in the emptied vector at +0x1A4, initialises +0x1B0 and sets the byte at +0x1C4; returns 1.
void func_08869900(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const HeldInS0_r44 held(ctx, self);
    call(rt, ctx, 0x08B28DCCu, {self});
    call(rt, ctx, 0x088B07B8u, {self + 0x28u});
    call(rt, ctx, 0x0887AF08u, {self + 0x74u});
    call(rt, ctx, 0x08B04D98u, {self + 0x80u, 0u, 0u, 0u});
    call(rt, ctx, 0x0890BD30u, {self + 0x90u});
    put(rt, self + 0x1A0u, 0x08CD70F8u);
    const u32 words = self + 0x1A4u;
    put(rt, words, 0u);
    put(rt, words + 4u, 0u);
    put(rt, words + 8u, 0u);
    call(rt, ctx, 0x08B8EA8Cu, {words, 8u});
    call(rt, ctx, 0x0886A658u, {self + 0x1B0u});
    put8(rt, self + 0x1C4u, 1u);
    give(ctx, 1u);
}

} // namespace st_08863D8C_r44
} // namespace gt::game

GT_DECOMP(0x08869900u, gt::game::st_08863D8C_r44::func_08869900, gt::ReturnKind::Word);
