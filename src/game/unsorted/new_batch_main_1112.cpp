// New batch main 1112: 30 small functions drafted from tools.disasm (unverified: the gate runs later).
// Shapes for the synthetic generator: gt-ops/shapes/shapes_main1112.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1112 {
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

// 0x08B2BCA0: func_08B344E0(this), func_08B2BC5C(this), tail func_08B3457C(this); v0 = the second call.

// 0x08AC1130: a3 is a byte moved to t0, the stack block goes in a3; call func_08AC1060.

} // namespace

#define NEW1112(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1112::name, gt::ReturnKind::kind)

} // namespace new_batch_main_1112
} // namespace gt::game
