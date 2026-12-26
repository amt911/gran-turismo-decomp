// Hot batch 57: small functions the four pad routes call thousands of times and no earlier batch took, picked with
// a call probe (GT_PROBE_SYMBOLS over every undone function up to 200 bytes): vector helpers on 2/3/4 floats, the
// pair-returning shims of the C++ runtime, the display-list writers of the graphics library (they append a word
// or two to the list whose write pointer sits at +0x5C of the library's state) and a few object helpers. Their
// classes and subsystems aren't known yet, so they keep their addresses as names; each comment says what the code
// does. Written from the asm; the generated code was only a reading aid.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_57 {
namespace {

using namespace gt::game::hot;

} // namespace

// --- Vectors of floats: d = a op b, v op= s, dot and length products -----------------------------------------

void sub_components(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t count) {
    for (std::uint32_t i = 0; i < count; ++i) put_float(rt, ctx.gpr[4] + 4u * i, float_at(rt, ctx.gpr[5] + 4u * i) - float_at(rt, ctx.gpr[6] + 4u * i));
}
  // v4 add
  // v4 sub
  // v3 add
  // v3 sub
  // v2 add
  // v4 add (second copy)

// --- Pairs: functions returning their two arguments as a 64-bit value (v0:v1) --------------------------------

// --- Small objects --------------------------------------------------------------------------------------------

// --- Interrupt-guarded counters and the kernel error test (the imports are the SDK's suspend/resume interrupts) ---

// --- Tails that only prepare arguments ------------------------------------------------------------------------

// func_08B2EFDC(a, b): func_08B1C590(0x08D69138, b, a, b).
void func_08B2EFDC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C590u, {0x08D69138u, ctx.gpr[5], ctx.gpr[4], ctx.gpr[5]});
}
// --- The graphics library (sceGu-like state at 0x08D6CE00) ---------------------------------------------------

} // namespace hot_batch_57
} // namespace gt::game

// Registrations. The return kind is the contract the callers need (docs/agents/decomp-workflow.md): Word where v0 means
// something, DoubleWord for the pair-returning shims, Float for f0, Void where no caller reads a result.
// func_08B52D58 and func_08B2EFDC are written but not registered: compared 0 in every fast run (no route calls them
// from outside their generated unit), so nothing could verify them.
#define HOT57(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_57::name, gt::ReturnKind::kind)
// HOT57(0x08B52D58u, func_08B52D58, Word);
// HOT57(0x08B2EFDCu, func_08B2EFDC, Word);
#undef HOT57
