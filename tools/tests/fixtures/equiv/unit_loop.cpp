// Synthetic unit in the recompiler's style (made up, not game code): 0B030000 adds the four words at a0 up and stores
// each running sum at a1, a pointer loop whose exit compares two registers, as the recompiler writes a counted loop
// (the branch condition held in `branch_taken` across the delay slot). Used by test_equiv_extract.py and
// test_equiv_run.py.
#include "psprecomp/runtime.hpp"
#include "generated_units.hpp"
#include <cstdint>

namespace psprecomp {
static const std::uint16_t kEntryIds_recomp_unit_9998[4] = {1u, 0u, 0u, 0u};
void recomp_unit_9998_entry(Runtime &rt, AllegrexContext &ctx, std::uint16_t direct_entry_id, GuestMemory::AotFastView &aot_mem) {
    std::uint32_t jump_target = 0u;
    std::uint32_t local_transfers = 0u;
    std::uint32_t local_pc = ctx.pc;
    std::uint32_t entry_id = direct_entry_id;
LOCAL_DISPATCH:
    {
    if (entry_id == 0u) {
        const std::uint32_t entry_delta = local_pc - 0x0B030000u;
        entry_id = (entry_delta < 16u && (entry_delta & 3u) == 0u) ? kEntryIds_recomp_unit_9998[entry_delta >> 2u] : 0u;
    }
    switch (entry_id) {
    case 1u: goto L_0B030000;
    default: break;
    }
    }
    if (local_transfers == 2048u) rt.unsupported(ctx.pc, 0u, "invalid internal function entry");
    else ctx.pc = local_pc;
    return;
L_0B030000:
    ctx.gpr[8] = (ctx.gpr[4] + static_cast<std::uint32_t>(16));
    ctx.gpr[2] = (0u + 0u);
    goto L_0B030008;
L_0B030008:
    ctx.gpr[9] = (aot_mem.aot_load32(ctx.gpr[4] + static_cast<std::uint32_t>(0)));
    ctx.gpr[4] = (ctx.gpr[4] + static_cast<std::uint32_t>(4));
    ctx.gpr[2] = (ctx.gpr[2] + ctx.gpr[9]);
    ctx.gpr[5] = (ctx.gpr[5] + static_cast<std::uint32_t>(4));
    { const bool branch_taken = ctx.gpr[4] != ctx.gpr[8];
    aot_mem.aot_store32(ctx.gpr[5] + static_cast<std::uint32_t>(-4), ctx.gpr[2]);
      if (branch_taken) {
          goto L_0B030008;
      }
      goto L_0B030020;
    }
L_0B030020:
    jump_target = ctx.gpr[31];
    // nop
    local_pc = jump_target;
    if (++local_transfers < 2048u) { entry_id = 0u; goto LOCAL_DISPATCH; }
    ctx.pc = jump_target;
    return;
}
void recomp_unit_9998(Runtime &rt, AllegrexContext &ctx) {
    auto aot_mem = rt.memory().aot_fast_view();
    recomp_unit_9998_entry(rt, ctx, 0u, aot_mem);
}
} // namespace psprecomp
