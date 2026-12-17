// Main-session batch 3561, drafted for the formal proof (tools.equiv). Structured C from tools.disasm.
// Not in this batch: 0x08C7B1E8-0x08C7B238 lie past .text (import stubs, nothing to decompile) and 0x08B35530 is a
// `break 0` trap with no faithful C form.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace new_batch_main_3561_p15 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// 0x08ACCD54 (a1 = object, a3 = a pointer to a word): tail jump into 0x08C7AD78(object[0xB0], object[0xB8], a2, *a3)
// with v0 = object; v0, v1 and f0 are the callee's.
void func_08ACCD54(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 value = word(rt, ctx.gpr[7]);
    const u32 second = word(rt, object + 0xB8u);
    const u32 first = word(rt, object + 0xB0u);
    ctx.gpr[2] = object;
    const GuestResult result = call_guest(rt, ctx, 0x08C7AD78u, {first, second, a2, value}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

} // namespace
} // namespace new_batch_main_3561_p15
} // namespace gt::game

GT_DECOMP(0x08ACCD54u, gt::game::new_batch_main_3561_p15::func_08ACCD54, gt::ReturnKind::Word);
