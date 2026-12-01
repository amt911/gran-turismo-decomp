// Hot batch 188: twenty-three-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_188 {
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
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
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

void func_088183D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0xB0u); G[2] = word(rt, frame.at(0xB0u)); G[16] = G[4]; G[4] = frame.at(0x14u); put(rt, frame.at(0u), G[5]); G[5] = word(rt, G[2]); store8(frame.at(5u), G[6]); G[2] = 1u; G[6] = 0x80u; put(rt, frame.at(8u), G[8]); store8(frame.at(0xCu), G[10]); put(rt, frame.at(0x10u), G[11]); store8(frame.at(4u), G[2]); call_here(rt, ctx, 0x08B7C830u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08818168u); } G[16] = s0; }
void func_0881FD90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = word(rt, G[6]); G[4] = 0x08C99294u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[2]; tail = true; } } G[16] = s0; if (tail) jump(ctx, 0x0881FAF8u); }
void func_0885EC98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[2] = word(rt, G[4]); G[16] = word(rt, G[2] + 0x5ACu); G[4] = G[16]; call_here(rt, ctx, 0x088DA0BCu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x088DE700u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x088A40B0u); G[4] = G[16]; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x088DA57Cu); }
void func_0886A2EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF680u; G[17] = G[4] + 4u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 4u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 4u, 0u); } } G[16] = s0; G[17] = s1; }
void func_0886B5A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = high_half(0x08CE2E30u); G[16] = G[4]; G[4] = 0x08CE2E30u; call_here(rt, ctx, 0x08B344E0u); G[3] = 0x08CE2E58u; G[2] = word(rt, G[3] + 0x30u); G[5] = G[16]; G[4] = G[2] << 4; G[2] <<= 2; G[4] -= G[2]; G[4] += G[3]; call_here(rt, ctx, 0x08B1FBECu); G[4] = 0x08CE2E30u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
void func_08887180(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; call_here(rt, ctx, 0x08887094u); G[3] = word(rt, G[2]); put(rt, G[16], G[3]); G[2] = word(rt, G[2] + 4u); put(rt, G[16] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = G[16]; } G[16] = s0; }
void func_08894C6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x28u; G[16] = 0u; for (;;) { G[4] = G[17]; G[5] = 1u; call_here(rt, ctx, 0x08B1C958u); G[2] |= G[3]; if (G[2] == 0u) break; G[16] += 1u; } G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x08B1C958u); G[4] = 1u << (G[16] & 31u); G[2] = G[4] + G[2]; } G[16] = s0; G[17] = s1; }
void func_088A532C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC2BD0u; G[3] = G[4] + 0x38u; put(rt, G[4], G[2]); if (G[3] != 0u) { G[16] = G[4] + 0x4B8u; G[17] = 3u; if (G[3] != G[16]) { G[16] -= 0x180u; do { G[17] -= 1u; G[4] = G[16]; call_here(rt, ctx, 0x08932448u); G[16] -= 0x180u; } while (G[17] != 0u); } } } G[16] = s0; G[17] = s1; }
void func_088A5388(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC2BD0u; G[3] = G[4] + 0x38u; put(rt, G[4], G[2]); if (G[3] != 0u) { G[16] = G[4] + 0x4B8u; G[17] = 3u; if (G[3] != G[16]) { G[16] -= 0x180u; do { G[17] -= 1u; G[4] = G[16]; call_here(rt, ctx, 0x08932448u); G[16] -= 0x180u; } while (G[17] != 0u); } } } G[16] = s0; G[17] = s1; }
void func_088A60E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[6]; G[16] = G[5]; G[3] = word(rt, G[4]); G[2] = sext(load8(G[3] + 8u), 8u); G[4] = G[2] << 9; G[2] <<= 7; G[4] -= G[2]; G[4] += G[3]; G[4] += 0x38u; call_here(rt, ctx, 0x08932558u); G[4] = G[2]; G[6] = G[16]; G[7] = G[17]; G[5] = G[3]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08930A9Cu); }
void func_088B1938(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC30D0u; G[16] = G[4]; G[3] = word(rt, G[4] + 4u); put(rt, G[16], G[2]); G[4] = G[3]; if (G[3] != 0u) { G[2] = word(rt, G[3]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[2] = 0x08CC3138u; put(rt, G[16] + 4u, 0u); put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B64654u); }
void func_088C55FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = 4u; call_here(rt, ctx, 0x088C541Cu); G[3] = G[2] + 0x40u; ctx.fpr[0] = 0.0f; if (G[2] != 0u) { G[5] = G[16] + 3u; if (G[3] != 0u) { G[2] = word(rt, G[2]); G[4] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (static_cast<std::int32_t>(G[5]) >= 0) { G[2] = (G[5] << 6) + G[3]; if (G[4] != 0u) ctx.fpr[0] = float_at(rt, G[2] + 0x14u); } } } } G[16] = s0; }
void func_088CED68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, G[4] + 0xA8u, 0u); G[2] = G[4]; G[3] = 0u; put(rt, G[4] + 0xACu, 0u); G[5] = 0xAu; put(rt, G[4] + 0xB4u, 0u); put(rt, G[4] + 0xB8u, 0u); put(rt, G[4] + 0xBCu, 0u); put(rt, G[4] + 0xC0u, 0u); put(rt, G[4] + 0xC4u, 0u); put(rt, G[4] + 0xB0u, 0u); put(rt, G[4] + 0xCCu, 0u); put(rt, G[4] + 0xD0u, 0u); put(rt, G[4] + 0xD4u, 0u); put(rt, G[4] + 0xE0u, 0u); put(rt, G[4] + 0xE4u, 0u); put(rt, G[4] + 0xDCu, 0u); do { G[3] += 1u; put(rt, G[2] + 0xECu, 0u); G[2] += 4u; } while (G[3] != G[5]); }
void func_088CF4F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[2] = 0.0f; ctx.fpr[1] = float_at(rt, G[4] + 0x150u); G[1] = 0x3F99999Au; ctx.fpr[3] = std::bit_cast<float>(G[1]); const bool positive = ctx.fpr[2] < ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[2]; if (!positive) return; ctx.fpr[12] = ctx.fpr[12] / ctx.fpr[1]; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); if (ctx.fpr[3] < ctx.fpr[12]) return; const bool negative = ctx.fpr[12] < ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[2]; if (negative) return; ctx.fpr[0] = ctx.fpr[12] / ctx.fpr[3]; }
void func_088E4804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5] << 3; G[4] = word(rt, G[4]) + 0x1C8u; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[17]); G[3] = 0u; G[16] += G[2]; G[2] = 0u; put(rt, G[16] + 0x488u, G[2]); put(rt, G[16] + 0x48Cu, G[3]); G[4] = word(rt, G[17]) + 0x1C8u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
void func_088EAB20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4]); const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[3] + 0x34u); G[16] = G[4]; call_here(rt, ctx, G[2]); if (G[2] == 0u) { put(rt, G[16] + 0x574u, 0u); put(rt, G[16] + 0x560u, 0u); put(rt, G[16] + 0x564u, 0u); put(rt, G[16] + 0x568u, 0u); put(rt, G[16] + 0x570u, 0u); } else { G[2] = word(rt, G[16] + 0x530u); const bool set = G[2] != 0u; G[2] = 3u; if (!set) put(rt, G[16] + 0x530u, G[2]); } G[2] = 1u; } G[16] = s0; }
void func_088F8DB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = G[5] << 1; G[7] = G[5] + G[4]; G[6] = static_cast<std::int32_t>(G[5]) < 4 ? 1u : 0u; G[3] = G[4] + 0x2Cu; if (static_cast<std::int32_t>(G[5]) >= 0) { G[2] = sra(G[5], 5u) << 2; G[2] += G[3]; if (G[6] != 0u) { G[2] = word(rt, G[2]); G[2] = sra(G[2], G[5] & 31u) & 1u; if (G[2] != 0u) { G[2] = 0u; return; } } } G[3] = sext(load8(G[7] + 0x24u), 8u); G[2] = G[8] + G[3]; G[2] <<= 2; G[2] += G[4]; if (static_cast<std::int32_t>(G[3]) < 0) { G[2] = 0u; return; } G[2] = word(rt, G[2] + 4u); }
void func_088FB274(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] <<= 2; G[2] = G[7] + G[5]; ctx.fpr[0] = float_at(rt, G[2]); G[7] += G[6]; ctx.fpr[2] = float_at(rt, G[7]); ctx.fpr[12] = ctx.fpr[12] - ctx.fpr[0]; ctx.fpr[0] = float_at(rt, G[6]); ctx.fpr[1] = float_at(rt, G[5]); ctx.fpr[12] = ctx.fpr[12] / ctx.fpr[2]; ctx.fpr[0] = psp_mul(ctx.fpr[12], ctx.fpr[0]); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[4], ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[6] + 4u); ctx.fpr[1] = float_at(rt, G[5] + 4u); ctx.fpr[0] = psp_mul(ctx.fpr[12], ctx.fpr[0]); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[4] + 4u, ctx.fpr[1]); ctx.fpr[2] = float_at(rt, G[6] + 8u); ctx.fpr[0] = float_at(rt, G[5] + 8u); ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[2]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[12]; put_float(rt, G[4] + 8u, ctx.fpr[0]); }
void func_088FDFE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[4]; if (G[4] == 0u) return; G[2] = word(rt, G[4]); G[8] = G[4] - G[2]; if (G[2] == G[4]) return; G[3] = word(rt, G[4] + 4u); G[5] = word(rt, G[7] + 0xCu); G[4] = word(rt, G[4] + 8u); G[6] = word(rt, G[7] + 0x10u); G[2] = word(rt, G[7] + 0x14u); G[3] += G[8]; G[4] += G[8]; G[2] += G[8]; G[5] += G[8]; G[6] += G[8]; put(rt, G[7], G[7]); put(rt, G[7] + 0x14u, G[2]); put(rt, G[7] + 4u, G[3]); put(rt, G[7] + 8u, G[4]); put(rt, G[7] + 0xCu, G[5]); put(rt, G[7] + 0x10u, G[6]); }
void func_088FE308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x10u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); store8(G[16] + 0xBu, 0u); G[4] += 0x10u; call_here(rt, ctx, 0x0896275Cu); G[4] = word(rt, G[16]); G[5] = 0u; G[6] = 0x20u; G[4] += 0x44u; call_here(rt, ctx, 0x08B36018u); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
void func_0890AE00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[8]; G[17] = G[7]; G[16] = word(rt, G[4]); G[4] = 0u; call_here(rt, ctx, 0x08B29E88u); G[4] = G[2]; G[5] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x08B29E88u); G[16] = __builtin_bswap32(G[16]); G[16] ^= G[2]; G[2] = G[16] == 0u ? 1u : 0u; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089320A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x0893205Cu); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[3] = G[16] << 4; G[4] = 0xFFFFFFFFu; G[5] = 0xFFFFFFFFu; if (G[2] != 0u) { G[2] = word(rt, G[17] + 0x18u); G[2] = G[3] + G[2]; G[4] = word(rt, G[2] + 0x10u); G[5] = word(rt, G[2] + 0x10u + 4u); } G[2] = G[4]; G[3] = G[5]; } G[16] = s0; G[17] = s1; }
void func_08932100(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x0893205Cu); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[3] = G[16] << 4; G[4] = 0xFFFFFFFFu; G[5] = 0xFFFFFFFFu; if (G[2] != 0u) { G[2] = word(rt, G[17] + 0x18u); G[2] = G[3] + G[2]; G[4] = word(rt, G[2] + 0x8u); G[5] = word(rt, G[2] + 0x8u + 4u); } G[2] = G[4]; G[3] = G[5]; } G[16] = s0; G[17] = s1; }
void func_08938554(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC67E8u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 0x28u; call_here(rt, ctx, 0x08939FA4u); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 8u, G[2]); put(rt, G[16] + 0x24u, 0u); put(rt, G[16] + 0x4u, 0u); put(rt, G[16] + 0xCu, 0u); put(rt, G[16] + 0x10u, 0u); put(rt, G[16] + 0x14u, 0u); put(rt, G[16] + 0x18u, 0u); put(rt, G[16] + 0x1Cu, 0u); put(rt, G[16] + 0x20u, 0u); } G[16] = s0; }
void func_0893C4F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[1] = 0x40490FDBu; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[3] = float_at(rt, G[4]); ctx.fpr[1] = std::bit_cast<float>(bits_of(ctx.fpr[3]) & 0x7FFFFFFFu); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; G[1] = 0x40C90FDBu; ctx.fpr[2] = std::bit_cast<float>(G[1]); ctx.fpr[0] = 0.0f; ctx.fpr[4] = ctx.fpr[2]; ctx.fpr[1] = ctx.fpr[1] / ctx.fpr[2]; const bool negative = ctx.fpr[3] < ctx.fpr[0]; ctx.fpr[0] = std::bit_cast<float>(static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[1]))); if (!negative) { G[1] = 0xC0C90FDBu; ctx.fpr[4] = std::bit_cast<float>(G[1]); } ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[0]))); ctx.fpr[0] = psp_mul(ctx.fpr[4], ctx.fpr[0]); ctx.fpr[0] = ctx.fpr[3] + ctx.fpr[0]; }
void func_089424EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = load8(G[4] + 0x149Du); ctx.fpr[3] = 0.0f; if (static_cast<std::int32_t>(G[9]) > 0) { G[8] = 0u; G[4] = 0u; do { G[2] = G[5] + G[4]; G[3] = G[4] + G[6]; ctx.fpr[1] = float_at(rt, G[2]); ctx.fpr[2] = float_at(rt, G[3]); G[2] = G[7] + G[4]; ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[1]); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[2]); ctx.fpr[0] = float_at(rt, G[2]); G[8] += 1u; G[4] += 4u; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[2]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[0]; } while (G[9] != G[8]); } ctx.fpr[0] = ctx.fpr[13] - ctx.fpr[3]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[12]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[3]; }
void func_08950714(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = 1u; G[2] = G[6] << (G[4] & 31u); G[4] = G[4] < 0xCu ? 1u : 0u; G[3] = G[2] & 0x81u; store8(G[5], 0u); store8(G[5] + 1u, 0u); if (G[4] == 0u) return; G[4] = G[2] & 0xF7Cu; if (G[3] != 0u) { store8(G[5] + 1u, G[6]); return; } G[2] &= 2u; if (G[4] != 0u) { store8(G[5] + 1u, G[6]); store8(G[5], G[6]); return; } if (G[2] != 0u) store8(G[5], G[6]); }
void func_08956758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[18] = 4u; G[17] = G[4]; G[16] = 0u; do { G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08955300u); G[16] += 1u; put_float(rt, G[2] + 0x84u, ctx.fpr[20]); } while (G[16] != G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_0895B5B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x0895B59Cu); G[4] = 0u; if (G[2] != 0u) { G[2] = high_half(0x08CF35DCu); G[3] = word(rt, 0x08CF35DCu); if (G[3] != 0u) { G[4] = 1u; G[2] = word(rt, G[16] + 8u); ctx.fpr[0] = float_at(rt, G[2] + 0x780u); put_float(rt, G[17], ctx.fpr[0]); } } else G[2] = high_half(0x08CF35DCu); G[2] = G[4]; } G[16] = s0; G[17] = s1; }
void func_0895B60C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x0895B59Cu); G[4] = 0u; if (G[2] != 0u) { G[2] = high_half(0x08CF35CCu); G[3] = word(rt, 0x08CF35CCu); if (G[3] != 0u) { G[4] = 1u; G[2] = word(rt, G[16] + 8u); ctx.fpr[0] = float_at(rt, G[2] + 0x77Cu); put_float(rt, G[17], ctx.fpr[0]); } } else G[2] = high_half(0x08CF35CCu); G[2] = G[4]; } G[16] = s0; G[17] = s1; }
void func_0896B750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), bits_of(f20)); G[8] = frame.at(0u); ctx.fpr[20] = ctx.fpr[12]; G[5] = 0u; G[6] = 0u; G[7] = 0u; G[16] = G[4]; call_here(rt, ctx, 0x0896A35Cu); ctx.fpr[0] = float_at(rt, frame.at(0u)); G[3] = word(rt, G[16] + 0xE0u); G[2] = 0x00100000u; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[20]); G[3] |= G[2]; put(rt, G[16] + 0xE0u, G[3]); put_float(rt, G[16] + 0xC0u, ctx.fpr[0]); } G[16] = s0; ctx.fpr[20] = f20; }
void func_0897767C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const float f20 = ctx.fpr[20]; bool tail = false; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); G[2] = load8(G[4] + 0x1B4u); ctx.fpr[20] = ctx.fpr[12]; if (G[2] == 0u) { call_here(rt, ctx, 0x08977260u); G[3] = G[2]; G[2] = load8(G[2] + 0x6Eu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[3]; if (G[2] != 0u) { G[2] = word(rt, G[3]); G[25] = word(rt, G[2] + 0x16Cu); tail = true; } } } ctx.fpr[20] = f20; if (tail) jump(ctx, G[25]); }
void func_08993668(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = high_half(0x08CF442Cu); G[16] = G[4]; G[4] = 0x08CF442Cu; call_here(rt, ctx, 0x08B344E0u); G[3] = word(rt, G[16] + 0x144u); G[4] = 0x08CF442Cu; if (G[3] == 0u) G[16] = 0u; else { G[2] = word(rt, G[3] + 4u); G[16] = G[3]; if (G[2] == 0u) G[16] = 0u; } call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08994660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = high_half(0x08CF6ED8u); G[16] = G[4]; call_here(rt, ctx, 0x08A02B98u); G[2] = 0x08CC8EC0u; put(rt, G[16], G[2]); G[2] = 0x08CC9118u; G[4] = G[16] + 0x118u; G[5] = 0x08CF6ED8u; put(rt, G[16] + 0x38u, G[2]); call_here(rt, ctx, 0x08A0EB5Cu); G[4] = G[16] + 0x11Cu; G[5] = 0x08CF6ED8u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A0EB5Cu); }
void func_089946BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = high_half(0x08CF6ED8u); G[16] = G[4]; call_here(rt, ctx, 0x08A02B98u); G[2] = 0x08CC8EC0u; put(rt, G[16], G[2]); G[2] = 0x08CC9118u; G[4] = G[16] + 0x118u; G[5] = 0x08CF6ED8u; put(rt, G[16] + 0x38u, G[2]); call_here(rt, ctx, 0x08A0EB5Cu); G[4] = G[16] + 0x11Cu; G[5] = 0x08CF6ED8u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A0EB5Cu); }
void func_089999CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = high_half(0x08CF45FCu); G[16] = G[4]; G[4] = 0x08CF45FCu; call_here(rt, ctx, 0x08B344E0u); G[3] = word(rt, G[16] + 0x138u); G[4] = 0x08CF45FCu; if (G[3] == 0u) G[16] = 0u; else { G[2] = word(rt, G[3] + 4u); G[16] = G[3]; if (G[2] == 0u) G[16] = 0u; } call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_0899E2A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCB5F8u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CCB850u; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x16Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x168u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x164u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x160u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x089A29E4u); }
void func_089A7120(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x089A70D4u); G[4] = G[16]; if (G[2] == 0u) G[4] = 0u; else { call_here(rt, ctx, 0x089A6EA4u); G[3] = 3u; G[4] = G[16]; if (G[2] == G[3]) G[4] = 0u; else { call_here(rt, ctx, 0x089A6F38u); G[3] = 2u; G[4] = 1u; if (G[2] == G[3]) G[4] = 0u; } } G[2] = G[4]; } G[16] = s0; }
void func_089B5DB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; call_here(rt, ctx, 0x089B5D48u); G[4] = G[16]; G[5] = frame.at(0u); if (G[2] != 0u) put(rt, frame.at(0u), G[2]); else { G[5] = 0x08CF6ED8u; G[4] = G[16]; } call_here(rt, ctx, 0x08969188u); G[2] = G[16]; } G[16] = s0; }
void func_089BF6C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x2B0u; G[16] = G[4] + 0x22Cu; G[4] = G[18]; G[19] = G[5]; G[17] = G[6]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[18]; put(rt, G[16] + 0xCu, G[17]); put(rt, G[16] + 8u, G[19]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
void func_089C3CF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[1] = 0x3C8EFA35u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[0]); const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B49F68u); ctx.fpr[2] = float_at(rt, G[16] + 0x0u); ctx.fpr[4] = float_at(rt, G[16] + 0x4u); ctx.fpr[3] = float_at(rt, G[16] + 0xCu); ctx.fpr[2] = psp_mul(ctx.fpr[0], ctx.fpr[2]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[4]); ctx.fpr[1] = float_at(rt, G[16] + 0x10u); ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[2]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[16] + 0xCu, ctx.fpr[3]); put_float(rt, G[16] + 0x10u, ctx.fpr[1]); } G[16] = s0; }
void func_089C3D4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[1] = 0x3C8EFA35u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[0]); const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B49F68u); ctx.fpr[2] = float_at(rt, G[16] + 0xCu); ctx.fpr[4] = float_at(rt, G[16] + 0x10u); ctx.fpr[3] = float_at(rt, G[16] + 0x0u); ctx.fpr[2] = psp_mul(ctx.fpr[0], ctx.fpr[2]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[4]); ctx.fpr[1] = float_at(rt, G[16] + 0x4u); ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[2]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[16] + 0x0u, ctx.fpr[3]); put_float(rt, G[16] + 0x4u, ctx.fpr[1]); } G[16] = s0; }
void func_089C6A58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCD338u; G[3] = G[4] + 0x240u; G[16] = G[4]; G[5] = G[4] + 0x4D0u; put(rt, G[4], G[2]); if (G[3] != 0u) { G[4] = G[3]; if (G[3] != G[5]) { G[2] = word(rt, G[16] + 0x240u); G[3] = word(rt, G[2]); call_here(rt, ctx, G[3]); } } G[4] = G[16] + 0x208u; call_here(rt, ctx, 0x08B22AF0u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08978B04u); }
void func_089CE09C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = high_half(0x08CF5134u); G[17] = G[5]; G[16] = G[4]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089CE03Cu); G[16] = G[2]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089CE508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6] & 0xFFu; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x089CE03Cu); G[4] = G[16]; G[5] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x089CE1F4u); G[3] = word(rt, G[2] + 0x20u); G[3] = (G[3] & ~(1u << 20)) | ((G[18] & 1u) << 20); put(rt, G[2] + 0x20u, G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089CE694(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6] & 0xFFu; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x089CE03Cu); G[4] = G[16]; G[5] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x089CE1F4u); G[3] = word(rt, G[2] + 0x20u); G[3] = (G[3] & ~(1u << 19)) | ((G[18] & 1u) << 19); put(rt, G[2] + 0x20u, G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089CEAE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6] & 0xFFu; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x089CE03Cu); G[4] = G[16]; G[5] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x089CE1F4u); G[3] = word(rt, G[2] + 0x20u); G[3] = (G[3] & ~(1u << 18)) | ((G[18] & 1u) << 18); put(rt, G[2] + 0x20u, G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089CEC74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6] & 0xFFu; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x089CE03Cu); G[4] = G[16]; G[5] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x089CE1F4u); G[3] = word(rt, G[2] + 0x20u); G[3] = (G[3] & ~(1u << 17)) | ((G[18] & 1u) << 17); put(rt, G[2] + 0x20u, G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089CEE00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6] & 0xFFu; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x089CE03Cu); G[4] = G[16]; G[5] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x089CE1F4u); G[3] = word(rt, G[2] + 0x20u); G[3] = (G[3] & ~(1u << 16)) | ((G[18] & 1u) << 16); put(rt, G[2] + 0x20u, G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089CEF8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; put(rt, frame.at(0x14u), bits_of(f21)); ctx.fpr[21] = ctx.fpr[12]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[13]; call_here(rt, ctx, 0x089CE1F4u); G[3] = G[2]; G[2] = word(rt, G[16] + 0x120u); if (G[2] != 0u) { put_float(rt, G[3] + 0x14u, ctx.fpr[21]); put_float(rt, G[3] + 0x10u, ctx.fpr[20]); } else { put_float(rt, G[3] + 0x14u, ctx.fpr[20]); put_float(rt, G[3] + 0x10u, ctx.fpr[21]); } } G[16] = s0; ctx.fpr[21] = f21; ctx.fpr[20] = f20; }
void func_089CF084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = high_half(0x08CF5134u); G[17] = G[5]; G[16] = G[4]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089CF030u); G[16] = G[2]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089CF134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = high_half(0x08CF5134u); G[17] = G[5]; G[16] = G[4]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089CF0E0u); G[16] = G[2]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089CF818(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = high_half(0x08CF5134u); G[17] = G[5]; G[16] = G[4]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089CF7C8u); G[16] = G[2]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089CF8C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = high_half(0x08CF5134u); G[17] = G[5]; G[16] = G[4]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089CF874u); G[16] = G[2]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089CF978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = high_half(0x08CF5134u); G[17] = G[5]; G[16] = G[4]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089CF924u); G[16] = G[2]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089CFC00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = high_half(0x08CF5134u); G[17] = G[5]; G[16] = G[4]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089CFBACu); G[16] = G[2]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089CFCCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = high_half(0x08CF5134u); G[17] = G[5]; G[16] = G[4]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089CE170u); G[16] = G[2]; G[4] = 0x08CF5134u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A03C80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = G[4] + 0x20u; G[5] <<= 2; G[16] = word(rt, G[6]); G[4] = 0x08CA8D38u; G[17] = G[2] + G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17], ctx.fpr[0]); } G[16] = s0; G[17] = s1; }
void func_08A13A7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x10u; G[16] = G[4]; G[4] = G[17]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B34888u); G[4] = G[16] + 0x240u; G[2] = load8(G[16] + 0x1F6u); ctx.fpr[12] = ctx.fpr[20]; if (G[2] != 0u) call_here(rt, ctx, 0x08ACD174u); G[4] = G[17]; } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x08B34B24u); }
void func_08A13AD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x10u; G[16] = G[4]; G[4] = G[17]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B34888u); G[4] = G[16] + 0x240u; G[2] = load8(G[16] + 0x1F6u); ctx.fpr[12] = ctx.fpr[20]; if (G[2] != 0u) call_here(rt, ctx, 0x08ACD1F8u); G[4] = G[17]; } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x08B34B24u); }
void func_08A18EB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = G[5]; G[17] = G[5]; call_here(rt, ctx, 0x08A7BCC0u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A5D5A0u); G[2] = 0x08CD0618u; put(rt, G[16], G[2]); G[4] = G[16] + 0x14u; G[5] = frame.at(0u); put(rt, frame.at(0u), G[17]); call_here(rt, ctx, 0x089BAC3Cu); } G[16] = s0; G[17] = s1; }
void func_08A2AA84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; for (;;) { G[4] = G[16]; call_here(rt, ctx, 0x08ACBA58u); G[4] = 0x3E8u; if (G[2] != 0u) break; call_here(rt, ctx, 0x08B2E2B8u); call_here(rt, ctx, 0x08B1A844u); G[4] = G[16]; if (G[2] != 0u) { tail = true; break; } } } G[16] = s0; if (tail) jump(ctx, 0x08ACBBF4u); }
void func_08A34B50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD1B20u; G[16] = G[4]; G[3] = word(rt, G[4] + 0x14u); put(rt, G[16], G[2]); G[4] = G[3]; if (G[3] != 0u) call_here(rt, ctx, 0x08B2E28Cu); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x24u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
void func_08A35894(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCE588u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08A35114u); G[4] = G[16] + 0x1Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x28u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
void func_08A3F258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = word(rt, G[6]); G[4] = 0x08CADA48u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[2]; tail = true; } } G[16] = s0; if (tail) jump(ctx, 0x08B21404u); }
void func_08A4CD7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = load8(G[4]); G[2] -= 0x30u; G[2] &= 0xFFu; G[2] = G[2] < 0xAu ? 1u : 0u; G[3] = 0u; if (G[2] != 0u) { put(rt, G[5], 0u); for (;;) { G[6] = sext(load8(G[4]), 8u); G[2] = (G[6] - 0x30u) & 0xFFu; G[2] = G[2] < 0xAu ? 1u : 0u; if (G[2] == 0u) break; G[2] = G[3] << 3; G[3] <<= 1; G[3] += G[2]; G[3] += G[6]; G[3] -= 0x30u; G[4] += 1u; put(rt, G[5], G[3]); } } G[2] = G[4]; }
void func_08A4FC60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; call_here(rt, ctx, 0x08A4F6ECu); G[2] = high_half(0x08D75298u); G[3] = word(rt, G[16]); G[2] = 0x08D75298u; G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; }
void func_08A57F78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD2100u; G[16] = G[4]; G[3] = word(rt, G[4] + 0x14u); put(rt, G[4], G[2]); if (G[3] != 0u) { G[2] = word(rt, G[4] + 0xCu); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, G[3]); } G[4] = G[16]; call_here(rt, ctx, 0x08A5BB5Cu); G[4] = G[16]; G[5] = 0x18u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
void func_08A5D544(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD2578u; G[16] = G[4]; G[3] = word(rt, G[4] + 0x10u); put(rt, G[16], G[2]); G[4] = G[3]; if (G[3] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[16] + 0xCu; call_here(rt, ctx, 0x08A69D68u); G[4] = G[16]; call_here(rt, ctx, 0x08A5BB5Cu); G[4] = G[16]; G[5] = 0x14u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
void func_08A64198(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A61C18u); G[4] = 0x08CB02D0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08A640ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// 0x08A70D40: appends a1's low byte to the byte queue at a0+0x18. When its word at +4 equals the one at +8 (or, after
// the same check for a null +4, which stores 1) 0x08C24AEC(queue, +4 word, &byte, queue) grows it; otherwise the byte
// is stored at the pointer and the pointer advanced by 1. v0 is the queue's word at +8 (the grow call's result there).
void func_08A70D40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 queue = ctx.gpr[4] + 0x18u;
    const u32 value = ctx.gpr[5] & 0xFFu;
    store8(frame.at(0x0u), value);
    const u32 begin = word(rt, queue + 0x4u), capacity = word(rt, queue + 0x8u);
    if (begin == capacity) {
        call_set(rt, ctx, 0x08C24AECu, {queue, begin, frame.at(0x0u), queue});
        return;
    }
    if (begin == 0u) {
        put(rt, queue + 0x4u, 1u);
        ctx.gpr[2] = capacity;
        return;
    }
    store8(begin, value);
    put(rt, queue + 0x4u, word(rt, queue + 0x4u) + 1u);
    ctx.gpr[2] = capacity;
}
void func_08A76E94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[7]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x24u); G[16] = G[5]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[2]); G[5] = G[16]; G[6] = G[18]; G[25] = word(rt, G[3] + 0x11Cu); G[7] = G[17]; G[4] = G[2]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, G[25]); }
void func_08A7810C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD3C58u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x10u); put(rt, G[17], G[2]); G[4] = G[16]; if (G[16] != 0u) { G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08C25BFCu); G[4] = G[16]; G[5] = 0x240u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5BB5Cu); }
void func_08A7B08C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[7]; G[17] = G[6]; G[16] = G[4]; call_here(rt, ctx, 0x08A5CFB8u); G[2] = 0x08CD2758u; G[5] = G[17]; G[4] = G[16] + 0x18u; put(rt, G[16], G[2]); call_here(rt, ctx, 0x08A76ABCu); G[4] = G[16] + 0x1Cu; G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A5D424u); }
void func_08A845C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[7]; G[17] = G[6]; G[16] = G[4]; call_here(rt, ctx, 0x08A5CFB8u); G[2] = 0x08CD2648u; G[5] = G[17]; G[4] = G[16] + 0x18u; put(rt, G[16], G[2]); call_here(rt, ctx, 0x08A76ABCu); G[4] = G[16] + 0x1Cu; G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A76ABCu); }
void func_08A80550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CCFA70u; G[5] = G[17]; G[4] = G[16] + 0x14u; put(rt, G[16], G[2]); call_here(rt, ctx, 0x08A76ABCu); G[4] = G[16] + 0x18u; G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A802CCu); }
void func_08A88838(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[2] = G[4]; G[16] = G[5]; ctx.fpr[1] = float_at(rt, G[4] + 0x14u); G[4] = frame.at(0u); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; ctx.fpr[12] = ctx.fpr[1]; put_float(rt, G[2] + 0x14u, ctx.fpr[1]); call_here(rt, ctx, 0x08A87EECu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_08A88894(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[2] = G[4]; G[16] = G[5]; ctx.fpr[1] = float_at(rt, G[4] + 0x14u); G[4] = frame.at(0u); ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[0]; ctx.fpr[12] = ctx.fpr[1]; put_float(rt, G[2] + 0x14u, ctx.fpr[1]); call_here(rt, ctx, 0x08A87EECu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_08A8C688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[4] + 0x30u); G[4] = 0x08CB1CC0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x30u); G[4] = 0x08CB1CC8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[16] + 0x20u); G[2] -= G[3]; G[2] = sra(G[2], 2u); } G[16] = s0; }
void func_08A93CC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[2] = word(rt, G[4]); G[3] = word(rt, G[2] + 0x11Cu); G[16] = G[4]; call_here(rt, ctx, G[3]); G[2] = G[16] + 0x1Cu; G[4] = G[2]; if (G[2] != G[17]) { G[5] = word(rt, G[17]); call_here(rt, ctx, 0x08A5BAD8u); } G[3] = 1u; put(rt, G[16] + 0x14u, 0u); G[2] = 1u; put(rt, G[16] + 0x18u, G[3]); } G[16] = s0; G[17] = s1; }
void func_08AA623C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[5] = frame.at(0u); G[6] = 8u; call_here(rt, ctx, 0x08AA61D8u); G[8] = 0u; G[9] = 0u; G[7] = frame.at(7u); G[10] = frame.at(0u) - 1u; do { G[2] = load8(G[7]); G[6] = G[8] >> 24; G[5] = G[9] << 8; G[5] |= G[6]; G[4] = G[8] << 8; G[7] -= 1u; G[8] = G[4] | G[2]; G[9] = G[5]; } while (G[7] != G[10]); G[2] = G[8]; G[3] = G[5]; } }
void func_08AAD860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08AAD7A0u); G[2] = 0x8000u; if (G[16] != 0u) { G[16] += G[2]; G[17] = 0x800u; G[16] -= 0x10u; do { G[4] = G[16] + 0xCu; call_here(rt, ctx, 0x08A5B9ECu); G[17] -= 1u; G[4] = G[16] + 8u; call_here(rt, ctx, 0x08A69D68u); G[16] -= 0x10u; } while (G[17] != 0u); } } G[16] = s0; G[17] = s1; }
void func_08AC2D10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4]); G[16] = G[4]; if (static_cast<std::int32_t>(G[2]) >= 0) call_here(rt, ctx, 0x08AC2CDCu); G[4] = G[16] + 0xCu; call_here(rt, ctx, 0x08C7A850u); put(rt, G[16], G[2]); G[3] = 1u; put(rt, G[16] + 8u, 0u); if (static_cast<std::int32_t>(G[2]) < 0) { G[2] = 0xFFFFFFFFu; put(rt, G[16] + 4u, G[2]); G[3] = 0u; store8(G[16] + 0xCu, 0u); } G[2] = G[3]; } G[16] = s0; }
// 0x08AC4F98: calls 0x08B344E0(a0 + 8) (flag = a1's low byte kept in s2); when the float at +0x25AC is 0.0, stores the flag at +0x25B1.
// Then tail-calls 0x08B3457C(a0 + 8).
void func_08AC4F98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 object = G[4];
        const u32 record = object + 8u;
        const u32 flag = G[5] & 0xFFu;
        G[16] = record;
        G[17] = object;
        G[18] = flag;
        G[4] = record;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.fpr[0] = 0.0f;
        ctx.fpr[1] = float_at(rt, object + 0x25ACu);
        G[4] = record;
        if (ctx.fpr[1] == ctx.fpr[0]) store8(object + 0x25B1u, flag);
    }
    jump(ctx, 0x08B3457Cu);
}
// 0x08AC766C: calls 0x08B34888(a0 + 8) (flag = a1's low byte kept in s2); when the float at +0x560 is 0.0, stores the flag at +0x565.
// Then tail-calls 0x08B34B24(a0 + 8).
void func_08AC766C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 8u; G[17] = G[4]; G[4] = G[16]; G[18] = G[5] & 0xFFu; call_here(rt, ctx, 0x08B34888u); ctx.fpr[0] = 0.0f; ctx.fpr[1] = float_at(rt, G[17] + 0x560u); G[4] = G[16]; if (ctx.fpr[1] == ctx.fpr[0]) store8(G[17] + 0x565u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
// 0x08AD1098: resets the record at a0 (leaf, no calls). Zeroes the words at +0x40, +0x4C, +0x58, +0x64 and their +4/+8 neighbours,
// except that +0x54 and +0x5C get 1.0f; then word 0 at +0x70, float 1.0 at +0x74, bytes 0 at +0x78 and +0x79.
void func_08AD1098(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const float one = 1.0f;
    G[1] = 0x3F800000u;
    ctx.fpr[0] = one;
    const u32 block_a = self + 0x40u;
    const u32 block_b = self + 0x4Cu;
    const u32 block_c = self + 0x58u;
    const u32 block_d = self + 0x64u;
    G[2] = block_a;
    G[3] = block_b;
    G[5] = block_c;
    G[6] = block_d;
    put(rt, self + 0x70u, 0u);
    put_float(rt, self + 0x74u, one);
    store8(self + 0x78u, 0u);
    store8(self + 0x79u, 0u);
    put(rt, block_a, 0u);
    put(rt, block_a + 4u, 0u);
    put(rt, block_a + 8u, 0u);
    put(rt, block_b, 0u);
    put(rt, block_b + 4u, 0u);
    put_float(rt, block_b + 8u, one);
    put(rt, block_c, 0u);
    put_float(rt, block_c + 4u, one);
    put(rt, block_c + 8u, 0u);
    put(rt, block_d, 0u);
    put(rt, block_d + 4u, 0u);
    put(rt, block_d + 8u, 0u);
}
// 0x08AD63FC: calls 0x08B2B7D8(a0) and keeps its result as v0. When that result is non-null, calls 0x08C3E24C(a0, result) and then
// 0x08B2A934(a0 + 0x1C, the new result, 1). v0 is the first result either way.
void func_08AD63FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 object = G[4];
    G[17] = object;
    G[5] = 0u;
    call_here(rt, ctx, 0x08B2B7D8u);
    const u32 found = G[2];
    G[16] = found;
    G[4] = object;
    G[5] = found;
    if (found != 0u) {
        call_here(rt, ctx, 0x08C3E24Cu);
        G[5] = G[2];
        G[4] = object + 0x1Cu;
        G[6] = 1u;
        call_here(rt, ctx, 0x08B2A934u);
    }
    G[2] = found;
}
// 0x08AD800C: calls 0x08AD7E28 with the four arguments (a3 reduced to its low byte), then tail-calls 0x08AD7EB0 with the same four.
void func_08AD800C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        const u32 a0 = G[4];
        const u32 a1 = G[5];
        const u32 a2 = G[6];
        const u32 a3 = G[7] & 0xFFu;
        G[16] = a0;
        G[17] = a1;
        G[18] = a2;
        G[19] = a3;
        G[4] = a0;
        G[5] = a1;
        G[6] = a2;
        G[7] = a3;
        call_here(rt, ctx, 0x08AD7E28u);
        G[4] = a0;
        G[5] = a1;
        G[6] = a2;
        G[7] = a3;
    }
    jump(ctx, 0x08AD7EB0u);
}
// 0x08AE687C: when the word at 0x08D40978 is non-zero, calls 0x08AD85C8 on the words at its +0x24, +0x3C and +0x54, then
// 0x08B36018(0x08D40978, 0, 0xC0). v0 is the high half of the table address unless a call ran (then the last callee's v0).
void func_08AE687C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 table = 0x08D40978u;
    G[16] = table;
    G[2] = high_half(table);
    G[3] = word(rt, table);
    if (G[3] != 0u) {
        G[4] = word(rt, table + 0x24u);
        call_here(rt, ctx, 0x08AD85C8u);
        G[4] = word(rt, table + 0x3Cu);
        call_here(rt, ctx, 0x08AD85C8u);
        G[4] = word(rt, table + 0x54u);
        call_here(rt, ctx, 0x08AD85C8u);
        G[4] = table;
        G[5] = 0u;
        G[6] = 0xC0u;
        call_here(rt, ctx, 0x08B36018u);
    }
}
// 0x08AF1068: with a2's low byte non-zero, copies the two words at a0 into a frame temporary and calls 0x08C3EACC(temp + 4, temp, a1, a1);
// otherwise calls 0x08C3EB78(word a0, word a0+4, a1) (a2 = a1 in both).
void func_08AF1068(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[2] = G[6] & 0xFFu; G[3] = G[4]; G[7] = G[5]; G[6] = G[5]; G[4] = frame.at(4u); G[5] = frame.at(0u); if (G[2] != 0u) { G[2] = word(rt, G[3]); G[3] = word(rt, G[3] + 4u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[3]); call_here(rt, ctx, 0x08C3EACCu); } else { G[5] = word(rt, G[3] + 4u); G[4] = word(rt, G[3]); G[6] = G[7]; call_here(rt, ctx, 0x08C3EB78u); } } }
// 0x08AF2758: f0 = the dot product of the three floats at a1 with the three floats at the pointer returned by 0x08AF2724(*a0);
// f0 = 0.0 when that pointer is null. v0 = that pointer.
void func_08AF2758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    G[16] = G[5];
    G[4] = word(rt, G[4]);
    call_here(rt, ctx, 0x08AF2724u);
    ctx.fpr[0] = 0.0f;
    if (G[2] != 0u) {
        const u32 other = G[2];
        const u32 vec = G[16];
        ctx.fpr[3] = float_at(rt, other);
        ctx.fpr[2] = float_at(rt, vec);
        ctx.fpr[1] = float_at(rt, vec + 4u);
        ctx.fpr[4] = float_at(rt, other + 4u);
        ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[3]);
        ctx.fpr[0] = float_at(rt, vec + 8u);
        ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[4]);
        ctx.fpr[3] = float_at(rt, other + 8u);
        ctx.fpr[2] = ctx.fpr[2] + ctx.fpr[1];
        ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[3]);
        ctx.fpr[0] = ctx.fpr[2] + ctx.fpr[0];
    }
}
// 0x08AF4130: when a1's +4 pointer is set (else its +8 one), calls the virtual at +0x14 of that object with (a0, object);
// when neither is set, zeroes the three words at a0. v0 = a0 in every case.
void func_08AF4130(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 result = G[4];
    const u32 owner = G[5];
    G[16] = result;
    u32 object = word(rt, owner + 4u);
    if (object == 0u) object = word(rt, owner + 8u);
    G[5] = object;
    if (object == 0u) {
        put(rt, result, 0u);
        put(rt, result + 4u, 0u);
        put(rt, result + 8u, 0u);
    } else {
        G[3] = word(rt, object);
        call_here(rt, ctx, word(rt, G[3] + 0x14u));
    }
    G[2] = result;
}
// 0x08AFCF50: when the object at [a0] is non-null, scales its ints at +0x18 (by f13) and +0x14 (by f12), truncates them, stores them at
// +8 (x) and +4 (y), and tail-calls the object's vtable slot 0x34 with a0 = object, a3 = y, t0 = x. Otherwise returns with a0 = 0.
void func_08AFCF50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 object = word(rt, self);
    G[9] = object;
    G[2] = self;
    G[5] = 0u;
    G[6] = 0u;
    G[4] = object;
    if (object == 0u) return;
    const float x_scaled = psp_mul(static_cast<float>(static_cast<s32>(bits_of(float_at(rt, self + 0x18u)))), ctx.fpr[13]);
    const float y_scaled = psp_mul(static_cast<float>(static_cast<s32>(bits_of(float_at(rt, self + 0x14u)))), ctx.fpr[12]);
    const u32 x = static_cast<u32>(trunc_w_s(x_scaled));
    const u32 y = static_cast<u32>(trunc_w_s(y_scaled));
    ctx.fpr[0] = std::bit_cast<float>(x);
    ctx.fpr[1] = std::bit_cast<float>(y);
    put_float(rt, object + 8u, ctx.fpr[0]);
    G[8] = x;
    put_float(rt, object + 4u, ctx.fpr[1]);
    G[3] = word(rt, object);
    G[25] = word(rt, G[3] + 0x34u);
    G[7] = y;
    jump(ctx, G[25]);
}
// 0x08B053E8: calls 0x08B05370 on each entry of the table at a0 (entries at +0x80, 0x200 apart), once for each count at +0x7E
// (the count is read again after every call).
void func_08B053E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = load16(G[4] + 0x7Eu); G[18] = G[4]; if (static_cast<std::int32_t>(G[2]) > 0) { G[17] = 0u; G[16] = G[4] + 0x80u; do { G[4] = G[16]; call_here(rt, ctx, 0x08B05370u); G[2] = load16(G[18] + 0x7Eu); G[17] += 1u; G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[16] += 0x200u; } while (G[2] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08B0A3A4 (a0 = ?, a1 = a value): with the flag word at 0x08D47348 zero nothing happens; otherwise a block on the frame is filled with
// (2, 0, 0, -1, -1, the value, 4, 0) and 0x08B09538(block) is called. The value is kept at sp + 0x20, which is the block's sixth word.
void func_08B0A3A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x30u}});
    put(rt, frame.at(0x20u), value);
    if (word(rt, 0x08D47348u) == 0u) {
        // the asm's `lui v0` half still holds the address's high half
        ctx.gpr[2] = high_half(0x08D47348u);
        return;
    }
    const u32 block = frame.at(0u);
    put(rt, block, 0x2u);
    put(rt, block + 0x4u, 0u);
    put(rt, block + 0x8u, 0u);
    put(rt, block + 0xCu, 0xFFFFFFFFu);
    put(rt, block + 0x10u, 0xFFFFFFFFu);
    put(rt, block + 0x14u, frame.at(0x20u));
    put(rt, block + 0x18u, 0x4u);
    put(rt, block + 0x1Cu, 0u);
    call_set(rt, ctx, 0x08B09538u, {block});
}
// 0x08B0CD6C: calls 0x08B0CBCC(a0), then sets the vtable at +0 to 0x08CD7B68, the vtable-like word at +0x18 to 0x08B0C9B8,
// and clears the words at +0x1C, +0x20, +0x24, +0x28, +0x2C and the byte at +0x30. v0 = 0x08CD7B68 on exit.
void func_08B0CD6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = G[4];
    G[16] = self;
    call_here(rt, ctx, 0x08B0CBCCu);
    put(rt, self + 0x18u, 0x08B0C9B8u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self, 0x08CD7B68u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    store8(self + 0x30u, 0u);
    put(rt, self + 0x1Cu, 0u);
    G[2] = 0x08CD7B68u;
    G[3] = 0u;
}
// 0x08B0DEB0: when the callback at +0x48 is set, clears it and calls it with a0 = word +0x4C and a1 = this. Then, when the
// function pointer at +0x30 is set, clears it and tail-calls it with a0 = word +0x34 and a1 = this.
void func_08B0DEB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 self = G[4];
        G[16] = self;
        G[5] = self;
        const u32 callback = word(rt, self + 0x48u);
        put(rt, self + 0x48u, 0u);
        if (callback != 0u) {
            G[4] = word(rt, self + 0x4Cu);
            call_here(rt, ctx, callback);
        }
        target = word(rt, self + 0x30u);
        G[5] = self;
        put(rt, self + 0x30u, 0u);
        if (target != 0u) {
            G[4] = word(rt, self + 0x34u);
            tail = true;
        }
    }
    if (tail) jump(ctx, target);
}
// 0x08B11D7C: stores the vtables 0x08CD7D60 at +0 and 0x08CD7E40 at +0xA0, calls 0x08B2B910(a0 + 0x280), 0x08B28DC4(a0 + 0x1E0),
// 0x08B28DC4(a0 + 0x1B8) and 0x08B0CEB4(a0 + 0xA0), then tail-calls 0x08B11918(a0).
void func_08B11D7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 self = G[4];
        G[16] = self;
        G[2] = 0x08CD7D60u;
        put(rt, self, G[2]);
        G[2] = 0x08CD7E40u;
        put(rt, self + 0xA0u, G[2]);
        G[4] = self + 0x280u;
        call_here(rt, ctx, 0x08B2B910u);
        G[4] = self + 0x1E0u;
        call_here(rt, ctx, 0x08B28DC4u);
        G[4] = self + 0x1B8u;
        call_here(rt, ctx, 0x08B28DC4u);
        G[4] = self + 0xA0u;
        call_here(rt, ctx, 0x08B0CEB4u);
        G[4] = self;
    }
    jump(ctx, 0x08B11918u);
}
// 0x08B11F30: calls 0x08B33B30(word a0 +0x1B4, a1, a1, 0, 0) (a2 = a1), then tail-calls 0x08B33E50(word a0 +0x1B4, the original a2,
// the original a3) on the same object.
void func_08B11F30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 self = G[4];
        G[16] = G[6];
        G[17] = G[7];
        G[18] = self;
        G[7] = 0u;
        G[8] = 0u;
        G[6] = G[5];
        G[4] = word(rt, self + 0x1B4u);
        call_here(rt, ctx, 0x08B33B30u);
        G[4] = word(rt, self + 0x1B4u);
        G[5] = G[16];
        G[6] = G[17];
    }
    jump(ctx, 0x08B33E50u);
}
void func_08B12268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = G[4]; G[4] = word(rt, G[4]); G[3] = high_half(0x08C92BC0u); G[7] = 0x08C92BC0u; G[2] = load8(G[4]); G[5] = G[4] + 1u; G[2] += G[7]; G[3] = load8(G[2]); G[4] = sext(G[3], 8u); G[2] = G[3] & 0x7Fu; if (static_cast<std::int32_t>(G[4]) < 0) { do { G[3] = load8(G[5]); G[4] = G[2] + 1u; G[4] <<= 7; G[3] += G[7]; G[2] = load8(G[3]); G[5] += 1u; G[3] = sext(G[2], 8u); G[2] &= 0x7Fu; G[2] = G[4] + G[2]; } while (static_cast<std::int32_t>(G[3]) < 0); } put(rt, G[6], G[5]); }
void func_08B1ED7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = 1u; G[2] = 0x6C070000u; G[9] = G[4]; put(rt, G[4], G[5]); G[11] = 0x6C078965u; G[7] = 1u; put(rt, G[4] + 0x9C4u, G[5]); put(rt, G[4] + 0x9C0u, G[8]); do { G[4] = (G[7] << 2) + G[9]; G[2] = word(rt, G[4] - 4u); ctx.lo = G[7]; G[8] += 1u; G[3] = G[2] >> 30; G[2] ^= G[3]; const std::uint64_t accumulator = (static_cast<std::uint64_t>(ctx.hi) << 32 | ctx.lo) + static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int32_t>(G[11])); ctx.lo = static_cast<std::uint32_t>(accumulator); ctx.hi = static_cast<std::uint32_t>(accumulator >> 32); G[6] = static_cast<std::int32_t>(G[8]) < 0x270 ? 1u : 0u; G[7] = G[8]; G[5] = ctx.lo; put(rt, G[4], G[5]); } while (G[6] != 0u); put(rt, G[9] + 0x9C0u, G[8]); }
// 0x08B1F67C: calls 0x08B34D40(a0 + 8, a1), stores the word at a0 +4 to *a1, then calls 0x08B34D80(a0 + 8) and returns
// the word at a0 (v0).
void func_08B1F67C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = G[4];
    const u32 record = self + 8u;
    const u32 out = G[5];
    G[16] = self;
    G[17] = record;
    G[18] = out;
    G[4] = record;
    call_here(rt, ctx, 0x08B34D40u);
    G[2] = word(rt, self + 4u);
    G[4] = record;
    put(rt, out, G[2]);
    G[17] = word(rt, self);
    call_here(rt, ctx, 0x08B34D80u);
    G[2] = G[17];
}
// 0x08B1F7B4: calls 0x08B344E0(a0 + 0xC), then 0x08B1FCD4(a0, a1) keeping its result, then 0x08B3457C(a0 + 0xC); returns that result.
void func_08B1F7B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0xCu; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B1FCD4u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08B1FC78 (leaf): links the record at a0 with the two neighbours a1 (its +4 word) and a2 (its +8 word): a0 takes the
// neighbours' back-links, each neighbour takes a0's links, and a1 +4 and a2 +8 are cleared.
void func_08B1FC78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[5] + 4u); G[8] = 0u; if (G[3] != 0u) G[8] = word(rt, G[3] + 4u); G[2] = word(rt, G[6] + 8u); G[7] = 0u; if (G[2] != 0u) G[7] = word(rt, G[2] + 8u); if (G[3] == 0u) put(rt, G[4] + 4u, G[7]); else if (G[8] != 0u) put(rt, G[8] + 8u, G[7]); if (G[2] == 0u) put(rt, G[4] + 8u, G[8]); else if (G[7] != 0u) put(rt, G[7] + 4u, G[8]); put(rt, G[5] + 4u, 0u); put(rt, G[6] + 8u, 0u); }
// 0x08B20008: the record at table + (a1 & 0xFF) * 16 (table = the word at a0 + 0x218); which of its four words is returned
// depends on a2 & 0x22 (xor a3 & 2) and on a2 & 0x40: flipped uses +0x4 / +0xC, not flipped +0x0 / +0x8 (the high one for 0x40).
void func_08B20008(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4] + 0x218u);
    const u32 record = table + ((ctx.gpr[5] & 0xFFu) << 4);
    const bool flipped = ((ctx.gpr[6] & 0x22u) != 0u) != ((ctx.gpr[7] & 0x2u) != 0u);
    const bool high = (ctx.gpr[6] & 0x40u) != 0u;
    const u32 offset = flipped ? (high ? 0xCu : 0x4u) : (high ? 0x8u : 0x0u);
    ctx.gpr[2] = word(rt, record + offset);
}
// 0x08B2DF58: 0x08C7B008(record) and then 0x08C7B010(record, record2) (record = sp, record2 = sp + 8, both on the stack) must
// both return 0; then 0x08B2DE94(record2) gives the result (tail call). Otherwise v0 = v1 = -1.
void func_08B2DF58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[4] = frame.at(0u); G[16] = frame.at(8u); call_here(rt, ctx, 0x08C7B008u); G[4] = G[16]; G[5] = frame.at(0u); bool fail = G[2] != 0u; if (!fail) { call_here(rt, ctx, 0x08C7B010u); G[4] = G[16]; fail = G[2] != 0u; if (!fail) call_here(rt, ctx, 0x08B2DE94u); } if (fail) { G[2] = 0xFFFFFFFFu; G[3] = 0xFFFFFFFFu; } } G[16] = s0; }
// 0x08B2F550: a1 is a count. Above zero and below 6: 0x08B36018(a0 + 0xB0, 0, 0x848) runs, then a1 is stored at a0 + 0x8F8
// and the result is 1. Zero or below returns 1 at once; 6 or more returns 0.
void func_08B2F550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    ctx.gpr[16] = count;
    ctx.gpr[17] = self;
    if (static_cast<s32>(count) <= 0) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (static_cast<s32>(count) >= 6) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, 0x08B36018u, {self + 0xB0u, 0u, 0x848u});
    put(rt, self + 0x8F8u, count);
    ctx.gpr[2] = 1u;
}
// 0x08B2FBEC: a0's word at +0xC (a signed status) below zero returns 0 at once. Otherwise, with a2 above zero and a3
// set, 0x08C7AE90(status, a1, a2, a3) runs; without them 0x08C7AEB0(status, a1) does. Either result not negative
// returns 1, a negative one 0 (the two `bgezl` delay slots hold the 1).
void func_08B2FBEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const s32 status = static_cast<s32>(word(rt, ctx.gpr[4] + 0xCu));
    if (status < 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    s32 result;
    if (static_cast<s32>(ctx.gpr[6]) > 0 && ctx.gpr[7] != 0u) {
        result = static_cast<s32>(call_set(rt, ctx, 0x08C7AE90u, {static_cast<u32>(status), ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]}));
    } else {
        result = static_cast<s32>(call_set(rt, ctx, 0x08C7AEB0u, {static_cast<u32>(status), ctx.gpr[5]}));
    }
    ctx.gpr[2] = result >= 0 ? 1u : 0u;
}
// 0x08B340D0: when the word at 0x08D69274 is above zero, 0x08C7A820(0x08CB54FC, 0x02415822, &word, 4) runs with the word stored
// at sp + 0 (its fifth argument); then 0x08C7A9C0(the word at 0x08D69274 again) runs and that word is cleared. Otherwise nothing.
void func_08B340D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = high_half(0x08D69274u); G[2] = word(rt, 0x08D69274u); G[4] = 0x08CB54FCu; G[5] = 0x02415822u; G[6] = frame.at(0u); G[7] = 4u; G[8] = 0u; G[9] = 0u; if (static_cast<std::int32_t>(G[2]) > 0) { put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08C7A820u); G[4] = word(rt, 0x08D69274u); call_here(rt, ctx, 0x08C7A9C0u); put(rt, 0x08D69274u, 0u); } } G[16] = s0; }
// 0x08B3EA88: a table index from the float ratio a1 / count * 100 (count = the word at a0 + 0x644, truncated toward zero, out of
// range giving 0x7FFFFFFF): above zero it is kept below count (count - 1 at or above it), at or below zero it is 1. v0 and v1 are
// the words at a0 + 8 * index + 0x320 and + 0x324; f0 keeps the truncated value.
void func_08B3EA88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x644u); ctx.fpr[1] = std::bit_cast<float>(G[5]); G[6] = G[4]; G[3] = G[2] - 1u; ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[5])); ctx.fpr[1] = std::bit_cast<float>(G[2]); ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(G[2])); G[1] = 0x42C80000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[2]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[0] = std::bit_cast<float>(static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[0]))); G[4] = bits_of(ctx.fpr[0]); const bool positive = static_cast<std::int32_t>(G[4]) > 0; G[2] = static_cast<std::int32_t>(G[4]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (positive) { if (G[2] == 0u) G[4] = G[3]; } else G[4] = 1u; G[4] = (G[4] << 3) + G[6]; G[2] = word(rt, G[4] + 0x320u); G[3] = word(rt, G[4] + 0x324u); }
// 0x08B3F9E0: 0x08B3F910(a0) decides. Nonzero: 0x08B3F964(a0, a1, 0x10) runs and its result is the result. Zero: 0x08B36170(a0, a1)
// runs and the result is 1 when it returned 0, else 0.
void func_08B3F9E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    ctx.gpr[16] = self;
    ctx.gpr[17] = value;
    const u32 probe = call_set(rt, ctx, 0x08B3F910u, {self});
    ctx.gpr[4] = self;
    ctx.gpr[5] = value;
    ctx.gpr[6] = 0x10u;
    if (probe != 0u) {
        call_set(rt, ctx, 0x08B3F964u, {self, value, 0x10u});
        return;
    }
    const u32 result = call_set(rt, ctx, 0x08B36170u, {self, value, 0x10u});
    ctx.gpr[2] = result == 0u ? 1u : 0u;
}
// 0x08B407B0: a0 + 0x12C is the object for 0x08B344E0 and 0x08B3457C; 0x08B3ED84(a0 + 0x154, a1) gives the result, whose low
// half (sign-extended) is returned.
void func_08B407B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 inner = self + 0x12Cu;
    ctx.gpr[18] = inner;
    ctx.gpr[17] = self;
    ctx.gpr[16] = value;
    call_set(rt, ctx, 0x08B344E0u, {inner});
    const u32 found = call_set(rt, ctx, 0x08B3ED84u, {self + 0x154u, value});
    ctx.gpr[16] = found;
    call_set(rt, ctx, 0x08B3457Cu, {inner});
    ctx.gpr[2] = sext(found, 16);
}
// 0x08B4257C: a stack record (sp + 0) is filled by 0x08B3FF90(record) (a1 = a2 as the asm has it) and 0x08B3FA3C(record, 0x4E9C);
// then the method at +0x60 of the vtable of the object at a0 + 0xB0 runs with (object, 0x2714, a0 + 0x990, 0x348, record, 1).
void func_08B4257C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[5] = G[6]; G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B3FF90u); G[4] = frame.at(0u); G[5] = 0x4E9Cu; call_here(rt, ctx, 0x08B3FA3Cu); G[4] = word(rt, G[16] + 0xB0u); G[6] = G[16] + 0x990u; G[8] = frame.at(0u); G[3] = word(rt, G[4]); G[5] = 0x2714u; G[7] = 0x348u; G[2] = word(rt, G[3] + 0x60u); G[9] = 1u; call_here(rt, ctx, G[2]); } G[16] = s0; }
// 0x08B42974: the method at +0xA4 of a0's vtable runs on a0; 0 from it returns -1. Otherwise 0x08B3F478(record, -1) and
// 0x08B4043C(a0, record) run, and the halfword the second one left in the record is the result when it returned nonzero, else -1.
void func_08B42974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x50u}, {31u, 0x54u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const u32 probe = call_set(rt, ctx, word(rt, word(rt, self) + 0xA4u), {self});
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (probe == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 record = frame.at(0u);
    call_set(rt, ctx, 0x08B3F478u, {record, 0xFFFFFFFFu});
    const u32 found = call_set(rt, ctx, 0x08B4043Cu, {self, record});
    ctx.gpr[2] = found != 0u ? static_cast<u32>(load16(record)) : 0xFFFFFFFFu;
}
// 0x08B548E4: unlinks the node at a1 (nothing when it is 0). Its predecessor slot (+0x18) takes its successor (+0x10); the
// successor's back link (+0x18) points at that slot. The node's +0x14 chain is then spliced after the last node of the chain
// starting at that successor (or at the slot itself when there is none), and the node's three links are cleared.
// v0 is the node's +0x14 link (its successor in the chain), v1 the last slot written to.
void func_08B548E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 node = ctx.gpr[5];
    if (node == 0u) return;
    const u32 slot = word(rt, node + 0x18u);
    const u32 next = word(rt, node + 0x10u);
    put(rt, slot, next);
    if (next != 0u) put(rt, next + 0x18u, slot);
    u32 tail = slot;
    if (next != 0u) {
        u32 current = next;
        tail = current + 0x14u;
        u32 following = word(rt, current + 0x14u);
        while (following != 0u) {
            current = following;
            tail = current + 0x14u;
            following = word(rt, current + 0x14u);
        }
    }
    const u32 after = word(rt, node + 0x14u);
    if (after != 0u) {
        put(rt, tail, after);
        put(rt, after + 0x18u, tail);
    }
    put(rt, node + 0x18u, 0u);
    put(rt, node + 0x14u, 0u);
    put(rt, node + 0x10u, 0u);
    ctx.gpr[2] = after;
    ctx.gpr[3] = tail;
}
// 0x08B5B69C: drops the count at 0x08D72B90 by one (0x08B60804(0x08D72B90, -1)); when the count it returns is 2 the
// three records 0x08D72A70, 0x08D729E4 and 0x08D72958 are released with 0x08C70238 in that order.
void func_08B5B69C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 count = call_set(rt, ctx, 0x08B60804u, {0x08D72B90u, 0xFFFFFFFFu});
    if (count != 2u) return;
    call_set(rt, ctx, 0x08C70238u, {0x08D72A70u});
    call_set(rt, ctx, 0x08C70238u, {0x08D729E4u});
    call_set(rt, ctx, 0x08C70238u, {0x08D72958u});
}
// 0x08B5B714: the same release as 0x08B5B69C without a tail call — 0x08B60804(0x08D72B90, -1) drops the count and,
// when it returns 2, 0x08C70238 releases 0x08D72A70, 0x08D729E4 and 0x08D72958 in that order.
void func_08B5B714(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 count = call_set(rt, ctx, 0x08B60804u, {0x08D72B90u, 0xFFFFFFFFu});
    if (count != 2u) return;
    call_set(rt, ctx, 0x08C70238u, {0x08D72A70u});
    call_set(rt, ctx, 0x08C70238u, {0x08D729E4u});
    call_set(rt, ctx, 0x08C70238u, {0x08D72958u});
}
// 0x08B5D72C: a zero-terminated list of words at a2 (the first at a2, the rest from a2 + 4): 0x08B5D6B0(a0, a1, element) runs
// for each element up to the zero.
void func_08B5D72C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 list = ctx.gpr[6];
    ctx.gpr[18] = self;
    ctx.gpr[17] = value;
    ctx.gpr[16] = list;
    u32 element = word(rt, list);
    ctx.gpr[6] = element;
    if (element == 0u) return;
    u32 next = list + 4u;
    do {
        ctx.gpr[16] = next;
        call_set(rt, ctx, 0x08B5D6B0u, {self, value, element});
        element = word(rt, next);
        next += 4u;
    } while (element != 0u);
    ctx.gpr[16] = next;
}
// 0x08B62100: when the word at 0x08CE0E04 is nonzero: if it is negative, 0x08B62038() runs and the word is read again; if the
// word is still nonzero, 0x08B35DA0(8) and then 0x08B6459C() run. v0 is 0x08D721A8 at the end.
void func_08B62100(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    ctx.gpr[16] = high_half(0x08CE0E04u);
    const s32 state = static_cast<s32>(word(rt, 0x08CE0E04u));
    if (state != 0) {
        bool proceed = true;
        if (state < 0) {
            call_here(rt, ctx, 0x08B62038u);
            proceed = word(rt, 0x08CE0E04u) != 0u;
        }
        if (proceed) {
            call_set(rt, ctx, 0x08B35DA0u, {8u});
            call_here(rt, ctx, 0x08B6459Cu);
        }
    }
    ctx.gpr[2] = 0x08D721A8u;
}
// 0x08B6534C: walks the list at a0 + 0x18 (nodes of: +0 next, +4 function, +8 argument): each node's function runs with
// (a1, a0, its argument) until the end of the list.
void func_08B6534C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    ctx.gpr[18] = self;
    ctx.gpr[17] = value;
    u32 node = word(rt, self + 0x18u);
    ctx.gpr[16] = node;
    while (node != 0u) {
        call_set(rt, ctx, word(rt, node + 0x4u), {value, self, word(rt, node + 0x8u)});
        node = word(rt, node);
        ctx.gpr[16] = node;
    }
}
// 0x08B85B5C: from a0 up to a1 in 4-byte steps, 0x08A5BAD8(cursor, word at a2) runs for each cursor
// that is not a2 (the first cursor is a0; nothing runs when a0 == a1). v0 is the end at the end.
void func_08B85B5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[6]; if (G[4] != G[5]) { G[2] = G[4]; G[16] = G[4]; do { G[4] = G[2]; if (G[17] != G[2]) { G[5] = word(rt, G[17]); call_here(rt, ctx, 0x08A5BAD8u); } G[2] = G[16] + 4u; G[16] = G[2]; } while (G[2] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08C02894: from a0 up to a1 in 4-byte steps, 0x08A5BAD8(cursor, word at a2) runs for each cursor
// that is not a2 (the first cursor is a0; nothing runs when a0 == a1). v0 is the end at the end.
void func_08C02894(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[6]; if (G[4] != G[5]) { G[2] = G[4]; G[16] = G[4]; do { G[4] = G[2]; if (G[17] != G[2]) { G[5] = word(rt, G[17]); call_here(rt, ctx, 0x08A5BAD8u); } G[2] = G[16] + 4u; G[16] = G[2]; } while (G[2] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08BA56EC: a0's word at 0 becomes the vtable 0x08CC1488 while 0x08B9A574(word at +0x50, word at +0x54, sp) runs; then, if
// the word at +0x50 is nonzero, 0x08B35254(it) runs and the word at 0 becomes the vtable 0x08CC1238 (also the result, in v0).
void func_08BA56EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const u32 first = word(rt, self + 0x50u);
    const u32 second = word(rt, self + 0x54u);
    put(rt, self, 0x08CC1488u);
    call_set(rt, ctx, 0x08B9A574u, {first, second, frame.at(0u)});
    const u32 owned = word(rt, self + 0x50u);
    if (owned != 0u) call_set(rt, ctx, 0x08B35254u, {owned});
    put(rt, self, 0x08CC1238u);
    ctx.gpr[2] = 0x08CC1238u;
}
// 0x08C3F7A8: a0's word at 0 becomes the vtable 0x08CD70F8 while 0x08B8E4D0(word at +4, word at +8, sp) runs; then, if the
// word at +4 is nonzero, 0x08B35254(it) runs and the word at 0 becomes the vtable 0x08CD7118 (also the result, in v0).
void func_08C3F7A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    put(rt, self, 0x08CD70F8u);
    call_set(rt, ctx, 0x08B8E4D0u, {word(rt, self + 0x4u), word(rt, self + 0x8u), frame.at(0u)});
    const u32 owned = word(rt, self + 0x4u);
    if (owned != 0u) call_set(rt, ctx, 0x08B35254u, {owned});
    put(rt, self, 0x08CD7118u);
    ctx.gpr[2] = 0x08CD7118u;
}
// 0x08BBBC8C: the 4-byte steps from a1 + 4 up to the end word at a0 + 4 (signed (end - (a1 + 4)) >> 2 of them) are copied as
// two halfwords each to a1 upward; the end word becomes end - 4. v0 is a1.
void func_08BBBC8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 dest = ctx.gpr[5];
    u32 end = word(rt, self + 4u);
    const u32 source = dest + 4u;
    if (source != end) {
        const s32 steps = static_cast<s32>(end - source) >> 2;
        if (steps > 0) {
            u32 out = dest;
            u32 in = source;
            for (s32 i = 0; i < steps; ++i) {
                store16(out, load16(in));
                store16(out + 2u, load16(in + 2u));
                out += 4u;
                in += 4u;
            }
            end = word(rt, self + 4u);
        }
    }
    put(rt, self + 4u, end - 4u);
    ctx.gpr[2] = dest;
}
// 0x08BC31A0: a new 0x18-byte object from 0x08B62344(0x18) gets the vtable 0x08CC4970 and the words at +0x4, +0x8, +0xC, +0x10
// and +0x14 of a0 at the same offsets; v0 is the new object.
void func_08BC31A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 source = ctx.gpr[4];
    ctx.gpr[16] = source;
    const u32 copy = call_set(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, copy, 0x08CC4970u);
    put(rt, copy + 0x4u, word(rt, source + 0x4u));
    put(rt, copy + 0x8u, word(rt, source + 0x8u));
    put(rt, copy + 0xCu, word(rt, source + 0xCu));
    put(rt, copy + 0x10u, word(rt, source + 0x10u));
    put(rt, copy + 0x14u, word(rt, source + 0x14u));
}
// 0x08BF0EF0: a1 records of 0x24 bytes from a0 (advancing 0x24 each): a nonzero record takes the nine words at a2 (its first
// 0x24 bytes); a zero record is skipped.
void func_08BF0EF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = 0u; if (G[5] != 0u) { do { if (G[4] == 0u) G[9] += 1u; else { G[3] = G[4]; G[2] = G[6]; G[7] = 3u; G[8] = 0xFFFFFFFFu; do { ctx.fpr[0] = float_at(rt, G[2]); G[7] -= 1u; put_float(rt, G[3], ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[2] + 4u); G[2] += 8u; put_float(rt, G[3] + 4u, ctx.fpr[1]); G[3] += 8u; } while (G[7] != G[8]); ctx.fpr[0] = float_at(rt, G[6] + 0x20u); put_float(rt, G[4] + 0x20u, ctx.fpr[0]); G[9] += 1u; } G[4] += 0x24u; } while (G[5] != G[9]); } }
// 0x08C12584: the list at a0 keeps its end pointer at +4. When that end is not a1 + 4, 0x08B79BAC(a1, a1 + 4, end - (a1 + 4))
// moves the rest; then the end pointer drops by 4. Returns a1.
void func_08C12584(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 list = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 next = first + 4u;
    ctx.gpr[16] = first;
    ctx.gpr[17] = list;
    const u32 end = word(rt, list + 4u);
    if (next != end) call_set(rt, ctx, 0x08B79BACu, {first, next, end - next});
    put(rt, list + 4u, word(rt, list + 4u) - 4u);
    ctx.gpr[2] = first;
}
// 0x08C47150: the same list step as 0x08C12584 (end pointer at a0 + 4; 0x08B79BAC moves the rest when it differs from a1 + 4).
// Returns a1.
void func_08C47150(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = G[5] + 4u; G[17] = G[4]; G[16] = G[5]; G[5] = G[2]; G[3] = word(rt, G[4] + 4u); G[4] = G[16]; G[6] = G[3] - G[2]; if (G[2] != G[3]) call_here(rt, ctx, 0x08B79BACu); G[3] = word(rt, G[17] + 4u); G[3] -= 4u; put(rt, G[17] + 4u, G[3]); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// 0x08C15DB8: sets the vtable 0x08CD04B0 on the object at a0 and clears its word at +0x14, then 0x08B28BE0 runs on the
// sub-objects at +0xD8 and +0xAC, 0x08A1A9A0 on +0x18 and 0x08A2A4B0 on the object itself. Tail-calls 0x08A5BC54(object, 0x1B0, 4).
void func_08C15DB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD04B0u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 0xD8u; put(rt, G[16] + 0x14u, 0u); call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16] + 0xACu; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08A1A9A0u); G[4] = G[16]; call_here(rt, ctx, 0x08A2A4B0u); G[4] = G[16]; G[5] = 0x1B0u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
// 0x08C37B00: stores a1 sign-extended from 16 bits in a 2-byte buffer at sp (high byte first, unless the flag at a0 + 0x1C is
// zero), then calls the vtable slot +0x108 of a0 with (buffer, 2) and returns the callee's v0. a3 is the flag.
void func_08C37B00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 flag = word(rt, ctx.gpr[4] + 0x1Cu);
    ctx.gpr[7] = flag;
    const u32 value = sext(ctx.gpr[5], 16u);
    for (u32 i = 0; i < 2u; ++i) {
        // the byte at sp + i: the flag picks which byte of the value comes first
        const u32 shift = (flag == 0u ? i : 1u - i) * 8u;
        store8(frame.at(i), sra(value, shift & 31u));
    }
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[6] = 2u;
    call_here(rt, ctx, word(rt, word(rt, ctx.gpr[4]) + 0x108u));
}
// 0x08C37C64: the same as 0x08C37B00 with a1 zero-extended from 16 bits (andi): stores it in a 2-byte buffer at sp (high byte
// first, unless the flag at a0 + 0x1C is zero), then calls the vtable slot +0x108 of a0 with (buffer, 2).
void func_08C37C64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 flag = word(rt, ctx.gpr[4] + 0x1Cu);
    ctx.gpr[7] = flag;
    const u32 value = ctx.gpr[5] & 0xFFFFu;
    for (u32 i = 0; i < 2u; ++i) {
        // the byte at sp + i: the flag picks which byte of the value comes first
        const u32 shift = (flag == 0u ? i : 1u - i) * 8u;
        store8(frame.at(i), sra(value, shift & 31u));
    }
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[6] = 2u;
    call_here(rt, ctx, word(rt, word(rt, ctx.gpr[4]) + 0x108u));
}
// 0x08C471AC: the same list step as 0x08C12584 (end pointer at a0 + 4; 0x08B79BAC moves the rest when it differs from a1 + 4).
// Returns a1.
void func_08C471AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 list = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 next = first + 4u;
    ctx.gpr[16] = first;
    ctx.gpr[17] = list;
    const u32 end = word(rt, list + 4u);
    if (next != end) call_set(rt, ctx, 0x08B79BACu, {first, next, end - next});
    put(rt, list + 4u, word(rt, list + 4u) - 4u);
    ctx.gpr[2] = first;
}
// 0x08C4AD04: copies the 0x70-byte blocks from a0 up to a1 (a1 exclusive) to a2 and onward, in 16-byte chunks; a zero destination
// skips the copy but still advances it by 0x70. Returns the destination after the last block.
void func_08C4AD04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[10] = G[5]; G[9] = G[6]; if (G[4] != G[5]) { do { G[8] = G[4] + 0x70u; if (G[9] != 0u) { G[6] = G[4]; G[7] = G[9]; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); } G[9] += 0x70u; G[4] = G[8]; } while (G[10] != G[8]); } G[2] = G[9]; }
// 0x08C4AD94: copies 0x18-byte records from a0 up to a1 to a2 onward; a zero destination skips the copy but still advances the
// source. Returns the destination after the last record.
void func_08C4AD94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = G[4]; G[10] = G[5]; G[8] = G[6]; if (G[4] != G[5]) { do { if (G[8] == 0u) G[9] += 0x18u; else { G[2] = word(rt, G[9]); G[3] = word(rt, G[9] + 4u); G[4] = word(rt, G[9] + 8u); G[5] = word(rt, G[9] + 0xCu); G[6] = word(rt, G[9] + 0x10u); G[7] = word(rt, G[9] + 0x14u); put(rt, G[8], G[2]); put(rt, G[8] + 4u, G[3]); put(rt, G[8] + 8u, G[4]); put(rt, G[8] + 0xCu, G[5]); put(rt, G[8] + 0x10u, G[6]); put(rt, G[8] + 0x14u, G[7]); G[9] += 0x18u; } G[8] += 0x18u; } while (G[10] != G[9]); } G[2] = G[8]; }
// 0x08C4AEAC: copies the 0x18-byte record at a2 to a0, then to each following 0x18-byte slot, a1 times (a zero slot pointer skips
// the copy). Returns nothing new: v0 is left as it was.
void func_08C4AEAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[11] = G[5]; G[9] = G[6]; if (G[5] != 0u) { G[8] = G[4]; G[10] = 0u; do { G[10] += 1u; if (G[8] != 0u) { G[2] = word(rt, G[9]); G[3] = word(rt, G[9] + 4u); G[4] = word(rt, G[9] + 8u); G[5] = word(rt, G[9] + 0xCu); G[6] = word(rt, G[9] + 0x10u); G[7] = word(rt, G[9] + 0x14u); put(rt, G[8], G[2]); put(rt, G[8] + 4u, G[3]); put(rt, G[8] + 8u, G[4]); put(rt, G[8] + 0xCu, G[5]); put(rt, G[8] + 0x10u, G[6]); put(rt, G[8] + 0x14u, G[7]); } G[8] += 0x18u; } while (G[11] != G[10]); } }
// 0x08C5068C: sets the vtable 0x08CDA8F8 on the object at a0; when its pointer at +4 is set, that owner's count (+4) drops by one
// and at zero the owner's vtable slot +4 runs on it. Tail-calls 0x08B64654(a0).
void func_08C5068C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[16] = self;
        ctx.gpr[2] = 0x08CDA8F8u;
        const u32 owner = word(rt, self + 4u);
        put(rt, self, 0x08CDA8F8u);
        if (owner != 0u) {
            ctx.gpr[4] = owner;
            const u32 count = word(rt, owner + 4u) - 1u;
            ctx.gpr[2] = count;
            put(rt, owner + 4u, count);
            if (count == 0u) {
                const u32 vtable = word(rt, owner);
                call_here(rt, ctx, word(rt, vtable + 4u));
            }
        }
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// 0x08C506E8: sets the vtable 0x08CDA8F8 on the object at a0; when its pointer at +4 is set, that owner's count (+4) drops by one
// and at zero the owner's vtable slot +4 runs on it. Tail-calls 0x08B64654(a0).
void func_08C506E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[16] = self;
        ctx.gpr[2] = 0x08CDA8F8u;
        const u32 owner = word(rt, self + 4u);
        put(rt, self, 0x08CDA8F8u);
        if (owner != 0u) {
            ctx.gpr[4] = owner;
            const u32 count = word(rt, owner + 4u) - 1u;
            ctx.gpr[2] = count;
            put(rt, owner + 4u, count);
            if (count == 0u) {
                const u32 vtable = word(rt, owner);
                call_here(rt, ctx, word(rt, vtable + 4u));
            }
        }
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// 0x08C50C70: sets the vtable 0x08CDA8F8 on the object at a0; when its pointer at +4 is set, that owner's count (+4) drops by one
// and at zero the owner's vtable slot +4 runs on it. Tail-calls 0x08B64654(a0).
void func_08C50C70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[16] = self;
        ctx.gpr[2] = 0x08CDA8F8u;
        const u32 owner = word(rt, self + 4u);
        put(rt, self, 0x08CDA8F8u);
        if (owner != 0u) {
            ctx.gpr[4] = owner;
            const u32 count = word(rt, owner + 4u) - 1u;
            ctx.gpr[2] = count;
            put(rt, owner + 4u, count);
            if (count == 0u) {
                const u32 vtable = word(rt, owner);
                call_here(rt, ctx, word(rt, vtable + 4u));
            }
        }
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// 0x08C50D4C: sets the vtable 0x08CDA8F8 on the object at a0; when its pointer at +4 is set, that owner's count (+4) drops by one
// and at zero the owner's vtable slot +4 runs on it. Tail-calls 0x08B64654(a0).
void func_08C50D4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[16] = self;
        ctx.gpr[2] = 0x08CDA8F8u;
        const u32 owner = word(rt, self + 4u);
        put(rt, self, 0x08CDA8F8u);
        if (owner != 0u) {
            ctx.gpr[4] = owner;
            const u32 count = word(rt, owner + 4u) - 1u;
            ctx.gpr[2] = count;
            put(rt, owner + 4u, count);
            if (count == 0u) {
                const u32 vtable = word(rt, owner);
                call_here(rt, ctx, word(rt, vtable + 4u));
            }
        }
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// 0x08C50EA4: sets the vtable 0x08CD93D8 on the object at a0 and calls 0x08C4F124(word(a0 + 8), word(a0 + 0xC), sp). Then, when
// the pointer at +8 is set, 0x08B35254 runs on it; the vtable becomes 0x08CD9428 and v0 is that value.
void func_08C50EA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {16u, 0x10u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    ctx.gpr[2] = 0x08CD93D8u;
    put(rt, self, 0x08CD93D8u);
    ctx.gpr[4] = word(rt, self + 8u);
    ctx.gpr[5] = word(rt, self + 0xCu);
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08C4F124u);
    const u32 owner = word(rt, self + 8u);
    if (owner != 0u) {
        ctx.gpr[4] = owner;
        call_here(rt, ctx, 0x08B35254u);
    }
    put(rt, self, 0x08CD9428u);
    ctx.gpr[2] = 0x08CD9428u;
}
// 0x08C555D8: calls 0x08C5477C(a0 + word(word(a0) - 0xC), 0xA, a2) and tail-calls 0x08B5FB4C(a0, a1, a2, result) with its result
// as a3.
void func_08C555D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5]; G[5] = 0xAu; G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C5477Cu); G[7] = G[2]; G[4] = G[16]; G[5] = G[17]; G[6] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B5FB4Cu); }
// 0x08C572C8: the same as 0x08C555D8 with the tail call 0x08C57080(a0, a1, a2, result).
void func_08C572C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5]; G[5] = 0xAu; G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C5477Cu); G[7] = G[2]; G[4] = G[16]; G[5] = G[17]; G[6] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08C57080u); }
// 0x08C5921C: copies a1's two words to sp+0x10/sp+0x14 and a2's two words to sp+8/sp+0xC (s0 and s1 are saved but unused)
// and dispatches to the vtable entry at +0x8 of the object a0's word points at, with a0 = the object, a1 = sp+0x10,
// a2 = sp+8, a3 = a3's low byte (t3 keeps word(a1), as the asm leaves it).
void func_08C5921C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}});
    const u32 object = ctx.gpr[4];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    const u32 left_low = word(rt, ctx.gpr[5]), left_high = word(rt, ctx.gpr[5] + 0x4u);
    const u32 right_low = word(rt, ctx.gpr[6]), right_high = word(rt, ctx.gpr[6] + 0x4u);
    put(rt, frame.at(0x10u), left_low);
    put(rt, frame.at(0x14u), left_high);
    put(rt, frame.at(0x8u), right_low);
    put(rt, frame.at(0xCu), right_high);
    call_set(rt, ctx, word(rt, word(rt, object) + 0x8u),
             {object, frame.at(0x10u), frame.at(0x8u), flag, ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], left_low});
}
// 0x08C59278: copies the word pair at a1 to sp + 0x10 / 0x14 and the pair at a2 to sp + 8 / 0xC, then calls slot +0xC of the
// vtable of a0 with (a0, sp + 0x10, sp + 8, a3 & 0xFF). Returns the callee's v0.
void func_08C59278(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); G[12] = word(rt, G[4]); G[7] &= 0xFFu; G[14] = word(rt, G[6]); G[3] = word(rt, G[5] + 4u); G[11] = word(rt, G[5]); G[13] = word(rt, G[6] + 4u); G[2] = word(rt, G[12] + 0xCu); put(rt, frame.at(0x14u), G[3]); G[5] = frame.at(0x10u); G[6] = frame.at(8u); put(rt, frame.at(0x10u), G[11]); put(rt, frame.at(0xCu), G[13]); put(rt, frame.at(8u), G[14]); call_here(rt, ctx, G[2]); } }
// 0x08C59E34: calls 0x08C5942C(t1, sext8(a3), a1, a2), where t1 = the word at t3 plus t2 (the loaded word is a0), and stores
// the result minus t1 at the word t3 points to (s1). Returns that difference.
void func_08C59E34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 pointer = word(rt, ctx.gpr[11]);
    const u32 base = ctx.gpr[9];
    const u32 out = ctx.gpr[11];
    const u32 t2 = ctx.gpr[10];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[16] = base;
    ctx.gpr[17] = out;
    ctx.gpr[8] = t2;
    ctx.gpr[9] = pointer + t2;
    ctx.gpr[4] = base;
    ctx.gpr[5] = sext(a3 & 0xFFu, 8u);
    ctx.gpr[6] = a1;
    ctx.gpr[7] = a2;
    call_here(rt, ctx, 0x08C5942Cu);
    const u32 result = ctx.gpr[2] - base;
    put(rt, out, result);
    ctx.gpr[2] = result;
}
// 0x08C5A2B4: a3, t1 and t2 are sign-extended from 8 bits. The word at a1 and the byte at a1 + 4 are passed on: the slot +8 of the
// vtable of the object at [a0] is called with a1 = sp + 8 (word and byte stored there). Its v1 low byte goes to sp + 4; returns
// its v0 and v1 = the word at sp + 4.
void func_08C5A2B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); G[7] = sext(G[7] & 0xFFu, 8u); G[9] = sext(G[9] & 0xFFu, 8u); G[11] = word(rt, G[4]); G[3] = load8(G[5] + 4u); G[12] = word(rt, G[5]); G[2] = word(rt, G[11] + 8u); G[5] = frame.at(8u); store8(frame.at(0xCu), G[3]); G[10] = sext(G[10] & 0xFFu, 8u); put(rt, frame.at(8u), G[12]); call_here(rt, ctx, G[2]); G[4] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[4]; G[5] = word(rt, frame.at(4u)); } G[3] = G[5]; }
// 0x08C670F8: a3 is sign-extended from 8 bits; calls 0x08C66DAC(a0, sp + 8, a2, a3) with the word at a1 and the byte at a1 + 4
// stored at sp + 8 and sp + 0xC. Its v1 low byte goes to sp + 4; returns its v0 and v1 = the word at sp + 4.
void func_08C670F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[7] = sext(G[7] & 0xFFu, 8u); G[2] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[5] = frame.at(8u); store8(frame.at(0xCu), G[2]); put(rt, frame.at(8u), G[3]); call_here(rt, ctx, 0x08C66DACu); G[16] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[16]; G[3] = word(rt, frame.at(4u)); } G[16] = s0; G[17] = s1; }
// 0x08C67778: hands 0x08C67404 a sign-extended a3, a1 pointing at a frame copy of a1's first word, and that word's second byte at
// sp+0xC. Its v0 comes back in v0; the low byte of its v1 (stored at sp+0x14 and read back as the word at sp+4) is returned in v1.
void func_08C67778(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[7] = sext(G[7] & 0xFFu, 8u); G[2] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[5] = frame.at(8u); store8(frame.at(0xCu), G[2]); put(rt, frame.at(8u), G[3]); call_here(rt, ctx, 0x08C67404u); G[16] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[16]; G[3] = word(rt, frame.at(4u)); } G[16] = s0; G[17] = s1; }
// 0x08C67B7C: the same shuffle as 0x08C67778, with 0x08C677D4 as the callee.
void func_08C67B7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 source = ctx.gpr[5];
    store8(frame.at(0xCu), load8(source + 0x4u));
    put(rt, frame.at(0x8u), word(rt, source));
    ctx.gpr[7] = sext(ctx.gpr[7] & 0xFFu, 8u);
    ctx.gpr[5] = frame.at(0x8u);
    call_here(rt, ctx, 0x08C677D4u);
    const u32 result = ctx.gpr[2];
    put(rt, frame.at(0x14u), ctx.gpr[3]);
    store8(frame.at(0x4u), load8(frame.at(0x14u)));
    ctx.gpr[2] = result;
    ctx.gpr[3] = word(rt, frame.at(0x4u));
}
// 0x08C67EE0: the same shuffle as 0x08C67778, with 0x08C67BD8 as the callee.
void func_08C67EE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[7] = sext(G[7] & 0xFFu, 8u); G[2] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[5] = frame.at(8u); store8(frame.at(0xCu), G[2]); put(rt, frame.at(8u), G[3]); call_here(rt, ctx, 0x08C67BD8u); G[16] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[16]; G[3] = word(rt, frame.at(4u)); } G[16] = s0; G[17] = s1; }
// 0x08C6F78C: a1 is the index to use, or -1 to take the one at a0+0x24 (and if that is -1 too the call is skipped and v0 = v1 = -1).
// Otherwise 0x08B7EF8C(index, a0+0x20) runs and its v0 comes back in v0 and in v1; a0+0x24 is then set to -1.
void func_08C6F78C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    u32 index = ctx.gpr[5];
    if (index == 0xFFFFFFFFu) {
        index = word(rt, object + 0x24u);
        if (index == 0xFFFFFFFFu) {
            put(rt, object + 0x24u, 0xFFFFFFFFu);
            ctx.gpr[2] = 0xFFFFFFFFu;
            ctx.gpr[3] = 0xFFFFFFFFu;
            return;
        }
    }
    const u32 result = call_set(rt, ctx, 0x08B7EF8Cu, {index, word(rt, object + 0x20u)});
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
    put(rt, object + 0x24u, 0xFFFFFFFFu);
}
// 0x08C73830: the byte buffer is the word a0 points at, its length the word at -0xC. Starting at index a2, it advances while the
// byte equals the sign-extended a1 and returns the first index whose byte differs, or -1 once the range runs out (v1 = that index,
// or the length when it ran out). An a2 outside the buffer returns -1 at once.
void func_08C73830(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 buffer = word(rt, ctx.gpr[4]);
    const u32 length = word(rt, buffer - 0xCu);
    const u32 character = sext(ctx.gpr[5] & 0xFFu, 8u);
    const u32 start = ctx.gpr[6];
    ctx.gpr[3] = length;
    if (start >= length) {
        ctx.gpr[6] = 0xFFFFFFFFu;
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    u32 address = buffer + start;
    if (sext(load8(address), 8u) != character) {
        ctx.gpr[3] = start;
        ctx.gpr[2] = start;
        return;
    }
    u32 index = start;
    for (;;) {
        index += 1u;
        ctx.gpr[3] = index;
        if (index == length) {
            ctx.gpr[6] = 0xFFFFFFFFu;
            ctx.gpr[2] = 0xFFFFFFFFu;
            return;
        }
        address += 1u;
        if (sext(load8(address), 8u) != character) break;
    }
    ctx.gpr[6] = index;
    ctx.gpr[2] = index;
}
// 0x08C75524: with the word at a0 pointing at the 0x08D77498 descriptor (its -0xC header) nothing is done and v0 keeps the
// descriptor. Otherwise a positive count at the word's -4 starts 0x08C74B68(a0, 0, 0, 0), the word is reloaded and the count reset
// to -1; v0 ends -1 either way.
void func_08C75524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 argument = ctx.gpr[4];
    u32 object = word(rt, argument);
    ctx.gpr[3] = object - 0xCu;
    if (ctx.gpr[3] == 0x08D77498u) {
        ctx.gpr[2] = 0x08D77498u;
        return;
    }
    if (static_cast<s32>(word(rt, object - 0x4u)) > 0) {
        call_set(rt, ctx, 0x08C74B68u, {argument, 0u, 0u, 0u});
        object = word(rt, argument);
    }
    put(rt, object - 0x4u, 0xFFFFFFFFu);
    ctx.gpr[2] = 0xFFFFFFFFu;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_188
} // namespace gt::game

