// 0x088E7894: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
//
// a0 = self, a1..a3 = arguments, f12 = scale. The object at word(a0) hands +0x148 (a handle) and +0x14C (asked through
// 0x088F8D58), word(a0) itself through 0x088DAF88. The handle's virtual +0x30 gets eight arguments (a1..a3, 0, 0, the
// 0x088F8D58 answer, the 0x088DAF88 answer), then +0x44 gets a1 and the scale times 0x3E8E38E4, then the 0x088F8D58
// answer's +0x1C gets 1, and the function ends in a tail call of that answer's +0x10 with 0, made at the caller's sp
// (the frame's release sits in the `jr $t9` delay slot).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088E7894 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

} // namespace
} // namespace big_088E7894
} // namespace gt::game

