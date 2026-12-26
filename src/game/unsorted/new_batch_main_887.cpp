// Batch main-887 (draft-only, unverified): the epilogue-shaped functions the earlier seeds could not run with useful
// inputs. Every one of them saves s0/ra into a 0x10 frame, does one or two things and then returns or tail-calls; the
// vtable word the asm's lui/addiu pair leaves in v0 is stored at +0 of the object a0 points at, and the first call is
// the base destructor (or the field getter) that runs before it. Inputs: /home/andres/repos/gt-ops/shapes/shapes_main887.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_887 {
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

// The shape of most of this batch: the first call takes this (a0), then the class's vtable is stored at +0 and v0 keeps
// it, because the asm loads it into v0 for that store. v0 is therefore the vtable on this path, not the call's answer.
void store_vtable_after_call(Runtime &rt, AllegrexContext &ctx, u32 first_call, u32 vtable) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, first_call, {self});
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}

// The same, then the frame is popped and the work goes on in a tail call of `tail` with this + `tail_offset`; v0 still
// holds the vtable as the guest code at `tail` starts.
void store_vtable_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first_call, u32 vtable, u32 tail, u32 tail_offset) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, first_call, {self});
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
    tail_call(ctx, tail, {self + tail_offset});
}

} // namespace
} // namespace new_batch_main_887
} // namespace gt::game

#define MAIN887(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_887::name, gt::ReturnKind::kind)
