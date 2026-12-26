// Big function 0x08A09824 (a0 = self, f12 = position, clamped to [0, 1]): inserts the position into the knot vector at
// self+0xE8 (a vector of floats: begin, end), builds a temporary vector of rows * (knots + 1) 16-byte entries with the
// matching row duplicated, and assigns it to the vector at self+0x100. rows = the size of the vector at self+0xF4 plus
// one; the old knot count + 1 is the source's row length, the new one the destination's. A position that falls in a
// knot interval is inserted at that index (s7), a position past the last knot but not above 1.0 is appended.
// The a1 register is what the previous call left (the byte count after the allocation, the fill's total after it).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A09824 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: the argument registers are set as the original sets them (what the call does not pass keeps the
// value the context holds); afterwards v0 / v1 / f0 / a1 are the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

} // namespace

// 0x08B26EB8 (a0 = pool of 16-byte nodes, a1 = order, a2 = size): takes the order's block, splits it down while the
// size needs it, then relinks the first `order` lists sorted by (log, rank) and writes each node's path bits.
} // namespace big_08A09824
} // namespace gt::game

