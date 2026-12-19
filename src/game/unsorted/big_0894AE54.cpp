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

void func_0894AE54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const bool reset = (ctx.gpr[5] & 0xFFu) != 0u;
    SavedRegisters saved(ctx);
    SavedFpr saved_fpr(ctx);
    GuestFrame frame(ctx, 0x50u);
    const u32 state = word(rt, self + 8u);
    const u32 shared = word(rt, self + 0xCu);
    const float step_time = call_args(rt, ctx, 0x0895549Cu, {self}).f0;
    if (reset) {
        put(rt, state + 0x6B8u, 0u);
        for (u32 wheel = 0u; wheel != 4u; ++wheel) put(rt, call(rt, ctx, 0x08955300u, {self, wheel}) + 0x80u, 0u);
        return;
    }
    float sum_x = 0.0f;
    float sum_y = 0.0f;
    for (u32 wheel = 0u; wheel != 4u; ++wheel) {
        const u32 record = call(rt, ctx, 0x08955300u, {self, wheel});
        const u32 contact = call(rt, ctx, 0x089554A8u, {self, wheel});
        const float dir_y = float_at(rt, contact + 0x10u);
        const float dir_x = float_at(rt, contact + 0xCu);
        const float neg_y = -dir_y;
        const float neg_x = -dir_x;
        const float speed = float_at(rt, record + 0x74u);
        const float factor = float_at(rt, record + 0x7Cu);
        const float lead_x = fsub(fmul(speed, neg_y), float_at(rt, record + 0x44u));
        const float lead_y = fsub(fmul(speed, neg_x), float_at(rt, record + 0x48u));
        const float base_x = fadd(lead_x, fmul(neg_y, factor));
        const float base_y = fadd(lead_y, fmul(neg_x, factor));
        const float lateral = fadd(float_at(rt, record + 0x88u), float_at(rt, record + 0x8Cu));
        float slip = 0.0f;
        float use_dir_y = dir_y;
        float use_dir_x = dir_x;
        if (float_at(rt, record + 0x58u) != 0.0f) {
            const float angle = float_at(rt, record + 0x34u);
            const float centre = float_at(rt, record + 0x30u);
            if (!(angle < bits(0xBFB1C71Du)) && !(bits(0x3FB1C71Du) < angle)) {
                const float delta = fsub(centre, angle);
                const float low = bits(0xBF0E38E4u);
                const float high = bits(0x3F0E38E4u);
                if (!(delta < low) && !(high < delta)) {
                    float curve = fadd(fmul(dir_y, float_at(rt, record + 0x2Cu)), fmul(dir_x, centre));
                    if (!(bits(0x4031C71Du) < curve) && !(curve < bits(0xC031C71Du))) {
                        if (high < curve) {
                            curve = fmul(fadd(fdiv(fsub(curve, high), bits(0x400E38E4u)), 1.0f), bits(0x3FC90FDBu));
                        } else if (curve < low) {
                            curve = fmul(fsub(fdiv(fadd(curve, high), bits(0x400E38E4u)), 1.0f), bits(0x3FC90FDBu));
                        } else {
                            curve = fmul(curve, bits(0x4034F4ABu));
                        }
                        const float first = call_floats(rt, ctx, 0x08B49CC8u, {}, {curve});
                        const float second = call_floats(rt, ctx, 0x08B499B8u, {}, {fmul(angle, bits(0x3F90C3BCu))});
                        slip = fmul(fmul(first, second), float_at(rt, record + 0x58u));
                        use_dir_y = float_at(rt, contact + 0x10u);
                        use_dir_x = float_at(rt, contact + 0xCu);
                    }
                }
            }
        }
        float force_x = fsub(base_x, fmul(slip, use_dir_y));
        force_x = fsub(force_x, fmul(lateral, use_dir_x));
        float force_y = fsub(base_y, fmul(slip, use_dir_x));
        force_y = fadd(force_y, fmul(lateral, use_dir_y));
        put_float(rt, record + 0x80u, force_x);
        sum_x = fadd(sum_x, force_x);
        const float torque = fsub(fmul(force_y, float_at(rt, contact + 0x14u)), fmul(force_x, float_at(rt, contact + 0x18u)));
        sum_y = fadd(sum_y, torque);
    }
    const u32 flags = rt.memory().load8(state + 1u);
    ctx.gpr[2] = flags < 0x7Du ? 1u : 0u;
    if (flags >= 0x7Du) {
        const float load = float_at(rt, state + 0x698u);
        if (0.0f < load) {
            float lateral_gain = fmul(float_at(rt, state + 0x6C8u), bits(0x3E3851EBu));
            if (1.0f < lateral_gain) lateral_gain = 1.0f;
            else if (lateral_gain < -1.0f) lateral_gain = -1.0f;
            float steer_gain = fmul(float_at(rt, state + 0x6F8u), bits(0x3E22F983u));
            sum_x = fadd(sum_x, fmul(fmul(lateral_gain, load), bits(0xC6992000u)));
            if (1.0f < steer_gain) steer_gain = 1.0f;
            else if (steer_gain < -1.0f) steer_gain = -1.0f;
            sum_y = fadd(sum_y, fmul(fmul(steer_gain, load), bits(0xC765B000u)));
        }
    }
    const float scale = float_at(rt, shared + 0x14Cu);
    float steer = float_at(rt, state + 0x6F8u);
    const float previous = float_at(rt, state + 0x568u);
    float second_state = float_at(rt, state + 0x56Cu);
    const float torque_now = fmul(sum_y, scale);
    const float damping = fmul(second_state, bits(0xC1A00000u));
    const float advance = fmul(step_time, torque_now);
    float rate = fmul(fsub(torque_now, previous), bits(0x43FA0000u));
    put_float(rt, state + 0x6E0u, torque_now);
    steer = fadd(steer, advance);
    rate = fadd(rate, damping);
    put_float(rt, state + 0x6F8u, steer);
    rate = fmul(rate, bits(0x3C88AB7Cu));
    second_state = fadd(second_state, rate);
    const float second_step = fmul(second_state, bits(0x3C88AB7Cu));
    put_float(rt, state + 0x56Cu, second_state);
    put_float(rt, state + 0x568u, fadd(previous, second_step));
    if (bits(0x40C90FDBu) < steer) {
        put_float(rt, state + 0x6F8u, bits(0x40C90FDBu));
    } else if (steer < bits(0xC0C90FDBu)) {
        put_float(rt, state + 0x6F8u, bits(0xC0C90FDBu));
    }
    const float result = fdiv(sum_x, float_at(rt, state + 0x5D8u));
    put_float(rt, state + 0x6B8u, result);
    ctx.fpr[0] = result;
}

} // namespace
} // namespace big_0894AE54
} // namespace gt::game

GT_DECOMP(0x0894AE54u, gt::game::big_0894AE54::func_0894AE54, gt::ReturnKind::Word);
