// Hot batch 59: the call-heavy functions batch 58 left (call probe as in batches 57/58). Four families make most of it:
// node initialisers that store three words and jump to a per-type routine (11 instances), wrappers that build a script
// value into a stack holder, assign it to the caller's holder and destroy the local one (11), float getters that call a
// routine of the 0x0896xxxx family with one of its out parameters on the stack (6), and what looks like range erases of a vector (4); the rest are
// destructors of small classes (set the vtable, destroy members, free) and argument shufflers that call or tail-call
// another function. Their classes aren't known yet, so they keep their addresses as names; each comment says what the
// code does. Written from the asm; the generated code was only a reading aid.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <unordered_map>

namespace gt::game {
namespace hot_batch_59 {
namespace {

using namespace gt::game::hot;

} // namespace

// --- Node initialisers: this[0] = a, this[1] = *p, this[2] = p[1], this[3] = 0, then a per-type routine (tail call) ---

// --- Wrappers that build a value into a local holder (sp + 0), assign it to a1's holder and destroy it ---

// --- Float getters: func_0896A35C / func_08969B98 (they look like layout routines) fill the float at sp + 0 (the other out parameters are 0) ---

float out_float(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t function, std::uint32_t position) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t outs[4] = {position == 1u ? frame.at(0u) : 0u, position == 2u ? frame.at(0u) : 0u,
                                   position == 3u ? frame.at(0u) : 0u, position == 4u ? frame.at(0u) : 0u};
    (void)call_guest(rt, ctx, function, {self, outs[0], outs[1], outs[2], outs[3]});
    return float_at(rt, frame.at(0u));
}
// --- What looks like range erases of a vector of words: (vec, first, last) -> first, a memmove of the tail then a per-type routine ---

// --- Destructors (vtable set, members destroyed, then freed or handed on) ---

// --- Argument shufflers ----------------------------------------------------------------------------------------

// func_08B28CD4(l): func_08B34880(l), func_08B28C04(l), then func_08B34B1C(l) (tail call).
void func_08B28CD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t l = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B34880u, {l});
        ctx.gpr[2] = call_guest(rt, ctx, 0x08B28C04u, {l});
    }
    tail_call(ctx, 0x08B34B1Cu, {l});
}
} // namespace hot_batch_59
} // namespace gt::game

#define HOT59(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_59::name, gt::ReturnKind::kind)
// Written but not registered: compared 0 in every fast run (no route calls func_08AD95A0, func_08B28CD4, func_08B34DC0 or
// func_08B1B99C from outside their generated unit), so nothing could verify them.
// HOT59(0x08B28CD4u, func_08B28CD4, Word);
// HOT59(0x08B1B99Cu, func_08B1B99C, Word);
#undef HOT59
