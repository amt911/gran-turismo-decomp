// Hot batch 318: functions no route reaches (straight-line code, forward branches, simple loops and FPU arithmetic),
// drafted from `tools.disasm` with a register-level emitter (pipeline/bodyx.py), read against the asm and verified
// by synthetic cases.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_318 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
// `trunc.w.s` as the recompiled baseline does it: NaN and +inf give 0x7FFFFFFF, -inf 0x80000000, finite values
// truncate toward zero and clamp to the int32 range.
std::uint32_t trunc_to_word(float value) {
    if (std::isnan(value)) return 0x7FFFFFFFu;
    const double t = std::trunc(static_cast<double>(value));
    if (t >= 2147483647.0) return 0x7FFFFFFFu;
    if (t <= -2147483648.0) return 0x80000000u;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(t));
}
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap), and a
// zero divisor leaves hi = the dividend and lo = -1 (dividend >= 0) or 1, as Allegrex does.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
    if (b == 0) { ctx.lo = a >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = dividend; return; }
    if (b == -1) { ctx.lo = static_cast<std::uint32_t>(0u - dividend); ctx.hi = 0u; return; }
    ctx.lo = static_cast<std::uint32_t>(a / b);
    ctx.hi = static_cast<std::uint32_t>(a % b);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

u32 signed_byte(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}
u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08B062BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x60u); put(rt, frame.at(0x48u), G[31]); put(rt, frame.at(0x44u), G[21]); put(rt, frame.at(0x40u), G[20]); put(rt, frame.at(0x3Cu), G[19]); put(rt, frame.at(0x38u), G[18]); put(rt, frame.at(0x34u), G[17]); put(rt, frame.at(0x30u), G[16]); auto &F = ctx.fpr; G[21] = G[6]; G[20] = G[4] + 0xCu; G[19] = G[5]; G[18] = G[4] + 0x30u; G[16] = G[4]; G[17] = G[16] + 0x3Cu; put_float(rt, frame.at(0x54u), F[21]); put_float(rt, frame.at(0x50u), F[20]); G[1] = 0x3F800000u; F[20] = std::bit_cast<float>(G[1]); G[2] = word(rt, G[5] + 0xD8u); F[12] = float_at(rt, G[2] + 0x60u); call_here(rt, ctx, 0x08C45E40u); G[6] = G[3]; G[4] = G[18]; G[5] = frame.at(0xCu); put(rt, frame.at(0xCu), G[2]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); put(rt, frame.at(0x10u), G[3]); call_here(rt, ctx, 0x08C46718u); G[5] = G[19] + 0x5Cu; G[4] = G[20]; call_here(rt, ctx, 0x08C4AC84u); G[5] = G[2]; G[6] = G[3]; G[4] = G[17]; put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); put(rt, frame.at(0x4u), G[2]); put(rt, frame.at(0x8u), G[3]); call_here(rt, ctx, 0x08C4B5C8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08BBBEC4u); F[21] = F[0]; G[4] = G[17]; G[5] = G[20]; call_here(rt, ctx, 0x08BBBEC4u); F[21] = F[21] + F[0]; G[4] = G[18]; G[5] = frame.at(0u); F[20] = F[20] / F[21]; put_float(rt, frame.at(0x0u), F[20]); call_here(rt, ctx, 0x08C4ACD0u); G[4] = G[17]; G[5] = frame.at(0u); put_float(rt, frame.at(0x0u), F[20]); call_here(rt, ctx, 0x08C4ACD0u); G[5] = G[16]; F[0] = float_at(rt, G[16] + 0x64u); G[2] = word(rt, G[16] + 0x6Cu); F[12] = float_at(rt, G[16] + 0x60u); F[20] = psp_mul(F[20], F[0]); G[2] = (G[2] >> 12) & 0x3FFu; G[4] = G[2] << 5; G[2] = G[2] << 3; G[4] = G[4] - G[2]; put_float(rt, G[16] + 0x64u, F[20]); G[4] = G[4] + G[21]; call_here(rt, ctx, 0x08B057F0u); F[21] = float_at(rt, frame.at(0x54u)); F[20] = float_at(rt, frame.at(0x50u));  G[21] = word(rt, frame.at(0x44u)); G[20] = word(rt, frame.at(0x40u)); G[19] = word(rt, frame.at(0x3Cu)); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); }  } }
void func_0889B0B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); auto &F = ctx.fpr; G[18] = G[4] + 0x20u; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; put_float(rt, frame.at(0x20u), F[20]); G[1] = 0x3F800000u; F[20] = std::bit_cast<float>(G[1]); F[9] = float_at(rt, G[5] + 0x0u); F[10] = float_at(rt, G[5] + 0x4u); F[2] = float_at(rt, G[6] + 0x0u); F[3] = float_at(rt, G[6] + 0x4u); F[8] = float_at(rt, G[5] + 0x8u); F[2] = F[2] - F[9]; F[3] = F[3] - F[10]; F[1] = float_at(rt, G[6] + 0x8u); F[6] = float_at(rt, G[7] + 0x8u); F[0] = psp_mul(F[2], F[2]); F[1] = F[1] - F[8]; F[5] = psp_mul(F[3], F[3]); F[4] = float_at(rt, G[7] + 0x0u); F[6] = F[6] - F[8]; F[7] = psp_mul(F[1], F[1]); F[0] = F[0] + F[5]; F[5] = float_at(rt, G[7] + 0x4u); F[4] = F[4] - F[9]; put_float(rt, frame.at(0x8u), F[6]); F[0] = F[0] + F[7]; F[5] = F[5] - F[10]; put_float(rt, frame.at(0x0u), F[4]); G[5] = G[16]; F[0] = std::sqrt(F[0]); put_float(rt, frame.at(0x4u), F[5]); G[6] = frame.at(0u); F[0] = F[20] / F[0]; F[1] = psp_mul(F[1], F[0]); F[2] = psp_mul(F[2], F[0]); F[3] = psp_mul(F[3], F[0]); put_float(rt, G[16] + 0x8u, F[1]); put_float(rt, G[16] + 0x0u, F[2]); put_float(rt, G[16] + 0x4u, F[3]); call_here(rt, ctx, 0x088996D8u); G[5] = G[18]; F[2] = float_at(rt, G[16] + 0x20u); F[3] = float_at(rt, G[16] + 0x24u); F[1] = float_at(rt, G[16] + 0x28u); F[0] = psp_mul(F[2], F[2]); F[4] = psp_mul(F[3], F[3]); F[5] = psp_mul(F[1], F[1]); G[4] = G[16] + 0x10u; G[6] = G[16]; F[0] = F[0] + F[4]; F[0] = F[0] + F[5]; F[0] = std::sqrt(F[0]); F[0] = F[20] / F[0]; F[1] = psp_mul(F[0], F[1]); F[2] = psp_mul(F[0], F[2]); F[0] = psp_mul(F[0], F[3]); put_float(rt, G[16] + 0x28u, F[1]); put_float(rt, G[16] + 0x24u, F[0]); put_float(rt, G[16] + 0x20u, F[2]); call_here(rt, ctx, 0x088996D8u); put(rt, G[16] + 0xCu, 0u); put(rt, G[16] + 0x1Cu, 0u); put(rt, G[16] + 0x2Cu, 0u); F[0] = float_at(rt, G[17] + 0x0u); put_float(rt, G[16] + 0x30u, F[0]); F[1] = float_at(rt, G[17] + 0x4u); put_float(rt, G[16] + 0x34u, F[1]); F[0] = float_at(rt, G[17] + 0x8u); put_float(rt, G[16] + 0x3Cu, F[20]); put_float(rt, G[16] + 0x38u, F[0]); F[20] = float_at(rt, frame.at(0x20u));  G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x089DE7D4 (a0 = the object; v0 = its flag word at +0x140 after the update): constructor. The base 0x0896BDF8(object) runs first; the object gets two vtable words (+0 = 0x08CBC738, +0x38 = 0x08CBC970), the word 0x08C8CC04 at +0xE8,
// six zeroed 12-byte entries from +0xEC to +0x128, the empty-string data pointer (0x08D74FD0 + 0xC) at +0x134 and two members built with 0x089E4BB8 (+0x138, +0x13C). The flag word at +0x140 gets bits 0-1 set and bits 2-12
// cleared; +0x144 is cleared; three 16-byte records follow (+0x150, +0x170, +0x190: the last word -1, the float 1.0 in the first one's three words and in the others' last word, the rest 0) and the words +0x1B0..+0x1BC are cleared.
void func_089DE7D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    ctx.gpr[16] = self;
    call_set(rt, ctx, 0x0896BDF8u, {self});
    put(rt, self, 0x08CBC738u);
    put(rt, self + 0x38u, 0x08CBC970u);
    put(rt, self + 0xE8u, word(rt, 0x08C8CC04u));
    for (u32 entry = self + 0xECu; entry < self + 0x134u; entry += 0xCu) {
        put(rt, entry, 0u);
        put(rt, entry + 0x4u, 0u);
        put(rt, entry + 0x8u, 0u);
    }
    put(rt, self + 0x134u, 0x08D74FD0u + 0xCu);
    call_set(rt, ctx, 0x089E4BB8u, {self + 0x138u});
    call_set(rt, ctx, 0x089E4BB8u, {self + 0x13Cu});
    const float one = 1.0f;
    ctx.fpr[0] = one;
    // bits 2-12 cleared (`ins flags, zero, 2, 11`)
    const u32 flags = (word(rt, self + 0x140u) | 0x3u) & ~(((1u << 11) - 1u) << 2);
    ctx.gpr[2] = flags;
    put(rt, self + 0x140u, flags);
    put(rt, self + 0x144u, 0u);
    const u32 first = self + 0x150u, second = self + 0x170u, third = self + 0x190u;
    put_float(rt, first, one);
    put(rt, first + 0x10u, 0xFFFFFFFFu);
    put_float(rt, first + 0x4u, one);
    put_float(rt, first + 0x8u, one);
    put_float(rt, first + 0xCu, one);
    put(rt, second, 0u);
    put(rt, second + 0x10u, 0xFFFFFFFFu);
    put(rt, second + 0x4u, 0u);
    put(rt, second + 0x8u, 0u);
    put_float(rt, second + 0xCu, one);
    put(rt, third, 0u);
    put(rt, third + 0x10u, 0xFFFFFFFFu);
    put_float(rt, third + 0xCu, one);
    put(rt, third + 0x4u, 0u);
    put(rt, third + 0x8u, 0u);
    for (const u32 offset : {0x1B8u, 0x1B0u, 0x1BCu, 0x1B4u}) put(rt, self + offset, 0u);
}
// 0x0896ABF4 (a0 = the object, f12 / f13 = two scale floats; v0 = the last call's): 0x0896A178(object, 0) runs first, then
// 0x0896A35C(object, sp, sp+4, sp+8, sp+0xC) fills four words. Each is scaled (f12 for the 1st and 3rd, f13 for the 2nd and
// 4th) and written both to sp+0x2C..sp+0x20 and back to sp+0..sp+0xC, and 0x0896A9C4(object, sp+0x2C..sp+0x20) takes the copies;
// 0x0896A4E0(object) then 0x08966B20(object, sp+0x10..sp+0x1C) fills four more words, each read as an int32, converted to float,
// scaled by the same floats, given +0.5 and truncated to int32. Those four results are written back to sp+0x10..sp+0x1C and
// passed to 0x089668D8(object, them).
void func_0896ABF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x30u}, {31u, 0x34u}, {53u, 0x44u}, {52u, 0x40u}});
    const float scale_x = ctx.fpr[12];
    const float scale_y = ctx.fpr[13];
    ctx.gpr[16] = object;
    ctx.fpr[20] = scale_x;
    ctx.fpr[21] = scale_y;
    const u32 in_a = frame.at(0x0u), in_b = frame.at(0x4u), in_c = frame.at(0x8u), in_d = frame.at(0xCu);
    const u32 out_a = frame.at(0x2Cu), out_b = frame.at(0x28u), out_c = frame.at(0x24u), out_d = frame.at(0x20u);
    const u32 pick_a = frame.at(0x10u), pick_b = frame.at(0x14u), pick_c = frame.at(0x18u), pick_d = frame.at(0x1Cu);
    call_set(rt, ctx, 0x0896A178u, {object, 0u});
    call_set(rt, ctx, 0x0896A35Cu, {object, in_a, in_b, in_c, in_d});
    const float x = psp_mul(float_at(rt, in_a), scale_x);
    const float y = psp_mul(float_at(rt, in_b), scale_y);
    const float z = psp_mul(scale_x, float_at(rt, in_c));
    const float w = psp_mul(scale_y, float_at(rt, in_d));
    put_float(rt, out_a, x);
    put_float(rt, out_b, y);
    put_float(rt, out_c, z);
    put_float(rt, out_d, w);
    put_float(rt, in_a, x);
    put_float(rt, in_b, y);
    put_float(rt, in_c, z);
    put_float(rt, in_d, w);
    call_set(rt, ctx, 0x0896A9C4u, {object, out_a, out_b, out_c, out_d});
    call_set(rt, ctx, 0x0896A4E0u, {object});
    call_set(rt, ctx, 0x08966B20u, {object, pick_a, pick_b, pick_c, pick_d});
    const float half = std::bit_cast<float>(0x3F000000u);
    const s32 raw_a = static_cast<s32>(bits_of(float_at(rt, pick_a)));
    const s32 raw_b = static_cast<s32>(bits_of(float_at(rt, pick_b)));
    const s32 raw_c = static_cast<s32>(bits_of(float_at(rt, pick_c)));
    const s32 raw_d = static_cast<s32>(bits_of(float_at(rt, pick_d)));
    const u32 count_a = trunc_to_word(psp_mul(scale_x, static_cast<float>(raw_a)) + half);
    const u32 count_b = trunc_to_word(psp_mul(scale_x, static_cast<float>(raw_b)) + half);
    const u32 count_c = trunc_to_word(psp_mul(scale_y, static_cast<float>(raw_c)) + half);
    const u32 count_d = trunc_to_word(psp_mul(scale_y, static_cast<float>(raw_d)) + half);
    ctx.fpr[20] = std::bit_cast<float>(count_b);
    ctx.fpr[21] = std::bit_cast<float>(count_d);
    put_float(rt, pick_b, std::bit_cast<float>(count_b));
    put_float(rt, pick_d, std::bit_cast<float>(count_d));
    put_float(rt, pick_a, std::bit_cast<float>(count_a));
    put_float(rt, pick_c, std::bit_cast<float>(count_c));
    call_set(rt, ctx, 0x089668D8u, {object, count_a, count_b, count_c, count_d});
}
// 0x0899FD68 (a0 = the object, a1 = a pointer kept for 0x089AF5E8 and 0x089AB114 / 0x08A76AAC). 0x08A36C3C fills frame +8 and the
// object's first pointer goes to 0x08A34DA8 (a1 = 0x08CA4A14), then 0x08A5B9EC on frame +8. When the object's flags word at +0x13C
// has bit 4, 0x0899D06C, 0x0899D0D0 and 0x0899D108 run first (f12 from +0x150 / +0x120). The flags get bit 3 cleared and bit 2 passed to
// 0x089AF5E8, then 0x089AB114. With the pointer at +0x164 set, two blocks come from 0x08A76AA0 and 0x08A76AAC (the pointer is stored
// at frame +0), and the object's method +0xCC runs with a1 = the frame block, a2 = 1, a3 = the second block. v0 is 0 when +0x164 is 0.
void func_0899FD68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x30u), G[20]); auto &F = ctx.fpr; G[19] = frame.at(0x8u); G[17] = G[4]; G[4] = G[19]; G[18] = G[5]; call_here(rt, ctx, 0x08A36C3Cu); G[16] = word(rt, frame.at(0x8u)); { const bool tk = G[16] != 0u; G[5] = 0x08CA0000u; if (!tk) { G[4] = 0x08CA0000u; G[4] = 0x08CA4A0Cu; call_here(rt, ctx, 0x08A5BB7Cu); G[5] = 0x08CA0000u; } } G[5] = 0x08CA4A14u; G[4] = G[16]; call_here(rt, ctx, 0x08A34DA8u); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, G[17] + 0x13Cu); G[2] = G[3] & 0x10u; { const bool tk = G[2] == 0u; G[2] = G[3]; if (!tk) { F[12] = float_at(rt, G[17] + 0x150u); G[4] = G[17]; call_here(rt, ctx, 0x0899D06Cu); F[12] = float_at(rt, G[17] + 0x120u); G[4] = G[17]; call_here(rt, ctx, 0x0899D0D0u); F[12] = float_at(rt, G[17] + 0x120u); G[4] = G[17]; call_here(rt, ctx, 0x0899D108u); G[3] = word(rt, G[17] + 0x13Cu); G[2] = G[3]; } } G[2] = (G[2] & ~0x8u) | ((0u << 3) & 0x8u); G[5] = (G[2] >> 2) & 0x1u; put(rt, G[17] + 0x13Cu, G[2]); G[4] = G[18]; call_here(rt, ctx, 0x089AF5E8u); G[4] = G[18]; G[5] = 0u; call_here(rt, ctx, 0x089AB114u); G[2] = word(rt, G[17] + 0x164u); { const bool tk = G[2] == 0u; G[20] = frame.at(0xCu); if (!tk) { G[4] = G[20]; G[19] = frame.at(0x10u); call_here(rt, ctx, 0x08A76AA0u); G[16] = frame.at(0x4u); G[4] = G[19]; call_here(rt, ctx, 0x08A76AA0u); G[4] = G[16]; G[5] = frame.at(0u); put(rt, frame.at(0x0u), G[18]); call_here(rt, ctx, 0x08A76AACu); { const bool tk = G[19] == G[16]; G[5] = word(rt, frame.at(0x4u)); if (!tk) { G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); } } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[17] + 0x164u); { const bool tk = G[16] != 0u; if (tk) { G[2] = word(rt, G[16] + 0x0u); } else { G[4] = 0x08CA0000u; G[4] = 0x08CA485Cu; call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0x0u); } } G[4] = G[16]; G[5] = G[20]; G[3] = word(rt, G[2] + 0xCCu); G[6] = 0x1u; { const std::uint32_t tg = G[3]; G[7] = G[19]; call_here(rt, ctx, tg); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); } }  G[19] = word(rt, frame.at(0x2Cu)); G[17] = word(rt, frame.at(0x24u)); G[18] = word(rt, frame.at(0x28u)); G[16] = word(rt, frame.at(0x20u)); G[20] = word(rt, frame.at(0x30u)); }  } }
// 0x08866B40 (a0 = the object, a1 = a pair of words [a1] and [a1+4]). Calls 0x0890B3D8 and 0x0890B56C on the object's block at +0x98,
// 0x0890B3E0 with f12 = 1.0 and a2 = 0 on the second word, 0x08AF2640 on the object at +0x4524, 0x08916C58 on the first word; the
// returned pointer (plus 4, or 0) is stored at +0x30 of the block. 0x0888A0F4 gets the block's words through a frame buffer; with the
// pointer set, 0x08917060 follows. Then the object at +0x94 gets its vtable calls (+0x30 of its table, +0x14 of its table's owner).
void func_08866B40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x70u); put(rt, frame.at(0x68u), G[31]); put(rt, frame.at(0x64u), G[21]); put(rt, frame.at(0x60u), G[20]); put(rt, frame.at(0x5Cu), G[19]); put(rt, frame.at(0x58u), G[18]); put(rt, frame.at(0x54u), G[17]); put(rt, frame.at(0x50u), G[16]); auto &F = ctx.fpr; G[20] = G[4]; G[21] = G[20] + 0x4524u; G[19] = G[20] + 0x45D4u; G[18] = frame.at(0x14u); G[4] = word(rt, G[4] + 0x98u); G[17] = word(rt, G[5] + 0x0u); G[16] = word(rt, G[5] + 0x4u); call_here(rt, ctx, 0x0890B3D8u); G[4] = word(rt, G[20] + 0x98u); call_here(rt, ctx, 0x0890B56Cu); G[4] = word(rt, G[20] + 0x98u); G[5] = G[16]; G[1] = 0x3F800000u; F[12] = std::bit_cast<float>(G[1]); G[6] = 0u; call_here(rt, ctx, 0x0890B3E0u); G[4] = G[21]; call_here(rt, ctx, 0x08AF2640u); G[4] = G[20] + 0x45DCu; G[5] = G[17]; call_here(rt, ctx, 0x08916C58u); G[16] = G[2]; G[2] = word(rt, G[20] + 0x98u); G[3] = G[16] + 0x4u; if (G[16] == 0u) G[3] = 0u; put(rt, G[2] + 0x30u, G[3]); G[6] = G[19]; G[7] = G[17]; G[2] = word(rt, G[20] + 0x98u); G[4] = G[20] + 0x4584u; G[5] = G[18]; G[12] = word(rt, G[2] + 0x28u); G[13] = word(rt, G[2] + 0xE0u); G[8] = word(rt, G[2] + 0x20u); G[9] = word(rt, G[2] + 0x8u); G[10] = word(rt, G[2] + 0x10u); G[11] = word(rt, G[2] + 0x18u); put(rt, frame.at(0x18u), G[8]); put(rt, frame.at(0x1Cu), G[9]); put(rt, frame.at(0x20u), G[10]); put(rt, frame.at(0x24u), G[11]); put(rt, frame.at(0x28u), G[12]); put(rt, frame.at(0x2Cu), G[3]); put(rt, frame.at(0x38u), G[13]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x30u), 0u); put(rt, frame.at(0x34u), 0u); store8(frame.at(0x3Cu), 0u); put(rt, frame.at(0x40u), 0u); call_here(rt, ctx, 0x0888A0F4u); G[6] = G[19]; G[7] = G[17]; G[4] = G[16]; { const bool tk = G[16] == 0u; G[5] = G[18]; if (!tk) { call_here(rt, ctx, 0x08917060u); } } G[2] = word(rt, G[20] + 0x98u); G[5] = frame.at(0u); put(rt, G[2] + 0x34u, G[21]); G[3] = word(rt, G[20] + 0x3F98u); G[2] = word(rt, G[20] + 0x98u); G[6] = word(rt, G[20] + 0x94u); put(rt, frame.at(0x0u), G[3]); put(rt, frame.at(0x8u), G[2]); put(rt, frame.at(0x4u), 0u); G[2] = word(rt, G[6] + 0x0u); G[3] = word(rt, G[2] + 0x30u); { const std::uint32_t tg = G[3]; G[4] = G[6]; call_here(rt, ctx, tg); } G[4] = word(rt, G[20] + 0x94u); G[3] = word(rt, G[4] + 0x0u); G[2] = word(rt, G[3] + 0x14u); { const std::uint32_t tg = G[2]; call_here(rt, ctx, tg); }  G[21] = word(rt, frame.at(0x64u)); G[20] = word(rt, frame.at(0x60u)); G[19] = word(rt, frame.at(0x5Cu)); G[18] = word(rt, frame.at(0x58u)); G[17] = word(rt, frame.at(0x54u)); G[16] = word(rt, frame.at(0x50u)); }  } }
// 0x08869514 (a0 = the object, with two blocks at +0x90 and +0x1B0). 0x0890B56C and 0x0890B3D8 on the first block; 0x08869E84 on the
// second: when it is nonzero, 0x08869EC0 and 0x08869ECC give the value a1 of 0x0890B3E0 (f12 = 1.0, a2 = 0) on the first block, and
// the call's result is stored at +0x30 of it (0x0890B00C with the block's words when set). 0x08869ECC runs again, then the first
// block's words go to a frame buffer for 0x089098B8, and the object's sub-object at +0x1C0 gets vtable calls (+0x30, +0x14, +0x30)
// around 0x08B344E0 and 0x08B3457C.
void func_08869514(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x38u), G[18]); put(rt, frame.at(0x3Cu), G[19]); put(rt, frame.at(0x44u), G[31]); put(rt, frame.at(0x40u), G[20]); put(rt, frame.at(0x34u), G[17]); put(rt, frame.at(0x30u), G[16]); auto &F = ctx.fpr; G[18] = G[4] + 0x90u; G[19] = G[4]; G[4] = G[18]; G[20] = G[19] + 0x1B0u; call_here(rt, ctx, 0x0890B56Cu); G[4] = G[18]; call_here(rt, ctx, 0x0890B3D8u); G[4] = G[20]; G[5] = 0u; call_here(rt, ctx, 0x08869E84u); G[5] = 0u; { const bool tk = G[2] == 0u; G[4] = G[20]; if (!tk) { call_here(rt, ctx, 0x08869EC0u); G[4] = G[20]; G[5] = 0u; G[17] = G[2]; call_here(rt, ctx, 0x08869ECCu); G[16] = G[2]; G[4] = G[18]; G[5] = G[17]; G[1] = 0x3F800000u; F[12] = std::bit_cast<float>(G[1]); G[6] = 0u; call_here(rt, ctx, 0x0890B3E0u); G[7] = G[17]; G[4] = G[16]; { const bool tk = G[16] == 0u; put(rt, G[18] + 0x30u, G[16]); if (!tk) { G[8] = word(rt, G[18] + 0xFCu); G[6] = word(rt, G[18] + 0x8u); G[5] = word(rt, G[18] + 0x20u); G[8] = 0u < G[8] ? 1u : 0u; call_here(rt, ctx, 0x0890B00Cu); } } } } G[4] = G[20]; G[5] = 0u; G[16] = word(rt, G[18] + 0xE0u); call_here(rt, ctx, 0x08869ECCu); G[10] = word(rt, G[18] + 0x28u); G[6] = word(rt, G[18] + 0x20u); G[7] = word(rt, G[18] + 0x8u); G[8] = word(rt, G[18] + 0x10u); G[9] = word(rt, G[18] + 0x18u); G[3] = G[19] + 0x1A0u; G[4] = frame.at(0u); G[5] = 0u; put(rt, frame.at(0x4u), G[6]); put(rt, frame.at(0x8u), G[7]); put(rt, frame.at(0xCu), G[8]); put(rt, frame.at(0x10u), G[9]); put(rt, frame.at(0x14u), G[10]); put(rt, frame.at(0x18u), G[2]); put(rt, frame.at(0x0u), G[3]); put(rt, frame.at(0x24u), G[16]); put(rt, frame.at(0x1Cu), 0u); put(rt, frame.at(0x20u), 0u); store8(frame.at(0x28u), 0u); put(rt, frame.at(0x2Cu), 0u); call_here(rt, ctx, 0x089098B8u); G[4] = word(rt, G[19] + 0x1C0u); G[3] = word(rt, G[4] + 0x0u); G[2] = word(rt, G[3] + 0x30u); { const std::uint32_t tg = G[2]; G[5] = frame.at(0u); call_here(rt, ctx, tg); } G[4] = G[19]; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[19] + 0x1C0u); G[3] = word(rt, G[4] + 0x0u); G[2] = word(rt, G[3] + 0x14u); { const std::uint32_t tg = G[2]; call_here(rt, ctx, tg); } G[4] = G[19]; call_here(rt, ctx, 0x08B3457Cu); G[4] = word(rt, G[19] + 0x1C0u); G[3] = word(rt, G[4] + 0x0u); G[2] = word(rt, G[3] + 0x30u); { const std::uint32_t tg = G[2]; G[5] = 0u; call_here(rt, ctx, tg); }  G[18] = word(rt, frame.at(0x38u)); G[19] = word(rt, frame.at(0x3Cu)); G[20] = word(rt, frame.at(0x40u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); }  } }
// 0x088ACBA0 (a0 = the object, a1 = an output pointer, a2 = a vector index base, a3 = a 40-byte record table). Records are indexed
// by the object's word at +0x3D0 (record = a3 + 40 * index + 0x284) and by +0x3CC (self + 40 * index + 0x294 and + 0x29C). Vectors go
// through 0x08B4AD90, 0x08B4AC30, 0x08B4AC0C and 0x08B4ABCC in order; the sum of the last record's float at +0x29C and the
// vector's first component decides (f0 <= 0 skips) whether 0x08B4A560 and 0x08B4AC0C / 0x08B4AC30 run, with f12 = -sum * 0.5.
void func_088ACBA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x4Cu), G[31]); put(rt, frame.at(0x48u), G[22]); put(rt, frame.at(0x44u), G[21]); put(rt, frame.at(0x40u), G[20]); put(rt, frame.at(0x3Cu), G[19]); put(rt, frame.at(0x38u), G[18]); put(rt, frame.at(0x34u), G[17]); put(rt, frame.at(0x30u), G[16]); auto &F = ctx.fpr; G[22] = G[7] + 0x8u; G[20] = frame.at(0x28u); G[19] = G[5]; G[5] = G[6]; G[18] = frame.at(0x20u); G[17] = G[4]; G[21] = G[17] + 0x8u; G[16] = G[7]; G[2] = word(rt, G[4] + 0x3D0u); G[4] = G[18]; G[3] = G[2] << 5; G[2] = G[2] << 3; G[2] = G[2] + G[3]; G[2] = G[2] + G[7]; G[6] = G[2] + 0x284u; call_here(rt, ctx, 0x08B4AD90u); F[0] = float_at(rt, G[16] + 0x8u); F[1] = float_at(rt, G[22] + 0x4u); G[4] = frame.at(0u); G[5] = frame.at(0u); G[6] = G[21]; put_float(rt, frame.at(0x0u), F[0]); G[16] = frame.at(0x18u); put_float(rt, frame.at(0x4u), F[1]); call_here(rt, ctx, 0x08B4AC30u); G[4] = frame.at(0x8u); F[0] = float_at(rt, frame.at(0x0u)); F[1] = float_at(rt, frame.at(0x4u)); G[5] = G[4]; G[6] = G[18]; put_float(rt, frame.at(0x8u), F[0]); put_float(rt, frame.at(0xCu), F[1]); call_here(rt, ctx, 0x08B4AC0Cu); G[5] = G[19]; G[6] = word(rt, G[17] + 0x3CCu); F[1] = float_at(rt, frame.at(0xCu)); F[0] = float_at(rt, frame.at(0x8u)); G[2] = G[6] << 5; G[6] = G[6] << 3; G[6] = G[6] + G[2]; G[6] = G[6] + G[17]; G[6] = G[6] + 0x294u; G[4] = G[16]; put_float(rt, frame.at(0x14u), F[1]); put_float(rt, frame.at(0x10u), F[0]); call_here(rt, ctx, 0x08B4AD90u); G[4] = G[16]; G[5] = frame.at(0x10u); call_here(rt, ctx, 0x08B4ABCCu); G[2] = word(rt, G[17] + 0x3CCu); G[1] = 0x3F000000u; F[12] = std::bit_cast<float>(G[1]); G[4] = G[20]; G[3] = G[2] << 5; G[2] = G[2] << 3; G[2] = G[2] + G[3]; G[2] = G[2] + G[17]; F[1] = float_at(rt, G[2] + 0x29Cu); F[0] = F[0] + F[1]; F[1] = std::bit_cast<float>(0u); F[2] = -F[0]; ctx.set_fpu_condition(F[0] <= F[1]); { const bool tk = ctx.fpu_condition(); F[12] = psp_mul(F[2], F[12]); if (!tk) { F[0] = float_at(rt, frame.at(0x18u)); F[1] = float_at(rt, frame.at(0x1Cu)); put_float(rt, frame.at(0x28u), F[0]); put_float(rt, frame.at(0x2Cu), F[1]); call_here(rt, ctx, 0x08B4A560u); G[4] = G[22]; G[5] = G[22]; G[6] = G[20]; call_here(rt, ctx, 0x08B4AC0Cu); G[4] = G[21]; G[5] = G[21]; G[6] = G[20]; call_here(rt, ctx, 0x08B4AC30u); } }  G[22] = word(rt, frame.at(0x48u)); G[21] = word(rt, frame.at(0x44u)); G[20] = word(rt, frame.at(0x40u)); G[19] = word(rt, frame.at(0x3Cu)); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); }  } }
// 0x088AD340 (a0 = the object; v0 = the entry address (the float-returning callees leave it) or 0x088AB798's result): the vector A on the frame (+0x18: x, -z of the object's word +0x3EC point, then the y of the entry) and the vector B (+0x28 / +0x2C and +0x24 from the entry
// object + 0x70 + index * 68 (index = word +0x3E8), floats +4 and +8) are set; 0x08B4AC30(B, B, A) combines them and 0x08B4ABEC(B, object + 0x3E0) must give a length above 0. Then the scale f22 = 1.0 is
// 0x08B4ABCC(B, object + 0x3E0) / 0x08B4A708(object + 0x3E0) when that second length is not 0. The two floats of A are copied to a vector (+8) combined with 0x08B4AC30(+8, +8, +0x20); the pair at object + 0x3E0 is copied to frame +0
// and scaled by 0x08B4A560(frame + 0) (f12 = the scale); +8 / +0xC are copied to +0x10 and 0x08B4AC0C(+0x10, +0x10, frame + 0) added; the result (+0x10, +0x14 copied to +0x30) is added to object + 8 with 0x08B4AC0C(object + 8, object + 8, +0x30)
// and 0x088AB798(object, object + 4, 1) finishes it. f20-f22 are the caller's afterwards.
void func_088AD340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}, {16u, 0x40u}, {54u, 0x58u}, {53u, 0x54u}, {52u, 0x50u}});
    const u32 vector_a = frame.at(0x18u), vector_b = frame.at(0x28u);
    const u32 position = self + 0x3E0u;
    ctx.gpr[18] = vector_b;
    ctx.gpr[17] = self;
    ctx.gpr[16] = position;
    float scale = 1.0f;
    const float zero = 0.0f;
    ctx.fpr[22] = scale;
    ctx.fpr[21] = zero;
    const u32 point = word(rt, self + 0x3ECu);
    const u32 index = word(rt, self + 0x3E8u);
    const u32 entry = self + index * 68u + 0x70u;
    ctx.gpr[2] = entry;
    ctx.gpr[3] = point;
    put_float(rt, vector_a, float_at(rt, point));
    put_float(rt, vector_a + 0x4u, -float_at(rt, point + 0x8u));
    put_float(rt, vector_a + 0x8u, float_at(rt, entry + 0x4u));
    put_float(rt, vector_b, float_at(rt, entry + 0x4u));
    put_float(rt, vector_b + 0x4u, float_at(rt, entry + 0x8u));
    put_float(rt, frame.at(0x24u), float_at(rt, entry + 0x8u));
    call_set(rt, ctx, 0x08B4AC30u, {vector_b, vector_b, vector_a});
    call_set(rt, ctx, 0x08B4ABECu, {vector_b, position});
    if (zero < ctx.fpr[0]) {
        call_set(rt, ctx, 0x08B4A708u, {position});
        const float length = ctx.fpr[0];
        ctx.fpr[20] = length;
        if (!(length == zero)) {
            call_set(rt, ctx, 0x08B4ABCCu, {vector_b, position});
            scale = ctx.fpr[0] / length;
            ctx.fpr[22] = scale;
        }
        const u32 copy = frame.at(0x8u), direction = frame.at(0x0u), moved = frame.at(0x10u), target = frame.at(0x30u);
        put_float(rt, copy, float_at(rt, vector_a));
        put_float(rt, copy + 0x4u, float_at(rt, vector_a + 0x4u));
        call_set(rt, ctx, 0x08B4AC30u, {copy, copy, frame.at(0x20u)});
        ctx.fpr[12] = scale;
        put_float(rt, direction + 0x4u, float_at(rt, position + 0x4u));
        put_float(rt, direction, float_at(rt, position));
        call_set(rt, ctx, 0x08B4A560u, {direction});
        put_float(rt, moved, float_at(rt, copy));
        put_float(rt, moved + 0x4u, float_at(rt, copy + 0x4u));
        call_set(rt, ctx, 0x08B4AC0Cu, {moved, moved, direction});
        put_float(rt, target, float_at(rt, moved));
        put_float(rt, target + 0x4u, float_at(rt, moved + 0x4u));
        call_set(rt, ctx, 0x08B4AC0Cu, {self + 0x8u, self + 0x8u, target});
        call_set(rt, ctx, 0x088AB798u, {self, self + 0x4u, 1u});
    }
}
void func_0891B64C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xF0u); put(rt, frame.at(0xD0u), G[31]); put(rt, frame.at(0xCCu), G[19]); put(rt, frame.at(0xC8u), G[18]); put(rt, frame.at(0xC4u), G[17]); put(rt, frame.at(0xC0u), G[16]); auto &F = ctx.fpr; F[13] = std::bit_cast<float>(0u); G[7] = 0x6u; G[19] = G[6]; G[18] = frame.at(0x80u); G[17] = G[4]; G[16] = frame.at(0x40u); put_float(rt, frame.at(0xE0u), F[20]); G[1] = 0x3F800000u; F[20] = std::bit_cast<float>(G[1]); G[2] = word(rt, G[5] + 0x8u); F[12] = float_at(rt, G[6] + 0x4u); G[5] = frame.at(0u); G[4] = word(rt, G[2] + 0x61Cu); G[6] = frame.at(0xCu); call_here(rt, ctx, 0x088D390Cu); G[4] = G[16]; call_here(rt, ctx, 0x08B4E648u); F[0] = float_at(rt, frame.at(0x0u)); F[1] = float_at(rt, frame.at(0x4u)); G[5] = G[18]; put_float(rt, frame.at(0xB0u), F[0]); G[4] = G[16]; F[0] = float_at(rt, frame.at(0x8u)); put_float(rt, frame.at(0xB4u), F[1]); put_float(rt, frame.at(0xB8u), F[0]); put_float(rt, frame.at(0x80u), F[20]); put_float(rt, frame.at(0x94u), F[20]); put_float(rt, frame.at(0xA8u), F[20]); put_float(rt, frame.at(0xBCu), F[20]); put(rt, frame.at(0x90u), 0u); put(rt, frame.at(0xA0u), 0u); put(rt, frame.at(0x84u), 0u); put(rt, frame.at(0xA4u), 0u); put(rt, frame.at(0x88u), 0u); put(rt, frame.at(0x98u), 0u); put(rt, frame.at(0x8Cu), 0u); put(rt, frame.at(0x9Cu), 0u); put(rt, frame.at(0xACu), 0u); call_here(rt, ctx, 0x08B4E9D4u); G[4] = G[16]; F[12] = float_at(rt, frame.at(0x10u)); call_here(rt, ctx, 0x08B4F3B0u); F[12] = float_at(rt, frame.at(0xCu)); G[4] = G[16]; call_here(rt, ctx, 0x08B4F2E4u); F[12] = float_at(rt, frame.at(0x14u)); G[4] = G[16]; call_here(rt, ctx, 0x08B4F47Cu); F[0] = float_at(rt, G[19] + 0x0u); G[5] = G[18]; G[4] = G[16]; put_float(rt, frame.at(0xB0u), F[0]); put_float(rt, frame.at(0x80u), F[20]); put_float(rt, frame.at(0x94u), F[20]); put_float(rt, frame.at(0xA8u), F[20]); put_float(rt, frame.at(0xBCu), F[20]); put(rt, frame.at(0x90u), 0u); put(rt, frame.at(0xA0u), 0u); put(rt, frame.at(0x84u), 0u); put(rt, frame.at(0xA4u), 0u); put(rt, frame.at(0xB4u), 0u); put(rt, frame.at(0x88u), 0u); put(rt, frame.at(0x98u), 0u); put(rt, frame.at(0xB8u), 0u); put(rt, frame.at(0x8Cu), 0u); put(rt, frame.at(0x9Cu), 0u); put(rt, frame.at(0xACu), 0u); call_here(rt, ctx, 0x08B4E9D4u); G[5] = G[16]; G[4] = frame.at(0x28u); G[6] = frame.at(0x18u); put_float(rt, frame.at(0x24u), F[20]); put(rt, frame.at(0x18u), 0u); put(rt, frame.at(0x1Cu), 0u); put(rt, frame.at(0x20u), 0u); call_here(rt, ctx, 0x08B4A774u); G[2] = G[17]; F[2] = float_at(rt, frame.at(0x30u)); F[1] = float_at(rt, frame.at(0x28u)); F[0] = float_at(rt, frame.at(0x2Cu)); put_float(rt, G[17] + 0x8u, F[2]); put_float(rt, G[17] + 0x4u, F[0]); put_float(rt, G[17] + 0x0u, F[1]); F[20] = float_at(rt, frame.at(0xE0u));  G[19] = word(rt, frame.at(0xCCu)); G[18] = word(rt, frame.at(0xC8u)); G[17] = word(rt, frame.at(0xC4u)); G[16] = word(rt, frame.at(0xC0u)); }  } }
// 0x08982EA8 (a0 = the object; v0 = object + 0x21C, v1 = object + 0x228): constructor. Base 0x0896BDF8(object); vtable words +0 = 0x08CCCAB8, +0x38 = 0x08CCCCF4; the member at +0xF0 is built with 0x08984824. A circular list head at +0x1E4 (pointing to itself,
// +0x1E0 = the empty-string data pointer 0x08D74FD0 + 0xC) gets a first node: 0x08A5BC20(0xC, 4) allocates it, its +8 part is built with 0x08B88F44(node + 8, frame + 4) when not null, and 0x08B5C078(node, head) links it. The temporary
// string on the frame (+4) is released (unless it is the empty header its count 0x08B60804(data - 4, -1) drops and, with none left, 0x08B8542C(header, sp) frees it). Then the flag +0x1EC = 1, +0x1F0 = 0, two members 0x08A76AA0(+0x1F4 / +0x1F8),
// the float 1.0 at +0x200, 10.0 at +0x238, and the other fields (bytes at +0x1FC, +0x204..+0x206, words +0x208..+0x21C, two 8-byte pairs at +0x21C / +0x228 (+4, +8 words), +0x23C, +0x234) and the member's bytes (+0xF0 + 0xC4 = 1, +0x38, +0x36, +0x37 = 0) are set.
void func_08982EA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[21] = 1u;
    ctx.gpr[16] = self;
    call_set(rt, ctx, 0x0896BDF8u, {self});
    put(rt, self, 0x08CCCAB8u);
    const u32 member = self + 0xF0u;
    ctx.gpr[19] = member;
    put(rt, self + 0x38u, 0x08CCCCF4u);
    call_set(rt, ctx, 0x08984824u, {member});
    const u32 empty = 0x08D74FD0u;
    ctx.gpr[20] = empty;
    const u32 text_data = empty + 0xCu;
    const u32 head = self + 0x1E4u;
    ctx.gpr[17] = head;
    put(rt, self + 0x1E0u, text_data);
    put(rt, self + 0x1E4u, head);
    put(rt, head + 0x4u, head);
    put(rt, frame.at(0x4u), text_data);
    const u32 node = call_set(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
    ctx.gpr[18] = node;
    if (node + 0x8u != 0u) call_set(rt, ctx, 0x08B88F44u, {node + 0x8u, frame.at(0x4u)});
    call_set(rt, ctx, 0x08B5C078u, {node, head});
    const u32 data = word(rt, frame.at(0x4u));
    const u32 header = data - 0xCu;
    ctx.gpr[17] = header;
    if (header != empty) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    put(rt, self + 0x1ECu, 1u);
    put(rt, self + 0x1F0u, 0u);
    call_set(rt, ctx, 0x08A76AA0u, {self + 0x1F4u});
    call_set(rt, ctx, 0x08A76AA0u, {self + 0x1F8u});
    put_float(rt, self + 0x200u, 1.0f);
    const u32 pair_1 = self + 0x21Cu, pair_2 = self + 0x228u;
    ctx.gpr[2] = pair_1;
    ctx.gpr[3] = pair_2;
    ctx.fpr[0] = 10.0f;
    for (const u32 offset : {0x1FCu, 0x204u, 0x205u, 0x206u}) store8(self + offset, 0u);
    for (const u32 offset : {0x208u, 0x20Cu, 0x210u, 0x214u, 0x218u, 0x21Cu}) put(rt, self + offset, 0u);
    put(rt, pair_1 + 0x8u, 0u);
    put(rt, pair_1 + 0x4u, 0u);
    put(rt, pair_2 + 0x8u, 0u);
    put(rt, pair_2 + 0x4u, 0u);
    put(rt, self + 0x228u, 0u);
    put_float(rt, self + 0x238u, 10.0f);
    put(rt, self + 0x23Cu, 0u);
    put(rt, self + 0x234u, 0u);
    store8(member + 0xC4u, 1u);
    store8(member + 0x38u, 0u);
    store8(member + 0x36u, 0u);
    store8(member + 0x37u, 0u);
}
// 0x088CB668 (a0 = the object, a1 = a pointer to a pointer, a2 / a3 = two output blocks; f12 = a float). Calls the method at +0x2C of the
// object's first table (+0x1C) on the pointer, then, when the returned object is set, its method +0x10 with a1 = frame(0); then the
// method at +0x1C of the object at +0x63C with a block built on the frame (a1 = 2 when +0x30 is 4) and the method at +0x8 of the
// result, 0x089545BC on the frame's vector, and the two output blocks get the floats; the method +0x18 of a2 runs when a2 is set.
// v0 is the byte flag at frame +0x3C (1), or 0 when the first call returns 0.
void func_088CB668(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xD0u); put(rt, frame.at(0xACu), G[19]); put(rt, frame.at(0xA8u), G[18]); put(rt, frame.at(0xA4u), G[17]); put(rt, frame.at(0xA0u), G[16]); put(rt, frame.at(0xB8u), G[31]); put(rt, frame.at(0xB4u), G[21]); put(rt, frame.at(0xB0u), G[20]); auto &F = ctx.fpr; G[3] = G[5]; G[19] = frame.at(0x10u); G[18] = G[7]; G[17] = G[6]; G[16] = G[4]; put_float(rt, frame.at(0xC0u), F[20]); F[20] = F[12]; put_float(rt, frame.at(0xCCu), F[23]); put_float(rt, frame.at(0xC8u), F[22]); put_float(rt, frame.at(0xC4u), F[21]); G[5] = word(rt, G[5] + 0x0u); G[20] = word(rt, G[16] + 0x5F0u); G[21] = word(rt, G[16] + 0x5F4u); G[2] = word(rt, G[5] + 0x1Cu); G[5] = word(rt, G[4] + 0x2Cu); { const std::uint32_t tg = G[2]; G[4] = G[3]; call_here(rt, ctx, tg); } G[4] = G[2]; { const bool tk = G[2] == 0u; G[5] = frame.at(0u); if (!tk) { G[2] = word(rt, G[2] + 0x0u); G[3] = word(rt, G[2] + 0x10u); { const std::uint32_t tg = G[3]; call_here(rt, ctx, tg); } G[6] = word(rt, G[16] + 0x30u); G[7] = word(rt, G[16] + 0x63Cu); G[5] = 0x2u; G[2] = G[6] ^ 0x4u; if (G[2] != 0u) G[5] = 0u; G[3] = 0x3u; put(rt, frame.at(0x4Cu), G[5]); G[4] = G[7]; put(rt, frame.at(0x50u), G[6]); put_float(rt, frame.at(0x58u), F[20]); put(rt, frame.at(0x48u), G[3]); put(rt, frame.at(0x54u), 0u); put(rt, frame.at(0x5Cu), 0u); G[3] = word(rt, G[7] + 0x0u); G[2] = word(rt, G[3] + 0x1Cu); { const std::uint32_t tg = G[2]; F[21] = float_at(rt, frame.at(0x4u)); call_here(rt, ctx, tg); } G[3] = word(rt, G[2] + 0x0u); G[5] = word(rt, G[16] + 0x63Cu); G[4] = G[2]; G[2] = word(rt, G[3] + 0x8u); { const std::uint32_t tg = G[2]; G[6] = frame.at(0x48u); call_here(rt, ctx, tg); } F[20] = float_at(rt, frame.at(0x74u)); G[4] = G[19]; F[22] = float_at(rt, frame.at(0x70u)); F[23] = float_at(rt, frame.at(0x78u)); call_here(rt, ctx, 0x089545BCu); G[1] = 0x3F800000u; F[0] = std::bit_cast<float>(G[1]); F[20] = -F[20]; F[21] = F[21] + F[0]; G[2] = 0x1u; store8(frame.at(0x3Cu), G[2]); G[4] = G[17]; G[5] = G[19]; put_float(rt, G[18] + 0x0u, F[22]); put_float(rt, G[18] + 0x8u, F[20]); put_float(rt, frame.at(0x14u), F[21]); put(rt, frame.at(0x40u), G[20]); put(rt, frame.at(0x44u), G[21]); put_float(rt, frame.at(0x10u), F[22]); { const bool tk = G[17] == 0u; put_float(rt, frame.at(0x18u), F[20]); if (!tk) { G[3] = word(rt, G[17] + 0x0u); G[2] = word(rt, G[3] + 0x18u); { const std::uint32_t tg = G[2]; call_here(rt, ctx, tg); } } } G[2] = load8(frame.at(0x3Cu)); { const bool tk = G[2] != 0u; if (tk) { put_float(rt, G[18] + 0x4u, F[23]); } else { F[0] = float_at(rt, frame.at(0x1Cu)); put_float(rt, G[18] + 0x4u, F[0]); } } } } F[23] = float_at(rt, frame.at(0xCCu)); F[22] = float_at(rt, frame.at(0xC8u)); F[21] = float_at(rt, frame.at(0xC4u)); F[20] = float_at(rt, frame.at(0xC0u));  G[19] = word(rt, frame.at(0xACu)); G[18] = word(rt, frame.at(0xA8u)); G[17] = word(rt, frame.at(0xA4u)); G[16] = word(rt, frame.at(0xA0u)); G[21] = word(rt, frame.at(0xB4u)); G[20] = word(rt, frame.at(0xB0u)); }  } }
// 0x0897837C (a1 = a pointer kept for 0x08978000 and the final call, a2 = a count, a3 = an output block with four object pointers
// at +0, +4, +8, +0xC). With a positive count the first object's method +0x3C gives the value the final call takes as a1. Each of
// the next objects (up to four) gives a float by its method +0x54 (f22, f21, f20; 1.0 when the count is too small). 0x08978000 fills
// frame +0, and the frame's object gets method +0x138 with f12..f14 = f22, f21, f20 and a1 = that value, then 0x08A5B9EC on the frame.
// A null object calls 0x08A5BB7C with a message first.
void func_0897837C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x10u), G[16]); auto &F = ctx.fpr; G[20] = 0u; G[19] = G[5]; G[18] = G[7]; G[17] = G[6]; put_float(rt, frame.at(0x38u), F[22]); put_float(rt, frame.at(0x34u), F[21]); { const bool tk = static_cast<std::int32_t>(G[6]) <= 0; put_float(rt, frame.at(0x30u), F[20]); if (!tk) { G[16] = word(rt, G[7] + 0x0u); { const bool tk = G[16] != 0u; if (tk) { G[3] = word(rt, G[16] + 0x0u); } else { G[4] = 0x08CA0000u; G[4] = 0x08CA2F84u; call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x0u); } } G[2] = word(rt, G[3] + 0x3Cu); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } G[20] = G[2]; } } G[2] = static_cast<std::int32_t>(G[17]) < 2 ? 1u : 0u; G[1] = 0x3F800000u; F[22] = std::bit_cast<float>(G[1]); { const bool tk = G[2] != 0u; G[2] = static_cast<std::int32_t>(G[17]) < 3 ? 1u : 0u; if (!tk) { G[16] = word(rt, G[18] + 0x4u); { const bool tk = G[16] != 0u; if (tk) { G[3] = word(rt, G[16] + 0x0u); } else { G[4] = 0x08CA0000u; G[4] = 0x08CA2F84u; call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x0u); } } G[2] = word(rt, G[3] + 0x54u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } F[22] = F[0]; G[2] = static_cast<std::int32_t>(G[17]) < 3 ? 1u : 0u; } } G[1] = 0x3F800000u; F[21] = std::bit_cast<float>(G[1]); { const bool tk = G[2] != 0u; G[2] = static_cast<std::int32_t>(G[17]) < 4 ? 1u : 0u; if (!tk) { G[16] = word(rt, G[18] + 0x8u); { const bool tk = G[16] != 0u; if (tk) { G[3] = word(rt, G[16] + 0x0u); } else { G[4] = 0x08CA0000u; G[4] = 0x08CA2F84u; call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x0u); } } G[2] = word(rt, G[3] + 0x54u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } F[21] = F[0]; G[2] = static_cast<std::int32_t>(G[17]) < 4 ? 1u : 0u; } } G[1] = 0x3F800000u; F[20] = std::bit_cast<float>(G[1]); { const bool tk = G[2] != 0u; G[5] = G[19]; if (!tk) { G[16] = word(rt, G[18] + 0xCu); { const bool tk = G[16] != 0u; if (tk) { G[3] = word(rt, G[16] + 0x0u); } else { G[4] = 0x08CA0000u; G[4] = 0x08CA2F84u; call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x0u); } } G[2] = word(rt, G[3] + 0x54u); { const std::uint32_t tg = G[2]; G[4] = G[16]; call_here(rt, ctx, tg); } F[20] = F[0]; G[5] = G[19]; } } G[4] = frame.at(0u); call_here(rt, ctx, 0x08978000u); G[16] = word(rt, frame.at(0x0u)); { const bool tk = G[16] != 0u; if (tk) { G[3] = word(rt, G[16] + 0x0u); } else { G[4] = 0x08CA0000u; G[4] = 0x08CA2F94u; call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x0u); } } F[12] = F[22]; F[13] = F[21]; F[14] = F[20]; G[2] = word(rt, G[3] + 0x138u); G[4] = G[16]; { const std::uint32_t tg = G[2]; G[5] = G[20]; call_here(rt, ctx, tg); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); F[22] = float_at(rt, frame.at(0x38u)); F[21] = float_at(rt, frame.at(0x34u)); F[20] = float_at(rt, frame.at(0x30u));  G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x089D5E94 (a0 = the context for 0x089D5DF4, a2 = an opcode that must be 6, a3 = the values; v0 = 6 when the opcode differs, else the
// last release's). The context at sp is built (0x089D5DF4(sp)), the temporaries sp+4 (0x089AB370, from a3) and sp+8 (0x089A354C, from
// a3+4) are filled, the word at sp gets the sp+4 word at +0x1C and 0x089D5B7C(word at sp, word at sp+8) runs. The four values at a3+8,
// a3+0xC, a3+0x10 and a3+0x14 are then called through their own vtable (entry +0x3C for the first two, +0x54 for the last two, each with the
// value as a0) and what they return is stored on the word at sp: +0x28 and +0x2C as words, +0x34 and +0x38 as floats. Every object and
// temporary is null-checked first (0x08CA6E2C for the word at sp, 0x08CA6DE0 for the others), and the two temporaries and the context are
// released with 0x08A5B9EC.
void func_089D5E94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 opcode = ctx.gpr[6];
    const u32 values = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}});
    const u32 context = frame.at(0u), first = frame.at(0x4u), second = frame.at(0x8u);
    ctx.gpr[2] = 6u;
    if (opcode != 6u) return;
    call_set(rt, ctx, 0x089D5DF4u, {context});
    call_set(rt, ctx, 0x089AB370u, {first, values});
    call_set(rt, ctx, 0x089A354Cu, {second, values + 0x4u});
    const auto checked_owner = [&]() {
        const u32 owner = word(rt, context);
        if (owner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6E2Cu});
        return owner;
    };
    u32 owner = checked_owner();
    put(rt, owner + 0x1Cu, word(rt, first));
    owner = checked_owner();
    call_set(rt, ctx, 0x089D5B7Cu, {owner, word(rt, second)});

    // Each value at values+source is asked through its vtable entry `slot`; the answer goes to owner+target.
    struct Field { u32 source, slot, target; bool is_float; };
    static constexpr Field fields[] = {
        {0x8u, 0x3Cu, 0x28u, false}, {0xCu, 0x3Cu, 0x2Cu, false}, {0x10u, 0x54u, 0x34u, true}, {0x14u, 0x54u, 0x38u, true}};
    for (const Field &field : fields) {
        owner = checked_owner();
        const u32 value = word(rt, values + field.source);
        if (value == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6DE0u});
        const u32 vtable = word(rt, value);
        ctx.gpr[3] = vtable;
        const u32 answer = call_indirect(rt, ctx, word(rt, vtable + field.slot), {value});
        if (field.is_float) put_float(rt, owner + field.target, ctx.fpr[0]);
        else put(rt, owner + field.target, answer);
    }
    call_set(rt, ctx, 0x08A5B9ECu, {second});
    call_set(rt, ctx, 0x08A5B9ECu, {first});
    call_set(rt, ctx, 0x08A5B9ECu, {context});
}
void func_08A12C54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); auto &F = ctx.fpr; G[16] = G[4]; G[17] = G[16] + 0x240u; put_float(rt, frame.at(0x20u), F[20]); call_here(rt, ctx, 0x089C1614u); G[2] = 0x08CD0000u; G[2] = 0x08CD0418u; put(rt, G[16] + 0x0u, G[2]); G[4] = G[16] + 0x10u; G[1] = 0x3F800000u; F[20] = std::bit_cast<float>(G[1]); put(rt, G[16] + 0xCu, 0u); call_here(rt, ctx, 0x08B28D34u); G[2] = 0x08A10000u; G[2] = 0x08A13BE0u; G[5] = 0u; put(rt, frame.at(0x8u), G[2]); G[4] = 0x3u; G[2] = 0x00010000u; put(rt, frame.at(0xCu), G[16]); put(rt, frame.at(0x4u), G[2]); put(rt, frame.at(0x0u), 0u); call_here(rt, ctx, 0x08B2E314u); G[4] = G[2]; call_here(rt, ctx, 0x08B2E134u); G[6] = G[2]; G[5] = frame.at(0u); G[7] = 0u; G[4] = frame.at(0x8u); call_here(rt, ctx, 0x08B1B92Cu); put(rt, G[16] + 0x3Cu, G[2]); G[4] = G[16] + 0x5Cu; store8(G[16] + 0x40u, 0u); store8(G[16] + 0x41u, 0u); put(rt, G[16] + 0x44u, 0u); put(rt, G[16] + 0x48u, 0u); put(rt, G[16] + 0x4Cu, 0u); put(rt, G[16] + 0x50u, 0u); put(rt, G[16] + 0x54u, 0u); put(rt, G[16] + 0x58u, 0u); call_here(rt, ctx, 0x08C15D40u); G[4] = G[16] + 0xA0u; put(rt, G[16] + 0x78u, 0u); put(rt, G[16] + 0x7Cu, 0u); put(rt, G[16] + 0x80u, 0u); put(rt, G[16] + 0x84u, 0u); put(rt, G[16] + 0x88u, 0u); put(rt, G[16] + 0x8Cu, 0u); put(rt, G[16] + 0x90u, 0u); put(rt, G[16] + 0x94u, 0u); put(rt, G[16] + 0x98u, 0u); put(rt, G[16] + 0x9Cu, 0u); call_here(rt, ctx, 0x08B2410Cu); G[4] = G[16] + 0x140u; call_here(rt, ctx, 0x08A19CC0u); G[4] = G[16] + 0x178u; call_here(rt, ctx, 0x08A19CC0u); G[2] = 0x4u; G[3] = 0u; put(rt, G[16] + 0x1B8u, G[2]); G[2] = 0u; G[4] = G[16] + 0x200u; put(rt, G[16] + 0x1C0u, G[2]); put(rt, G[16] + 0x1C4u, G[3]); put_float(rt, G[16] + 0x1B0u, F[20]); put_float(rt, G[16] + 0x1B4u, F[20]); put(rt, G[16] + 0x1BCu, 0u); put(rt, G[16] + 0x1C8u, 0u); store8(G[16] + 0x1F4u, 0u); store8(G[16] + 0x1F5u, 0u); store8(G[16] + 0x1F6u, 0u); store8(G[16] + 0x1F7u, 0u); store8(G[16] + 0x1F8u, 0u); store8(G[16] + 0x1F9u, 0u); store8(G[16] + 0x1FAu, 0u); store8(G[16] + 0x1FBu, 0u); put(rt, G[16] + 0x1FCu, 0u); call_here(rt, ctx, 0x08B28D34u); G[4] = G[17]; call_here(rt, ctx, 0x08ACECFCu); G[4] = G[16] + 0x78u; store8(G[16] + 0x780u, 0u); G[5] = 0x1u; G[6] = 0u; store8(G[16] + 0x781u, 0u); G[7] = 0u; store8(G[16] + 0x782u, 0u); put(rt, G[16] + 0x784u, 0u); call_here(rt, ctx, 0x08ACCF00u); G[7] = 0u; G[4] = G[16] + 0x8Cu; G[5] = 0x1u; G[6] = 0u; call_here(rt, ctx, 0x08ACCF00u); G[4] = G[16] + 0x1CCu; G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08A128E0u); G[6] = 0u; G[4] = G[16] + 0x1E0u; G[5] = 0u; call_here(rt, ctx, 0x08A128E0u); F[12] = F[20]; G[4] = G[17]; call_here(rt, ctx, 0x08ACCC38u); G[4] = G[17]; G[5] = 0u; call_here(rt, ctx, 0x08ACCBA0u); G[2] = 0x08D00000u; G[4] = word(rt, 0x08CFFAACu); G[5] = 0x1u; call_here(rt, ctx, 0x08ACF184u); F[20] = float_at(rt, frame.at(0x20u));  G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_318
} // namespace gt::game

