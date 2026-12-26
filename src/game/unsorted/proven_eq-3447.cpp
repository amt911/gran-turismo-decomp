// New batch main-3447 (draft for the equivalence proof). Phase A functions, structured C from tools.disasm.
// Shape of all 20 functions: a 16-instruction frame saves a0 (s1) and a1 (s0); the first call is F(a0, 0x08CF6ED8) with
// the constant in the lui/addiu pair; the frame is popped and the function tail-calls G(a0, a1) with the original arguments.
// v0 is the first call's result on the way out.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3447 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// s0 and s1 as the caller had them; the epilogue restores both before the tail call.
struct SavedPair {
    AllegrexContext &ctx;
    u32 s0;
    u32 s1;
    explicit SavedPair(AllegrexContext &c) : ctx(c), s0(c.gpr[16]), s1(c.gpr[17]) {}
    ~SavedPair() {
        ctx.gpr[16] = s0;
        ctx.gpr[17] = s1;
    }
};

// v0 = F(a0, 0x08CF6ED8); then G(a0, a1) with the entry values of a0 and a1.
void call_then_tail_pair(Runtime &rt, AllegrexContext &ctx, u32 first_call, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 result;
    {
        SavedPair saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = argument;
        ctx.gpr[17] = self;
        result = call(rt, ctx, first_call, {self, 0x08CF6ED8u});
    }
    ctx.gpr[2] = result;
    tail_call(ctx, tail, {self, argument});
}

}  // namespace
}  // namespace new_batch_main_3447
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3447::name, gt::ReturnKind::kind)
