// New batch main-1575 (30 functions, unverified draft). Phase A functions, structured C from tools.disasm.
// All 30 share one shape: a1 points at a word `object`; a null object gives 0. Otherwise `prepared` = pre(a0, a1),
// then the result is 1 when 0x08A76F20(object, prepared) is nonzero, else 0. A nonzero result also calls 0x08A5BAD8(a0, *a1)
// and returns 1. Only the `pre` callee differs per function.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1575 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The shared shape (asm: 0x08974...-0x08974828 pattern, identical in all 30). Arguments are read once at entry.
void guarded_pair(Runtime &rt, AllegrexContext &ctx, u32 pre) {
    GuestFrame frame(ctx, 0x10u);
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 object = word(rt, a1);
    if (object == 0u) {
        ctx.gpr[2] = 0u;
    } else {
        // pre(a0, a1) first; its result is the second argument of 0x08A76F20(object, result).
        const u32 prepared = call(rt, ctx, pre, {a0, a1});
        const u32 ok = call(rt, ctx, 0x08A76F20u, {object, prepared});
        if (ok == 0u) {
            ctx.gpr[2] = 0u;
        } else {
            // The delay slot of this call loads *a1 (a1 is still the entry value in the asm).
            call(rt, ctx, 0x08A5BAD8u, {a0, word(rt, a1)});
            ctx.gpr[2] = 1u;
        }
    }
}

} // namespace

// 0x089E0FEC: pre = 0x089DF9F0.
// 0x089E5A44: pre = 0x089E4D54.

} // namespace new_batch_main_1575
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1575::name, gt::ReturnKind::kind)
