// Hot batch 74: more members of the shape families of batches 59-68 (call probe over every function of up to 70 instructions not yet
// decompiled, run on the five routes with --decomp off, as in batches 57-73; the reached ones grouped by instruction shape with
// `tools.family_members`). Each family's implementation is the one of the batch that first read it by hand against the asm. Every member here
// was compared with its family's template word by word (`tools.family_members`: the words that differ are only the relocated constants, the
// one displacement named below and the jal / j target, never a register or a stack offset; `--check` re-reads every row of this file against
// the member's own words), and the generated code of each member was diffed against its template's with the numbers masked (the only
// differences are how the generator spells a call that leaves its code unit). The constants and call targets were read from each member's own
// relocated words (the generated code only gave the relocation; it was not copied) and the jal / j targets checked against the raw word
// (target * 4 + the load base 0x08804000). As in batches 60-73, each function's comment lists the branches the compared cases of the fast gate
// do not take; those were compared against the asm by hand, reading the branch TARGET (a value set in a delay slot is the result only if the
// target does not overwrite it). Their classes aren't known yet, so they keep their addresses as names.
//
// Families (the implementation is the one of the earlier batch, with this member's constants):
//  - "empty container accessor" (32 instructions, batches 63 / 68): a function-local static container built under the C++ guard. These six
//    have the words of batch 68's members; func_08BF0A98 was read in full by hand against the asm. The object sits at the guard + 12 (+ 8 for
//    func_08BEE9BC, + 24 for func_08C10DE0), so the guard and the object are separate columns;
//  - "target setting" (68 instructions, func_088492F8 of hot_leaves.cpp): with n > 0 the held object's virtual +0x3C is stored into the
//    property of a target, else the property is read into the result holder;
//  - "getter, then setter with the value" (47 instructions, batch 67);
//  - "static record" (44 instructions, batch 67);
//  - "range erase" (32 instructions, batch 59), "convert, then tail" (12 instructions, batch 59), "call with a constant" (11 instructions,
//    batch 66), "holder conversion" (22 instructions, func_08818064 of hot_leaves.cpp), "base constructor, then two stores" (16 instructions,
//    func_0891FD28 of hot_leaves.cpp; the member's second store is at +16, not +8) and the "clamp step" (batches 63 / 65 / 68).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3): the ones it leaves alone keep
// the caller's value, which call_guest copies from ctx.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace hot_batch_74 {
namespace {

using namespace gt::game::hot;

// The script setting of a target: the target `make` gives (`convert` of it; `target_message` when the made object is null). With n > 0
// `set`(target, the held object's virtual +0x3C, as a bool when `as_bool`) (`held_message` when the held object is null), v0 = its result; else
// out = func_08A85B1C of `get`(target), assigned (func_08A5BAD8) when out is not the local holder, the holder released, v0 = the release's result.
// The made holder sits at sp + `slot` (n > 0) or sp + 4; the result holder at sp + 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the null checks of the made and the held object
// (null_check); out being the local holder (the beq skips func_08A5BAD8; its delay slot a0 = out is dead, the holder is released next).
struct TargetSetting {
    std::uint32_t make, target_message, convert, held_message, set, get;
    bool as_bool;
    std::uint32_t slot;
};

// clamp_step: the two-bound step shared with batches 63, 65 and 68. `limits` holds the bounds (+8 lower, +12 upper) and the words +0 / +4 added to
// the value; the result replaces *p, and is v0.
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

// func_XXXXXXXX (clamp step): see clamp_step.
void func_08C401C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C40FA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C413DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C41934(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C41A04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }

} // namespace hot_batch_74
} // namespace gt::game

#define HOT74(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_74::name, gt::ReturnKind::kind)
// Written but not registered:
// func_08829E58 and func_0882A068 (holder conversion): their only call (on the options route) is "not comparable" (it reaches a Sony import the harness can neither replay nor record) and no route compares them (compared 0).
// HOT74(0x08829E58u, func_08829E58, Word);
// HOT74(0x0882A068u, func_0882A068, Word);
// func_08BBB908 and func_08C49DC0 (range erase) write memory (the vector end) and none of their compared cases (2 and 1) changed any (an empty range: the store of the same end).
// HOT74(0x08BBB908u, func_08BBB908, Word);
// HOT74(0x08C49DC0u, func_08C49DC0, Word);
// the five clamp-step members write *p and none of their compared cases (49, 17, 17, 2, 1) changed any (every case saw a zero *p, so the store of 0 over 0 changed nothing; as func_08C401C4 of batch 68).
// HOT74(0x08C401C4u, func_08C401C4, Word);
// HOT74(0x08C40FA4u, func_08C40FA4, Word);
// HOT74(0x08C413DCu, func_08C413DC, Word);
// HOT74(0x08C41934u, func_08C41934, Word);
// HOT74(0x08C41A04u, func_08C41A04, Word);
// HOT74(0x08849408u, func_08849408, Void);  // no comparable synthetic case yet
// HOT74(0x08849628u, func_08849628, Void);  // no comparable synthetic case yet
// HOT74(0x08849738u, func_08849738, Void);  // no comparable synthetic case yet
// HOT74(0x08849A7Cu, func_08849A7C, Void);  // no comparable synthetic case yet
// HOT74(0x08849E5Cu, func_08849E5C, Void);  // no comparable synthetic case yet
// HOT74(0x0884AA0Cu, func_0884AA0C, Void);  // no comparable synthetic case yet
// HOT74(0x0884AB1Cu, func_0884AB1C, Void);  // no comparable synthetic case yet
// HOT74(0x0884AC2Cu, func_0884AC2C, Void);  // no comparable synthetic case yet
// HOT74(0x08850574u, func_08850574, Void);  // no comparable synthetic case yet
// HOT74(0x088565D8u, func_088565D8, Void);  // no comparable synthetic case yet
