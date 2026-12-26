// Main-session batch 293: functions the synthetic gate had no usable inputs for. Written by hand from
// `tools.disasm`; structured C, one `void func_XXXXXXXX(` per address, the party that verifies runs the gate.
//
//  0x08B6B354 (f12 = x, f13 = y) -> f0  the libm power core behind the SVID wrapper 0x08B67720 (hot_batch_121):
//                                      special cases on the bit patterns, then 2**(y*log2|x|) with the log2 from a
//                                      range-reduced mantissa (bp / dp_h / dp_l tables at 0x08C96220) and the
//                                      exponential from a polynomial; returns through f0 only (ReturnKind::Float:
//                                      v0/v1 are mfc1/ins scratch).
// No argument register or global is dereferenced: the only float arguments arrive in f12/f13, so no input shape.
//
// The other two addresses of the batch were NOT drafted (deliberately, see the batch note): 0x088877DC (460 insns) is a
// container assignment over type-erased objects - it dispatches through three different vtables (a0's slots
// 0x18/0x1C/0x20/0x24, a1's rep at +4, a2's +0x20) and through the `ll/sc` shared-count release the original inlines
// six times; its v0 at the dozen exits is a different leftover per path, so the return contract cannot be pinned from
// the asm alone, and any case needs live objects with real vtables. 0x08C518D4 (466 insns) is an `_Rb_tree` hint
// insert whose key comparator is inlined six times (each copy a length test plus two byte loops) with shared merge
// points tangled together; getting one of them wrong silently reorders the tree walk. Both stay recompiled.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_293 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 bits(float value) { return std::bit_cast<u32>(value); }
float value_of(u32 pattern) { return std::bit_cast<float>(pattern); }
// `ins rX, $zero, 31, 1`: the pattern without its sign bit.
constexpr u32 kMagnitude = 0x7FFFFFFFu;
// `ins rX, $zero, 0, 12`: the pattern with its low 12 mantissa bits cleared.
constexpr u32 kLow12 = 0xFFFFF000u;
float truncate12(float value) { return value_of(bits(value) & kLow12); }

// The .rodata floats the power core loads (fdlibm's constants: the 0x08CB64xx block at the end of .rodata and the
// bp / dp_h / dp_l table at 0x08C96220). The value each word holds is in the comment; the code reads guest memory.
constexpr u32 kOne = 0x08CB640Cu;     // 1.0
constexpr u32 kInfinity = 0x08CB6410u; // +inf (also the overflow result)
constexpr u32 kLg2High = 0x08CB6414u; // 1.44268798828125
constexpr u32 kLg2Low = 0x08CB6418u;  // 7.052607543300837e-06
constexpr u32 kMinusQuarter = 0x08CB641Cu;    // -0.25
constexpr u32 kThird = 0x08CB6420u;           // 0.3333333432674408
constexpr u32 kHalf = 0x08CB6424u;            // 0.5
constexpr u32 kMinusLg2 = 0x08CB6428u;        // -1.4426950216293335
constexpr u32 kTwo24 = 0x08CB642Cu;           // 16777216.0 (scales a subnormal base)
constexpr u32 kL6 = 0x08CB6430u;              // 0.20697501301765442
constexpr u32 kL5 = 0x08CB6434u;              // 0.23066075146198273
constexpr u32 kL4 = 0x08CB6438u;              // 0.2727281153202057
constexpr u32 kL3 = 0x08CB643Cu;              // 0.4285714328289032
constexpr u32 kL2 = 0x08CB6440u;              // 0.6000000238418579
constexpr u32 kThree = 0x08CB6444u;           // 3.0
constexpr u32 kLogHigh = 0x08CB6448u;         // 0.9617919921875
constexpr u32 kLogLowA = 0x08CB644Cu;         // 4.701738362200558e-06
constexpr u32 kLogLowB = 0x08CB6450u;         // 0.9617967009544373
constexpr u32 kHuge = 0x08CB6458u;            // 1.0000000150474662e+30
constexpr u32 kThreshold128 = 0x08CB645Cu;    // 4.299566569443414e-08
constexpr u32 kTiny = 0x08CB6460u;            // 1.0000000031710769e-30
constexpr u32 kExpHigh = 0x08CB6464u;         // 0.693145751953125
constexpr u32 kExpLow = 0x08CB6468u;          // 0.6931471824645996
constexpr u32 kExpLowA = 0x08CB646Cu;         // 1.4286065379565116e-06
// The exponential's polynomial, in the order the code multiplies them in (the innermost coefficient first).
constexpr u32 kExpP1 = 0x08CB6470u;           // 4.138136944220605e-08
constexpr u32 kExpP2 = 0x08CB6474u;           // 1.6533901998627698e-06 (added with a minus)
constexpr u32 kExpP3 = 0x08CB6478u;           // 6.61375597701408e-05
constexpr u32 kExpP4 = 0x08CB647Cu;           // 0.0027777778450399637 (added with a minus)
constexpr u32 kExpP5 = 0x08CB6480u;           // 0.1666666716337204
constexpr u32 kTwo = 0x08CB6484u;             // 2.0
// The range-reduction tables: dp_h, dp_l and bp, indexed by the interval the mantissa falls in.
constexpr u32 kDpHigh = 0x08C96220u;  // {0.0, 0.584960938}
constexpr u32 kDpLow = 0x08C96228u;   // {0.0, 1.56322085e-06}
constexpr u32 kBp = 0x08C96230u;      // {1.0, 1.5}

// A guest call with float arguments in f12-f15 and integers in a0-a3, results left in v0 / v1 / f0 like the original
// leaves them after its `jal`.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

} // namespace
} // namespace new_batch_main_293
} // namespace gt::game

#define NEW293(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_293::name, gt::ReturnKind::kind)
