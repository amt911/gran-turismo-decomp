// Hot batch 72: finishes more members of the shape families of batches 59 and 66 (call probe over every function of up to 70 instructions
// not yet decompiled, run on the five routes with --decomp off, as in batches 57-71 (probe logs of batch 70; batch 71's functions excluded); the reached ones grouped by instruction shape with
// `tools.shapes`). The instruction shape hides the immediates and the call targets, so every member was compared with its family's
// template word by word: the words that differ are only the relocated constants (the lui / addiu / lw of a static address) and the jal / j
// target, never a stack offset, a field offset or a register. The constants and call targets were then read from each member's own words
// (the generated code only gave the relocation; it was not copied) and the jal / j targets checked against the raw word (target * 4 + the
// load base 0x08804000). The members are straight-line code (no branch): there is no untaken path to check against the asm.
// Rows generated with tools.family_members (--cpp) and re-read with --check against the words. Their classes aren't known yet, so they keep their addresses as names.
//
// Families (the implementation is the one of the earlier batch, with this member's constants):
//  - "pair call A" (18 instructions, batch 66): copies the pair at a static address and the pair a2 points to to the stack and calls a worker;
//  - "pair call B" (23 instructions, batch 66): the same with a3's pair as well;
// (Left for a later batch: the rest of these two families, the init-handle and node-initialiser families.)
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3): the ones it leaves alone keep
// the caller's value, which call_guest copies from ctx.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace hot_batch_72 {
namespace {

using namespace gt::game::hot;

// Pair call A: copies the pair at `pairs` (static) to frame+0 and the pair a2 points to to frame+8, then calls `callee`
// (a0, a1, &frame[0], &frame[8], t0 = a2[0], t1 = a2[1], t2 = pairs[1], t3 as it was); v0 = its result.
void pair_call_a(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t pairs, std::uint32_t callee) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t source = ctx.gpr[6];
    const std::uint32_t arg_hi = word(rt, source + 4u), arg_lo = word(rt, source);
    const std::uint32_t static_hi = word(rt, pairs + 4u), static_lo = word(rt, pairs);
    put(rt, frame.at(12u), arg_hi);
    put(rt, frame.at(8u), arg_lo);
    put(rt, frame.at(0u), static_lo);
    put(rt, frame.at(4u), static_hi);
    ctx.gpr[2] = call_guest(rt, ctx, callee, {ctx.gpr[4], ctx.gpr[5], frame.at(0u), frame.at(8u), arg_lo, arg_hi, static_hi, ctx.gpr[11]});
}

// Pair call B: frame+0 = the static pair, frame+8 = a3's pair, frame+16 = a2's pair; calls `callee`
// (a0, a1, &frame[0], &frame[16], t0 = &frame[8], t1 = a2[0], t2 = a2[1], t3 = pairs[0]); v0 = its result.
void pair_call_b(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t pairs, std::uint32_t callee) {
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t second = ctx.gpr[6], third = ctx.gpr[7];
    const std::uint32_t third_lo = word(rt, third);
    const std::uint32_t second_hi = word(rt, second + 4u);
    const std::uint32_t second_lo = word(rt, second);
    const std::uint32_t static_hi = word(rt, pairs + 4u);
    const std::uint32_t static_lo = word(rt, pairs);
    const std::uint32_t third_hi = word(rt, third + 4u);
    put(rt, frame.at(0x14u), second_hi);
    put(rt, frame.at(0x10u), second_lo);
    put(rt, frame.at(0x0Cu), third_hi);
    put(rt, frame.at(8u), third_lo);
    put(rt, frame.at(0u), static_lo);
    put(rt, frame.at(4u), static_hi);
    ctx.gpr[2] = call_guest(rt, ctx, callee, {ctx.gpr[4], ctx.gpr[5], frame.at(0u), frame.at(0x10u), frame.at(8u), second_lo, second_hi, static_lo});
}

} // namespace

} // namespace hot_batch_72
} // namespace gt::game

#define HOT72(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_72::name, gt::ReturnKind::kind)
