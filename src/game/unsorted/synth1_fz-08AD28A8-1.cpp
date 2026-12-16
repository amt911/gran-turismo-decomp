// New batch main-220 (draft, unverified). Structured C from tools.disasm; four functions of the eight listed.
//
// Skipped (not drafted; each needs a decision the asm alone doesn't settle, not a guess):
//  - 0x089DC808, 0x089BAF40, 0x0881E0AC: std::list / std::vector manipulation inlined into the body (node relinking,
//    reference-counted element release, inlined push_back, temporaries on the frame that the callees at 0x08A5BAD8 /
//    0x08A5B9EC / 0x08A87EEC / 0x089DB3B4 fill), whose exact memory shape has to be read from those helpers first.
//  - 0x08AC48D0: 170 instructions of compiler-generated 64-bit comparisons (`slt`/`sltu` pairs, `ins`, `movn`) over the
//    words at +0x120..+0x134 selecting between stack slots; the asm never names the source operation, so the draft would
//    be a register-level transcription rather than structured C.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f15):
// `call_set` / `call_setf` write them to ctx like the original does. Call results stay in v0 / v1 / f0 the way the
// recompiled callee leaves them (`call_keep`), because a callee that never writes v0 hands the caller's value on. The
// delay slot of a `jal` runs BEFORE the call; a likely branch's delay slot only when the branch is taken, the delay
// slot of a non-likely branch on both paths. v0 is set where the original sets it (including the paths that return the
// value the caller passed in). The dead stack is not reproduced, the frames that callees read are (GuestFrame, the
// original prologue's size).
//
// tools.sp_loads reports six `lw $s0/$s1` from the frame for func_08863340: they belong to the function that follows it
// (0x08863348), which the tool's range for a `j`-only stub swallows — this function is two instructions, `j 0x0886309C`
// and its delay slot.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_220_s1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 as the callee left them: what the next instruction of the original sees.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A call whose a0-a3 / t0-t3 the original sets before the jal.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}

