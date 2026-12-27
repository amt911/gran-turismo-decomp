// Synthetic decompiled body (made up, not game code) equal to unit_wrap.cpp's 0B060000 as the game's build compiles it
// (-fwrapv: a signed sum wraps). Used by test_equiv_fuzz_runtime.py.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include <cstdint>
namespace gt::game::fixture_wrap {
void func_0B060000(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    const auto number = static_cast<std::int32_t>(ctx.gpr[4]);
    ctx.gpr[8] = ctx.gpr[4] + 1u;
    ctx.gpr[2] = number < number + 1 ? 1u : 0u;
}
}  // namespace gt::game::fixture_wrap
