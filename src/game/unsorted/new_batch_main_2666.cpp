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
void func_08A0F5D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[4];
    const u32 selector = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const u32 sp = frame.at(0u);
    ctx.gpr[2] = 1u;
    if (mode == 1u) {
        if (selector != 0xFFFFu) {
            ctx.gpr[2] = 0xFFFFu;
            return;
        }
        call(rt, ctx, 0x08A92114u, {0x08CF612Cu, 0x08CA96B4u, 0x78u, 0x08A0F050u, 0x08A11700u, 0x08A0F074u});
        call(rt, ctx, 0x08B28DCCu, {0x08CF61B0u});
        call(rt, ctx, 0x08B2095Cu, {0x08CF61A8u, 0x08C8E004u, 0x10u});
        call(rt, ctx, 0x0897D534u, {0x08CF611Cu, 0x08CA96B4u, 0x08A101D8u, 0x08A10194u});
        static constexpr u32 kValues[] = {0x08C8E138u, 0x08C8E130u, 0x08C8E128u,
                                          0x08C8E120u, 0x08C8E118u, 0x08C8E110u};
        static constexpr u32 kDestinations[] = {0x08CF6198u, 0x08CF6188u, 0x08CF6178u,
                                                0x08CF6168u, 0x08CF6158u, 0x08CF6148u};
        static constexpr u32 kFormats[] = {0x08CA96BCu, 0x08CA96CCu, 0x08CA96D4u,
                                           0x08CA9604u, 0x08CA96E4u, 0x08CA96FCu};
        static constexpr u32 kSlots[] = {0x28u, 0x20u, 0x18u, 0x10u, 0x8u, 0x0u};
        for (unsigned i = 0; i < 6u; ++i) {
            put(rt, sp + kSlots[i], word(rt, kValues[i]));
            put(rt, sp + kSlots[i] + 4u, word(rt, kValues[i] + 4u));
            call(rt, ctx, 0x08C14850u, {kDestinations[i], kFormats[i], sp + kSlots[i], 0x08CF611Cu});
        }
        return;
    }
    if (mode == 0u && selector == 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        tail_call(ctx, 0x08B28DC4u, {0x08CF61B0u});
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
}

} // namespace
} // namespace new_batch_main_2666
} // namespace gt::game

#define NEW2666(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2666::name, gt::ReturnKind::kind)
NEW2666(0x08A0F5D4u, func_08A0F5D4, Word);
