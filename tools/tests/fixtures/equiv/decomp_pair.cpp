// Synthetic decompiled body (made up, not game code) equal to unit_idioms.cpp's function 0B002000: keeps a0, calls
// 0B000000 with a1, returns the result plus the kept a0. Used by test_equiv_harness.py.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include <cstdint>
namespace gt::game::fixture_pair {
void func_0B002000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
#ifdef FIXTURE_STORE_BEFORE_CALL
    rt.memory().store8(self, 1u);
#endif
#ifdef FIXTURE_WRONG_ARGUMENT
    const GuestResult result = call_guest(rt, ctx, 0x0B000000u, {ctx.gpr[6]}, {});
#else
    const GuestResult result = call_guest(rt, ctx, 0x0B000000u, {ctx.gpr[5]}, {});
#endif
    ctx.gpr[2] = result.v0 + self;
}
}  // namespace gt::game::fixture_pair
