// New batch main 3562 (draft only, to be verified by formal proof): structured C from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3562_p3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A `jal`: afterwards v0 / v1 / f0 are the callee's.
void call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// The shared shape: first(a0, 0x08CF6ED8) with s0 = a1 and s1 = a0, then a tail call of second(a0, a1) with the originals.
void call_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first, u32 second) {
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = argument;
        ctx.gpr[17] = object;
        call(rt, ctx, first, {object, 0x08CF6ED8u});
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    tail_call(ctx, second, {object, argument});
}

} // namespace

// 0x08B2E030: the 64-bit result of 0x08B2DF58 plus 0x7E90.
void func_08B2E030(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B2DF58u, {});
    }
    const u32 low = ctx.gpr[2];
    const u32 sum = low + 0x7E90u;
    const u32 carry = sum < low ? 1u : 0u;
    ctx.gpr[4] = low;
    ctx.gpr[6] = carry;
    ctx.gpr[2] = sum;
    ctx.gpr[3] += carry;
}

void func_0882A690(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A2A218u, 0x088296FCu); }

// 0x0890F838: 0x0890F664(a0, a1, a3), then the object in a1 gets 0x08AB8774(object, 0) and a tail call of
// 0x08AB8768(object) with f12 = 30.0f.
void func_0890F838(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[6] = ctx.gpr[7];
        ctx.gpr[16] = object;
        call(rt, ctx, 0x0890F664u, {ctx.gpr[4], object, ctx.gpr[6], ctx.gpr[7]});
        call(rt, ctx, 0x08AB8774u, {object, 0u});
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[1] = 0x41F00000u;
    ctx.fpr[12] = 30.0f;
    tail_call(ctx, 0x08AB8768u, {object});
}

void func_08995594(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x089948F4u, 0x089953B4u); }
void func_089A3704(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x089A274Cu, 0x089A34A0u); }
void func_089AB62C(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A76AB4u, 0x089AB2C4u); }
void func_089BEF20(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x089E119Cu, 0x089BEDA0u); }
void func_089CAE00(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A0D868u, 0x089CACF4u); }
void func_089CD66C(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x0899537Cu, 0x089CD580u); }

} // namespace new_batch_main_3562_p3
} // namespace gt::game

#define NEW3562(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3562_p3::name, gt::ReturnKind::kind)
NEW3562(0x0882A690u, func_0882A690, Word);
NEW3562(0x0890F838u, func_0890F838, Word);
NEW3562(0x08995594u, func_08995594, Word);
NEW3562(0x089A3704u, func_089A3704, Word);
NEW3562(0x089AB62Cu, func_089AB62C, Word);
NEW3562(0x089BEF20u, func_089BEF20, Word);
NEW3562(0x089CAE00u, func_089CAE00, Word);
NEW3562(0x089CD66Cu, func_089CD66C, Word);
NEW3562(0x08B2E030u, func_08B2E030, DoubleWord);
