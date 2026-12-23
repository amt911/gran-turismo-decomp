// New batch main 2360: functions drafted by the delegate for the main session (unverified draft; the verifier gates them).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2360 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// --- 184-byte function ------------------------------------------------------------------------------------
}  // namespace
}  // namespace new_batch_main_2360
}  // namespace gt::game

#define NEW2360(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2360::name, gt::ReturnKind::kind)
