// Hot batch 280: sixty-eight to seventy-two-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (teardowns, a logarithm, list scans, bounds tests and constructors).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_280 {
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

void func_08AEB3BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); G[18] = 0x08D40000u; G[2] = word(rt, 0x08D41AD0u); G[16] = 0x08D41AD0u; if (G[2] != 0u) { call_here(rt, ctx, 0x08AE94DCu); G[2] = word(rt, G[16] + 0x8Cu); put(rt, G[16] + 0x90u, 0u); G[17] = 0u; if (static_cast<std::int32_t>(G[2]) > 0) { G[19] = G[16]; G[16] += 0x3Cu; do { G[4] = G[16]; call_here(rt, ctx, 0x08AEBCB8u); G[2] = word(rt, G[19] + 0x8Cu); G[17] += 1u; G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[16] += 0x28u; } while (G[2] != 0u); } G[16] = 0x08D41AD0u; G[2] = word(rt, G[16] + 0x468u); if (G[2] != 0u) call_here(rt, ctx, 0x08AECD60u); G[2] = word(rt, G[16] + 0x498u); if (G[2] != 0u) call_here(rt, ctx, 0x08AEC1A4u); call_here(rt, ctx, 0x08AEFF5Cu); call_here(rt, ctx, 0x08AEE490u); call_here(rt, ctx, 0x08B82FFCu); G[4] = G[16] + 0x10u; call_here(rt, ctx, 0x08C7AA38u); G[4] = word(rt, G[16] + 0xCu); if (static_cast<std::int32_t>(G[4]) >= 0) { call_here(rt, ctx, 0x08C7A9E0u); G[3] = 0xFFFFFFFFu; put(rt, G[16] + 0xCu, G[3]); } G[4] = G[16]; G[5] = 0u; G[6] = 0x568u; call_here(rt, ctx, 0x08B36018u); } G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); }  } }
// 0x08B11148: under the lock at 0x08D47468, scans the list at 0x08D47460. Each node's object answers a pair of words
// through the virtual method at vtable+0x24. With `selector` zero the answer is the entry with the greatest second word
// (ties: the greatest first word, both compared unsigned); with `selector` non-zero it is the first entry whose method at
// vtable+0x1C answers non-zero and whose pair is not both zero, which ends the scan.
void func_08B11148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame,
                         {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}, {19, 0xCu}, {20, 0x10u}, {21, 0x14u}, {22, 0x18u}, {23, 0x1Cu}});
    put(rt, frame.at(0x20u), G[31]);
    const u32 selector = G[4];
    ctx.gpr[22] = selector;
    call_set(rt, ctx, 0x08B34888u, {0x08D47468u});
    u32 best_first = 0u;
    u32 best_second = 0u;
    G[20] = best_first;
    G[21] = best_second;
    for (u32 node = word(rt, 0x08D47460u); node != 0u; node = word(rt, node + 8u)) {
        const u32 object = word(rt, node);
        ctx.gpr[18] = object;
        ctx.gpr[19] = node;
        const u32 method = word(rt, word(rt, object) + 0x24u);
        call_set(rt, ctx, method, {object});
        const u32 first = G[2];
        const u32 second = G[3];
        G[16] = first;
        G[17] = second;
        if (selector != 0u) {
            const u32 accept = word(rt, word(rt, object) + 0x1Cu);
            call_set(rt, ctx, accept, {object, selector});
            if (G[2] != 0u && (first | second) != 0u) {
                best_first = first;
                best_second = second;
                G[20] = best_first;
                G[21] = best_second;
                break;
            }
        } else if (best_second < second || (best_second == second && best_first < first)) {
            best_first = first;
            best_second = second;
            G[20] = best_first;
            G[21] = best_second;
        }
    }
    G[20] = best_first;
    G[21] = best_second;
    call_set(rt, ctx, 0x08B34B24u, {0x08D47468u});
    G[2] = best_first;
    G[3] = best_second;
}
void func_08BF6E48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[21] = G[6]; G[20] = G[4] + 4u; G[19] = G[7]; G[18] = G[4]; G[22] = 1u; if (G[5] == 0u && G[6] != G[20]) { G[22] = 0u; G[4] = word(rt, G[7]); G[2] = word(rt, G[6] + 0x10u); G[16] = word(rt, G[4] - 0xCu); G[5] = G[2]; put(rt, frame.at(0u), G[16]); G[17] = word(rt, G[2] - 0xCu); G[2] = frame.at(4u); G[3] = G[17] < G[16] ? 1u : 0u; if (G[3] == 0u) G[2] = frame.at(0u); put(rt, frame.at(4u), G[17]); G[16] -= G[17]; G[6] = word(rt, G[2]); call_here(rt, ctx, 0x08B36170u); if (G[2] != 0u) G[16] = G[2]; if (static_cast<std::int32_t>(G[16]) < 0) G[22] = 1u; } G[4] = 0x18u; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2] + 0x10u; G[17] = G[2]; G[5] = G[19]; G[4] = G[16]; if (G[16] != 0u) { call_here(rt, ctx, 0x08B88F44u); G[2] = word(rt, G[19] + 4u); G[4] = G[2]; put(rt, G[16] + 4u, G[2]); if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); } G[4] = G[22]; G[6] = G[21]; G[7] = G[20]; G[5] = G[17]; call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[18] + 0x14u); G[2] = G[17]; G[3] += 1u; put(rt, G[18] + 0x14u, G[3]); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[22] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x08B6B238: log2 of the float in f12 in two steps: the exponent is split out of the bit pattern (a denormal is first
// scaled by 2^25 with the constant at 0x08CB63FC) and 0x08B6AF7C gives the mantissa part; the answer is
// mantissa * 0x08CB6400 + exponent * 0x08CB6404, plus exponent * 0x08CB6408. Zero, negative values and NaN/inf take the
// PSP's special-value paths.
void func_08B6B238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[31]);
    put_float(rt, frame.at(0x10u), F[20]);
    u32 bits = bits_of(F[12]);
    const u32 magnitude = bits & 0x7FFFFFFFu;
    G[2] = magnitude;
    G[5] = bits;
    if (magnitude == 0u) {
        G[2] = 0x08CB0000u;
        F[1] = float_at(rt, 0x08CB63F8u);
        F[0] = 0.0f;
        F[0] = F[1] / F[0];
        F[20] = float_at(rt, frame.at(0x10u));
        return;
    }
    G[2] = 0x7F7FFFFFu;
    const bool huge = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(bits);
    if (static_cast<std::int32_t>(bits) < 0) {
        F[1] = F[12] - F[12];
        F[0] = 0.0f;
        F[0] = F[1] / F[0];
        F[20] = float_at(rt, frame.at(0x10u));
        return;
    }
    const bool tiny = static_cast<std::int32_t>(0x007FFFFFu) < static_cast<std::int32_t>(bits);
    G[2] = tiny ? 1u : 0u;
    if (huge) {
        F[0] = F[12] + F[12];
        F[20] = float_at(rt, frame.at(0x10u));
        return;
    }
    u32 adjust = 0u;
    if (!tiny) {
        G[2] = 0x08CB0000u;
        F[0] = float_at(rt, 0x08CB63FCu);
        adjust = 0xFFFFFFE7u;
        F[1] = F[12] * F[0];
        bits = bits_of(F[1]);
        G[5] = bits;
    }
    u32 exponent = sra(bits, 23);
    exponent = adjust + exponent;
    exponent -= 0x7Fu;
    const u32 underflow = exponent >> 31;
    G[2] = 0x7Fu - underflow;
    G[2] <<= 23;
    bits &= 0x7FFFFFu;
    bits |= G[2];
    exponent += underflow;
    F[0] = std::bit_cast<float>(exponent);
    F[12] = std::bit_cast<float>(bits);
    F[20] = static_cast<float>(static_cast<std::int32_t>(exponent));
    call_here(rt, ctx, 0x08B6AF7Cu);
    G[2] = 0x08CB0000u;
    F[2] = float_at(rt, 0x08CB6400u);
    F[1] = float_at(rt, 0x08CB6404u);
    F[2] = F[20] * F[2];
    F[0] = F[0] * F[1];
    F[2] = F[2] + F[0];
    F[0] = float_at(rt, 0x08CB6408u);
    F[20] = F[20] * F[0];
    F[0] = F[2] + F[20];
    F[20] = float_at(rt, frame.at(0x10u));
}
// 0x08C4C6A4: releases what the structure in a1 owns: the four objects at +0xB8, +0xBC, +0xC0 and +0xB4 (each through
// the virtual method at vtable+4), then the three at +0x104, +0x108 and +0x10C with 0x08B64654, then the parts at +0x9770,
// +0x120 and +0x100, and finally tears the structure itself down (tail call to 0x08B64654). a1 == 0 does nothing.
void func_08C4C6A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x0u}});
    put(rt, frame.at(0x4u), G[31]);
    const u32 object = G[5];
    ctx.gpr[16] = object;
    if (object == 0u) return;
    for (const u32 offset : {0xB8u, 0xBCu, 0xC0u, 0xB4u}) {
        const u32 handle = word(rt, object + offset);
        if (handle == 0u) continue;
        call_set(rt, ctx, word(rt, word(rt, handle) + 0x4u), {handle});
        put(rt, object + offset, 0u);
    }
    for (const u32 offset : {0x104u, 0x108u, 0x10Cu}) {
        const u32 handle = word(rt, object + offset);
        if (handle == 0u) continue;
        call_set(rt, ctx, 0x08B64654u, {handle});
        put(rt, object + offset, 0u);
    }
    call_set(rt, ctx, 0x08B44818u, {object + 0x9770u});
    call_set(rt, ctx, 0x08B2FF20u, {object + 0x120u});
    call_set(rt, ctx, 0x08B088ACu, {object + 0x100u});
    G[4] = object;
    jump(ctx, 0x08B64654u);
}
void func_08808690(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xA0u); put(rt, frame.at(0x98u), G[18]); put(rt, frame.at(0x90u), G[16]); put(rt, frame.at(0x9Cu), G[31]); put(rt, frame.at(0x94u), G[17]); G[6] = 1u; G[18] = G[4]; G[16] = frame.at(0x50u); G[4] = G[16]; G[5] = word(rt, G[5]); call_here(rt, ctx, 0x08B10204u); G[6] = frame.at(8u); G[7] = frame.at(0x80u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16]); G[4] = word(rt, G[16] + 4u); put(rt, G[6] + 8u, G[2]); put(rt, G[6], G[3]); put(rt, G[6] + 4u, G[4]); G[2] = word(rt, frame.at(8u)); G[5] = 0x08CF0000u; if (G[2] != 0u) { G[5] = 0x08CF6ED8u; G[4] = G[18]; call_here(rt, ctx, 0x08A40C14u); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A32A94u); G[17] = word(rt, frame.at(0u)); G[16] = word(rt, frame.at(0x28u)); if (G[17] == 0u) { G[4] = 0x08C98024u; call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(0x28u)); } G[6] = word(rt, frame.at(0x18u)); G[4] = G[17]; G[5] = G[16]; G[7] = 1u; call_here(rt, ctx, 0x08A32350u); G[4] = G[16]; call_here(rt, ctx, 0x08B35254u); G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) { G[4] = 0x08C98024u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[18]; G[5] = G[16] + 0x14u; call_here(rt, ctx, 0x08A40C24u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[2] = G[18]; G[18] = word(rt, frame.at(0x98u)); G[16] = word(rt, frame.at(0x90u)); G[17] = word(rt, frame.at(0x94u)); }  } }
void func_08828374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[18] = frame.at(8u); G[20] = G[4]; G[4] = G[18]; G[19] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x088248E4u); G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) { G[4] = 0x08C99B4Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[18]; G[18] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A5B9ECu); const bool some = static_cast<std::int32_t>(G[17]) > 0; G[17] = frame.at(4u); if (some) { G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9A1B4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[19]); if (G[16] == 0u) { G[4] = 0x08C99B24u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[18]; G[7] = G[3]; call_here(rt, ctx, 0x0885BBC8u); } else { G[4] = G[18]; call_here(rt, ctx, 0x0885BBD8u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[5] = word(rt, frame.at(0u)); if (G[20] != frame.at(0u)) { G[4] = G[20]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x088423B8: with a2 (> 0) objects to make: 0x088418B4 fills a handle in the frame (a null handle reports 0x08C9C584
// through 0x08A5BB7C) and 0x0884177C takes its key from it (the frame handle is released with 0x08A5B9EC). The first object
// of the array a3 answers its virtual method at vtable+0x3C, then a second object (when a2 >= 2) the one at vtable+0x30
// (a null object reports 0x08C9C520), and 0x0888EBE0 combines the two values with the key; a zero answer stops there, else
// 0x08857EE4 writes it through the caller's handle (0x08A5BAD8 copies it out). v0 ends as the last call's result.
void func_088423B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x10u}, {17, 0x14u}, {18, 0x18u}, {19, 0x1Cu}, {20, 0x20u}, {21, 0x24u}});
    put(rt, frame.at(0x28u), G[31]);
    const u32 out = G[4];
    const s32 count = static_cast<s32>(G[6]);
    const u32 items = G[7];
    ctx.gpr[21] = out;
    ctx.gpr[19] = G[6];
    ctx.gpr[20] = items;
    if (count <= 0) return;
    call_set(rt, ctx, 0x088418B4u, {frame.at(4u), G[5]});
    const u32 handle = word(rt, frame.at(4u));
    ctx.gpr[16] = handle;
    if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9C584u});
    const u32 key = call_set(rt, ctx, 0x0884177Cu, {handle});
    ctx.gpr[17] = key;
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    u32 second_value = 0u;
    const u32 first_object = word(rt, items);
    ctx.gpr[16] = first_object;
    if (first_object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9C520u});
    const u32 first_value = call_set(rt, ctx, word(rt, word(rt, first_object) + 0x3Cu), {first_object});
    const u32 result = call_set(rt, ctx, 0x0888EBE0u, {key, first_value});
    ctx.gpr[17] = result;
    G[2] = count < 2 ? 1u : 0u;
    if (count >= 2) {
        const u32 second_object = word(rt, items + 4u);
        ctx.gpr[16] = second_object;
        if (second_object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9C520u});
        second_value = call_set(rt, ctx, word(rt, word(rt, second_object) + 0x30u), {second_object});
    }
    if (result == 0u) return;
    call_set(rt, ctx, 0x08857EE4u, {frame.at(0u), result, second_value});
    const u32 handle_out = word(rt, frame.at(0u));
    if (out != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {out, handle_out});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// 0x0887A830: builds a temporary at frame+8 (0x08AB85F0 then 0x08AB856C) and, when its count at +0x10 is positive, looks
