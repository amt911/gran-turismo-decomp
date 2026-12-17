// New batch main 3562 (draft only, to be verified by formal proof): structured C from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3562 {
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

void func_08824F30(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A76AB4u, 0x08824838u); }

// 0x0890F838: 0x0890F664(a0, a1, a3), then the object in a1 gets 0x08AB8774(object, 0) and a tail call of
// 0x08AB8768(object) with f12 = 30.0f.


} // namespace new_batch_main_3562
} // namespace gt::game

#define NEW3562(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3562::name, gt::ReturnKind::kind)
NEW3562(0x08824F30u, func_08824F30, Word);