// The callee-saved registers s0-s7 and fp as they were at entry: the original saves them in its frame and restores
// them before it returns or tail-calls, and the harness compares them.
class SavedRegs {
public:
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};
// A floating-point register as it was at entry (the callee-saved $f20 / $f21).
class SavedFloat {
public:
    SavedFloat(AllegrexContext &ctx, unsigned index) : ctx_(ctx), index_(index), saved_(ctx.fpr[index]) {}
    ~SavedFloat() { ctx_.fpr[index_] = saved_; }
    SavedFloat(const SavedFloat &) = delete;
    SavedFloat &operator=(const SavedFloat &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned index_;
    float saved_;
};

inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// A record copied word by word into the frame (the original's straight-line `lwc1` / `swc1` pairs).
inline void copy_words(Runtime &rt, u32 destination, u32 source, unsigned words) {
    for (unsigned i = 0; i < words; ++i) put(rt, destination + 4u * i, word(rt, source + 4u * i));
}

// 0x08863340 (a0 = object): the whole body is `j 0x0886309C` with `lw $a0, 0x0($a0)` in the delay slot, so the word at
// +0 of the object becomes the callee's a0. v0 is left alone.

// 0x0891EE68 (a0 = output, a1 = state object, a2 = byte flag): a three-state timer on word(a1 + 0x21C).
//  - state 0: with a non-negative word(a1 + 0x224) the fraction is value(a1 + 0x218) / 180, otherwise the word at +0x224
//    is cleared, a random number is drawn (2 x 0x08B1EFF8(0x08B1ED60(0x08CF28A8)), truncated to a word) into
//    word(a1 + 0x228) — replaced by 1 when the flag byte is set — and the value is reloaded; then, at 180 or above, the
//    word at +0x224 is cleared, the one at +0x220 zeroed and the state word +0x21C advanced; the word at +0x224 is
//    cleared on both paths.
//  - state 1: byte +0xC0 and word +0x220 are set to 1 when +0x220 was zero; fraction = (value - 180) / 120, and at 300
//    or above the state becomes 2 with +0x220 cleared.
//  - state 2: the same with 1 when +0x220 was zero, fraction = (value - 300) / 180, and at 480 or above
//    0x089281E4(word(a1 + 0x1E0), 3) runs and the state becomes 3 with +0x220 cleared.
//  - any other state: fraction = 0.
// The fraction is clamped to 1 at the top, and the table word(a1 + 0x228) picks the base (1 -> 0x08CF22A4, else
// 0x08CF237C); the 0x48-byte record word(a1 + 0x224) records in is copied to the frame and 0x0891E2A8(output, state
// object, frame, fraction) runs. v0 = output.

// 0x08AD28A8 (a0 = object, a1 = entry): refreshes the entry's geometry from the object's field at +4 and hands three
// numbers to the entry's virtual slot 0xC. The object's virtual slot 8 runs first (a1 = 0, f12 = field[0x54]); the
// entry's +0x10 receives field[0x50] and its +0x14 the float 0x08AD11E4(object + 0x210, object + 0x234, field + 0x20,
// field + 0x2C) answers. 0x08B4AA68(frame, field + 0x20, object + 0x210) fills the frame's vector, whose
// (frame[0xC], frame[0x14]) is turned into an angle in quarter turns (0x08B4A430 with the sign of the negated second
// component, flipped to its absolute value when byte object[0x27A] is zero, times 0x3F22F983) into the entry's +0x18.
// The first slot 0xC call gets field[0x60], ramped by field[0x64] between field[0x68] and field[0x6C] when it is below
// that limit; then the value 0x08AD23E4(object, f12 = max(that ramp with field[0x70] as answer, f13 = object[0x260]),
// scaled by object[0x244], goes to slot 0xC with a1 = 1.
void func_08AD28A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 entry = ctx.gpr[5];
    const u32 field = word(rt, entry + 4u);
    const u32 base = field + 0x20u;
    const u32 state_block = self + 0x1D0u;
    SavedRegs saved(ctx);
    SavedFloat saved_f20(ctx, 20);
    SavedFloat saved_f21(ctx, 21);
    GuestFrame frame(ctx, 0x90u);
    const float one = 1.0f;
    // The object's virtual slot 8, then field[0x50] into the entry.
    const u32 slot8 = word(rt, word(rt, entry) + 8u);
    const float amount = float_at(rt, base + 0x34u);
    (void)call_indirect(rt, ctx, slot8, {entry, 0u}, {amount});
    const float direct = float_at(rt, base + 0x30u);
    const u32 scratch = self + 0x210u;
    put_float(rt, entry + 0x10u, direct);
    const GuestResult geometry =
        call_setf(rt, ctx, 0x08AD11E4u, {scratch, self + 0x234u, base, field + 0x2Cu}, {});
    put_float(rt, entry + 0x14u, geometry.f0);
    // The frame's vector and the object's axis length.
    (void)call_set(rt, ctx, 0x08B4AA68u, {frame.at(0u), base, scratch});
    const float length = call_setf(rt, ctx, 0x08B4A720u, {frame.at(0u)}, {}).f0;
    const float inverse = 1.0f / std::sqrt(length);
    float magnitude = psp_mul(length, inverse);  // the jal's delay slot: f21 = length x (1 / sqrt(length))
    (void)call_setf(rt, ctx, 0x08B4A5E8u, {frame.at(0u)}, {inverse});
    (void)call_set(rt, ctx, 0x08B4E734u, {frame.at(0x20u), state_block});
    (void)call_set(rt, ctx, 0x08B4ACE0u, {frame.at(0xCu), frame.at(0x20u), base});
    // The angle: sqrt(y^2 + z^2) / object[0x254] below 1 takes sqrt(1 - (y / scale)^2) with the sign of -z, else -z.
    const float y = float_at(rt, frame.at(0xCu));
    const float z = float_at(rt, frame.at(0x14u));
    const float scale = float_at(rt, self + 0x254u);
    float angle_x = y;
    float angle_z = -z;
    if (std::sqrt(y * y + z * z) / scale < one) {
        angle_x = y / scale;
        angle_z = std::copysign(std::fabs(std::sqrt(one - angle_x * angle_x)), angle_z);
    }
    if (byte_u(rt, self + 0x27Au) == 0u) angle_z = std::fabs(angle_z);
    const float ratio = call_setf(rt, ctx, 0x08B4A430u, {}, {angle_x, angle_z}).f0;
    put_float(rt, entry + 0x18u, psp_mul(ratio, std::bit_cast<float>(0x3F22F983u)));
    // The entry's gain: field[0x60], ramped by field[0x64] between field[0x68] and field[0x6C].
    float gain = float_at(rt, field + 0x60u);
    if (float_at(rt, field + 0x64u) < one) {
        const u32 ramp = field + 0x38u;  // the asm's $v0
        put_float(rt, frame.at(0xCu), float_at(rt, ramp));
        put_float(rt, frame.at(0x10u), float_at(rt, ramp + 4u));
        put_float(rt, frame.at(0x14u), float_at(rt, ramp + 8u));
        const float moved = call_setf(rt, ctx, 0x08B4A9A0u, {frame.at(0u), frame.at(0xCu)}, {}).f0;
        const float projected = call_setf(rt, ctx, 0x08B49F3Cu, {}, {moved}).f0;
        const float limit = float_at(rt, field + 0x6Cu);
        if (projected < limit) {
            const float lower = float_at(rt, field + 0x68u);
            const float upper = float_at(rt, field + 0x64u);
            float scaled = upper;
            if (lower < projected) {
                float weight = (projected - lower) / (limit - lower);
                if (weight < 0.0f) {
                    weight = 0.0f;
                } else if (!(weight < one)) {
                    weight = one;
                }
                scaled = upper + psp_mul(weight, one - upper);
            }
            gain = psp_mul(gain, scaled);
        }
    }
    {
        const u32 slot = word(rt, word(rt, entry) + 0xCu);
        (void)call_indirect(rt, ctx, slot, {entry, 0u}, {gain});
    }
    const float ceiling = float_at(rt, field + 0x70u);
    if (magnitude < ceiling) magnitude = ceiling;
    const u32 table = word(rt, entry);  // read in the jal's delay slot, before the call
    const float answer = call_setf(rt, ctx, 0x08AD23E4u, {self}, {magnitude, float_at(rt, self + 0x260u)}).f0;
    const u32 slot = word(rt, table + 0xCu);
    (void)call_indirect(rt, ctx, slot, {entry, 1u}, {psp_mul(answer, float_at(rt, state_block + 0x74u))});
}

// 0x088EFD54 (a0 = self, a1 = element word, a2 = unused key word, a3 = index): with the index inside the signed byte
// table at [self + 0xD4] and its byte non-zero, drives the entry the object at [self + 4] keeps for that index through
// 0x088F0F24(entry, object, index, word, flag). 0x088DD0E4(object, index) < 0 or byte self[0x24] != 1 returns; the word
// argument only drives 0x088F0F24 when the index is 3..5 and the table byte is -1, where the entry is taken from
// [self + 0xCC][8] and its threshold at +0x14 is compared with a fractional part computed from the object's +0xC
// virtual slot 0x5C object (its byte +0x19 in tens) and the +0xC object's virtual slot 0x14 (a float). v0 is the word
// the original has in it on that path.

} // namespace
} // namespace new_batch_main_220_s1
} // namespace gt::game

GT_DECOMP(0x08AD28A8u, gt::game::new_batch_main_220_s1::func_08AD28A8, gt::ReturnKind::Word);
