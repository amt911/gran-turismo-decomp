// Main session batch 892: derived constructors of one form. Every one of them (but 0x089ED504) is the same 16-instruction
// body: run the base constructor with (this, 0x08CF6ED8), then tail-call the real initialiser with (this, the original a1),
// so v0 is the tail call's. They were unreachable with useful inputs before, which is why they come with shapes: a0 must be
// a writable object (the base constructor stores into it) and the object is rebuilt, never read.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_892 {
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

// s0 / s1 saved and restored as the prologue does (both are the only s-registers these bodies touch).
struct Saved {
    AllegrexContext &ctx;
    u32 s0;
    u32 s1;
    explicit Saved(AllegrexContext &c) : ctx(c), s0(c.gpr[16]), s1(c.gpr[17]) {}
    ~Saved() {
        ctx.gpr[16] = s0;
        ctx.gpr[17] = s1;
    }
};

// The shared shape: s0 = a1, s1 = a0, call base(this, 0x08CF6ED8), then a0 = this, a1 = the saved argument, frame popped
// (the original's delay slot) and a tail call. v0 = the tail call's.
void construct_then_forward(Runtime &rt, AllegrexContext &ctx, u32 base, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = argument;
        ctx.gpr[17] = self;
        call(rt, ctx, base, {self, 0x08CF6ED8u});
        ctx.gpr[4] = self;
        ctx.gpr[5] = argument;
    }
    tail_call(ctx, tail, {self, argument});
}

} // namespace
} // namespace new_batch_main_892
} // namespace gt::game

#define NEW892(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_892::name, gt::ReturnKind::kind)
