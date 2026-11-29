// New batch main-2666 (drafted by hand from tools.disasm; unverified until the verdict gate).
// Structured C for the functions of the batch; each one is compared by the gate before it counts as decompiled.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2666 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08A0F5D4 (a0 = a mode, a1 = a selector): an initialisation pair. mode 1 with selector 0xFFFF runs the big init:
// 0x08A92114 with six arguments (the last two in t0 / t1), 0x08B28DCC, 0x08B2095C, 0x0897D534, then six statistic
// strings formatted by 0x08C14850 from the 64-bit constants at 0x08C8E110..0x08C8E13C into the frame.
// mode 1 with another selector returns 0xFFFF. mode 0 with 0xFFFF tail-calls 0x08B28DC4 with the state 0x08CF61B0;
// every other combination returns 0xFFFF. v0 = the last callee's result on the init path.

} // namespace
} // namespace new_batch_main_2666
} // namespace gt::game

#define NEW2666(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2666::name, gt::ReturnKind::kind)
