// New batch (main session 2396): one function requeued after it mismatched the gate, written as structured C from
// `tools.disasm`. Draft only: the differential gate decides whether it lands.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2396 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0, v1, f0 and a1 hold what the callee left, as after the original's `jal` (the next
// call can read the a1 a callee leaves behind).
u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
// The same for a `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address.
u32 call_target(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments);
}

} // namespace
} // namespace new_batch_main_2396
} // namespace gt::game

#define NEW2396(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2396::name, gt::ReturnKind::kind)
