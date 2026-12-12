// Synthetic decompiled body (made up, not game code) equal to unit_loop.cpp's 0B030000: the running sums of the four
// words at a0, each stored at a1; returns the total. Used by test_equiv_run.py.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include <cstdint>
namespace gt::game::fixture_loop {
void func_0B030000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t source = ctx.gpr[4];
    const std::uint32_t destination = ctx.gpr[5];
    std::uint32_t sum = 0u;
    for (std::uint32_t offset = 0u; offset < 16u; offset += 4u) {
        sum += rt.memory().load32(source + offset);
        rt.memory().store32(destination + offset, sum);
    }
    ctx.gpr[2] = sum;
}
}  // namespace gt::game::fixture_loop
