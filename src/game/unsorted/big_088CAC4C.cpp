// Big function 0x088CAC4C (draft from the equivalence fuzzer's pool, fixed against the asm; verified by synthetic cases).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088CAC4C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


// A guest call; afterwards `v0` holds its result, as after the original's `jal` (a callee that never writes v0
// leaves it what it was called with, and call_guest does the same).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12-$f19 and a float result in $f0; v0, v1 and f0 land in the context as after
// the original's `jal`.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Copies the four floats of one frame slot block to another (the original's lwc1/swc1 runs).
void copy_quad(Runtime &rt, u32 from, u32 to) {
    for (u32 i = 0u; i < 4u; ++i) put_float(rt, to + 4u * i, float_at(rt, from + 4u * i));
}

} // namespace
} // namespace big_088CAC4C
} // namespace gt::game

#define BIG088CAC4C(address, name, kind) GT_DECOMP(address, gt::game::big_088CAC4C::name, gt::ReturnKind::kind)