#define HOT188(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_188::name, gt::ReturnKind::kind)
// HOT188(0x088183D4u, func_088183D4, Word);  // no comparable synthetic case yet
HOT188(0x0881FD90u, func_0881FD90, Word);
// HOT188(0x0885EC98u, func_0885EC98, Word);  // no comparable synthetic case yet
HOT188(0x0886A2ECu, func_0886A2EC, Word);
HOT188(0x0886B5A4u, func_0886B5A4, Word);
HOT188(0x08887180u, func_08887180, Word);
HOT188(0x08894C6Cu, func_08894C6C, Word);
HOT188(0x088A532Cu, func_088A532C, Word);
HOT188(0x088A5388u, func_088A5388, Word);
HOT188(0x088A60E8u, func_088A60E8, Word);
HOT188(0x088B1938u, func_088B1938, Word);
HOT188(0x088C55FCu, func_088C55FC, Float);
HOT188(0x088CED68u, func_088CED68, Word);
HOT188(0x088CF4F8u, func_088CF4F8, Float);
HOT188(0x088E4804u, func_088E4804, Word);
HOT188(0x088EAB20u, func_088EAB20, Word);
HOT188(0x088F8DB4u, func_088F8DB4, Word);
HOT188(0x088FB274u, func_088FB274, Word);
HOT188(0x088FDFE0u, func_088FDFE0, Word);
// HOT188(0x088FE308u, func_088FE308, Word);  // no comparable synthetic case yet
HOT188(0x0890AE00u, func_0890AE00, Word);
HOT188(0x089320A4u, func_089320A4, DoubleWord);
HOT188(0x08932100u, func_08932100, DoubleWord);
HOT188(0x08938554u, func_08938554, Word);
HOT188(0x0893C4F0u, func_0893C4F0, Float);
HOT188(0x089424ECu, func_089424EC, Float);
HOT188(0x08950714u, func_08950714, Word);
HOT188(0x08956758u, func_08956758, Word);
HOT188(0x0895B5B0u, func_0895B5B0, Word);
HOT188(0x0895B60Cu, func_0895B60C, Word);
HOT188(0x0896B750u, func_0896B750, Word);
HOT188(0x0897767Cu, func_0897767C, Word);
HOT188(0x08993668u, func_08993668, Word);
HOT188(0x08994660u, func_08994660, Word);
HOT188(0x089946BCu, func_089946BC, Word);
HOT188(0x089999CCu, func_089999CC, Word);
// HOT188(0x0899E2A8u, func_0899E2A8, Word);  // no comparable synthetic case yet
HOT188(0x089A7120u, func_089A7120, Word);
HOT188(0x089B5DB4u, func_089B5DB4, Word);
HOT188(0x089BF6C0u, func_089BF6C0, Word);
HOT188(0x089C3CF0u, func_089C3CF0, Word);
HOT188(0x089C3D4Cu, func_089C3D4C, Word);
// HOT188(0x089C6A58u, func_089C6A58, Word);  // no comparable synthetic case yet
HOT188(0x089CE09Cu, func_089CE09C, Word);
HOT188(0x089CE508u, func_089CE508, Word);
HOT188(0x089CE694u, func_089CE694, Word);
HOT188(0x089CEAE8u, func_089CEAE8, Word);
HOT188(0x089CEC74u, func_089CEC74, Word);
HOT188(0x089CEE00u, func_089CEE00, Word);
HOT188(0x089CEF8Cu, func_089CEF8C, Word);
HOT188(0x089CF084u, func_089CF084, Word);
HOT188(0x089CF134u, func_089CF134, Word);
HOT188(0x089CF818u, func_089CF818, Word);
HOT188(0x089CF8C8u, func_089CF8C8, Word);
HOT188(0x089CF978u, func_089CF978, Word);
HOT188(0x089CFC00u, func_089CFC00, Word);
HOT188(0x089CFCCCu, func_089CFCCC, Word);
HOT188(0x08A03C80u, func_08A03C80, Word);
HOT188(0x08A13A7Cu, func_08A13A7C, Word);
// HOT188(0x08A13AD8u, func_08A13AD8, Word);  // no comparable synthetic case yet
HOT188(0x08A18EB8u, func_08A18EB8, Word);
HOT188(0x08A2AA84u, func_08A2AA84, Word);
HOT188(0x08A34B50u, func_08A34B50, Word);
// HOT188(0x08A35894u, func_08A35894, Word);  // no comparable synthetic case yet
HOT188(0x08A3F258u, func_08A3F258, Word);
HOT188(0x08A4CD7Cu, func_08A4CD7C, Word);
HOT188(0x08A4FC60u, func_08A4FC60, Word);
HOT188(0x08A57F78u, func_08A57F78, Word);
HOT188(0x08A5D544u, func_08A5D544, Word);
// HOT188(0x08A64198u, func_08A64198, Word);  // no comparable synthetic case yet
HOT188(0x08A70D40u, func_08A70D40, Word);
HOT188(0x08A76E94u, func_08A76E94, Word);
HOT188(0x08A7810Cu, func_08A7810C, Word);
HOT188(0x08A7B08Cu, func_08A7B08C, Word);
HOT188(0x08A845C8u, func_08A845C8, Word);
HOT188(0x08A80550u, func_08A80550, Word);
HOT188(0x08A88838u, func_08A88838, Word);
HOT188(0x08A88894u, func_08A88894, Word);
HOT188(0x08A8C688u, func_08A8C688, Word);
HOT188(0x08A93CC8u, func_08A93CC8, Word);
HOT188(0x08AA623Cu, func_08AA623C, DoubleWord);
// HOT188(0x08AAD860u, func_08AAD860, Word);  // no comparable synthetic case yet
// HOT188(0x08AC2D10u, func_08AC2D10, Word);  // no comparable synthetic case yet
HOT188(0x08AC4F98u, func_08AC4F98, Word);
HOT188(0x08AC766Cu, func_08AC766C, Word);
HOT188(0x08AD1098u, func_08AD1098, Word);
HOT188(0x08AD63FCu, func_08AD63FC, Word);
HOT188(0x08AD800Cu, func_08AD800C, Word);
HOT188(0x08AE687Cu, func_08AE687C, Word);
// HOT188(0x08AF1068u, func_08AF1068, Word);  // no comparable synthetic case yet
HOT188(0x08AF2758u, func_08AF2758, Float);
HOT188(0x08AF4130u, func_08AF4130, Word);
HOT188(0x08AFCF50u, func_08AFCF50, Word);
// HOT188(0x08B053E8u, func_08B053E8, Word);  // a synthetic case mismatched: to fix
HOT188(0x08B0A3A4u, func_08B0A3A4, Word);
HOT188(0x08B0CD6Cu, func_08B0CD6C, Word);
HOT188(0x08B0DEB0u, func_08B0DEB0, Word);
HOT188(0x08B11D7Cu, func_08B11D7C, Word);
HOT188(0x08B11F30u, func_08B11F30, Word);
HOT188(0x08B12268u, func_08B12268, Word);
HOT188(0x08B1ED7Cu, func_08B1ED7C, Word);
HOT188(0x08B1F67Cu, func_08B1F67C, Word);
HOT188(0x08B1F7B4u, func_08B1F7B4, Word);
// HOT188(0x08B1FC78u, func_08B1FC78, Word);  // no comparable synthetic case yet
HOT188(0x08B20008u, func_08B20008, Word);
// HOT188(0x08B2DF58u, func_08B2DF58, DoubleWord);  // no comparable synthetic case yet
HOT188(0x08B2F550u, func_08B2F550, Word);
HOT188(0x08B2FBECu, func_08B2FBEC, Word);
// HOT188(0x08B340D0u, func_08B340D0, Word);  // no comparable synthetic case yet
// HOT188(0x08B3EA88u, func_08B3EA88, DoubleWord);  // a synthetic case mismatched: to fix
HOT188(0x08B3F9E0u, func_08B3F9E0, Word);
HOT188(0x08B407B0u, func_08B407B0, Word);
// HOT188(0x08B4257Cu, func_08B4257C, Word);  // no comparable synthetic case yet
HOT188(0x08B42974u, func_08B42974, Word);
HOT188(0x08B548E4u, func_08B548E4, Word);
HOT188(0x08B5B69Cu, func_08B5B69C, Word);
HOT188(0x08B5B714u, func_08B5B714, Word);
HOT188(0x08B5D72Cu, func_08B5D72C, Word);
HOT188(0x08B62100u, func_08B62100, Word);
HOT188(0x08B6534Cu, func_08B6534C, Word);
HOT188(0x08B85B5Cu, func_08B85B5C, Word);
HOT188(0x08C02894u, func_08C02894, Word);
HOT188(0x08BA56ECu, func_08BA56EC, Word);
HOT188(0x08C3F7A8u, func_08C3F7A8, Word);
HOT188(0x08BBBC8Cu, func_08BBBC8C, Word);
HOT188(0x08BC31A0u, func_08BC31A0, Word);
HOT188(0x08BF0EF0u, func_08BF0EF0, Word);
HOT188(0x08C12584u, func_08C12584, Word);
// HOT188(0x08C47150u, func_08C47150, Word);  // no comparable synthetic case yet
// HOT188(0x08C15DB8u, func_08C15DB8, Word);  // no comparable synthetic case yet
HOT188(0x08C37B00u, func_08C37B00, Word);
HOT188(0x08C37C64u, func_08C37C64, Word);
HOT188(0x08C471ACu, func_08C471AC, Word);
// HOT188(0x08C4AD04u, func_08C4AD04, Word);  // no comparable synthetic case yet
HOT188(0x08C4AD94u, func_08C4AD94, Word);
HOT188(0x08C4AEACu, func_08C4AEAC, Word);
HOT188(0x08C5068Cu, func_08C5068C, Word);
HOT188(0x08C506E8u, func_08C506E8, Word);
HOT188(0x08C50C70u, func_08C50C70, Word);
HOT188(0x08C50D4Cu, func_08C50D4C, Word);
HOT188(0x08C50EA4u, func_08C50EA4, Word);
// HOT188(0x08C555D8u, func_08C555D8, Word);  // no comparable synthetic case yet
// HOT188(0x08C572C8u, func_08C572C8, Word);  // no comparable synthetic case yet
HOT188(0x08C5921Cu, func_08C5921C, Word);
HOT188(0x08C59278u, func_08C59278, Word);
HOT188(0x08C59E34u, func_08C59E34, Word);
HOT188(0x08C5A2B4u, func_08C5A2B4, DoubleWord);
// HOT188(0x08C670F8u, func_08C670F8, DoubleWord);  // no comparable synthetic case yet
// HOT188(0x08C67778u, func_08C67778, DoubleWord);  // no comparable synthetic case yet
HOT188(0x08C67B7Cu, func_08C67B7C, DoubleWord);
// HOT188(0x08C67EE0u, func_08C67EE0, DoubleWord);  // no comparable synthetic case yet
HOT188(0x08C6F78Cu, func_08C6F78C, Word);
HOT188(0x08C73830u, func_08C73830, Word);
HOT188(0x08C75524u, func_08C75524, Word);
