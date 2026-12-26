// New batch (main session 2277): functions that mismatched the original in the gate and are drafted again from
// tools.disasm. Draft-only: not gate-verified yet.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2277 {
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

// What the loader leaves in a register whose `lui` was relocated to the high half of `address` (the carry of a low
// half at or above 0x8000 folded in).
u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

} // namespace
} // namespace new_batch_main_2277
} // namespace gt::game

#define NEW2277(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2277::name, gt::ReturnKind::kind)
