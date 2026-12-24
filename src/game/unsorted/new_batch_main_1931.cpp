// New batch main 1931 (main-session draft, unverified): structured C from tools.disasm.
// The gate has not run on these; the synthetic gate and sabotage decide what stays.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1931 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

} // namespace
} // namespace new_batch_main_1931
} // namespace gt::game

#define NEW1931(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1931::name, gt::ReturnKind::kind)
