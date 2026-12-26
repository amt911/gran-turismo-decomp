// 0x088BC574 (a0 = the steering object, a1 = a target position (x, y floats), a2 = an output (x, y floats to add to),
// f12 = the time scale): one step of a smoothed input accumulator. Written against the asm (tools.disasm).
//
// Layout read: self+0x24 = the input state (byte +0x10 must be 6, else v0 = 6 and nothing else happens; +0x6A a
// half word that scales a lerp, +0x90 the accumulator, +0x98 / +0x9C a pair of floats, +0xA0 / +0xA1 signed bytes
// (-1 = none) and +0xA2 an unsigned byte), self+0x2C = a source holding two floats (+0x20, +0x24), self+4 = a holder
// whose +8 float bounds the step, self+8 = the parameters (gains at +0x28 / +0x2C, step gain at +0x4F4), self+0x14 a
// block whose +0x78 float is the hold rate, self+0 the owner asked by 0x088B29FC for a record (+0xC -> a position at
// +0x10 / +0x14).
//
//   * the state's two fractions come from 0x088BB63C(state, lo, hi) = lo + (half * 2^-15) * (hi - lo);
//   * path 1 (first byte set and the limit above +0x98 - 5): the record's offset from `from`, dotted with the gains,
//     outside +-0.3 adds +-1.5 * gain to the accumulator;
//   * path 2 (second byte set and the index below the +0xA2 byte): the dot inside +-1 adds -+0.3 * gain;
//   * otherwise the accumulator moves toward zero by half of the hold rate times the gain;
//   * the accumulator plus the first fraction * f12 is clamped to +-(f12 * holder[8]), limited by the source's
//     two floats minus one, and added (times the gains) to out[0] / out[1].
// The original reloads the source's two floats only on the paths that store the accumulator.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088BC574 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set as the original's `jal` leaves them (a0-a3, t0-t3 in order) and the
// floats in $f12..; afterwards v0 / v1 / f0 are the callee's (a callee that never writes v0 hands the previous one back).
GuestResult call_args(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_args(rt, ctx, target, arguments).v0;
}
float call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats) {
    return call_args(rt, ctx, target, arguments, floats).f0;
}

// Allegrex `trunc.w.s` (toward zero): NaN and +infinity or anything at or above 2^31 give 0x7FFFFFFF, anything at or
// below -2^31 (and -infinity) gives 0x80000000. The earlier draft answered 0x7FFFFFFF for both signs; the recompiled
// original (fpu_float_to_word_ct) saturates to the sign, which a synthetic case with a huge negative count showed.
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them and the caller's values come back.
// f20-f31 are callee-saved too (SavedFpr below).
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

class SavedFpr {
public:
    explicit SavedFpr(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFpr() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFpr(const SavedFpr &) = delete;
    SavedFpr &operator=(const SavedFpr &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};
} // namespace
} // namespace big_088BC574
} // namespace gt::game

