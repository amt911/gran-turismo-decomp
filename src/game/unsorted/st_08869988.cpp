// Structured rewrites of functions from 08869988 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08869988 {

using namespace gt::game::structured;

namespace {

// $s0-$s3 as the originals hold them during their calls (callees store them in live memory); restored on the way out.
struct HeldRegisters_r45 {
    AllegrexContext &ctx;
    u32 before[4];
    explicit HeldRegisters_r45(AllegrexContext &context)
        : ctx(context), before{context.gpr[16], context.gpr[17], context.gpr[18], context.gpr[19]} {}
    ~HeldRegisters_r45() {
        for (unsigned i = 0u; i < 4u; ++i) ctx.gpr[16u + i] = before[i];
    }
    void hold(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
};

} // namespace

// Constructor of (self): builds the members at +0, +0x28, +0x74, +0x80, +0x90 and +0x1B0, sets the vtable at +0x1A0, empties the
// block at +0x1A4 and raises the byte at +0x1C4. Returns 1.
void func_08869988(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    HeldRegisters_r45 held(ctx);
    held.hold(0u, self);
    call(rt, ctx, 0x08B28DCCu, {self});
    call(rt, ctx, 0x088B07B8u, {self + 0x28u});
    call(rt, ctx, 0x0887AF08u, {self + 0x74u});
    call(rt, ctx, 0x08B04D98u, {self + 0x80u, 0u, 0u, 0u});
    call(rt, ctx, 0x0890BD30u, {self + 0x90u});
    put(rt, self + 0x1A0u, methods_08CD70F8);
    put(rt, self + 0x1A4u, 0u);
    put(rt, self + 0x1A8u, 0u);
    put(rt, self + 0x1ACu, 0u);
    call(rt, ctx, 0x08B8EA8Cu, {self + 0x1A4u, 8u});
    call(rt, ctx, 0x0886A658u, {self + 0x1B0u});
    put8(rt, self + 0x1C4u, 1u);
    give(ctx, 1u);
}

} // namespace st_08869988
} // namespace gt::game

GT_DECOMP_NESTED(0x08869988u, gt::game::st_08869988::func_08869988, gt::ReturnKind::Word);
