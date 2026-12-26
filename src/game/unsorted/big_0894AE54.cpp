// 0x0894AE54 (a0 = the vehicle physics object, a1 = reset flag): the per-frame tyre force update. Written against the
// asm (tools.disasm). self+8 = the state block (+0x70 + wheel * 0x118 the wheel records, +1 a byte, +0x568 / +0x56C a
// pair of smoothing floats, +0x5D8 the mass, +0x698 / +0x6C8 / +0x6F8 steering inputs, +0x6B8 the result, +0x6E0 the raw
// torque), self+0xC = the shared tuning block (+0x14C a torque scale), self+0x14 the contact table (36 bytes per wheel
// from +0x20: direction at +0xC / +0x10, lever arms at +0x14 / +0x18). 0x0895549C(self) gives the time step, 0x08955300
// the wheel record, 0x089554A8 the contact.
//
//   * reset (a1 & 0xFF != 0): the result word and every wheel record's +0x80 are zeroed;
//   * otherwise each wheel computes a base force from its velocity words (+0x44 / +0x48 / +0x74 / +0x7C), a lateral
//     force (+0x88 + +0x8C) and, when its grip (+0x58) is not zero and the slip angle (+0x34) and delta (+0x30 - +0x34)
//     are inside the tyre curve's range, a slip force from 0x08B49CC8 / 0x08B499B8; the wheel's force is stored at +0x80
//     and summed, its torque about the lever arms summed apart;
//   * a byte at +1 of at least 0x7D with a positive +0x698 adds clamped steering terms, then the torque is smoothed into
//     +0x568 / +0x56C / +0x6F8 (clamped to +-6.28) and the summed force over the mass goes to +0x6B8.
// The float operations follow the recompiled original's NaN rules (the first operand's NaN wins, quieted).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0894AE54 {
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
// FPU operations with the asm's operand order: a NaN operand comes back quieted, the first operand's first.
float quiet(float value) { return std::bit_cast<float>(std::bit_cast<u32>(value) | 0x00400000u); }
bool nan_operand(float a, float b, float &out) {
    if (a != a) { out = quiet(a); return true; }
    if (b != b) { out = quiet(b); return true; }
    return false;
}
float fadd(float a, float b) { float r; return nan_operand(a, b, r) ? r : a + b; }
float fsub(float a, float b) { float r; return nan_operand(a, b, r) ? r : a - b; }
float fdiv(float a, float b) { float r; return nan_operand(a, b, r) ? r : a / b; }
float fmul(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    float r;
    return nan_operand(a, b, r) ? r : a * b;
}
float bits(u32 value) { return std::bit_cast<float>(value); }

} // namespace
} // namespace big_0894AE54
} // namespace gt::game

