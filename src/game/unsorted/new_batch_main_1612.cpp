// New batch main-1612 (draft, unverified): 31 small functions of the 0x08A8xxxx-0x08AAFxxx and 0x08A9Bxxx groups.
// Two shapes: (a) a wrapper that calls `first(this, 0x08CF6ED8)` and then tail-calls `tail(this, a1)`; (b) the
// constructors/setters that call one function and then store a vtable word (and a byte or float) at this.
// The B-family (0x08A9BBF0..0x08A9BD70) calls two functions on this + 0x4C and returns this + offset.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1612 {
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

// The second argument the wrappers pass to their first call (lui/addiu pair at the function start).
constexpr u32 kTableArgument = 0x08CF6ED8u;

// Saves s0 and s1 on entry and restores them on scope exit, as the asm does before the jump or the return.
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

// `first(this, K)`, the result discarded; then the frame is popped and `tail(this, a1)` is jumped to. v0 is the tail's answer.
void probe_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        SavedPair saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = argument;
        ctx.gpr[17] = self;
        call(rt, ctx, first, {self, kTableArgument});
    }
    tail_call(ctx, tail, {self, argument});
}

// a0 = this: s0 = this + 0x4C; two calls with s0; v0 = this + offset.
void member_calls_then_offset(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 self = ctx.gpr[4];
    {
        SavedPair saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        const u32 member = self + 0x4Cu;
        ctx.gpr[16] = member;
        ctx.gpr[17] = self;
        call(rt, ctx, 0x08B344E0u, {member});
        call(rt, ctx, 0x08B3457Cu, {member});
    }
    ctx.gpr[2] = self + offset;
}

} // namespace
} // namespace new_batch_main_1612
} // namespace gt::game

#define NEW1612(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1612::name, gt::ReturnKind::kind)
