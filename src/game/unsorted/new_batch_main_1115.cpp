// Main-session batch 1115 (unverified draft, drafted from tools.disasm). Functions that are mostly wrappers:
// a call with a constant, then a tail call with this/the argument; list pushes on the global at 0x08D77350;
// small field stores after one call. Calls pass the argument registers as the asm leaves them; leftovers
// of the callee (a2/a3 or a0/a1 read after a call) are taken from ctx as the callee left them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1115 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08AE64E4 family: func_2E7808(); v0 = func_2D4C5C(name, 0); func_2E782C(); return v0.
void probe_then_result(Runtime &rt, AllegrexContext &ctx, u32 name) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AEB808u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    const u32 result = call(rt, ctx, 0x08AD8C5Cu, {name, 0u});
    call(rt, ctx, 0x08AEB82Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    ctx.gpr[2] = result;
}

// Wrapper: first(this, 0x08CF6ED8), then tail(this, argument).
void const_call_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, first, {self, 0x08CF6ED8u, ctx.gpr[6], ctx.gpr[7]});
    }
    tail_call(ctx, tail, {self, argument, ctx.gpr[6], ctx.gpr[7]});
}

// init(this); then this pushed on the list whose head is the global 0x08D77350; node = this + offset.
void push_onto_list(Runtime &rt, AllegrexContext &ctx, u32 init, u32 offset) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, init, {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    ctx.gpr[4] = 0x08D70000u; // lui $a0, 0xA leaves the high half in a0
    const u32 head = word(rt, 0x08D77350u);
    const u32 node = self + offset;
    put(rt, node + 4u, self);
    put(rt, node, head);
    put(rt, 0x08D77350u, node);
    ctx.gpr[2] = node;
    ctx.gpr[3] = head;
}

// 0x08B77AC8: func_476B00 (no own arguments); v0 is its result.

} // namespace
} // namespace new_batch_main_1115
} // namespace gt::game

#define NEW1115(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1115::name, gt::ReturnKind::kind)
