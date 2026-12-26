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

// Appends two words to the display list and returns the new write pointer.
std::uint32_t append_two(psprecomp::Runtime &rt, std::uint32_t first, std::uint32_t second) {
    const std::uint32_t list = word(rt, kGuListPointer);
    put(rt, list, first);
    put(rt, list + 4u, second);
    put(rt, kGuListPointer, list + 8u);
    return list + 8u;
}

void set_flags(psprecomp::Runtime &rt, std::uint32_t bits) { put(rt, kGuFlags, word(rt, kGuFlags) | bits); }

// The library's "flags |= 2, then the command helper on the command block" tails: a0 = the block.
void flag_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    set_flags(rt, 2u);
    tail_call(ctx, target, {kGuCommandBlock});
}

} // namespace

// --- Vectors of floats: d = a op b, v op= s, dot and length products -----------------------------------------

// d = a + b / a - b over `count` floats (d = a0, a = a1, b = a2).
void add_components(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t count) {
    for (std::uint32_t i = 0; i < count; ++i) put_float(rt, ctx.gpr[4] + 4u * i, float_at(rt, ctx.gpr[5] + 4u * i) + float_at(rt, ctx.gpr[6] + 4u * i));
}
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

// func_08B52D58(this): func_08B58E28(this[0], this[1], this[2], this[3]) (returns this in v0 until the callee sets it).
void func_08B52D58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.gpr[2] = self;
    tail_call(ctx, 0x08B58E28u, {word(rt, self), word(rt, self + 4u), word(rt, self + 8u), word(rt, self + 12u)});
}
// func_08B2EFDC(a, b): func_08B1C590(0x08D69138, b, a, b).
void func_08B2EFDC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C590u, {0x08D69138u, ctx.gpr[5], ctx.gpr[4], ctx.gpr[5]});
}
// --- The graphics library (sceGu-like state at 0x08D6CE00) ---------------------------------------------------

// func_08B57DE8(x): stores x at 0x08D6D0C4.
void func_08B57DE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, 0x08D6D0C4u, ctx.gpr[4]); }
void func_08B57138(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, kGuState + 632u, word(rt, kGuState + 632u) & ~ctx.gpr[4]); }
// func_08B551D0(p0, p1, p2, p3): each non-null pointer receives the halfword +0x130 / +0x132 / +0x134 / +0x136 of the state (sign-extended).
void func_08B551D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    for (std::uint32_t i = 0; i < 4u; ++i) {
        const std::uint32_t out = ctx.gpr[4 + i];
        if (out != 0u) put(rt, out, static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(rt.memory().load16(kGuState + 304u + 2u * i)))));
    }
}
// func_08B54CE4(this): func_08B54A64(this, 2); this[2] += 1; clears the words 0x08D6CDEC and 0x08D6CDE8.
void func_08B54CE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B54A64u, {self, 2u});
    }
    put(rt, self + 8u, word(rt, self + 8u) + 1u);
    put(rt, 0x08D6CDECu, 0u);
    put(rt, 0x08D6CDE8u, 0u);
}

} // namespace hot_batch_57
} // namespace gt::game

// Registrations. The return kind is the contract the callers need (docs/agents/decomp-workflow.md): Word where v0 means
// something, DoubleWord for the pair-returning shims, Float for f0, Void where no caller reads a result.
// func_08B52D58 and func_08B2EFDC are written but not registered: compared 0 in every fast run (no route calls them
// from outside their generated unit), so nothing could verify them.
#define HOT57(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_57::name, gt::ReturnKind::kind)
// HOT57(0x08B52D58u, func_08B52D58, Word);
// HOT57(0x08B2EFDCu, func_08B2EFDC, Word);
HOT57(0x08B57DE8u, func_08B57DE8, Void);
HOT57(0x08B57138u, func_08B57138, Void);
HOT57(0x08B551D0u, func_08B551D0, Void);
HOT57(0x08B54CE4u, func_08B54CE4, Void);
#undef HOT57
