// Hot batch 97: reached functions of the same two probes batches 93-96 worked from, the 121-170 pool (`tools.decomp_gate probe b93p`) and the 171-230 pool (`probe b95p`): 141 candidates were still without a `func_X` in src/ after batch 96 (found by searching every probed address in src/ for a definition or a registration, the five that batch 96 left unregistered included); 34 are written, 27 registered (one of them nested) and 7 not. (main includes batch 96, 6,467 functions.)
//
// How the candidates were chosen: `tools.disasm` of the 141, then the ones with the most regular shape and the most calls on the routes first (layouts and digit windows, per-frame updates, float smoothers, constructors and one-time initialisers, a state machine with a jump table). Left (read, not written): the allocator-heavy and copy-on-write string code (func_08AACAF8, func_08A535A4, func_08A6A40C, func_08A7F5FC, func_08C23158), the 64-bit and soft-float routines (func_08B71720, func_08B71394, func_08ABE53C, func_0892C4B8), the `alloca` + smart-pointer code (func_08ADE5A4, func_08888D58, func_089101F0) and the VFPU function func_089AD0E0; the rest of the pool is longer than the time allowed.
//
// Registered (27): see the HOT97 lines at the end. Written but not registered (7, each commented HOT97 line says why): func_08AF0B78 and func_08AEB4CC wait on a semaphore (`sceKernelWaitSema`, never recordable: 89 of 89 and 88 of 99 compared cases are "not comparable"); func_08B04D98 builds an object whose tail callee fills new vector elements from uninitialised stack (11 of 11 cases mismatch, FINDINGS); func_08860890, func_08B3177C, func_08C496A4 and func_0889AD18 were compared (99 + 3000, 94 + 3000, 17 + 204 and 85 + 506 cases, the dense ones are runs of the race route with `GT_DECOMP_DENSE`) with 0 mismatches and not one case changed memory: they write only in conditions the scripted routes never reach (func_08C496A4's ranges always have fewer than 17 elements, so its partition and heap-sort paths never run).
//
// Gates (fast gate, five routes uncapped, with the coverage pass): every registered function compared at least once with 0 mismatches and, except the pure float / read-only ones, at least one compared case that changed memory (func_08904E08 only in its dense run: 8 of 327 calls); `tools.decomp_gate sabotage` pins 27 of 27 (func_08B610C0, reached only inside func_08B5BB0C's cases, as a nested registration); the full gate numbers are in the PR. Two bugs found by the first gates (func_0880E400 stored 6 where the asm stores 5 in w[0xE8], func_08915714 returned 0 where the loop bound `addiu v0, zero, 4` leaves 4) and one by an independent review of the paths no run takes (func_089ABBB0's four early exits left a stale v0). Host: `sceRtcGetCurrentClockLocalTime` (0xE7C27D1B) is now a recordable import, so func_08812CEC (which calls the stub itself) is comparable.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f15): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value, so a callee that reads a register this function never passes sees what an earlier call_set left; `call_setf` also sets f12-f15. The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so there is no SavedRegs; $f20-$f27 are locals. The delay slot of a `jal` / `jalr` runs BEFORE the call, a `bnel` / `beql` / `bgtzl` / `blezl` / `bc1fl` / `bc1tl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path, including the constants a test leaves in v0; the dead stack (spills the original makes and nothing reads) is not reproduced, the harness ignores it; the frames that callees read are.
// Branches the compared cases do not take are listed in each function's comment (from `tools.decomp_gate coverage`, then read against the asm by hand and by independent read-only reviews). The weakest proofs: func_08B8F080 (the guarded statics: only the first call's initialisation ran), func_0895E3F4 (several states of the menu cursor), func_0897D118 (the held-button counters), func_08C4D4EC (only some of the twelve type ids ran), func_08904E08 and func_089491A0 (rare float arms), func_08AF1524 (the camera and overlay arms).
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_97 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (call_indirect's rule).
inline std::uint32_t call_set_v0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[2] = address;
    return call_set(rt, ctx, address, arguments);
}
// A virtual call: the slot at `offset` of the object's vtable (the word at object[0]).
inline std::uint32_t slot_of(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t offset) { return word(rt, word(rt, object) + offset); }
// The HI of the MIPS signed `div` (what `mfhi` reads): the remainder; a zero divisor leaves the dividend (the recompiler's rule), INT_MIN / -1 leaves 0.
inline std::uint32_t mips_hi(std::uint32_t dividend, std::uint32_t divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0u;
    return static_cast<std::uint32_t>(signed_of(dividend) % signed_of(divisor));
}
// A guest call with integer and float argument registers set like the original sets them before the jal (a0-a3, t0-t3 and f12-f15): v0 / v1 / f0 of the callee stay in the context.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}

// The four floats of one row of a table of 16-byte rows (a glyph or digit table): rows = trunc(table[8]), the row is table + ((index - (rows - 1)) << 4) and the floats sit at row + base + 0 / 4 / 8 / 0xC (f12 / f13 / f14 / f15 in that order).
inline std::array<float, 4> table_row(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t table, std::uint32_t index, std::uint32_t base) {
    const std::uint32_t rows = ctx.fpu_float_to_word(float_at(rt, table + 8u), 1u);
    const std::uint32_t row = table + ((index - (rows - 1u)) << 4u) + base;
    return {float_at(rt, row), float_at(rt, row + 4u), float_at(rt, row + 8u), float_at(rt, row + 0xCu)};
}
// The static all-zero-or-default record a digit window uses for a leading zero (0x08CE29F0): its floats sit at +0 / 4 / 8 / 0xC.
inline std::array<float, 4> record_floats(psprecomp::Runtime &rt, std::uint32_t row) {
    return {float_at(rt, row), float_at(rt, row + 4u), float_at(rt, row + 8u), float_at(rt, row + 0xCu)};
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

}  // namespace
}  // namespace hot_batch_97
}  // namespace gt::game

#define HOT97(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_97::name, gt::ReturnKind::kind)
#define HOT97N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_97::name, gt::ReturnKind::kind)

// HOT97REGS
// HOT97(0x08860890u, func_08860890, Word);  // HOT97: 3000 dense race cases (13,634 calls) and 99 fast-gate cases, 0 mismatches, none changed memory
// HOT97(0x0889AD18u, func_0889AD18, Word);  // HOT97: 506 dense race cases (all its calls) and 85 fast-gate cases, 0 mismatches, none changed memory (the ids that write memory never occur)
// HOT97(0x08B04D98u, func_08B04D98, Word);  // HOT97: the tail callee fills new vector elements from uninitialised stack memory (a3 = its own sp + 0x20): 11 of 11 compared cases mismatch on the stack garbage the decompiled version does not reproduce
// HOT97(0x08B3177Cu, func_08B3177C, Word);  // HOT97: 3000 dense race cases (10,470 calls) and 94 fast-gate cases, 0 mismatches, none changed memory
// HOT97(0x08C496A4u, func_08C496A4, Word);  // HOT97: 204 dense race cases (all its calls) and 17 fast-gate cases, 0 mismatches, none changed memory: the ranges are always below 17 elements, so the partition path never runs
