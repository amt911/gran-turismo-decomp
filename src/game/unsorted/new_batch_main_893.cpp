// New batch main 893 (main session): thunks/trampolines, structured C from tools.disasm.
// Comparable by synthetic cases (likely): every function here fills a slot from a named global and then hands
// the same object to a nearby worker; a0 is a pointer to the slot, a1 the object. Before registering: run the
// four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_893 {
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

// The thunks: the entry a0 / a1 are kept in s1 / s0, the named global is stored through a0 by `first`, the frame
// pops in the jump's delay slot and the work goes on in a tail call that gets the entry a0 / a1 back.
void reset_global_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first, u32 tail) {
    const u32 slot = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, first, {slot, 0x08CF6ED8u});
    }
    tail_call(ctx, tail, {slot, object});
}

} // namespace
} // namespace new_batch_main_893
} // namespace gt::game

#define NEWM893(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_893::name, gt::ReturnKind::kind)
