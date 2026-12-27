// Synthetic unit in the recompiler's style (made up, not game code): 0B060000 returns whether a0 < a0 + 1, both signed, which is
// false for the largest integer: the PSP's sum wraps. Used by test_equiv_fuzz_runtime.py.
#include "psprecomp/runtime.hpp"
#include "generated_units.hpp"
#include <cstdint>

namespace psprecomp {
static const std::uint16_t kEntryIds_recomp_unit_9995[4] = {1u, 0u, 0u, 0u};
void recomp_unit_9995_entry(Runtime &rt, AllegrexContext &ctx, std::uint16_t direct_entry_id, GuestMemory::AotFastView &aot_mem) {
    std::uint32_t jump_target = 0u;
    std::uint32_t local_transfers = 0u;
    std::uint32_t local_pc = ctx.pc;
    std::uint32_t entry_id = direct_entry_id;
LOCAL_DISPATCH:
    {
    if (entry_id == 0u) {
        const std::uint32_t entry_delta = local_pc - 0x0B060000u;
        entry_id = (entry_delta < 16u && (entry_delta & 3u) == 0u) ? kEntryIds_recomp_unit_9995[entry_delta >> 2u] : 0u;
    }
    switch (entry_id) {
    case 1u: goto L_0B060000;
    default: break;
    }
    }
    if (local_transfers == 2048u) rt.unsupported(ctx.pc, 0u, "invalid internal function entry");
    else ctx.pc = local_pc;
    return;
L_0B060000:
    ctx.gpr[8] = (ctx.gpr[4] + 1u);
    ctx.gpr[2] = static_cast<std::int32_t>(ctx.gpr[4]) < static_cast<std::int32_t>(ctx.gpr[8]) ? 1u : 0u;
    jump_target = ctx.gpr[31];
    // nop
    local_pc = jump_target;
    if (++local_transfers < 2048u) { entry_id = 0u; goto LOCAL_DISPATCH; }
    ctx.pc = jump_target;
    return;
}
void recomp_unit_9995(Runtime &rt, AllegrexContext &ctx) {
    auto aot_mem = rt.memory().aot_fast_view();
    recomp_unit_9995_entry(rt, ctx, 0u, aot_mem);
}
} // namespace psprecomp
