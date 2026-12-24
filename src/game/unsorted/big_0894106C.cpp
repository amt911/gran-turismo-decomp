// 0x0894106C (a0 = self, a1 unused, a2 / a3 = two words stored in the placement vector, t0 = mode, f12 / f13 / f14 =
// x / y / z, f15 = the heading angle): places the vehicle object. Written against the asm (tools.disasm).
//
// self+0 = the owning entry (its +0x14 the placement listener, asked through its vtable slot 8 with the vector),
// self+8 = the state block (+0x10 / +0x14 / +0x18 the position, +0x690 / +0x694 the two words, +0x6FC / +0x700 / +0x704
// the heading cells, +0x69D / +0x69E the flag counts, +0x708 / +0x70C the previous heading cells, +0xC bit 4, +3 a
// signed byte, +0 the id byte), self+0xC = the specification (+0, +0x70 lateral offsets, +0x5C / +0x60 / +0x64 / +0x18
// the height and heading terms, +0x13D0 / +0x370 / +0x3A4 per-axle tables, 116 bytes per axle), self+0x10 = the wheel
// transforms (56 bytes each, 0x0893C780), wheel records at state+0x70 (0x118 each, 0x08955300).
//
//   * 0x089545BC clears the placement vector at sp+8 (x, z, -y at +0 / +4 / +8, the two words at +0x30 / +0x34 of it);
//     mode 2 / 1 first moves x / y by spec[0] / -spec[0x70] along the heading (0x08B498AC fills cos / sin at sp);
//   * the vector goes to the listener, the state gets the position, the two words and the heading cells, and
//     0x0893C3E4 / 0x08954870 refresh the derived values;
//   * each wheel's transform is set from the record's offset and sent to the listener; a transform without the flag
//     byte (+0x2C) fills the record's id bytes (+0xE9..+0xED) and the counts go to state +0x69D / +0x69E;
//   * the second pass fills each record's grip and suspension floats from the specification (0x0894E9B4, 0x0894E714,
//     0x0893D0F4, 0x0893D064), then 0x08945F6C(self, 1), the heading through 0x08B4A430, 0x0893C3E4 again, the
//     derived height and the copies at state+0x764.. / +0x770; unless the byte state+3 is 4 the owner counts the slot
//     (0x0895A004). Returns 0.
// Float adds, subtracts and divides are the host's, as in the recompiled original.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0894106C {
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
// The recompiled original's add and subtract answer the PSP's default NaN for inf - inf; the divide is the host's.
float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}
float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a - b;
}
float psp_div(float a, float b) { return a / b; }

} // namespace
} // namespace big_0894106C
} // namespace gt::game

