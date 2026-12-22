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

void func_0894106C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first_word = ctx.gpr[6];
    const u32 second_word = ctx.gpr[7];
    const u32 mode = ctx.gpr[8];
    float x = ctx.fpr[12];
    float y = ctx.fpr[13];
    const float z = ctx.fpr[14];
    const float angle = ctx.fpr[15];
    SavedRegisters saved(ctx);
    SavedFpr saved_fpr(ctx);
    GuestFrame frame(ctx, 0xB0u);
    const u32 entry = word(rt, self);
    const u32 state = word(rt, self + 8u);
    const u32 spec = word(rt, self + 0xCu);
    const u32 vector = frame.at(8u);
    call_args(rt, ctx, 0x089545BCu, {vector, ctx.gpr[5], first_word, second_word});
    float offset = 0.0f;
    bool rotate = false;
    if (mode == 2u) {
        offset = float_at(rt, spec);
        rotate = true;
    } else if (mode == 1u) {
        offset = -float_at(rt, spec + 0x70u);
        rotate = true;
    }
    if (rotate) {
        call_floats(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {angle});
        x = psp_add(x, psp_mul(offset, float_at(rt, frame.at(0u))));
        y = psp_sub(y, psp_mul(offset, float_at(rt, frame.at(4u))));
    }
    put_float(rt, frame.at(0xCu), z);
    put_float(rt, frame.at(0x10u), -y);
    put(rt, frame.at(0x38u), first_word);
    put(rt, frame.at(0x3Cu), second_word);
    put_float(rt, vector, x);
    const u32 listener = word(rt, entry + 0x14u);
    if (listener != 0u) call(rt, ctx, word(rt, word(rt, listener) + 8u), {listener, vector});
    const u32 low = word(rt, frame.at(0x38u));
    const u32 high = word(rt, frame.at(0x3Cu));
    const float height = float_at(rt, frame.at(0x14u));
    put_float(rt, state + 0x10u, x);
    put(rt, state + 0x690u, low);
    put(rt, state + 0x694u, high);
    put_float(rt, state + 0x14u, y);
    put_float(rt, state + 0x704u, angle);
    put(rt, state + 0x6FCu, 0u);
    put_float(rt, state + 0x18u, psp_add(height, float_at(rt, spec + 0x5Cu)));
    put(rt, state + 0x700u, 0u);
    put(rt, frame.at(0x40u), state + 0x6FCu);
    put(rt, frame.at(0x54u), state + 0x1Cu);
    put(rt, frame.at(0x50u), state + 0x28u);
    put(rt, frame.at(0x4Cu), state + 0x34u);
    put(rt, frame.at(0x48u), state + 0x700u);
    put(rt, frame.at(0x44u), state + 0x704u);
    call(rt, ctx, 0x0893C3E4u, {state + 0x1Cu, state + 0x28u, state + 0x34u, state + 0x6FCu, state + 0x700u, state + 0x704u});
    call(rt, ctx, 0x08954870u, {self});
    u32 flagged = 0u;
    u32 bits = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 record = call(rt, ctx, 0x08955300u, {self, index});
        const u32 transform = call(rt, ctx, 0x0893C780u, {self, index});
        const float sum_y = psp_add(float_at(rt, state + 0x14u), float_at(rt, record + 4u));
        const float sum_z = psp_add(float_at(rt, state + 0x18u), float_at(rt, record + 8u));
        const float sum_x = psp_add(float_at(rt, state + 0x10u), float_at(rt, record));
        put_float(rt, transform + 4u, sum_z);
        put_float(rt, transform, sum_x);
        put_float(rt, transform + 8u, -sum_y);
        put(rt, transform + 0x30u, word(rt, state + 0x690u));
        put(rt, transform + 0x34u, word(rt, state + 0x694u));
        const u32 object = word(rt, entry + 0x14u);
        if (object != 0u) call(rt, ctx, word(rt, word(rt, object) + 8u), {object, transform});
        put_float(rt, record + 0xD0u, 1.0f);
        if (rt.memory().load8(transform + 0x2Cu) != 0u) {
            rt.memory().store8(record + 0xEDu, 0u);
            put_float(rt, record + 0xBCu, psp_add(height, float_at(rt, record + 8u)));
            rt.memory().store8(record + 0xE9u, 0u);
            rt.memory().store8(record + 0xEAu, 0u);
            rt.memory().store8(record + 0xEBu, 0u);
            rt.memory().store8(record + 0xECu, 0u);
        } else {
            put_float(rt, record + 0xBCu, float_at(rt, transform + 0xCu));
            rt.memory().store8(record + 0xE9u, call(rt, ctx, 0x08954618u, {transform}));
            rt.memory().store8(record + 0xEAu, rt.memory().load8(transform + 0x2Eu));
            rt.memory().store8(record + 0xEBu, rt.memory().load8(transform + 0x2Fu));
            bits += rt.memory().load8(transform + 0x2Fu) & 1u;
            if (call(rt, ctx, 0x08954670u, {transform}) == 0u) {
                rt.memory().store8(record + 0xEDu, 0u);
            } else {
                ++flagged;
                rt.memory().store8(record + 0xEDu, 1u);
            }
            const u32 ground = call(rt, ctx, 0x08954688u, {transform, rt.memory().load8(record + 0xE9u)});
            rt.memory().store8(record + 0xECu, ground == 0u ? 1u : 0u);
        }
    }
    rt.memory().store8(state + 0x69Du, flagged);
    rt.memory().store8(state + 0xCu, rt.memory().load8(state + 0xCu) & ~0x10u);
    rt.memory().store8(state + 0x69Eu, bits);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 record = call(rt, ctx, 0x08955300u, {self, index});
        const u32 axle = index >> 1;
        const u32 axle_block = spec + axle * 116u;
        const float across = psp_add(psp_mul(float_at(rt, spec + axle * 4u + 0x13D0u), 0.5f), float_at(rt, axle_block + 0x3A4u));
        rt.memory().store8(record + 0x10Cu, 0u);
        put_float(rt, record + 0x58u, across);
        put_float(rt, record + 0x54u, across);
        put(rt, record + 0xCCu, word(rt, axle_block + 0x370u));
        put_float(rt, record + 0x10u, call_floats(rt, ctx, 0x0894E9B4u, {spec, index}, {0.0f, 0.0f}));
        put(rt, record + 0x14u, 0u);
        put(rt, record + 0x18u, 0u);
        if (call(rt, ctx, 0x0894E714u, {}) == 2u) {
            const u32 lift = word(rt, record + 0x10u);
            put(rt, record + 0x18u, 0u);
            put(rt, record + 0x14u, lift);
        }
        put_float(rt, record + 0x1Cu, call_floats(rt, ctx, 0x0893D0F4u, {spec, index}, {0.0f, 0.0f}));
        put_float(rt, record + 0xCu, call_floats(rt, ctx, 0x0893D064u, {spec, index}, {0.0f, 0.0f}));
    }
    call(rt, ctx, 0x08945F6Cu, {self, 1u});
    float phase = float_at(rt, state + 0x708u);
    put_float(rt, state + 0x6FCu, phase);
    put(rt, state + 0x700u, word(rt, state + 0x70Cu));
    const float span = psp_sub(float_at(rt, spec + 0x60u), float_at(rt, spec + 0x64u));
    phase = psp_add(phase, call_floats(rt, ctx, 0x08B4A430u, {}, {span, float_at(rt, spec + 0x18u)}));
    put_float(rt, state + 0x6FCu, phase);
    call(rt, ctx, 0x0893C3E4u,
         {word(rt, frame.at(0x54u)), word(rt, frame.at(0x50u)), word(rt, frame.at(0x4Cu)), word(rt, frame.at(0x40u)),
          word(rt, frame.at(0x48u)), word(rt, frame.at(0x44u))});
    const float rate = psp_div(float_at(rt, spec + 0x5Cu), float_at(rt, state + 0x3Cu));
    put_float(rt, state + 0x18u, psp_add(float_at(rt, state + 0x48u), rate));
    call(rt, ctx, 0x08954870u, {self});
    put(rt, state + 0x770u, word(rt, state + 0x690u));
    put(rt, state + 0x774u, word(rt, state + 0x694u));
    put(rt, state + 0x764u, word(rt, state + 0x40u));
    put(rt, state + 0x768u, word(rt, state + 0x44u));
    put(rt, state + 0x76Cu, word(rt, state + 0x48u));
    if (static_cast<std::int8_t>(rt.memory().load8(state + 3u)) != 4)
        call(rt, ctx, 0x0895A004u, {word(rt, self), rt.memory().load8(state)});
    ctx.gpr[2] = 0u;
}

} // namespace
} // namespace big_0894106C
} // namespace gt::game

GT_DECOMP(0x0894106Cu, gt::game::big_0894106C::func_0894106C, gt::ReturnKind::Word);
