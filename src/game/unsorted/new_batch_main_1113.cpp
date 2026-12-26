// Main-session batch 1113 (30 functions, draft only, unverified). Structured C from tools.disasm.
// Shapes: gt-ops/shapes/shapes_main1113.txt.
//  - 08B247B0, 08B247E4, 08B24818, 08B32EF8: first call on this, then *this = vtable, then tail call on this + offset
//    (v0 = vtable on the tail entry).
//  - 08B27F74, 08A64668: call on this, *this = vtable, return the vtable (v0).
//  - 08B331E4: call on this, zero four fields, return the call's v0.
//  - 08B4AB98: copy the 3-word vector at a2 to a stack local, call 08B4AB04 with the local as a2; return its v0.
//  - 21 pairs 08B4BC24..08B4CCF0: a local filled by `first`, then `second(this, &local)`; return second's v0.
//  - 08BEECE8: *a0 = result of 08BEEC3C(a1, a2, a3); return it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1113 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// Saves $s0 on entry and restores it at scope exit, as the asm's sw/lw of $s0 around the body.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 s0;
    explicit SavedS0(AllegrexContext &c) : ctx(c), s0(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = s0; }
};

// call first(this); *this = vtable (after the call, as in the asm); v0 = vtable; tail call tail(this + tail_offset).
void call_store_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first, u32 vtable, u32 tail, u32 tail_offset) {
    const u32 self = ctx.gpr[4];
    {
        SavedS0 saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        call(rt, ctx, first, {self});
        put(rt, self, vtable);
        ctx.gpr[2] = vtable;
    }
    tail_call(ctx, tail, {self + tail_offset});
}

// The pair shape: first(&local) fills a stack local, then second(this, &local); v0 = second's result.
void local_pair(Runtime &rt, AllegrexContext &ctx, u32 first, u32 second) {
    const u32 self = ctx.gpr[4];
    SavedS0 saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[16] = self;
    const u32 local = ctx.gpr[29];
    call(rt, ctx, first, {local});
    call(rt, ctx, second, {self, local});
}

} // namespace
} // namespace new_batch_main_1113
} // namespace gt::game

#define NEW1113(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1113::name, gt::ReturnKind::kind)
