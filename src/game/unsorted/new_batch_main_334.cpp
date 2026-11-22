// New functions, main session batch 334. One module-initialiser whose shape no captured route took:
// 0x089675C8 is 985 instructions because it registers 71 static entries one by one with the same four-argument call,
// so the body is written here as the loop it is (the only per-entry data is a description string; the entry
// address, the frame slot and the two-word payload all step by a constant). Written from tools.disasm.
//
// Synthetic cases only reach the early returns: the body needs a0 == 1 and a1 == 0xFFFF, and the shape grammar only
// describes pointer arguments, not constants, so the generator cannot be told to build those. The body is checked
// against the asm by hand instead (see the comment on the function).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_334 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The 71 description strings handed to 0x08BE8E0C as a1, in the original's registration order (a packed blob from
// 0x08CA24C4 to 0x08CA2848; the uneven gaps are the string lengths). The table is outside the function body: the
// disassembly of the function shows each of these addresses as an `addiu` resolution ([LO]) of its own block.
constexpr u32 kDescriptions[71] = {
    0x08CA24C4u, 0x08CA24CCu, 0x08CA24D8u, 0x08CA24E4u, 0x08CA24F0u, 0x08CA24FCu, 0x08CA2510u, 0x08CA2520u,
    0x08CA2530u, 0x08CA2540u, 0x08CA2550u, 0x08CA2560u, 0x08CA2570u, 0x08CA2580u, 0x08CA2588u, 0x08CA2594u,
    0x08CA2598u, 0x08CA259Cu, 0x08CA25A4u, 0x08CA25ACu, 0x08CA25B8u, 0x08CA25C0u, 0x08CA25C8u, 0x08CA25D8u,
    0x08CA25E8u, 0x08CA25F8u, 0x08CA2608u, 0x08CA2618u, 0x08CA2620u, 0x08CA2628u, 0x08CA2634u, 0x08CA2644u,
    0x08CA2654u, 0x08CA2664u, 0x08CA2674u, 0x08CA2684u, 0x08CA2694u, 0x08CA26A4u, 0x08CA26B4u, 0x08CA26C4u,
    0x08CA26D0u, 0x08CA26DCu, 0x08CA26E8u, 0x08CA26F8u, 0x08CA2708u, 0x08CA2714u, 0x08CA2720u, 0x08CA2730u,
    0x08CA2740u, 0x08CA2754u, 0x08CA2768u, 0x08CA2778u, 0x08CA2784u, 0x08CA2790u, 0x08CA2798u, 0x08CA27A0u,
    0x08CA27A8u, 0x08CA27B4u, 0x08CA27BCu, 0x08CA27C4u, 0x08CA27D0u, 0x08CA27D8u, 0x08CA27E8u, 0x08CA27FCu,
    0x08CA2808u, 0x08CA2810u, 0x08CA281Cu, 0x08CA2824u, 0x08CA2830u, 0x08CA283Cu, 0x08CA2848u,
};

// 0x089675C8 (a0 = mode, a1 = key): the module initialiser, two modes behind the key 0xFFFF.
//   mode 1: initialises the three static locks at 0x08CF3F40, 0x08CF3F18, 0x08CF3EF0 through 0x08B28DCC (a thunk to
//   0x08B344B0, which zeroes +0x20 / +0x24 and tail-calls the LwMutex create import — src/core/thunks.cpp,
//   hot_batch_83.cpp), stores two descriptor blocks (0x08A92114 fills five words at 0x08CF3A64 with a1, a3, t0, t1 and
//   a zero, 0x0897D534 fills four at 0x08CF3A54 with a1..a3 and a zero), then registers 71 entries.
//   Every other mode/key combination returns 0xFFFF and has touched nothing, except mode 0 with the right key, which
//   runs the same three locks in the reverse order through 0x08B28DC4 (a thunk to the one-argument import stub
//   0x08C7AA38; the reverse order and the callers that use it while tearing a structure down say it is the LwMutex
//   counterpart of the create above) and tail-calls it for the third.
// The registration block, one block per entry in the original: entry k gets a0 = 0x08CF3EE0 - 0x10*k (its 0x10-byte
// structure at 0x08CF3A80..0x08CF3EE0), a1 = its description, a3 = 0x08CF3A54 (the descriptor above), and a2 pointing
// at its own two words on the frame (sp + 0x230 - 8*k, filled from the read-only table at 0x08C8B85C - 8*k). Consumed
// by 0x08BE8E0C (node initialiser, src/game/unsorted/hot_batch_59.cpp: name at +0, the pair at +4 / +8, zero at
// +0xC, then its per-type tail call).
// v0: 0xFFFF on every early return, otherwise the last call's result (the tail callee's on mode 0).
void func_089675C8(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kKey = 0xFFFFu;
    constexpr u32 kEntryCount = 71u;
    constexpr u32 kFirstEntry = 0x08CF3EE0u;  // the entry structures, stepping down by 0x10
    constexpr u32 kFirstPair = 0x08C8B85Cu;   // the two-word payloads, stepping down by 8
    constexpr u32 kFirstSlot = 0x230u;        // where the payload is staged on this frame, stepping down by 8
    constexpr u32 kRegistry = 0x08CF3A54u;
    const u32 mode = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x250u);
        if (mode == 1u) {
            if (key != kKey) {
                ctx.gpr[2] = kKey;
                return;
            }
            call(rt, ctx, 0x08B28DCCu, {0x08CF3F40u});
            call(rt, ctx, 0x08B28DCCu, {0x08CF3F18u});
            call(rt, ctx, 0x08B28DCCu, {0x08CF3EF0u});
            call(rt, ctx, 0x08A92114u, {0x08CF3A64u, 0x08CA24BCu, 0xF0u, 0x08965B9Cu, 0x0896D650u, 0x08965BC0u});
            call(rt, ctx, 0x0897D534u, {kRegistry, 0x08CA24BCu, 0x0896C068u, 0x0896BA78u});
            for (u32 index = 0u; index < kEntryCount; ++index) {
                const u32 source = kFirstPair - 8u * index;
                const u32 stage = frame.at(kFirstSlot - 8u * index);
                put(rt, stage, word(rt, source));
                put(rt, stage + 4u, word(rt, source + 4u));
                call(rt, ctx, 0x08BE8E0Cu,
                     {kFirstEntry - 16u * index, kDescriptions[index], stage, kRegistry});
            }
            return;
        }
        if (mode != 0u || key != kKey) {
            ctx.gpr[2] = kKey;
            return;
        }
        call(rt, ctx, 0x08B28DC4u, {0x08CF3EF0u});
        call(rt, ctx, 0x08B28DC4u, {0x08CF3F18u});
    }
    tail_call(ctx, 0x08B28DC4u, {0x08CF3F40u});
}

} // namespace
} // namespace new_batch_main_334
} // namespace gt::game

#define MAIN334(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_334::name, gt::ReturnKind::kind)
MAIN334(0x089675C8u, func_089675C8, Word);
