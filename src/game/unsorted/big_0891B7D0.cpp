// big functions batch 7: 0x0891B7D0 (2,752 bytes, 688 instructions; a0 = the driver state, a1 = the transform), written by hand from
// `tools.disasm`. Delay slots are read as "before the branch / call". The frame is 0x2E0 and the callees take addresses of its
// blocks, so every block is written where the original writes it. No names: none has evidence beyond the access shapes in the comments.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_common.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0891B7D0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using Runtime = psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call whose v1 and f0 the caller reads too (the original's 64-bit by-value struct returns land there).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

} // namespace
} // namespace big_0891B7D0
} // namespace gt::game

#define BIG0891B7D0(address, name, kind) GT_DECOMP(address, gt::game::big_0891B7D0::name, gt::ReturnKind::kind)
