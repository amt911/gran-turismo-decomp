// Synthetic decompiled body (made up, not game code) equal to unit_idioms.cpp's function 0B002000: keeps a0, calls
// 0B000000 with a1, returns the result plus the kept a0. Used by test_equiv_harness.py.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include <cstdint>
namespace gt::game::fixture_pair {
void func_0B002000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
#ifdef FIXTURE_STORE_BEFORE_CALL
    rt.memory().store8(self, 1u);
#endif
    const std::uint32_t argument = ctx.gpr[5];
#ifdef FIXTURE_READS_FREE_STACK
    // reads a free-stack word it never wrote (an uninitialised local): the original does not
    const std::uint32_t junk = rt.memory().load32(ctx.gpr[29] - 64u);
#elif defined(FIXTURE_READS_OUTSIDE_RAM)
    const std::uint32_t junk = rt.memory().load32(0x00000100u);  // the original never reads outside RAM
#else
    const std::uint32_t junk = 0u;
#endif
#ifdef FIXTURE_SCRATCH_A1
    ctx.gpr[5] = ~ctx.gpr[5];  // the original's a1 at the call is the entry a1; this one differs but is not passed
#endif
#ifdef FIXTURE_WRONG_ARGUMENT
    const GuestResult result = call_guest(rt, ctx, 0x0B000000u, {ctx.gpr[6]}, {});
#elif defined(FIXTURE_ENTRY_ARGUMENT)
    // passes its entry a0 where the original passes a1: a wrong argument equal to what the register held at entry
    const GuestResult result = call_guest(rt, ctx, 0x0B000000u, {self}, {});
#else
    const GuestResult result = call_guest(rt, ctx, 0x0B000000u, {argument}, {});
#endif
#ifdef FIXTURE_HANG
    if ((self & 0xFCu) == 0x40u) {  // never ends on some inputs: the original always does (tools.equiv.fuzz)
        volatile std::uint32_t spin = 0u;  // a volatile access: an endless loop that is not undefined behaviour
        for (;;) spin = spin + 1u;
    }
#endif
#ifdef FIXTURE_CLOBBER_F20
#include "clobber_f20.hpp"  // callee-saved $f20 changed: the original never writes it
#endif
    ctx.gpr[2] = result.v0 + self + junk;
}
// Equal to unit_idioms.cpp's 0B00C000, whose original computes its argument in $t0 (scratch the callee never reads).
void func_0B00C000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
    const GuestResult result = call_guest(rt, ctx, 0x0B000000u, {(ctx.gpr[5] + 1u) * 2u}, {});
    ctx.gpr[2] = result.v0 + self;
}
// Equal to unit_idioms.cpp's 0B00D000: stores a1 at a0, calls 0B000000 with a1, returns the result plus a0. The original
// spills s0 and ra; this one keeps them, so an a0 pointing at the original's spill slots would tell them apart.
void func_0B00D000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, ctx.gpr[5]);
    const GuestResult result = call_guest(rt, ctx, 0x0B000000u, {ctx.gpr[5]}, {});
    ctx.gpr[2] = result.v0 + self;
}
// Equal to unit_idioms.cpp's 0B010000: loads v0 and v1 from a0 and calls 0B000100 without passing them; it returns what
// the callee leaves in them. A callee that writes neither (a `jr $ra` stub) leaves the caller's values, so the function
// returns the two words; a callee that writes them returns its own. The fixture variants forget one of the two loads.
void func_0B010000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
#ifndef FIXTURE_STALE_V0
    ctx.gpr[2] = rt.memory().load32(self + 8u);
#endif
#ifndef FIXTURE_STALE_V1
    ctx.gpr[3] = rt.memory().load32(self + 12u);
#endif
    const GuestResult result = call_guest(rt, ctx, 0x0B000100u, {self}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
}
// Equal to unit_idioms.cpp's 0B011000, the virtual-call pattern `lw v1, 0(a0); lw v0, 0x18(v1); jalr v0` whose result
// is returned. The draft does not keep the function pointer in v0 before the call: the callee is unknown and writes v0,
// so the two returns are the callee's, whatever v0 held before the call.
void func_0B011000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t table = rt.memory().load32(self);
    const GuestResult result = call_guest(rt, ctx, rt.memory().load32(table + 0x18u), {self}, {});
    ctx.gpr[2] = result.v0;
}
}  // namespace gt::game::fixture_pair
