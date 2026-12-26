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

} // namespace
} // namespace new_batch_main_334
} // namespace gt::game

#define MAIN334(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_334::name, gt::ReturnKind::kind)
