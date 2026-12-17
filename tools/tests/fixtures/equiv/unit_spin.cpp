// Synthetic unit in the recompiler's style (made up, not game code): 0B040000 waits until the word at a0 is zero (a
// spin on memory nothing else writes: on most inputs it never ends) and returns 0. Used by test_equiv_fuzz_runtime.py:
// a long-running original must reject the input, never count as a difference.
#include "psprecomp/runtime.hpp"
#include "generated_units.hpp"
#include <cstdint>

namespace psprecomp {
static const std::uint16_t kEntryIds_recomp_unit_9997[3] = {1u, 0u, 0u};
void recomp_unit_9997_entry(Runtime &rt, AllegrexContext &ctx, std::uint16_t direct_entry_id, GuestMemory::AotFastView &aot_mem) {
    std::uint32_t jump_target = 0u;
    std::uint32_t local_transfers = 0u;
    std::uint32_t local_pc = ctx.pc;
    std::uint32_t entry_id = direct_entry_id;
LOCAL_DISPATCH:
    {
    if (entry_id == 0u) {
        const std::uint32_t entry_delta = local_pc - 0x0B040000u;
        entry_id = (entry_delta < 12u && (entry_delta & 3u) == 0u) ? kEntryIds_recomp_unit_9997[entry_delta >> 2u] : 0u;
    }
    switch (entry_id) {
    case 1u: goto L_0B040000;
    default: break;
    }
    }
    if (local_transfers == 2048u) rt.unsupported(ctx.pc, 0u, "invalid internal function entry");
    else ctx.pc = local_pc;
    return;
L_0B040000:
    ctx.gpr[9] = (aot_mem.aot_load32(ctx.gpr[4] + static_cast<std::uint32_t>(0)));
    {
    ctx.gpr[2] = (0u + 0u);
      if (ctx.gpr[9] != 0u) {
          goto L_0B040000;
      }
      goto L_0B040008;
    }
L_0B040008:
    jump_target = ctx.gpr[31];
    // nop
    local_pc = jump_target;
    if (++local_transfers < 2048u) { entry_id = 0u; goto LOCAL_DISPATCH; }
    ctx.pc = jump_target;
    return;
}
void recomp_unit_9997(Runtime &rt, AllegrexContext &ctx) {
    auto aot_mem = rt.memory().aot_fast_view();
    recomp_unit_9997_entry(rt, ctx, 0u, aot_mem);
}
} // namespace psprecomp
