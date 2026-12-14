// Synthetic unit in the recompiler's style (made up, not game code): 0B050000 returns 0, and when a0 is 5 it first loads
// from address 0, outside RAM, so every input that takes that branch is rejected. Used by test_equiv_fuzz_runtime.py:
// a branch side only rejected inputs take must not count as covered.
#include "psprecomp/runtime.hpp"
#include "generated_units.hpp"
#include <cstdint>

namespace psprecomp {
static const std::uint16_t kEntryIds_recomp_unit_9996[5] = {1u, 0u, 0u, 0u, 0u};
void recomp_unit_9996_entry(Runtime &rt, AllegrexContext &ctx, std::uint16_t direct_entry_id, GuestMemory::AotFastView &aot_mem) {
    std::uint32_t jump_target = 0u;
    std::uint32_t local_transfers = 0u;
    std::uint32_t local_pc = ctx.pc;
    std::uint32_t entry_id = direct_entry_id;
LOCAL_DISPATCH:
    {
    if (entry_id == 0u) {
        const std::uint32_t entry_delta = local_pc - 0x0B050000u;
        entry_id = (entry_delta < 20u && (entry_delta & 3u) == 0u) ? kEntryIds_recomp_unit_9996[entry_delta >> 2u] : 0u;
    }
    switch (entry_id) {
    case 1u: goto L_0B050000;
    default: break;
    }
    }
    if (local_transfers == 2048u) rt.unsupported(ctx.pc, 0u, "invalid internal function entry");
    else ctx.pc = local_pc;
    return;
L_0B050000:
    ctx.gpr[8] = (0u + 5u);
    {
    ctx.gpr[2] = (0u + 0u);
      if (ctx.gpr[4] == ctx.gpr[8]) {
          goto L_0B05000C;
      }
      goto L_0B050010;
    }
L_0B05000C:
    ctx.gpr[9] = (aot_mem.aot_load32(0u + static_cast<std::uint32_t>(0)));
L_0B050010:
    jump_target = ctx.gpr[31];
    // nop
    local_pc = jump_target;
    if (++local_transfers < 2048u) { entry_id = 0u; goto LOCAL_DISPATCH; }
    ctx.pc = jump_target;
    return;
}
void recomp_unit_9996(Runtime &rt, AllegrexContext &ctx) {
    auto aot_mem = rt.memory().aot_fast_view();
    recomp_unit_9996_entry(rt, ctx, 0u, aot_mem);
}
} // namespace psprecomp
