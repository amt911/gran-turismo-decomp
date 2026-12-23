// New batch main-1763 (main-session batch 1763). Structured C from tools.disasm, drafted by a fast model, unverified:
// the scripts verify it later. 0x08A63A6C is a redraft of the batch-1621 body, which mismatched in the gate: the calls now
// carry back v1 and f0 (a1 too, as the callee leaves it) instead of only v0, the loop-condition delay slot's a1 = self
// reaches the element virtuals, and the indirect calls leave v0 = the element's vtable, v1 = the slot's target, as the asm's
// `lw v0, 0(a0); lw v1, N(v0); jalr v1` does (0x08A63A6C 240 bytes).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1763 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A call with the registers as they stand: v0 / v1 / f0 back as the callee left them, and a1 too (the next callee reads
// it when the asm does not set it again).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}

}  // namespace
}  // namespace new_batch_main_1763
}  // namespace gt::game

#define NEW1763(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1763::name, gt::ReturnKind::kind)
