// 0x088C22C8 (a0 = self, a vehicle / driver controller): the per-frame update of its input state. Written against the
// asm (tools.disasm). self+0x24 = the state block (+0xA5 the mode byte, +0x10 the kind byte, +2 flags, +0x52 a
// countdown, +0x12 a flag), self+8 the parameters block (byte +3 the end flag, +0x70 + lane * 0x118 the lane records),
// self+0x1C a member object asked through its vtable (slot 0x18 a query, slot 0x24 a lookup), self+0xC / +0x10 the keys
// of the 0x088DF13C lookup, self+0x2C a flag word.
//
//   * mode 7 or 9: 0x088BD0C4(self, 0.0f) and out;
//   * end flag (the byte at params+3) 2: 0x088C4BB0(self); any other value skips the mode work;
//   * mode 0: the member's slot 0x24 answers for index 7 and a change of the kind is reported (0x088BF94C);
//   * modes 1, 2, 4, 5: the countdown at +0x52 steps down, the 0x088DF13C entry (byte +0x25) may start the reset path
//     (0x78 countdown, flag bit 1, the member's answer reported); otherwise kind 7 asks the member through slots 0x18
//     / 0x24 (modes 2 / 4: 3 or 6; modes 1 / 5: 0x088BF760 then slot 0x24) and reports through 0x088BF94C and
//     0x088BF978(6, 0, self), any other kind asks slot 0x18 for 7 and 3 and may report 0x088BF978(3, 1, self);
//   * then 0x088BEC3C(self) (its f0 kept), bit 0 of the flag word cleared when state+0x12 is set, 0x088BC21C(self), the
//     sum of four 0x0894268C lane elements, the ratio params[0x720] / (sum / 4) as an absolute value, and the chain
//     0x088BFE70 / 0x088C0738 / 0x088C10B0 / 0x088BE248 / 0x088BC000 / 0x088C12B0 over a record on the stack.
// Floats add and divide the way the recompiled original does: with two NaNs the second add operand wins.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088C22C8 {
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
// A NaN operand comes back quieted (the host's addss / divss); with two NaNs the add keeps the loaded element's.
float quiet(float value) { return std::bit_cast<float>(std::bit_cast<u32>(value) | 0x00400000u); }
float add_floats(float a, float b) {
    if (b != b) return quiet(b);
    if (a != a) return quiet(a);
    return a + b;
}
float div_floats(float a, float b) {
    if (a != a) return quiet(a);
    if (b != b) return quiet(b);
    return a / b;
}
// The virtual call the original makes: the vtable word at +offset of the object's first word, a0 = object, a1 = argument.
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, u32 argument) {
    return call(rt, ctx, word(rt, word(rt, object) + offset), {object, argument});
}

} // namespace
} // namespace big_088C22C8
} // namespace gt::game

