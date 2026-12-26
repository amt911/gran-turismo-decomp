// Hot batch 73: finishes the shape families of batches 59, 66 and 63/68 (call probe over every function of up to 70 instructions not yet
// decompiled, run on the five routes with --decomp off, as in batches 57-72 (probe logs of batch 70; the functions of batch 72's branch
// excluded); the reached ones grouped by instruction shape with `tools.shapes`). The instruction shape hides the immediates and the call targets,
// so every member was compared with its family's template word by word (`tools.family_members` prints no `!!` line for any of them): the words
// that differ are only the relocated constants (the lui / addiu / lw of a static address) and the jal / j target, never a stack offset, a field
// offset or a register. The constants and call targets were read from each member's own words (the generated code only gave the relocation;
// it was not copied) and the jal / j targets checked against the raw word (target * 4 + the load base 0x08804000).
// Rows generated with tools.family_members (--cpp) and re-read with --check against the words. Their classes aren't known yet, so they keep
// their addresses as names.
//
// Families (the implementation is the one of the earlier batch, with this member's constants):
//  - "pair call B" (23 instructions, batch 66): copies the static pair, a2's pair and a3's pair to the stack and calls a worker;
//  - "init handle" (16 instructions, batch 66): clears the first nine bytes of this and calls an initialiser;
//  - "node initialiser" (7 instructions, batch 59): stores three words into this and tail calls a per-type routine;
//  - "clamp step" (26 instructions, batches 63/68): the two-bound step, no constants of its own (every member has the same words).
// Written but not registered (the gate saw no case change memory): four clamp-step members, listed above the registrations.
// Left for a later batch: func_08C401C4 (clamp step; same reason, batch 68), the pair call A members that batch 72 takes, six empty-container accessors whose words differ from batch 68's template (two
// more statics and a displacement: a variant, not the same shape), and the larger families.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3): the ones it leaves alone keep
// the caller's value, which call_guest copies from ctx.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace hot_batch_73 {
namespace {

using namespace gt::game::hot;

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

// Init handle: this[0] = this[1] = 0, byte this[8] = 0 (that one before the call), then initialiser(this, a2 + a1[3], 0);
// a3 and t0-t3 reach the initialiser as they came. v0 = this.
void init_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t initialiser) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t offset = word(rt, ctx.gpr[5] + 12u);
    put(rt, self, 0u);
    const std::uint32_t where = ctx.gpr[6] + offset;
    put(rt, self + 4u, 0u);
    rt.memory().store8(self + 8u, 0u);
    (void)call_guest(rt, ctx, initialiser, {self, where, 0u});
    ctx.gpr[2] = self;
}

// clamp_step: the two-bound step shared with batches 63 and 65. `limits` holds the bounds (+8 lower, +12 upper) and the words +0 / +4 added to
// the value; the result replaces *p, and is v0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets; the members have the same words as func_08C3FEB8 /
// func_08C4045C, whose paths were read in batch 63): the word +4 nonzero while +12 is 0 (the bne loads the lower bound +8 in its delay slot, as when +12 is
// set), a value at or above the upper bound with a lower bound below it (word +4 is added), and a lower bound at or above the upper one (r2 = value < lower
// in the delay slot, then word +4 when it holds, else word +0). The routes only take upper != 0 or +4 == 0 with a value below the upper bound.
// Batch 73's coverage run agrees: upper == 0 (both inner branches and the unbounded sum), lower >= upper and x >= upper never ran.
void clamp_step(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t limits = ctx.gpr[4], p = ctx.gpr[5];
    const std::uint32_t x = word(rt, p);
    std::uint32_t result = 0u;
    if (x != 0u) {
        const std::uint32_t upper = word(rt, limits + 12u);
        std::uint32_t lower = 0u;
        bool bounded = true;
        if (upper != 0u) {
            lower = word(rt, limits + 8u);
        } else if (word(rt, limits + 4u) != 0u) {
            lower = word(rt, limits + 8u);
        } else {
            bounded = false;
            result = word(rt, limits) + x;
        }
        if (bounded) {
            std::uint32_t base;
            if (lower < upper) base = x < upper ? word(rt, limits) : word(rt, limits + 4u);
            else base = x < lower ? word(rt, limits + 4u) : word(rt, limits);
            result = base + x;
        }
    }
    put(rt, p, result);
    ctx.gpr[2] = result;
}

// Node initialisers: this[0] = a1, this[1] = *a2, this[2] = a2[1], this[3] = 0, then a per-type routine (tail call).
void node_init_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const std::uint32_t self = ctx.gpr[4], pair = ctx.gpr[6];
    const std::uint32_t first = word(rt, pair), second = word(rt, pair + 4u);
    put(rt, self, ctx.gpr[5]);
    put(rt, self + 8u, second);
    put(rt, self + 4u, first);
    put(rt, self + 12u, 0u);
    tail_call(ctx, target, {});
}

} // namespace

void func_08C40FA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C413DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C41934(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C41A04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
} // namespace hot_batch_73
} // namespace gt::game

#define HOT73(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_73::name, gt::ReturnKind::kind)
// Written but not registered: func_08C40FA4, func_08C413DC, func_08C41934 and func_08C41A04 write memory and none of their compared cases changed any
// (17, 17, 2 and 1 cases, every one saw a zero *p, so the store of 0 over 0 changed nothing), as with func_08C401C4 in batch 68.
// HOT73(0x08C40FA4u, func_08C40FA4, Word);
// HOT73(0x08C413DCu, func_08C413DC, Word);
// HOT73(0x08C41934u, func_08C41934, Word);
// HOT73(0x08C41A04u, func_08C41A04, Word);
