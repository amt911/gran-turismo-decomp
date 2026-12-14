// Synthetic decompiled body (made up, not game code) equal to unit_reject.cpp's 0B050000. Used by
// test_equiv_fuzz_runtime.py.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include <cstdint>
namespace gt::game::fixture_reject {
void func_0B050000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[8] = 5u;
    if (ctx.gpr[4] == 5u) ctx.gpr[9] = rt.memory().load32(0u);
    ctx.gpr[2] = 0u;
}
}  // namespace gt::game::fixture_reject