// an entry up with 0x088756F0 (0x08CA0084 / 0x08CA0074); when that entry is non-zero 0x0886C798 and 0x0886DF90 fill a
// second buffer at frame+4. A buffer whose header (+0xC back from the pointer) is not the empty pool 0x08D75298 is released
// through 0x08B60804 and 0x08B93554. The buffer at frame+8 is released the same way.
void func_0887A830(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x20u}, {17, 0x24u}, {18, 0x28u}});
    put(rt, frame.at(0x2Cu), G[31]);
    const u32 object = G[4];
    const u32 work = frame.at(8u);
    constexpr u32 kEmpty = 0x08D75298u;
    ctx.gpr[16] = work;
    ctx.gpr[17] = object;
    call_set(rt, ctx, 0x08AB85F0u, {work});
    const u32 count = call_set(rt, ctx, 0x08AB856Cu, {work});
    ctx.gpr[18] = count;
    if (static_cast<std::int32_t>(word(rt, frame.at(0x10u))) > 0) {
        const u32 entry = call_set(rt, ctx, 0x088756F0u, {object, 0x08CA0084u, 0x08CA0074u});
        ctx.gpr[16] = entry;
        ctx.gpr[17] = kEmpty;
        if (entry == 0u) {
            G[2] = 0x08D70000u;
        } else {
            call_set(rt, ctx, 0x0886C798u, {frame.at(4u), word(rt, object), count, G[7], G[8]});
            call_set(rt, ctx, 0x0886DF90u, {entry, word(rt, frame.at(4u))});
            const u32 buffer = word(rt, frame.at(4u));
            if (buffer - 0xCu != kEmpty) {
                call_set(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu});
                if (static_cast<std::int32_t>(G[2]) <= 0) call_set(rt, ctx, 0x08B93554u, {buffer - 0xCu, frame.at(1u)});
            }
        }
    } else {
        G[2] = kEmpty;
    }
    const u32 buffer = word(rt, frame.at(8u));
    if (buffer - 0xCu != kEmpty) {
        call_set(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu});
        if (static_cast<std::int32_t>(G[2]) <= 0) call_set(rt, ctx, 0x08B93554u, {buffer - 0xCu, frame.at(0u)});
    }
}
// 0x08885790: writes into a1 the 3D point in a1 for the object in a0. With a positive count at +0x7A, 0x088854DC copies
// the point into the frame and 0x08B4A774 transforms it by the object; otherwise a node at +0x48 (through its virtual
// method at vtable+0x4C) selects an entry of the owner's table at +0x40 (rows of 0x30 bytes), whose vector is copied into
// the frame (through the filter at +0x48, virtual method at vtable+0x58, when there is one) and 0x08B4A774 applies it. No
// transform at all writes zero.
void func_08885790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x18u), G[31]); G[17] = G[4]; G[2] = sext(load16(G[4] + 0x7Au), 16); G[16] = G[5]; bool transform = false; if (static_cast<std::int32_t>(G[2]) > 0) { G[5] = frame.at(0u); G[6] = 0u; call_here(rt, ctx, 0x088854DCu); G[4] = frame.at(0u); G[5] = G[17]; transform = true; } else { G[4] = word(rt, G[4] + 0x48u); G[5] = 0u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x4Cu); call_here(rt, ctx, G[2]); G[5] = G[2]; } G[2] = word(rt, G[17] + 0x40u); G[3] = G[5] << 6; if (G[2] != 0u) { G[2] = word(rt, G[2] + 0x30u); G[4] = G[5] << 4; G[3] -= G[4]; G[3] = G[2] + G[3]; G[2] = G[3] + 4u; if (G[3] != 0u) { F[0] = float_at(rt, G[3] + 4u); F[2] = float_at(rt, G[2] + 8u); F[1] = float_at(rt, G[2] + 4u); G[4] = word(rt, G[17] + 0x48u); put_float(rt, frame.at(0u), F[0]); G[1] = 0x3F800000u; F[0] = 1.0f; put_float(rt, frame.at(4u), F[1]); put_float(rt, frame.at(8u), F[2]); put_float(rt, frame.at(0xCu), F[0]); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x58u); G[5] = 0u; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08B4A774u); } G[5] = G[17]; G[4] = frame.at(0u); transform = true; } } } if (transform) { G[6] = frame.at(0u); call_here(rt, ctx, 0x08B4A774u); F[2] = float_at(rt, frame.at(4u)); F[1] = float_at(rt, frame.at(8u)); F[0] = float_at(rt, frame.at(0u)); put_float(rt, G[16] + 4u, F[2]); put_float(rt, G[16], F[0]); put_float(rt, G[16] + 8u, F[1]); } else { put(rt, G[16], 0u); put(rt, G[16] + 8u, 0u); put(rt, G[16] + 4u, 0u); } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } } }
void func_088BF82C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[19] = G[4]; G[20] = G[19] + 4u; put_float(rt, frame.at(0x30u), F[20]); G[18] = word(rt, G[4] + 0x24u); G[5] = word(rt, G[4] + 0x1Cu); G[4] = frame.at(0u); G[6] = load8(G[18] + 0x10u); call_here(rt, ctx, 0x088C50B8u); G[4] = word(rt, G[20] + 8u); G[5] = word(rt, G[20] + 0xCu); G[16] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x088DF13Cu); F[20] = float_at(rt, G[2]); store8(G[18] + 0x11u, G[16]); if (static_cast<std::int32_t>(G[16]) > 0) { G[17] = 0u; G[5] = G[17]; while (true) { G[4] = frame.at(0u); call_here(rt, ctx, 0x088C50C4u); F[0] = float_at(rt, G[2] + 0x14u); if (F[20] < F[0]) { store8(G[18] + 0x11u, G[17]); break; } G[17] += 1u; G[5] = G[17]; if (G[16] == G[17]) break; } } G[2] = load8(G[18] + 0x11u); G[2] = G[16] + G[2]; G[5] = G[2] - 1u; G[3] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[16]) ? 1u : 0u; if (G[3] == 0u) { do { G[5] -= G[16]; G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[16]) ? 1u : 0u; } while (G[2] == 0u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x088C52A0u); G[5] = G[2]; G[4] = frame.at(0u); G[16] = G[2]; call_here(rt, ctx, 0x088C50C4u); G[3] = load8(G[2]); store8(G[18] + 0x13u, G[3]); if (G[3] == 0u) { G[2] = word(rt, G[20]); F[0] = float_at(rt, G[2] + 0x1360u); } else { G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x088BDEE0u); } put_float(rt, G[18] + 0x1Cu, F[0]); G[4] = G[19]; call_here(rt, ctx, 0x088BE160u); F[20] = float_at(rt, frame.at(0x30u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); }  } } }
// 0x088E0A58: walks the table at object+0x14 (a non-zero +0x5D0 and +0x5D4 are required): 0x088FE398 gives a list with a
// count at +0x10 and an array of 0x20-byte records at +0x14. Per record 0x088FE620 resolves a state from the record's +4;
// a non-negative state enters the record's count at +8 of 0x30-byte entries at +0xC, each handed to 0x088E0984 with its
// +0x10 as a fifth argument.
void func_088E0A58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame,
                         {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}, {19, 0xCu}, {20, 0x10u}, {21, 0x14u}, {22, 0x18u}});
    put(rt, frame.at(0x1Cu), G[31]);
    const u32 object = G[4];
    ctx.gpr[20] = object;
    G[2] = word(rt, object + 0x5D0u);
    if (G[2] == 0u) return;
    G[2] = word(rt, object + 0x5D4u);
    if (G[2] == 0u) return;
    const u32 list = call_set(rt, ctx, 0x088FE398u, {word(rt, object + 0x14u)});
    ctx.gpr[21] = list;
    if (list == 0u) return;
    const s32 count = static_cast<s32>(word(rt, list + 0x10u));
    G[2] = static_cast<u32>(count);
    if (count <= 0) return;
    u32 index = 0u;
    do {
        const u32 record = word(rt, list + 0x14u) + (index << 5);
        ctx.gpr[16] = record;
        ctx.gpr[22] = index;
        const u32 state = call_set(rt, ctx, 0x088FE620u, {word(rt, object + 0x14u), word(rt, record + 4u)});
        ctx.gpr[19] = state;
        // A negative state skips the record; 0x088E0984 runs once per entry otherwise.
        if (static_cast<std::int32_t>(state) >= 0) G[2] = word(rt, record + 8u);
        if (static_cast<std::int32_t>(state) >= 0 && static_cast<std::int32_t>(G[2]) > 0) {
            u32 entry_index = 0u;
            u32 offset = 0u;
            do {
                const u32 entry = word(rt, record + 0xCu) + offset;
                call_set(rt, ctx, 0x088E0984u, {object, state, entry, entry + 0x10u, 0u, 0u});
                G[3] = word(rt, record + 8u);
                ++entry_index;
                G[3] = static_cast<std::int32_t>(entry_index) < static_cast<std::int32_t>(G[3]) ? 1u : 0u;
                offset += 0x30u;
            } while (G[3] != 0u);
        }
        G[2] = word(rt, list + 0x10u);
        ++index;
        G[2] = static_cast<std::int32_t>(index) < static_cast<std::int32_t>(G[2]) ? 1u : 0u;
    } while (G[2] != 0u);
}
void func_088EB410(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x150u); put(rt, frame.at(0x144u), G[17]); put(rt, frame.at(0x148u), G[31]); put(rt, frame.at(0x140u), G[16]); G[2] = frame.at(0u); G[17] = G[4]; G[4] = frame.at(8u); G[3] = 0xFFFFFFFFu; do { store16(G[2], G[3]); store16(G[2] + 8u, G[3]); store16(G[2] + 0x10u, G[3]); G[2] += 2u; } while (G[2] != G[4]); G[2] = word(rt, G[17] + 0x538u); store8(frame.at(0x18u), 0u); G[4] = G[2]; store8(frame.at(0x19u), 0u); G[8] = frame.at(0u); G[7] = 0u; store8(frame.at(0x1Au), 0u); G[9] = 1u; G[6] = 0x08CA0AD8u; G[3] = word(rt, G[2]); G[5] = sext(load16(G[17] + 0x57Cu), 16); G[2] = word(rt, G[3] + 0x68u); G[16] = frame.at(0x20u); call_here(rt, ctx, G[2]); G[6] = word(rt, G[17] + 0x538u); put(rt, G[17] + 0x55Cu, G[2]); G[5] = G[2]; G[3] = word(rt, G[6]); G[2] = word(rt, G[3] + 0x70u); G[4] = G[6]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x11Cu, G[2]); G[4] = G[16]; G[5] = 0u; G[6] = 0x120u; call_here(rt, ctx, 0x08B36018u); G[4] = word(rt, G[17] + 0x538u); G[5] = sext(load16(G[17] + 0x580u), 16); G[3] = word(rt, G[4]); G[8] = G[16]; G[6] = 0x08CA0B14u; G[2] = word(rt, G[3] + 0x68u); G[7] = 0u; G[9] = 1u; call_here(rt, ctx, G[2]); G[16] = G[2]; G[2] = word(rt, G[17] + 0x538u); put(rt, G[17] + 0x558u, G[16]); G[4] = G[2]; G[3] = word(rt, G[2]); G[2] = word(rt, G[3] + 0x70u); G[5] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088ED6F4u); G[4] = word(rt, G[17] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x84u); G[5] = sext(G[16] & 0xFFFFu, 16); call_here(rt, ctx, G[2]); G[17] = word(rt, frame.at(0x144u)); G[16] = word(rt, frame.at(0x140u)); }  } }
// 0x088F8EE8: collects at most a3 objects into the array a2 from four groups at a0 (each group contributes the two words
// at +4 and +8), skipping a group whose bit in the four-word mask at a0+0x2C (kept at frame+8) is set. A non-null word is
// taken when its virtual method at vtable+0x28 answers non-zero and fewer than a3 are collected. Returns the count.
void func_088F8EE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x30u), G[30]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[20] = G[4]; G[4] += 0x2Cu; G[30] = G[5]; G[22] = 0u; G[19] = 0u; put(rt, frame.at(0u), G[6]); put(rt, frame.at(4u), G[7]); put(rt, frame.at(8u), G[4]); do { G[3] = word(rt, frame.at(8u)); bool skip = false; if (static_cast<std::int32_t>(G[19]) >= 0) { G[2] = sra(G[19], 5); G[2] <<= 2; G[2] += G[3]; G[3] = word(rt, G[2]); G[3] = sra(G[3], G[19] & 31u); G[3] &= 1u; skip = G[3] != 0u; } if (!skip) { G[4] = word(rt, frame.at(0u)); G[2] = G[22] << 2; G[17] = G[20] + 4u; G[21] = G[2] + G[4]; G[18] = 0u; G[23] = 2u; G[16] = word(rt, G[17]); while (true) { G[18] += 1u; G[5] = G[30]; G[4] = G[16]; G[17] += 4u; if (G[16] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x28u); call_here(rt, ctx, G[2]); G[4] = word(rt, frame.at(4u)); G[3] = static_cast<std::int32_t>(G[22]) < static_cast<std::int32_t>(G[4]) ? 1u : 0u; if (G[2] != 0u && G[3] != 0u) { put(rt, G[21], G[16]); G[22] += 1u; G[21] += 4u; } } if (G[18] == G[23]) break; G[16] = word(rt, G[17]); } } G[19] += 1u; G[2] = 4u; G[20] += 8u; } while (G[19] != G[2]); G[2] = G[22]; G[20] = word(rt, frame.at(0x20u)); G[30] = word(rt, frame.at(0x30u)); G[22] = word(rt, frame.at(0x28u)); G[19] = word(rt, frame.at(0x1Cu)); G[23] = word(rt, frame.at(0x2Cu)); G[21] = word(rt, frame.at(0x24u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x08909348: the first list entry of the object in a0 that contains the point in a1, or f0 = -1 when the point is outside
// the box at +0x28..+0x3C or no entry matches: the count is the unsigned halfword at +2, the entries come from the array at
// +0x20 (indexed by the words at +0x1C / +0x20) and 0x08909184 answers each entry's distance, the first one >= 0 wins.
void func_08909348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}});
    put(rt, frame.at(0xCu), G[31]);
    put_float(rt, frame.at(0x10u), F[20]);
    const u32 bounds = G[4];
    const u32 point = G[5];
    ctx.gpr[16] = bounds;
    ctx.gpr[17] = point;
    F[1] = float_at(rt, point);
    F[0] = float_at(rt, bounds + 0x28u);
    bool outside = F[1] < F[0];
    if (!outside) {
        F[2] = float_at(rt, point + 4u);
        F[0] = float_at(rt, bounds + 0x2Cu);
        outside = F[2] < F[0];
    }
    if (!outside) {
        F[3] = float_at(rt, point + 8u);
        F[0] = float_at(rt, bounds + 0x30u);
        outside = F[3] < F[0];
    }
    if (!outside) {
        F[0] = float_at(rt, bounds + 0x34u);
        outside = F[0] < F[1];
    }
    if (!outside) {
        F[0] = float_at(rt, bounds + 0x38u);
        outside = F[0] < F[2];
    }
    if (!outside) {
        F[0] = float_at(rt, bounds + 0x3Cu);
        outside = F[0] < F[3];
    }
    bool hit = false;
    if (!outside) {
        G[2] = load16(bounds + 2u);
        F[20] = 0.0f;
        if (static_cast<std::int32_t>(G[2]) > 0) {
            u32 index = 0u;
            do {
                const u32 entry = word(rt, bounds + 0x20u) + (index << 2);
                const u32 list = word(rt, bounds + 0x1Cu);
                const u32 item = word(rt, entry);
                ++index;
                call_set(rt, ctx, 0x08909184u, {item, point, list});
                if (F[20] <= F[0]) {
                    hit = true;
                    break;
                }
                G[2] = load16(bounds + 2u);
                G[2] = static_cast<std::int32_t>(index) < static_cast<std::int32_t>(G[2]) ? 1u : 0u;
            } while (G[2] != 0u);
        }
    }
    if (!hit) {
        F[0] = -1.0f;
    }
    F[20] = float_at(rt, frame.at(0x10u));
}
void func_08927F9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); G[19] = 0u; G[18] = G[4]; G[17] = G[5]; G[16] = 0u; call_here(rt, ctx, 0x089273D8u); G[4] = G[2]; G[3] = word(rt, G[2]); G[2] = word(rt, G[3] + 0x2Cu); G[5] = 2u; call_here(rt, ctx, G[2]); if (G[2] != 0u) { while (true) { G[4] = G[17]; call_here(rt, ctx, 0x088D9F80u); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[5] = G[16]; G[4] = G[17]; if (G[2] == 0u) break; call_here(rt, ctx, 0x088DD0E4u); G[5] = G[16]; G[4] = G[17]; G[16] += 1u; if (G[2] != 0u) { call_here(rt, ctx, 0x088E1B90u); G[3] = 1u; if (G[2] != 0u) G[19] = G[3]; } } G[4] = G[17] + 4u; call_here(rt, ctx, 0x088D6358u); G[3] = 7u; bool flip = false; if (G[2] == G[3]) { G[4] = G[18]; call_here(rt, ctx, 0x089273B4u); flip = G[2] != 0u; } if (!flip) flip = G[19] != 0u; if (flip) { G[2] = load8(G[18] + 0x1FCEu); G[2] ^= 1u; store8(G[18] + 0x1FCEu, G[2]); } } G[4] = G[18]; call_here(rt, ctx, 0x089273D8u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0xCu); G[5] = 0x80u; call_here(rt, ctx, G[2]); if (G[2] != 0u) { G[2] = word(rt, G[18] + 0x1FC0u); G[2] += 1u; G[3] = static_cast<std::int32_t>(G[2]) < 3 ? 1u : 0u; put(rt, G[18] + 0x1FC0u, G[2]); if (G[3] == 0u) put(rt, G[18] + 0x1FC0u, 0u); } G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }
// 0x08930338: converts whatever the four words in (a0, a1, a2) describe. 0x089363FC makes a source list; with the list
// a triple of a0/a1 and 0x0893656C / 0x08936578 build two temporaries, the second of which is combined with the first's
// result; when the first list is null and 0x08938CB4 accepts the global at 0x08CF297C, the frame (filled by that call) is
// copied into a2: +0x38/+0x3C to +0x40/+0x44, the words 0..0x2C, the byte at +0x40 into +0x30 and +0x30/+0x34 into
// +0x38/+0x3C. Returns 1 when it converted, 0 otherwise.
void func_08930338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x50u}, {17, 0x54u}, {18, 0x58u}, {19, 0x5Cu}});
    put(rt, frame.at(0x60u), G[31]);
    const u32 first_arg = G[4];
    const u32 second_arg = G[5];
    const u32 out = G[6];
    ctx.gpr[16] = first_arg;
    ctx.gpr[17] = second_arg;
    ctx.gpr[19] = out;
    call_here(rt, ctx, 0x089363FCu);
    const u32 source = G[2];
    G[4] = source;
    G[6] = first_arg;
    G[7] = second_arg;
    call_here(rt, ctx, 0x0893656Cu);
    const u32 key = G[2];
    ctx.gpr[18] = key;
    call_here(rt, ctx, 0x089363FCu);
    G[4] = G[2];
    G[6] = first_arg;
    G[7] = second_arg;
    call_here(rt, ctx, 0x08936578u);
    G[5] = G[2];
    G[6] = frame.at(0u);
    G[24] = 0u;
    if (key == 0u) {
        G[4] = word(rt, 0x08CF297Cu);
        call_here(rt, ctx, 0x08938CB4u);
        if (G[2] != 0u) {
            G[24] = 1u;
            const u32 words[10] = {word(rt, frame.at(8u)),  word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u)),
                                   word(rt, frame.at(0x14u)), word(rt, frame.at(0x18u)), word(rt, frame.at(0x1Cu)),
                                   word(rt, frame.at(0x20u)), word(rt, frame.at(0x24u)), word(rt, frame.at(0x28u)),
                                   word(rt, frame.at(0x2Cu))};
            const u32 flag = load8(frame.at(0x40u));
            const u32 at30 = word(rt, frame.at(0x30u));
            const u32 at34 = word(rt, frame.at(0x34u));
            const u32 at38 = word(rt, frame.at(0x38u));
            const u32 at3c = word(rt, frame.at(0x3Cu));
            const u32 at00 = word(rt, frame.at(0u));
            const u32 at04 = word(rt, frame.at(4u));
            put(rt, out + 0x40u, at38);
            put(rt, out, at00);
            put(rt, out + 4u, at04);
            put(rt, out + 0x44u, at3c);
            for (unsigned i = 0u; i < 10u; ++i) put(rt, out + 8u + 4u * i, words[i]);
            store8(out + 0x30u, flag);
            put(rt, out + 0x38u, at30);
            put(rt, out + 0x3Cu, at34);
        }
    }
    G[2] = G[24];
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_280
} // namespace gt::game