#define HOT318(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_318::name, gt::ReturnKind::kind)
// HOT318(0x08B062BCu, func_08B062BC, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT318(0x0889B0B0u, func_0889B0B0, Word);  // a synthetic case mismatched: to fix
HOT318(0x089DE7D4u, func_089DE7D4, Word);
HOT318(0x0896ABF4u, func_0896ABF4, Word);
// HOT318(0x0899FD68u, func_0899FD68, Word);  // no comparable synthetic case yet
// HOT318(0x08866B40u, func_08866B40, Word);  // no comparable synthetic case yet
// HOT318(0x08869514u, func_08869514, Word);  // no comparable synthetic case yet
// HOT318(0x088ACBA0u, func_088ACBA0, Word);  // no comparable synthetic case yet
HOT318(0x088AD340u, func_088AD340, Word);
// HOT318(0x0891B64Cu, func_0891B64C, Word);  // no comparable synthetic case yet
HOT318(0x08982EA8u, func_08982EA8, Word);
// HOT318(0x088CB668u, func_088CB668, Word);  // no comparable synthetic case yet
// HOT318(0x0897837Cu, func_0897837C, Word);  // no comparable synthetic case yet
HOT318(0x089D5E94u, func_089D5E94, Word);
// HOT318(0x08A12C54u, func_08A12C54, Word);  // no comparable synthetic case yet
