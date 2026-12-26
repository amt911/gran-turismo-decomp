// New batch (main session 461): functions earlier drafts mismatched in the gate or left untouched, rewritten by hand from
// `tools.disasm`. DRAFT ONLY — nothing here has been through the differential gate yet.
//
//  0x089006DC  constructor: three vtable words, then one member constructor per sub-object, then a tail call. The earlier
//              draft (commit 4428e4c) omitted the func_08BA1BA8(object + 0x10) call, which is the one that sets the
//              function-local static behind 0x08D75498 / 0x08D75C68 — the gate's whole RAM difference.
//  0x08AFFECC  quaternion/matrix update of a node: reads bit 0 of the halfword +0xE2, builds a rotation from the
//              quaternion at +0xB0, multiplies it into the two quaternions the engine hands back, then picks the child
//              0x08B03124 returns with the smallest +4 and composes the result with +0x20.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_461 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with a0-a3 (then t0-t3) set like the original's `jal`, and the float arguments in f12 upwards. The
// callee's v0, v1 and f0 are the caller's afterwards, as after the `jal` (the context holds them too).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, address, arguments).v0;
}

} // namespace
} // namespace new_batch_main_461
} // namespace gt::game

#define NEW461(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_461::name, gt::ReturnKind::kind)
