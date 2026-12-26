// New batch main-session 2126: two functions previous verdicts drafted and found mismatching (08AF623C, 08AFD7B0),
// written from `tools.disasm` as structured C (named locals, `G[n]` only at the call boundary).
// What changed from the old drafts (commits 5793c5ba / 1ddc69dc):
//   0x08AFD7B0  the zero-magnitude exit answers the pointer loaded by `lw v0, 0xD8(s2)` into the points array: the
//               leaf 0x08BBBEC4 (which jumps to 0x08BBBE94) never writes v0, so the original exits with that pointer,
//               not with the record the draft left in v0. On the working path 0x08C45E00 answers its a0 (the frame
//               slot +4) and the three callees after it (0x08C46718 / 0x08BBBECC / 0x08C46508) leave v0 alone.
//   0x08AF623C  transcribed exactly as the asm has it (the verdict's 1173-byte RAM diff kept no argument detail);
//               the +0x9C block table and the +0x98 block-count halfword drive a first pass that marks referenced
//               blocks and a tail pass that packs the unmarked ones.
// Delay slots are read as "before the call / branch"; v0 is the asm's on every exit path. The shapes handed over with
// this batch (/home/andres/repos/gt-ops/shapes/shapes_main2126.txt) give the objects valid memory.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2126 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose v0 / v1 / f0 stay in the context as the callee left them (the original's `jal` then reads them).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).f0;
}

// 0x08AF623C (a0 = the object, a1 = the destination block array, a2 = the source record array, a3 = its count).
// The block table at +0x9C is written per source record's id (first pass, marking ids in the stack bitmap at sp+0x10),
// then the tail pass packs every block whose bit stayed clear into the destination in order; v0 ends as `limit`.

} // namespace
} // namespace new_batch_main_2126
} // namespace gt::game

#define NEW2126(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2126::name, gt::ReturnKind::kind)
