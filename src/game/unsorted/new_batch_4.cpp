// New batch 4: constructor- and destructor-shaped functions the extra seeds made emittable, written as structured C from `tools.disasm` and
// verified by synthetic cases. Each one stores a vtable word at *this, calls one or two base/member functions with `this + offset`, and either
// returns or ends with a tail call (the frame is popped first). The callee-saved register s0 holds `this` for the calls and is put back.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// s0 is callee-saved: the original keeps `this` in it and restores the caller's value.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};

// vtable store, one call with this + first_offset, then a tail call with this + tail_offset (v0 = the call's result).
void destroy_then_tail(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 call_target, u32 first_offset, u32 tail_target, u32 tail_offset) {
    const u32 self = ctx.gpr[4];
    {
        SavedS0 saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, vtable);
        call(rt, ctx, call_target, {self + first_offset});
    }
    tail_call(ctx, tail_target, {self + tail_offset});
}

// vtable store, a call with this + offset, a second vtable store: v0 = the second vtable (a constructor of a derived class).
void construct_in_two_steps(Runtime &rt, AllegrexContext &ctx, u32 first_vtable, u32 call_target, u32 offset, u32 second_vtable) {
    const u32 self = ctx.gpr[4];
    SavedS0 saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    put(rt, self, first_vtable);
    call(rt, ctx, call_target, {self + offset});
    put(rt, self, second_vtable);
    ctx.gpr[2] = second_vtable;
}

// vtable store, two calls with this + offsets, then a tail call with this.
void destroy_two_members_then_tail(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 first_target, u32 first_offset, u32 second_target,
                                   u32 second_offset, u32 tail_target) {
    const u32 self = ctx.gpr[4];
    {
        SavedS0 saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, vtable);
        call(rt, ctx, first_target, {self + first_offset});
        call(rt, ctx, second_target, {self + second_offset});
    }
    tail_call(ctx, tail_target, {self});
}

} // namespace
} // namespace new_batch_4
} // namespace gt::game

#define NEW4(address, name, kind) GT_DECOMP(address, gt::game::new_batch_4::name, gt::ReturnKind::kind)
