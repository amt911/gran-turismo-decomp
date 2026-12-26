// Main-session batch 1818 (draft, UNVERIFIED): functions written by hand from `tools.disasm` as structured C, started
// from batch 1792 (commit 71ecfd10) and repaired against the asm. Delay slots are read as "before the branch / call",
// `v0` ends as the asm leaves it on every exit path, and every callee-saved register the original keeps a value in
// stays untouched: the work lives in C++ locals, never in ctx.gpr[16..23], so nothing has to be saved or restored.
// No names: none has evidence beyond what its comment says.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1818 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A `jal`: afterwards v0 holds the callee's result, as the instruction after the call sees it.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

} // namespace

#define NEW1818(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1818::name, gt::ReturnKind::kind)

} // namespace new_batch_main_1818
} // namespace gt::game
