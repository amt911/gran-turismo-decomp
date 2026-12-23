// 0x08918498: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
//
// a0 = a table of cameras (the pointer for index a1 is the word at a0 + 8 + 4 * a1), a2 = a world position (three floats),
// a3 = the output (two floats). The position goes through the camera's view matrix (0x08927A88 + 0x08B4A774) and its
// projection (0x08928D74 + 0x08B4A774) and, in front of the camera (clip z >= 0), lands in the 0..1 screen square at
// a3; behind it a3 gets zeros and v0 is 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08918498 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call that sets the argument registers on the caller too, as the original's `addu $aN` do, and keeps v0.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

} // namespace
} // namespace big_08918498
} // namespace gt::game

