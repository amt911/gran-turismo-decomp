// Structured rewrites of functions from 088DF790 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DF790_r2299 {

using namespace gt::game::structured;

namespace {

// The FPU operations with the asm's operand order: a NaN operand comes back quieted, the first operand's first.
static bool nan_operand_r2299(float a, float b, float &out) {
    if (a != a) { out = float_of(bits_of(a) | 0x00400000u); return true; }
    if (b != b) { out = float_of(bits_of(b) | 0x00400000u); return true; }
    return false;
}
static float fadd_r2299(float a, float b) { float out; return nan_operand_r2299(a, b, out) ? out : a + b; }
static float fsub_r2299(float a, float b) { float out; return nan_operand_r2299(a, b, out) ? out : a - b; }
static float fdiv_r2299(float a, float b) { float out; return nan_operand_r2299(a, b, out) ? out : a / b; }
static float fmul_r2299(float a, float b) { float out; return nan_operand_r2299(a, b, out) ? out : psp_mul(a, b); }

} // namespace

// self = object, value = a1: when +0x5D0 or +0x5D4 is zero, locks and unlocks +0x5E8 and re-reads +0x5D4; then
// tail-calls 0x088F9E38(word at +0x5D4, value) with that word also in v0.
void func_088E0B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 member = self + 0x5E8u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        // The caller's s2, s1, s0 and ra: the callees find them in the dead stack.
        const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        if (word(rt, self + 0x5D0u) == 0u || word(rt, self + 0x5D4u) == 0u) {
            call(rt, ctx, 0x08B344E0u, {member});
            call(rt, ctx, 0x08B3457Cu, {member});
        }
        target = word(rt, self + 0x5D4u);
    }
    give(ctx, target);
    tail_call(ctx, 0x088F9E38u, {target, value});
}

} // namespace st_088DF790_r2299
} // namespace gt::game

GT_DECOMP(0x088E0B78u, gt::game::st_088DF790_r2299::func_088E0B78, gt::ReturnKind::Word);
