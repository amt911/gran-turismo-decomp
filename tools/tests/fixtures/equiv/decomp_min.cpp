// Synthetic decompiled file (made up, not game code) in the style of src/game/unsorted: helpers in an anonymous
// namespace, a GuestFrame, a call through call_guest and a registration macro. Used by test_equiv_headers.py.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cstdint>
namespace gt::game {
namespace fixture_min {
namespace {
using namespace gt::game::hot;
using u32 = std::uint32_t;
#define load8(address) rt.memory().load8(address)
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
}  // namespace
void func_0B000000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    put(rt, frame.at(4u), word(rt, self + 8u) + load8(self));
    call_set(rt, ctx, 0x0B000100u, {self, frame.at(4u)});
}
}  // namespace fixture_min
}  // namespace gt::game
#define FIX(address, name, kind) GT_DECOMP(address, gt::game::fixture_min::name, gt::ReturnKind::kind)
FIX(0x0B000000u, func_0B000000, Word);