#define HOT280(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_280::name, gt::ReturnKind::kind)
// HOT280(0x08AEB3BCu, func_08AEB3BC, Word);  // no comparable synthetic case yet
HOT280(0x08B11148u, func_08B11148, Word);
// HOT280(0x08BF6E48u, func_08BF6E48, Word);  // no comparable synthetic case yet
HOT280(0x08B6B238u, func_08B6B238, Float);
HOT280(0x08C4C6A4u, func_08C4C6A4, Word);
// HOT280(0x08808690u, func_08808690, Word);  // no comparable synthetic case yet
// HOT280(0x08828374u, func_08828374, Word);  // no comparable synthetic case yet
HOT280(0x088423B8u, func_088423B8, Word);
HOT280(0x0887A830u, func_0887A830, Word);
HOT280(0x08885790u, func_08885790, Word);
// HOT280(0x088BF82Cu, func_088BF82C, Word);  // no comparable synthetic case yet
HOT280(0x088E0A58u, func_088E0A58, Word);
// HOT280(0x088EB410u, func_088EB410, Word);  // no comparable synthetic case yet
HOT280(0x088F8EE8u, func_088F8EE8, Word);
HOT280(0x08909348u, func_08909348, Float);
// HOT280(0x08927F9Cu, func_08927F9C, Word);  // no comparable synthetic case yet
HOT280(0x08930338u, func_08930338, Word);
