// Synthetic decompiled body (made up, not game code) equal to unit_spin.cpp's 0B040000: waits for the word at a0 to be
// zero, returns 0. Used by test_equiv_fuzz_runtime.py.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include <cstdint>
namespace gt::game::fixture_spin {
void func_0B040000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    while (rt.memory().load32(ctx.gpr[4]) != 0u) {
    }
    ctx.gpr[9] = 0u;
    ctx.gpr[2] = 0u;
}
}  // namespace gt::game::fixture_spin
