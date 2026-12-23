// Structured rewrites of functions from 08805078 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08805078 {

using namespace gt::game::structured;

// Takes no arguments: forwards to 0x08805034 with (1, 0xFFFF) and returns its result.
void func_08805078(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08805034u, {1u, 0xFFFFu});
}

// Takes no arguments: forwards to 0x08805034 with (0, 0xFFFF) and returns its result.
void func_08805084(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08805034u, {0u, 0xFFFFu});
}

// Takes no arguments: forwards to 0x08805090 with (1, 0xFFFF) and returns its result.
void func_0880516C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08805090u, {1u, 0xFFFFu});
}

// Takes no arguments: forwards to 0x08805090 with (0, 0xFFFF) and returns its result.
void func_08805178(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08805090u, {0u, 0xFFFFu});
}

// Takes no arguments: forwards to 0x08805184 with (1, 0xFFFF) and returns its result.
void func_08805220(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08805184u, {1u, 0xFFFFu});
}

// Takes no arguments: forwards to 0x08805320 with (1, 0xFFFF) and returns its result.
void func_088053BC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08805320u, {1u, 0xFFFFu});
}

// Takes no arguments: forwards to 0x08805320 with (0, 0xFFFF) and returns its result.
void func_088053C8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08805320u, {0u, 0xFFFFu});
}

// Takes no arguments: forwards to 0x088053D4 with (1, 0xFFFF) and returns its result.
void func_0880542C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088053D4u, {1u, 0xFFFFu});
}

// Takes no arguments: forwards to 0x088053D4 with (0, 0xFFFF) and returns its result.
void func_08805438(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088053D4u, {0u, 0xFFFFu});
}

// Takes no arguments: forwards to 0x08805510 with (1, 0xFFFF) and returns its result.
void func_08805560(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08805510u, {1u, 0xFFFFu});
}

// Takes no arguments: forwards to 0x08805510 with (0, 0xFFFF) and returns its result.
void func_0880556C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08805510u, {0u, 0xFFFFu});
}

// Start-up sequence: 0x08B2DBF0(0x14D), FPU control register 31 cleared, eleven init calls, then a tail call to 0x08B1F178.
// The later calls set no argument, so a0 is passed on as it stands.
void func_08805C70(Runtime &rt, AllegrexContext &ctx) {
    u32 inherited = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B2DBF0u, {0x14Du});
        ctx.fcr31 = 0u;
        inherited = argument(ctx, 0);
        call(rt, ctx, 0x08AD0974u, {inherited});
        call(rt, ctx, 0x08AD0900u, {inherited});
        call(rt, ctx, 0x08B33218u, {inherited});
        call(rt, ctx, 0x08AD08A4u, {inherited});
        call(rt, ctx, 0x08AD0820u, {inherited});
        call(rt, ctx, 0x08B2DD2Cu, {inherited});
        call(rt, ctx, 0x08B33688u, {inherited});
        call(rt, ctx, 0x08B34060u, {inherited});
        call(rt, ctx, 0x08AD083Cu, {inherited});
        call(rt, ctx, 0x08B0EBF0u, {inherited});
        call(rt, ctx, 0x08AB9B04u, {inherited});
    }
    tail_call(ctx, 0x08B1F178u, {inherited});
}

} // namespace st_08805078
} // namespace gt::game

GT_DECOMP(0x08805078u, gt::game::st_08805078::func_08805078, gt::ReturnKind::Word);
GT_DECOMP(0x08805084u, gt::game::st_08805078::func_08805084, gt::ReturnKind::Word);
GT_DECOMP(0x0880516Cu, gt::game::st_08805078::func_0880516C, gt::ReturnKind::Word);
GT_DECOMP(0x08805178u, gt::game::st_08805078::func_08805178, gt::ReturnKind::Word);
GT_DECOMP(0x08805220u, gt::game::st_08805078::func_08805220, gt::ReturnKind::Word);
GT_DECOMP(0x088053BCu, gt::game::st_08805078::func_088053BC, gt::ReturnKind::Word);
GT_DECOMP(0x088053C8u, gt::game::st_08805078::func_088053C8, gt::ReturnKind::Word);
GT_DECOMP(0x0880542Cu, gt::game::st_08805078::func_0880542C, gt::ReturnKind::Word);
GT_DECOMP(0x08805438u, gt::game::st_08805078::func_08805438, gt::ReturnKind::Word);
GT_DECOMP(0x08805560u, gt::game::st_08805078::func_08805560, gt::ReturnKind::Word);
GT_DECOMP(0x0880556Cu, gt::game::st_08805078::func_0880556C, gt::ReturnKind::Word);
GT_DECOMP(0x08805C70u, gt::game::st_08805078::func_08805C70, gt::ReturnKind::Word);
