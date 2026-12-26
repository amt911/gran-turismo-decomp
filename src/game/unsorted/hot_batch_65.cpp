// Hot batch 65: more small functions with branches or loops that the five pad routes reach (call probe as in batches 57-64, now with the
// options route). As in batches 60-64, each function's comment lists the branches the compared cases of the fast gate do not take
// (found with `tools.decomp_gate coverage`); those were compared against the asm by hand, reading the branch TARGET (a value set in a
// delay slot is the result only if the target does not overwrite it). Their classes aren't known yet, so they keep their addresses as
// names. Written from the asm; the generated code was only a reading aid (it gives the relocated constants).
//
// Families: pointer-to-member-function call thunks, "call a function on every element of a range" loops (strides 8 / 0x30 / 0x40 / 0x60),
// element copy loops that skip a null destination, the "move the three words out of a smart pointer, call the erase function, free the
// node" quartet, the destructors that release a holder through its vtable, and the "release the holder, then operator delete" tails.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3): the ones it leaves alone keep the
// caller's value, which call_guest copies from ctx.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace hot_batch_65 {
namespace {

using namespace gt::game::hot;

// clamp_step (also in batch 63): `limits` holds the bounds (+8 lower, +12 upper) and the words +0 / +4 added to the value; *p becomes 0 for a zero
// *p, else *p + (word +0 or +4 chosen by comparing *p, unsigned, with the bounds); the result is v0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): *p != 0 with the upper bound +12 equal to 0 (the word +4 nonzero: the lower
// bound +8 is loaded in the delay slot of the bne and the compares go on as with +12 set; the word +4 zero: *p = word +0 + *p, v0 the same, the lw / addu sitting in the
// j's delay slot) and a lower bound at or above the upper one (sltu of *p with the lower bound, then word +4 when it holds, else word +0), as for func_08C4045C of batch 63.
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

} // namespace

// func_08C40FA4 / func_08C4100C / func_08C41074 / func_08C411D4 / func_08C413DC / func_08C41444 / func_08C4199C(limits, p): seven instances of the
// clamp step (the same instruction sequence as func_08C4045C of batch 63, compared op by op with the branch targets masked): see clamp_step.
void func_08C40FA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C413DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
} // namespace hot_batch_65
} // namespace gt::game

#define HOT65(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_65::name, gt::ReturnKind::kind)
// Written but not registered: no route reaches it (compared 0 in all five routes of the fast gate).
// Written but not registered: they write memory and no compared case of the five routes changed any (the box / vector / elements the routes
// pass leave the stores no visible effect: empty ranges, zero boxes, or values equal to what was there), so the gate cannot see their stores;
// func_08BDADAC is reached by no route (compared 0).
// HOT65(0x08C15F9Cu, func_08C15F9C, Word);
// HOT65(0x08C4B568u, func_08C4B568, Word);
// HOT65(0x08C4B740u, func_08C4B740, Word);
// HOT65(0x08C4B7A0u, func_08C4B7A0, Word);
// HOT65(0x08C4B800u, func_08C4B800, Word);
// HOT65(0x08C4B860u, func_08C4B860, Word);
// HOT65(0x088824F8u, func_088824F8, Word);
// func_08C40FA4 and func_08C413DC (clamp instances) only ever saw a zero *p, so their store of 0 over 0 changed nothing:
// HOT65(0x08C40FA4u, func_08C40FA4, Word);
// HOT65(0x08C413DCu, func_08C413DC, Word);
