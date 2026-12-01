// Hot batch 206: forty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_206 {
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

void func_08937BFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x90u); G[16] = frame.at(0x40u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08938DC8u); G[6] = frame.at(0u); G[7] = frame.at(0x70u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[3] = word(rt, G[16]); G[2] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 4u); put(rt, G[6], G[3]); G[4] = G[17]; put(rt, G[6] + 8u, G[2]); put(rt, G[6] + 4u, G[5]); G[16] = word(rt, frame.at(0x10u)); G[2] = word(rt, frame.at(0x20u)); put(rt, G[17] + 8u, G[16]); put(rt, G[17] + 4u, G[2]); call_here(rt, ctx, 0x08937B0Cu); G[3] = 0xFFFFFFFFu; if (G[2] != 0u) G[3] = G[16]; G[2] = G[3]; } G[16] = s0; G[17] = s1; }
void func_08A1C94C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CD0B38u; put(rt, G[16], G[2]); G[4] = 1u; call_here(rt, ctx, 0x08B62344u); put(rt, G[16] + 0x14u, G[2]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D77118u), 8); G[17] = 0x08D77118u; G[18] = 0x08D77120u; G[4] = G[17]; G[16] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D77120u; G[4] = G[17]; if (G[2] != 0u) { G[18] = 0x08D77120u; G[2] = 0x08CD0D88u; put(rt, 0x08D77120u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[16] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A5E294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = word(rt, G[7]); G[16] = word(rt, G[4] + 0x18u); G[17] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB0080u; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[18]; call_here(rt, ctx, G[2]); { const std::uint64_t p = static_cast<std::uint64_t>(G[16]) * G[2]; ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[4] = frame.at(0u); G[7] = ctx.hi; G[6] = ctx.lo; ctx.lo = G[7]; { std::uint64_t acc = (static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo; acc += static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[16])) * static_cast<std::int32_t>(G[3])); acc += static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int32_t>(G[17])); ctx.lo = static_cast<std::uint32_t>(acc); ctx.hi = static_cast<std::uint32_t>(acc >> 32); } G[7] = ctx.lo; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A8B224(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71328u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A8B098u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B7780C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[3] = 1u; G[17] = G[6]; G[16] = G[5]; if (G[4] == G[3]) call_here(rt, ctx, 0x08B77918u); else { G[3] = static_cast<std::int32_t>(G[4]) < 2 ? 1u : 0u; G[5] = 2u; if (G[3] != 0u) { if (G[4] != 0u) G[2] = G[4]; else call_here(rt, ctx, 0x08C7A910u); } else if (G[4] == G[5]) call_here(rt, ctx, 0x08C7A920u); else G[2] = G[4]; } G[3] = 0xFFFFFFF7u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = G[2]; G[5] = G[16]; G[6] = G[17]; call_here(rt, ctx, 0x08C7A830u); G[3] = G[2]; } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
void func_08B854DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4]); G[5] = word(rt, G[16] + 4u); G[4] += G[6]; G[6] = G[2]; call_here(rt, ctx, 0x08B8543Cu); G[7] = word(rt, G[16]); G[18] = G[2]; G[17] = G[2] + 0xCu; if (G[7] != 0u) { G[2] = 1u; G[6] = G[7]; G[4] = G[17]; G[5] = G[16] + 0xCu; if (G[7] != G[2]) call_here(rt, ctx, 0x08B79A88u); else { G[2] = load8(G[16] + 0xCu); store8(G[18] + 0xCu, G[2]); } G[7] = word(rt, G[16]); } G[4] = 0x08CB0000u; G[5] = load8(0x08CB7430u); G[3] = G[7] + G[17]; put(rt, G[18], G[7]); G[2] = G[17]; put(rt, G[18] + 8u, 0u); store8(G[3], G[5]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BBD2DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08D75298u; G[19] = G[2] + 0xCu; G[18] = sext(G[5] & 0xFFu, 8); G[5] = 0u; G[16] = G[4]; if (G[4] != 0u) { call_here(rt, ctx, 0x08B93B20u); G[19] = G[2] + 0xCu; G[17] = G[2]; G[3] = sext(G[18] & 0xFFu, 8); G[2] = 1u; G[6] = G[16]; G[5] = G[3]; G[4] = G[19]; if (G[16] != G[2]) call_here(rt, ctx, 0x08B36018u); else store8(G[17] + 0xCu, G[3]); G[3] = 0x08CC0000u; G[4] = load8(0x08CBF760u); G[2] = G[16] + G[19]; put(rt, G[17], G[16]); put(rt, G[17] + 8u, 0u); store8(G[2], G[4]); } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C3216C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = G[5]; G[5] = frame.at(8u); G[16] = G[6]; G[18] = frame.at(4u); call_here(rt, ctx, 0x08C317CCu); G[17] = word(rt, G[16]); G[4] = frame.at(0u); if (G[17] == 0u) { G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[4] = G[18]; call_here(rt, ctx, 0x08C3141Cu); G[4] = G[16]; if (G[16] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C3141Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, G[16]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A8B2C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B712B0u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A8B098u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A8B36C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71394u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A8B098u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A8B5D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B6683Cu); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A8B098u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C322AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = G[5]; G[5] = frame.at(8u); G[16] = G[6]; G[18] = frame.at(4u); call_here(rt, ctx, 0x08C318D0u); G[17] = word(rt, G[16]); G[4] = frame.at(0u); if (G[17] == 0u) { G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[4] = G[18]; call_here(rt, ctx, 0x08C3144Cu); G[4] = G[16]; if (G[16] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C3144Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, G[16]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C3253C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = G[5]; G[5] = frame.at(8u); G[16] = G[6]; G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31954u); G[17] = word(rt, G[16]); G[4] = frame.at(0u); if (G[17] == 0u) { G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[4] = G[18]; call_here(rt, ctx, 0x08C3150Cu); G[4] = G[16]; if (G[16] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C3150Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, G[16]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08937EBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x90u); G[16] = frame.at(0x40u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08938DC8u); G[6] = frame.at(0u); G[7] = frame.at(0x70u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[3] = word(rt, G[16]); G[2] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 4u); put(rt, G[6], G[3]); G[4] = G[17]; put(rt, G[6] + 8u, G[2]); put(rt, G[6] + 4u, G[5]); G[16] = word(rt, frame.at(0x10u)); G[2] = word(rt, frame.at(0x20u)); put(rt, G[17] + 8u, G[16]); put(rt, G[17] + 4u, G[2]); call_here(rt, ctx, 0x08937DCCu); G[3] = 0xFFFFFFFFu; if (G[2] != 0u) G[3] = G[16]; G[2] = G[3]; } G[16] = s0; G[17] = s1; }
void func_08A37B88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CD17F0u; put(rt, G[16], G[2]); G[4] = 1u; call_here(rt, ctx, 0x08B62344u); put(rt, G[16] + 0x14u, G[2]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D77160u), 8); G[17] = 0x08D77160u; G[18] = 0x08D77168u; G[4] = G[17]; G[16] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D77168u; G[4] = G[17]; if (G[2] != 0u) { G[18] = 0x08D77168u; G[2] = 0x08CD1E30u; put(rt, 0x08D77168u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[16] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A8350C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = word(rt, G[7]); G[16] = word(rt, G[4] + 0x18u); G[17] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[18]; call_here(rt, ctx, G[2]); { const std::uint64_t p = static_cast<std::uint64_t>(G[16]) * G[2]; ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[4] = frame.at(0u); G[7] = ctx.hi; G[6] = ctx.lo; ctx.lo = G[7]; { std::uint64_t acc = (static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo; acc += static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[16])) * static_cast<std::int32_t>(G[3])); acc += static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int32_t>(G[17])); ctx.lo = static_cast<std::uint32_t>(acc); ctx.hi = static_cast<std::uint32_t>(acc >> 32); } G[7] = ctx.lo; call_here(rt, ctx, 0x08A83160u); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B778B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[3] = 1u; G[17] = G[6]; G[16] = G[5]; if (G[4] == G[3]) call_here(rt, ctx, 0x08B77918u); else { G[3] = static_cast<std::int32_t>(G[4]) < 2 ? 1u : 0u; G[5] = 2u; if (G[3] != 0u) { if (G[4] != 0u) G[2] = G[4]; else call_here(rt, ctx, 0x08C7A910u); } else if (G[4] == G[5]) call_here(rt, ctx, 0x08C7A920u); else G[2] = G[4]; } G[3] = 0xFFFFFFF7u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = G[2]; G[5] = G[16]; G[6] = G[17]; call_here(rt, ctx, 0x08C7A818u); G[3] = G[2]; } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
void func_08B94288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4]); G[5] = word(rt, G[16] + 4u); G[4] += G[6]; G[6] = G[2]; call_here(rt, ctx, 0x08B93B20u); G[7] = word(rt, G[16]); G[18] = G[2]; G[17] = G[2] + 0xCu; if (G[7] != 0u) { G[2] = 1u; G[6] = G[7]; G[4] = G[17]; G[5] = G[16] + 0xCu; if (G[7] != G[2]) call_here(rt, ctx, 0x08B79A88u); else { G[2] = load8(G[16] + 0xCu); store8(G[18] + 0xCu, G[2]); } G[7] = word(rt, G[16]); } G[4] = 0x08CC0000u; G[5] = load8(0x08CBF760u); G[3] = G[7] + G[17]; put(rt, G[18], G[7]); G[2] = G[17]; put(rt, G[18] + 8u, 0u); store8(G[3], G[5]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C19348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08D74FD0u; G[19] = G[2] + 0xCu; G[18] = sext(G[5] & 0xFFu, 8); G[5] = 0u; G[16] = G[4]; if (G[4] != 0u) { call_here(rt, ctx, 0x08B8543Cu); G[19] = G[2] + 0xCu; G[17] = G[2]; G[3] = sext(G[18] & 0xFFu, 8); G[2] = 1u; G[6] = G[16]; G[5] = G[3]; G[4] = G[19]; if (G[16] != G[2]) call_here(rt, ctx, 0x08B36018u); else store8(G[17] + 0xCu, G[3]); G[3] = 0x08CB0000u; G[4] = load8(0x08CB7430u); G[2] = G[16] + G[19]; put(rt, G[17], G[16]); put(rt, G[17] + 8u, 0u); store8(G[2], G[4]); } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0880461C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08804578u); }
void func_0881BDD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[17] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C98F48u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[4] = frame.at(0u); G[18] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[17]); G[4] = 0x08C98EFCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x0881B660u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0882B31C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[17] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C9A2F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = frame.at(0u); G[18] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[17]); G[4] = 0x08C9A2B4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[18]; G[7] = G[3]; call_here(rt, ctx, 0x0885E83Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08833954(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; G[5] = frame.at(8u); call_here(rt, ctx, 0x0885EE7Cu); G[5] = G[2]; G[4] = frame.at(0u); G[7] = 0u; if (G[2] != 0u) { G[6] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A44D9Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0885D720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[18] = G[4]; put(rt, G[4] + 0x4Cu, 0u); G[4] = G[4] + 0x50u; call_here(rt, ctx, 0x088A79ACu); G[16] = G[18] + 0x58u; G[17] = 2u; do { G[4] = G[16]; G[17] -= 1u; call_here(rt, ctx, 0x08897B8Cu); G[16] += 0x30u; } while (G[17] != 0u); G[16] = G[18] + 0xB8u; G[17] = 2u; do { G[4] = G[16]; G[17] -= 1u; call_here(rt, ctx, 0x08897B8Cu); G[16] += 0x30u; } while (G[17] != 0u); G[4] = G[18] + 0x120u; G[5] = 0u; call_here(rt, ctx, 0x088A79ACu); G[16] = G[18] + 0x128u; G[17] = 2u; do { G[4] = G[16]; G[17] -= 1u; call_here(rt, ctx, 0x08897B8Cu); G[16] += 0x30u; } while (G[17] != 0u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x0885D5E0u); }
void func_0886B9AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[5] = 0x08C9F6BCu; G[17] = G[4]; if (G[6] == 0u) { G[2] = 0x08CA0000u; G[6] = 0x08C9F6B4u; } call_here(rt, ctx, 0x0886B9A4u); G[4] = G[2]; G[5] = 2u; bool ok = false; if (G[2] != 0u) { call_here(rt, ctx, 0x0886A9A0u); G[16] = G[2]; G[3] = G[18] << 2; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[17] + 4u); G[2] = G[3] + G[2]; put(rt, G[2] + 0x48u, G[16]); call_here(rt, ctx, 0x088723E8u); G[7] = G[2]; G[4] = G[17]; G[5] = G[18]; G[6] = G[16] + 0xCu; call_here(rt, ctx, 0x0886AFC8u); ok = true; } } G[2] = ok ? 1u : 0u; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0887F458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC1130u; G[5] = 5u; G[17] = G[4] + 0x74u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CC116Cu; put(rt, G[4] + 0x70u, G[2]); call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 2u; call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 4u; call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 3u; call_here(rt, ctx, 0x0886AA0Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x74u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x74u, 0u); } G[2] = 0x08CC1180u; put(rt, G[16] + 0x70u, G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0886A858u); }
void func_08880874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = word(rt, G[4] + 0x34u); put(rt, G[4] + 0x30u, 0u); put(rt, G[4] + 0x34u, 0u); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } G[2] = word(rt, G[17] + 0x38u); G[2] &= ~1u; put(rt, G[17] + 0x38u, G[2]); } G[16] = s0; G[17] = s1; }
void func_08891854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[17] = G[5]; G[16] = G[6]; G[2] = word(rt, G[4] + 0x40u); G[4] = G[5]; G[2] = G[2] < G[6] ? 1u : 0u; G[5] = G[6]; bool ok = false; if (G[2] == 0u) { call_here(rt, ctx, 0x08891124u); G[5] = G[17]; G[6] = G[16]; if (G[2] != 0u) { G[4] = word(rt, G[18] + 0x34u); call_here(rt, ctx, 0x08B79A88u); G[4] = word(rt, G[18] + 0x4Cu); call_here(rt, ctx, 0x08890068u); G[4] = word(rt, G[18] + 0x4Cu); G[5] = 0u; call_here(rt, ctx, 0x0889095Cu); G[3] = word(rt, G[2] + 0xCu); G[5] = 1u; G[2] = 1u; G[3] = __builtin_bswap32(G[3]); G[4] = word(rt, G[3] + 0x7Cu); store8(G[18] + 0x6Au, G[2]); put(rt, G[18] + 0x58u, G[4]); ok = true; } } if (!ok) G[5] = 0u; G[2] = G[5]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088B4894(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[6] = 0xC8u; G[5] = 0u; G[17] = G[4]; G[16] = G[4] + 4u; G[4] = G[4] + 0xF0u; call_here(rt, ctx, 0x08B36018u); G[4] = G[16]; call_here(rt, ctx, 0x088C37C0u); G[4] = word(rt, G[17] + 0x38u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); G[5] = G[16]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 8u); G[1] = 0x415E38E4u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = float_at(rt, G[3] + 0x6C4u); const bool ge = ctx.fpr[0] <= ctx.fpr[1]; G[2] = 0x20000u; if (ge) { G[3] = word(rt, G[16] + 0x24u); G[2] = 0x2BF20u; put(rt, G[3] + 8u, G[2]); } G[4] = word(rt, G[17] + 4u); call_here(rt, ctx, 0x088B19F4u); if (G[2] == 0u) { G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[17] + 0x120u, ctx.fpr[0]); } } G[16] = s0; G[17] = s1; }
void func_088B6908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[5]; G[20] = G[6]; G[19] = G[7]; G[3] = word(rt, G[4] + 0x188u); G[18] = G[4]; bool hit = false; if (G[3] != 0u) { G[17] = 0u; G[16] = G[4] + 0xA4u; G[6] = G[16]; do { G[4] = G[21]; G[5] = G[20]; const bool skip = G[17] == G[19]; G[16] += 0x48u; if (!skip) { call_here(rt, ctx, 0x088B67DCu); if (G[2] != 0u) { G[2] = 1u; hit = true; break; } G[3] = word(rt, G[18] + 0x188u); } G[17] += 1u; G[2] = G[17] < G[3] ? 1u : 0u; G[6] = G[16]; } while (G[2] != 0u); } if (!hit) G[2] = 0u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_088DD8E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x088D9F80u); G[9] = G[2]; G[8] = 0u; G[13] = 0u; G[7] = 0u; G[10] = 0u; G[5] = 0u; G[6] = 0u; G[12] = 1u; G[11] = 3u; for (;;) { G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[9]) ? 1u : 0u; const bool more = G[2] != 0u; G[5] += 1u; if (!more) break; G[2] = word(rt, G[16] + 0xC0u); G[3] = G[2] + G[6]; G[4] = word(rt, G[3] + 4u); G[6] += 0x2F8u; if (G[4] == G[12]) { G[2] = word(rt, G[3] + 0x1Cu); G[13] += 1u; G[2] = G[2] < 1u ? 1u : 0u; G[10] += G[2]; } if (G[4] != G[11]) { G[2] = word(rt, G[3] + 0x1Cu); G[8] += 1u; G[2] = G[2] < 1u ? 1u : 0u; G[7] += G[2]; } } put(rt, G[16] + 0x5ACu, G[10]); put(rt, G[16] + 0x5A0u, G[8]); put(rt, G[16] + 0x5A4u, G[13]); put(rt, G[16] + 0x5A8u, G[7]); } G[16] = s0; }
void func_088DEC58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[18] = G[4] + 4u; G[17] = 0u; G[3] = word(rt, G[4] + 0x130u); G[2] = load16(G[3] + 4u); G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; G[16] = G[4]; if (G[2] == 0u) G[2] = 1u; else { for (;;) { G[4] = G[18]; call_here(rt, ctx, 0x088D4C9Cu); G[17] += 1u; G[4] = 0x1388u; if (G[2] != 0u) { G[2] = load8(G[16] + 0x5BCu); if (G[2] == 0u) { G[2] = 0u; break; } } call_here(rt, ctx, 0x08B2E2B8u); G[3] = word(rt, G[16] + 0x130u); G[2] = load16(G[3] + 4u); G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; if (G[2] == 0u) { G[2] = 1u; break; } G[2] = 0x4651u; if (G[17] == G[2]) { G[2] = 0u; break; } } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088EB7C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x088EB530u); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x94u); call_here(rt, ctx, G[2]); G[5] = word(rt, G[16] + 0x538u); put(rt, G[16] + 0x548u, G[2]); G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 0x90u); G[4] = G[5]; call_here(rt, ctx, G[2]); G[5] = word(rt, G[16] + 0x538u); put(rt, G[16] + 0x54Cu, G[2]); G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 0x98u); G[4] = G[5]; call_here(rt, ctx, G[2]); G[5] = word(rt, G[16] + 0x538u); put(rt, G[16] + 0x550u, G[2]); G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 0xBCu); G[4] = G[5]; call_here(rt, ctx, G[2]); G[4] = G[16]; G[3] = 6u; if (G[2] == 0u) { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x10u); call_here(rt, ctx, G[3]); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; }
void func_088EC328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[5]; G[19] = G[6] + 0xECu; G[17] = G[6]; G[16] = G[4] << 2; G[2] = word(rt, G[6] + 0x538u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x74u); G[16] += G[17]; call_here(rt, ctx, G[2]); G[18] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[19]; put(rt, G[16] + 0x598u, G[20]); put(rt, G[16] + 0x5A8u, G[18]); call_here(rt, ctx, 0x08B3457Cu); call_here(rt, ctx, 0x08B0979Cu); G[5] = word(rt, G[16] + 0x5A8u); G[6] = word(rt, G[5] + 0x38u); G[4] = G[2]; G[5] += 0xBu; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08B0A338u); }
void func_088ED4BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0xFFFFFFFFu; G[16] = G[4]; G[17] = word(rt, G[4] + 0x548u); G[5] = 0u; if (G[17] != G[2]) { G[3] = word(rt, G[4]); G[2] = 1u; put(rt, frame.at(4u), G[2]); put(rt, frame.at(0u), 0u); G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); G[5] = G[3]; G[4] = G[2]; G[3] = G[16] + 0x4C0u; G[2] = word(rt, G[16] + 0x4C8u); if (G[2] == 0u) { put(rt, G[3] + 0x18u, G[4]); G[2] = 3u; put(rt, G[3] + 0x1Cu, G[5]); put(rt, G[3] + 4u, 0u); put(rt, G[16] + 0x4C8u, G[2]); } G[4] = word(rt, G[16] + 0x538u); G[6] = G[17]; G[5] = 2u; G[3] = word(rt, G[4]); G[7] = 6u; G[8] = frame.at(0u); G[2] = word(rt, G[3] + 0xF4u); G[9] = 8u; call_here(rt, ctx, G[2]); } } G[16] = s0; G[17] = s1; }
void func_08901498(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[16] = G[4]; static constexpr std::uint32_t offs[4] = {0x14u, 0x1Cu, 0x24u, 0xCu}; for (std::uint32_t off : offs) { G[2] = word(rt, G[16] + off); const bool nz = G[2] != 0u; G[2] = G[18] + G[2]; if (nz) put(rt, G[16] + off, G[2]); } G[2] = word(rt, G[16] + 0x10u); if (static_cast<std::int32_t>(G[2]) > 0) { G[17] = 0u; do { G[4] = word(rt, G[16] + 0x14u); G[5] = G[18]; G[17] += 1u; call_here(rt, ctx, 0x088FB578u); G[2] = word(rt, G[16] + 0x10u); G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; } while (G[2] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0891AB20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = G[4] + 0x10u; G[16] = G[4]; G[17] = word(rt, G[4] + 0x1F8u); G[4] = G[17]; call_here(rt, ctx, 0x0891A698u); G[1] = 0x3E4CCCCDu; ctx.fpr[12] = std::bit_cast<float>(G[1]); ctx.fpr[12] = ctx.fpr[0] + ctx.fpr[12]; ctx.fpr[13] = 0.0f; G[4] = G[17]; call_here(rt, ctx, 0x0891A6A0u); G[2] = word(rt, G[16] + 0x1F8u); G[5] = G[18]; put(rt, G[2] + 8u, G[19]); G[4] = word(rt, G[16] + 0x1F8u); call_here(rt, ctx, 0x0892632Cu); G[4] = G[16] + 0x1E4u; G[5] = G[18]; G[6] = frame.at(0u); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0xCu), ctx.fpr[0]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); call_here(rt, ctx, 0x08B4A774u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08929FD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; if (G[4] == 0u) { G[2] = 0x08CA0000u; G[19] = 0x08CA1AB4u; } G[2] = 0x08D70000u; G[16] = word(rt, 0x08D76A14u); G[17] = 0u; G[3] = 0u; if (G[16] != 0u) { G[18] = 0u; G[4] = word(rt, G[16] + 4u); bool found = false; for (;;) { G[5] = G[19]; G[17] += 1u; call_here(rt, ctx, 0x08929D98u); G[3] = G[2]; G[2] = G[17] ^ 1u; if (G[2] == 0u) G[18] = G[16]; if (G[3] != 0u) { found = true; break; } G[16] = word(rt, G[16]); if (G[16] == 0u) break; G[4] = word(rt, G[16] + 4u); } if (!found) { G[2] = 1u; if (G[17] != G[2]) G[3] = 0u; else { G[2] = word(rt, G[18] + 4u); G[3] = word(rt, G[2] + 4u); } } } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0894DCF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[7]; G[17] = G[4]; G[2] = word(rt, G[4] + 8u); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[16] = G[5]; bool ok = false; if (G[2] != 0u) { call_here(rt, ctx, 0x0894CF40u); G[3] = word(rt, G[2] + 4u); G[4] = G[17]; G[5] = G[16]; if (G[3] != 0u) { call_here(rt, ctx, 0x0894CFF8u); G[16] = word(rt, G[2] + 0xCu); G[5] = G[18]; G[6] = G[19]; G[7] = 0u; G[4] = G[16]; call_here(rt, ctx, 0x08941D74u); G[4] = G[16]; G[5] = G[19]; G[6] = 0u; call_here(rt, ctx, 0x08942548u); ok = true; } } G[2] = ok ? 1u : 0u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0897F134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = 0x08CF0000u; G[17] = G[4]; G[4] = 0x08CF4100u; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = frame.at(4u); G[5] = word(rt, G[16] + 0x1E4u); G[5] += 8u; call_here(rt, ctx, 0x08B88F44u); G[5] = word(rt, frame.at(4u)); G[4] = G[17]; G[6] = frame.at(1u); call_here(rt, ctx, 0x08B85EB8u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = 0x08CF4100u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089BFCA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = frame.at(4u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x089BEE4Cu); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x089BEE4Cu); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CA5EB4u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA5EB4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089BF170u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x089BFC50u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089E0F48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[16] = ctx.gpr[4];
    ctx.gpr[4] = frame.at(0u);
    const u32 out_x = ctx.gpr[5];
    ctx.gpr[17] = out_x;
    ctx.gpr[5] = ctx.gpr[16];
    const u32 out_y = ctx.gpr[6];
    ctx.gpr[18] = out_y;
    call_here(rt, ctx, 0x089E0570u);
    const u32 reference = word(rt, frame.at(0u));
    ctx.gpr[4] = ctx.gpr[16];
    ctx.gpr[7] = out_x;
    ctx.gpr[8] = out_y;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0u;
    if (reference == 0u) {
        call_here(rt, ctx, 0x0896A35Cu);
    } else {
        if (out_x != 0u) put_float(rt, out_x, static_cast<float>(static_cast<s32>(sext(load16(reference + 0x12u), 16u))));
        if (out_y != 0u) put_float(rt, out_y, static_cast<float>(static_cast<s32>(sext(load16(reference + 0x14u), 16u))));
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
}
// 0x08A06ED8 (a0 = object): sets bit 2 of +0x1A0, asks 0x089FA8A0 for a count and, while the item that
// 0x089F9B34 returns has its +0xC below 1.0f, clears bit 2 again; f20 is kept in the frame at 0x20.
void func_08A06ED8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 s3 = ctx.gpr[19];
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 list = self + 0x10Cu;
    ctx.gpr[19] = list;
    ctx.gpr[17] = self;
    put_float(rt, frame.at(0x20u), ctx.fpr[20]);
    const u32 flags = word(rt, self + 0x1A0u) | 4u;
    ctx.gpr[4] = list;
    put(rt, self + 0x1A0u, flags);
    call_here(rt, ctx, 0x089FA8A0u);
    const u32 count = ctx.gpr[2];
    ctx.gpr[18] = count;
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        ctx.gpr[16] = index;
        ctx.fpr[20] = 1.0f;
        ctx.gpr[5] = index;
        for (;;) {
            ctx.gpr[4] = list;
            call_here(rt, ctx, 0x089F9B34u);
            const float level = float_at(rt, ctx.gpr[2] + 0xCu);
            index += 1u;
            ctx.gpr[16] = index;
            if (level < ctx.fpr[20]) {
                const u32 cleared = word(rt, self + 0x1A0u) & ~4u;
                ctx.gpr[2] = cleared;
                put(rt, self + 0x1A0u, cleared);
                break;
            }
            ctx.gpr[5] = index;
            if (count == index) break;
        }
    }
    ctx.fpr[20] = float_at(rt, frame.at(0x20u));
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    ctx.gpr[19] = s3;
}
// 0x08A22210 (a0 = out, a2 = count, a3 = object): 0x08A22050 puts a reference at sp+0; when a2 > 0 the object's
// virtual +0x54 result is passed through 0x08AB87B4 on the reference's +0x14.
void func_08A22210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x08A22050u); G[4] = 0x08CAAA84u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[19] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[17]) > 0) { G[16] = word(rt, G[18]); G[4] = 0x08CAAA48u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[19]; call_here(rt, ctx, 0x08AB87B4u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A38A70 (a0 = this): a constructor: 0x08A76ACC initialises the object, then the vtable 0x08CCB088 is set,
// the fields are cleared (1.0f at +0x18, -1.0f at +0x40) and the 32 words from +0x50; v0 is the end pointer.
void func_08A38A70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_here(rt, ctx, 0x08A76ACCu);
    put_float(rt, self + 0x18u, 1.0f);
    put(rt, self, 0x08CCB088u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);
    put(rt, self + 0x48u, 0u);
    put(rt, self + 0x4Cu, 0u);
    put_float(rt, self + 0x40u, -1.0f);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0xD0u, 0u);
    put(rt, self + 0xD4u, 0u);
    u32 field = self;
    for (u32 cleared = 0u; cleared < 0x20u; ++cleared) {
        put(rt, field + 0x50u, 0u);
        field += 4u;
    }
    ctx.gpr[2] = field;
    ctx.gpr[16] = s0;
}
// 0x08A69E50 (a0 = owner, a1 = temporary, a3 = object): the object's virtual +0x5C goes into a temporary at
// sp+4 and 0x08A97A6C gets the comparison with the owner's +0x14 (`!(value < limit)`), then sp+4 is released.
void func_08A69E50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[4]; G[4] = 0x08CB044Cu; G[19] = G[5]; G[18] = frame.at(4u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[5] = word(rt, G[17] + 0x14u); G[2] = word(rt, frame.at(0u)); G[4] = G[18]; G[5] = G[2] < G[5] ? 1u : 0u; G[5] ^= 1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A69F94: the same as 0x08A69E50 with the comparison reversed (`!(limit < value)`).
void func_08A69F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[4]; G[4] = 0x08CB044Cu; G[19] = G[5]; G[18] = frame.at(4u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[5] = word(rt, G[17] + 0x14u); G[2] = word(rt, frame.at(0u)); G[4] = G[18]; G[5] = G[5] < G[2] ? 1u : 0u; G[5] ^= 1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A6A0D8: the same shape again, with `(limit ^ value) != 0` as the value passed to 0x08A97A6C.
void func_08A6A0D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[4]; G[4] = 0x08CB044Cu; G[19] = G[5]; G[18] = frame.at(4u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[5] = word(rt, G[17] + 0x14u); G[2] = word(rt, frame.at(0u)); G[4] = G[18]; G[5] ^= G[2]; G[5] = G[5] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A8B858 (a0 = pair, a1 = temporary, a3 = object): the object's virtual +0x58 result and a0's +0x18/+0x1C
// go to 0x08B71B30, and 0x08A97A6C gets that result's sign (`!(result < 0)`), then the temporary is released.
void func_08A8B858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71B30u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[2] ^ 1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A9AA30 (a0 = out, a2 = selector, a3 = value): only for selector 1: 0x08A98674 fills sp+0, then the +0x14
// container gets the value appended after the bounds check (0x08B8A03C at the end) and sp+0 is released.
void func_08A9AA30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = frame.at(0u);
    const u32 value = ctx.gpr[7];
    ctx.gpr[17] = value;
    if (ctx.gpr[6] == 1u) {
        call_here(rt, ctx, 0x08A98674u);
        const u32 owner = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CB23CCu;
        const u32 begin = owner + 0x14u;
        ctx.gpr[16] = begin;
        if (owner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 current = word(rt, begin + 4u);
        const u32 end = word(rt, begin + 8u);
        if (current == end) {
            ctx.gpr[4] = begin;
            ctx.gpr[5] = current;
            ctx.gpr[6] = value;
            call_here(rt, ctx, 0x08B8A03Cu);
        } else {
            u32 slot = current;
            ctx.gpr[4] = current;
            ctx.gpr[5] = value;
            if (current != 0u) {
                call_here(rt, ctx, 0x08A76ABCu);
                slot = word(rt, begin + 4u);
            }
            put(rt, begin + 4u, slot + 4u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
}
// 0x08AB70EC (a0 = this, a1 = pair): marks word(a1)+0x10, then word(a0+0x14)+4 gets the pair appended
// (0x08AB6F6C) or, when it is already at the end, the work is tail-called to 0x08C3BBB8.
void func_08AB70EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4] + 0x14u; G[18] = word(rt, G[5]); G[4] = 0x08CB4274u; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = 1u; store8(G[18] + 0x10u, G[2]); G[4] = G[16]; G[6] = G[17]; G[3] = word(rt, G[16] + 4u); G[2] = word(rt, G[16] + 8u); G[5] = G[3]; if (G[3] == G[2]) tail = true; else { G[4] = G[3]; G[5] = G[17]; if (G[3] != 0u) { call_here(rt, ctx, 0x08AB6F6Cu); G[3] = word(rt, G[16] + 4u); } G[3] += 4u; put(rt, G[16] + 4u, G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, 0x08C3BBB8u); }
// 0x08AC36E0 (a0 = this, a1 = name): when +0 stays non-negative 0x08AC2CDC is called; a non-empty name is looked
// up (0x08B0EB48, 0x08C7A850) and stored at +0 with +4 = -1 and +8 = 0. v0 is 0/1; a failed lookup clears +0xC.
void func_08AC36E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[2] = word(rt, G[4]); G[16] = G[5]; if (static_cast<std::int32_t>(G[2]) >= 0) call_here(rt, ctx, 0x08AC2CDCu); G[17] = G[18] + 0xCu; G[3] = 0u; if (G[16] != 0u) { G[2] = sext(load8(G[16]), 8); G[4] = G[16]; G[5] = G[17]; G[6] = 0x180u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B0EB48u); G[4] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x08C7A850u); G[3] = 0xFFFFFFFFu; put(rt, G[18] + 4u, G[3]); G[3] = 1u; put(rt, G[18], G[2]); put(rt, G[18] + 8u, 0u); if (static_cast<std::int32_t>(G[2]) < 0) { G[3] = 0u; store8(G[18] + 0xCu, 0u); } } } } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AC6F3C (a0 = object, f12 = rate): moves the level at +0x558 by +0x55C (up) or +0x560 (down), clamping it
// to [0, 1] (clearing +0x566 at the bottom), and returns +0x550 * +0x554 * the level.
void func_08AC6F3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float zero = 0.0f;
    const float one = 1.0f;
    const float rise = float_at(rt, self + 0x55Cu);
    const bool rising = zero < rise;
    const float up_step = psp_mul(rise, ctx.fpr[12]);
    float level;
    if (rising) {
        level = float_at(rt, self + 0x558u) + up_step;
        const bool full = one <= level;
        put_float(rt, self + 0x558u, level);
        if (full) {
            level = one;
            put_float(rt, self + 0x55Cu, zero);
            put_float(rt, self + 0x558u, one);
        }
    } else {
        const float fall = float_at(rt, self + 0x560u);
        const bool falling = zero < fall;
        ctx.fpr[12] = psp_mul(fall, ctx.fpr[12]);
        if (falling) {
            level = float_at(rt, self + 0x558u) - ctx.fpr[12];
            const bool empty = level <= zero;
            put_float(rt, self + 0x558u, level);
            if (empty) {
                level = zero;
                put_float(rt, self + 0x560u, zero);
                put_float(rt, self + 0x558u, zero);
                store8(self + 0x566u, 0u);
            }
        } else {
            level = float_at(rt, self + 0x558u);
        }
    }
    const float scale = psp_mul(float_at(rt, self + 0x550u), float_at(rt, self + 0x554u));
    ctx.fpr[0] = psp_mul(scale, level);
}
// 0x08AC7384 (a0 = this, a1-a3 = out): locks with 0x08B344E0, asks 0x08C7AB30 for three words at sp+0/+4/+8 and
// returns 1 with them copied out, or 0 (and sets +0x28) when it reports a negative result.
void func_08AC7384(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[16] = G[4]; G[20] = G[7]; G[19] = G[6]; G[18] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[5] = frame.at(0u); G[4] = word(rt, G[16] + 0x2Cu); G[6] = frame.at(4u); G[7] = frame.at(8u); call_here(rt, ctx, 0x08C7AB30u); G[17] = 0u; if (static_cast<std::int32_t>(G[2]) < 0) { G[2] = 1u; store8(G[16] + 0x28u, G[2]); } else { G[2] = word(rt, frame.at(4u)); G[4] = word(rt, frame.at(8u)); G[3] = word(rt, frame.at(0u)); G[17] = 1u; put(rt, G[18], G[3]); put(rt, G[19], G[2]); put(rt, G[20], G[4]); } G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08AC899C (a0 = id, a1 = value): for id 1 and value 0xFFFF it registers three handlers (0x08B28DCC,
// 0x08B2EE10 x3) and tail-calls 0x08AD454C with 0x08CFFE40; for id 0 and value 0xFFFF it tail-calls 0x08B28DC4.
void func_08AC899C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        if (ctx.gpr[4] == 1u) {
            ctx.gpr[4] = 0x08CFFF6Cu;
            ctx.gpr[2] = 0xFFFFu;
            if (ctx.gpr[5] != 0xFFFFu) return;
            call_here(rt, ctx, 0x08B28DCCu);
            ctx.gpr[4] = 0x08CFFF58u;
            ctx.gpr[5] = 2u;
            ctx.gpr[6] = 0x300u;
            call_here(rt, ctx, 0x08B2EE10u);
            ctx.gpr[4] = 0x08CFFF44u;
            ctx.gpr[5] = 2u;
            ctx.gpr[6] = 0x301u;
            call_here(rt, ctx, 0x08B2EE10u);
            ctx.gpr[4] = 0x08CFFF30u;
            ctx.gpr[5] = 2u;
            ctx.gpr[6] = 0x302u;
            call_here(rt, ctx, 0x08B2EE10u);
            ctx.gpr[4] = 0x08CFFE40u;
            target = 0x08AD454Cu;
        } else {
            const bool other = ctx.gpr[4] != 0u;
            ctx.gpr[4] = 0x08D00000u;
            if (other) return;
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08CFFF6Cu;
            if (ctx.gpr[5] != 0xFFFFu) return;
            target = 0x08B28DC4u;
        }
    }
    jump(ctx, target);
}
// 0x08ACD404 (a1 = object): when the object holds a +0xE4 reference it is taken and cleared; 0x08B344E0 /
// 0x08B3457C wrap the +0x84 work, 0x08B34888 / 0x08B34C1C / 0x08B34B24 update it and 0x08B1B99C is tail-called.
void func_08ACD404(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    bool tail = false;
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[5];
    const u32 lock = self + 0x84u;
    ctx.gpr[17] = lock;
    ctx.gpr[4] = lock;
    ctx.gpr[16] = self;
    const u32 reference = word(rt, self + 0xE4u);
    ctx.gpr[18] = reference;
    put(rt, self + 0xE4u, 0u);
    if (reference != 0u) {
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = lock;
        store8(self + 0xE8u, 0u);
        call_here(rt, ctx, 0x08B3457Cu);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B34888u);
        const u32 list = word(rt, self + 0xACu);
        const u32 current = word(rt, list + 0xCu);
        const u32 end = word(rt, list + 0x18u);
        ctx.gpr[4] = self;
        if (end == current) call_here(rt, ctx, 0x08B34C1Cu);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B34B24u);
        ctx.gpr[4] = reference;
        tail = true;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    if (tail) jump(ctx, 0x08B1B99Cu);
}
// 0x08AD343C (a0 = table, a1 = key): walks the count at +4 entries of word(a0), 0x20 bytes each, asking
// 0x08B35FD8 about key; the first match is released (0x08AB93B4) and its +0x10 byte cleared, and v0 is 0/1.
void func_08AD343C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 s3 = ctx.gpr[19];
    const u32 s4 = ctx.gpr[20];
    const u32 s5 = ctx.gpr[21];
    GuestFrame frame(ctx, 0x20u);
    const u32 key = ctx.gpr[5];
    ctx.gpr[20] = key;
    const u32 count = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[18] = count;
    const u32 table = ctx.gpr[4];
    ctx.gpr[19] = table;
    u32 found = 0u;
    if (static_cast<s32>(count) > 0) {
        u32 entry = word(rt, table);
        ctx.gpr[16] = entry;
        u32 index = 0u;
        ctx.gpr[17] = index;
        do {
            ctx.gpr[4] = entry + 0x10u;
            ctx.gpr[5] = key;
            const u32 offset = index << 5;
            ctx.gpr[21] = offset;
            index += 1u;
            ctx.gpr[17] = index;
            call_here(rt, ctx, 0x08B35FD8u);
            if (ctx.gpr[2] == 0u) {
                ctx.gpr[4] = entry;
                call_here(rt, ctx, 0x08AB93B4u);
                found = 1u;
                store8(word(rt, table) + offset + 0x10u, 0u);
                break;
            }
            entry += 0x20u;
            ctx.gpr[16] = entry;
        } while (index != count);
    }
    ctx.gpr[2] = found;
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    ctx.gpr[19] = s3;
    ctx.gpr[20] = s4;
    ctx.gpr[21] = s5;
}
// 0x08AD4FE8 (a0, a1): the module initialiser for (1, 0xFFFF): registers the 2-byte table 0x08C90808 at
// 0x08D40580, then clears 0x08D4056C and the two 0x44-byte entries starting at 0x08D404E4.
void func_08AD4FE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[2] = 1u; if (G[4] != G[2]) return; G[2] = 0xFFFFu; if (G[5] != G[2]) return; G[4] = 0x08D40580u; G[5] = 0x08C90808u; G[6] = 2u; call_here(rt, ctx, 0x08B2095Cu); G[4] = 0x08D40000u; G[3] = 0x08D4056Cu; G[5] = 0x08D404E4u; put(rt, G[3] + 0x10u, 0u); G[2] = 0x08D4056Cu; G[6] = G[5]; put(rt, 0x08D4056Cu, 0u); put(rt, G[3] + 4u, 0u); put(rt, G[3] + 8u, 0u); put(rt, G[3] + 0xCu, 0u); do { put(rt, G[6], 0u); G[3] = G[5] + 4u; G[4] = 4u; do { G[4] -= 1u; put(rt, G[3], 0u); put(rt, G[3] + 4u, 0u); put(rt, G[3] + 8u, 0u); put(rt, G[3] + 0xCu, 0u); G[3] += 0x10u; } while (G[4] != 0u); G[5] += 0x44u; G[6] += 0x44u; } while (G[5] != G[2]); } }
// 0x08AD9FF0: while word(0x08D405FC) is set it walks the list at 0x08D40604, calling 0x08ADA528 with
// word(node+8) until that link is negative; then 0x08AD85C8 runs on word(0x08D405F8+0x24) and +4..+0x28 clear.
void func_08AD9FF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[18] = 0x08D40000u;
    const u32 head = word(rt, 0x08D405FCu);
    ctx.gpr[2] = head;
    ctx.gpr[17] = 0x08D40000u;
    if (head != 0u) {
        const u32 list = 0x08D40600u;
        ctx.gpr[16] = list;
        for (;;) {
            u32 node = word(rt, list + 4u);
            if (static_cast<s32>(word(rt, node + 8u)) < 0) node = 0u;
            if (node == 0u) break;
            ctx.gpr[4] = word(rt, node + 8u);
            call_here(rt, ctx, 0x08ADA528u);
            ctx.gpr[16] = list;
        }
        const u32 block = list - 4u;
        ctx.gpr[16] = block;
        ctx.gpr[4] = word(rt, block + 0x24u);
        call_here(rt, ctx, 0x08AD85C8u);
        put(rt, 0x08D405FCu, 0u);
        put(rt, block + 0x28u, 0u);
        for (u32 offset = 4u; offset <= 0x24u; offset += 4u) put(rt, block + offset, 0u);
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
}
// 0x08ADA644 (a0, a1 = step, a2 = round): 0x08AD9E74 looks up a record for 0x08C90C4C; its +0x1C is rounded up
// to a multiple of a1 and +0x20 - the remainder down to a multiple of a2, stored as +0x28/+0x2C/+0x30/+0x34.
void func_08ADA644(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    GuestFrame frame(ctx, 0x10u);
    const u32 step = ctx.gpr[5];
    ctx.gpr[16] = step;
    ctx.gpr[5] = 0x08C90C4Cu;
    const u32 round = ctx.gpr[6];
    ctx.gpr[17] = round;
    call_here(rt, ctx, 0x08AD9E74u);
    const u32 record = ctx.gpr[2];
    ctx.gpr[4] = record;
    if (record != 0u) {
        const u32 offset = word(rt, record + 0x1Cu);
        u32 aligned = offset;
        if (static_cast<s32>(step) > 0) aligned = static_cast<u32>((static_cast<s32>(offset + step - 1u) / static_cast<s32>(step)) * static_cast<s32>(step));
        u32 base = word(rt, record + 0x20u) - (aligned - offset);
        if (static_cast<s32>(round) > 0) base = static_cast<u32>((static_cast<s32>(base) / static_cast<s32>(round)) * static_cast<s32>(round));
        put(rt, record + 0x34u, round);
        put(rt, record + 0x28u, aligned);
        put(rt, record + 0x2Cu, base);
        put(rt, record + 0x30u, step);
        ctx.gpr[2] = base;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
}
// 0x08B0F780 (a0, a1, a2, a3 = out): builds a temporary at sp+0, 0x08B0EA48 makes the object; when non-null its
// +0x7C/+0x98/+0x9C are set and 0x08B0DE3C / 0x08B0EA58 finish it. v0 is +0xB8, negated when +0xA8 is non-zero
// (or -1 without an object); 0x08B0DDF0 releases the temporary.
// 0x08AEDA20 (a0 = an index, a1 = a flag; v0 = the object at 0x08D41AD0's table or 0): a non-negative index below word(0x08D41AD0 + 0x47C) gives
// word(0x08D41AD0 + 0x478) + 0x60B0 * index; when that is not null and its byte +0x3A is zero it is the answer, else 0. With the flag set and bit 0
// of 0x08CDFB3C set, 0x08AD83B8(word(0x08CDFB40), 0x08C91F50, 0x9D4, 0x08C92334) logs that (t0-t3 hold the flag, the index and the caller's
// t2/t3, as the asm copies them).
void func_08AEDA20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4], complain = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 table = 0x08D41AD0u;
    if (static_cast<s32>(index) >= 0 && !(static_cast<s32>(word(rt, table + 0x47Cu) - 0x1u) < static_cast<s32>(index))) {
        const u32 entry = word(rt, table + 0x478u) + index * 0x60B0u;
        if (entry != 0u && load8(entry + 0x3Au) == 0u) {
            ctx.gpr[2] = entry;
            return;
        }
    }
    if (complain != 0u && (word(rt, 0x08CDFB3Cu) & 0x1u) != 0u)
        call_set(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0x9D4u, 0x08C92334u, complain, index, ctx.gpr[10], ctx.gpr[11]});
    ctx.gpr[2] = 0u;
}
void func_08B0F780(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x120u); G[16] = G[4]; G[4] = frame.at(0u); G[20] = G[6]; G[19] = G[7]; G[18] = G[5]; call_here(rt, ctx, 0x08B0E0CCu); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08B0EA48u); G[16] = G[2]; G[4] = G[2]; G[17] = 0xFFFFFFFFu; if (G[2] != 0u) { put(rt, G[2] + 0x7Cu, G[19]); put(rt, G[2] + 0x98u, G[18]); put(rt, G[2] + 0x9Cu, G[20]); call_here(rt, ctx, 0x08B0DE3Cu); G[4] = G[16]; G[3] = word(rt, G[16] + 0xA8u); G[17] = word(rt, G[16] + 0xB8u); G[2] = 0u - G[3]; if (G[3] != 0u) G[17] = G[2]; call_here(rt, ctx, 0x08B0EA58u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0DDF0u); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B1094C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = word(rt, G[5] + 0x54u); G[17] = G[5]; bool fail = true; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[16] = G[2]; fail = G[2] == 0u; } if (fail) { G[2] = 2u; put(rt, G[17] + 0xA8u, G[2]); } else { G[2] = word(rt, G[17] + 0x7Cu); if (G[2] == 0u) { G[4] = word(rt, G[16] + 0x2Cu); if (G[4] == 0u) { G[4] = word(rt, G[17] + 0xB8u); put(rt, G[16] + 0x2Cu, G[4]); } G[2] = word(rt, G[16] + 0x28u); if (G[2] == 0u) { G[5] = 1u; call_here(rt, ctx, 0x08B15490u); if (G[2] != 0u) { put(rt, G[16] + 0x28u, G[2]); G[2] = 1u; store8(G[16] + 0x30u, G[2]); } else { G[2] = 3u; put(rt, G[17] + 0xA8u, G[2]); } } } } } G[16] = s0; G[17] = s1; }
void func_08B11258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0x08D40000u; G[18] = G[4]; G[4] = 0x08D47468u; call_here(rt, ctx, 0x08B34888u); G[2] = 0x08D40000u; G[17] = word(rt, 0x08D47460u); G[16] = 0u; if (G[17] != 0u) { for (;;) { G[16] = word(rt, G[17]); G[5] = G[18]; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x1Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x28u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = G[2]; break; } G[2] = word(rt, G[17] + 8u); G[17] = G[2]; if (G[2] == 0u) { G[16] = 0u; break; } } } G[4] = 0x08D47468u; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B1B0F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[16] = G[4]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); call_here(rt, ctx, 0x08B1B000u); G[4] = G[16]; G[18] = G[2]; G[19] = G[3]; call_here(rt, ctx, 0x08B344E0u); G[21] = word(rt, G[16] + 0x34u); G[4] = G[16]; G[20] = word(rt, G[16] + 0x30u); call_here(rt, ctx, 0x08B3457Cu); G[4] = G[18]; G[5] = G[19]; bool calc = true; if (static_cast<std::int32_t>(G[21]) <= 0) { ctx.fpr[0] = 0.0f; if (G[21] != 0u || G[20] == 0u) calc = false; } if (calc) { call_here(rt, ctx, 0x08B6EF68u); ctx.fpr[20] = ctx.fpr[0]; G[4] = G[20]; G[5] = G[21]; call_here(rt, ctx, 0x08B6EF68u); ctx.fpr[0] = ctx.fpr[20] / ctx.fpr[0]; } ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08B23E50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = 0x08D70000u; G[17] = G[4]; G[4] = 0x08D68C98u; call_here(rt, ctx, 0x08B344E0u); call_here(rt, ctx, 0x08B2E05Cu); G[18] = G[2]; G[2] = 0x08D70000u; G[16] = word(rt, 0x08D68C90u); G[19] = G[3]; if (G[16] != 0u) { for (;;) { G[4] = word(rt, G[16]); G[5] = G[17]; G[6] = G[18]; G[7] = G[19]; call_here(rt, ctx, 0x08B23DA8u); if (G[2] != 0u) { G[16] = 1u; break; } G[2] = word(rt, G[16] + 8u); G[16] = G[2]; if (G[2] == 0u) { G[16] = 0u; break; } } } G[4] = 0x08D68C98u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B26E14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[5] <<= 4; G[20] = G[4]; G[19] = G[6] + 1u; G[18] = G[6]; G[17] = G[5] + G[4]; G[16] = G[6]; G[2] = sext(load16(G[17] + 8u), 16); store16(G[17] + 0xEu, G[6]); G[6] = G[19]; G[5] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08B26E14u); G[18] = G[2]; } G[2] = sext(load16(G[17] + 0xAu), 16); G[4] = G[20]; G[6] = G[19]; G[5] = G[2]; G[3] = G[16]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08B26E14u); G[3] = G[2]; } G[2] = G[18] < G[3] ? 1u : 0u; if (G[2] != 0u) G[18] = G[3]; G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B28524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 4u); G[18] = G[4]; bool fin = true; if (static_cast<std::int32_t>(G[2]) > 0) { call_here(rt, ctx, 0x08B28470u); G[3] = 1u; if (G[2] != 0u) fin = false; else { G[2] = word(rt, G[18] + 4u); G[3] = 0xFFFFu; if (static_cast<std::int32_t>(G[2]) > 0) { G[2] = word(rt, G[18] + 0x64u); G[2] = G[3] < G[2] ? 1u : 0u; G[4] = G[18]; if (G[2] != 0u) { put(rt, G[18] + 0x64u, G[3]); G[17] = 0x8000u; store8(G[18] + 0x58u, 0u); call_here(rt, ctx, 0x08B272A0u); G[2] = word(rt, G[18] + 0x5Cu); G[16] = G[2] + 0x7FFFu; do { G[5] = load8(G[16]); G[4] = G[18]; G[17] -= 1u; call_here(rt, ctx, 0x08B272D4u); G[16] += 1u; } while (G[17] != 0u); } } } } if (fin) { G[4] = G[18]; call_here(rt, ctx, 0x08B279BCu); G[3] = G[2]; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B2D4E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = 0x08CB541Cu; G[5] = 0u; G[6] = 0u; G[17] = 0x08D70000u; put(rt, 0x08D68CFCu, 0u); call_here(rt, ctx, 0x08C7B150u); G[6] = 0x08D68D00u; G[4] = 0x08CB5400u; G[16] = G[2]; G[5] = 0x40u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = 1u; put(rt, 0x08D68CFCu, G[2]); call_here(rt, ctx, 0x08C7B150u); G[16] = G[2]; G[4] = 0x1CBu; bool fail = static_cast<std::int32_t>(G[2]) < 0; if (!fail) { G[2] = 2u; put(rt, 0x08D68CFCu, G[2]); call_here(rt, ctx, 0x08C7B148u); G[16] = G[2]; fail = static_cast<std::int32_t>(G[2]) < 0; if (!fail) { G[2] = 3u; put(rt, 0x08D68CFCu, G[2]); } } if (fail) call_here(rt, ctx, 0x08B2D45Cu); } G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08B2F8A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[4]; call_here(rt, ctx, 0x08B2F854u); G[16] = G[2]; G[2] = 0u; if (G[16] != 0u) { G[17] += 0x8FCu; G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[7] = G[16]; G[6] = G[18]; G[8] = G[16] + 0x1A0u; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[6], G[2]); G[7] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[7] != G[8]); G[2] = word(rt, G[7] + 4u); G[3] = word(rt, G[7]); G[4] = G[17]; put(rt, G[6] + 4u, G[2]); put(rt, G[6], G[3]); call_here(rt, ctx, 0x08B3457Cu); G[2] = 1u; } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B37D8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[8] = word(rt, G[4] + 0x10u); G[17] = G[4]; if (static_cast<std::int32_t>(G[8]) > 0) { G[16] = 0u; G[3] = 0u; for (;;) { G[3] = static_cast<std::int32_t>(G[16]) < 0 ? 1u : 0u; G[2] = G[16] + 7u; G[4] = word(rt, G[18]); if (G[3] == 0u) G[2] = G[16]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 31); G[4] += G[2]; G[3] >>= 29; G[7] = load8(G[4]); G[2] = G[16] + G[3]; G[2] &= 7u; G[2] -= G[3]; G[7] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> (G[2] & 31u)); G[7] &= 1u; G[6] = G[16]; G[4] = G[17]; G[16] += 1u; G[5] = G[18]; if (G[7] != 0u) { call_here(rt, ctx, 0x08B37C24u); G[8] = word(rt, G[17] + 0x10u); } G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[8]) ? 1u : 0u; G[3] = static_cast<std::int32_t>(G[16]) < 0 ? 1u : 0u; if (G[2] == 0u) break; } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B4B7B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[11] = float_at(rt, G[5] + 4u); ctx.fpr[8] = float_at(rt, G[6] + 0xCu); ctx.fpr[9] = float_at(rt, G[5]); ctx.fpr[10] = float_at(rt, G[5] + 0xCu); ctx.fpr[7] = float_at(rt, G[6]); ctx.fpr[6] = float_at(rt, G[6] + 4u); ctx.fpr[5] = psp_mul(ctx.fpr[8], ctx.fpr[10]); ctx.fpr[0] = psp_mul(ctx.fpr[7], ctx.fpr[11]); ctx.fpr[12] = psp_mul(ctx.fpr[10], ctx.fpr[6]); ctx.fpr[14] = psp_mul(ctx.fpr[9], ctx.fpr[7]); ctx.fpr[3] = psp_mul(ctx.fpr[8], ctx.fpr[9]); ctx.fpr[13] = psp_mul(ctx.fpr[10], ctx.fpr[7]); ctx.fpr[2] = psp_mul(ctx.fpr[8], ctx.fpr[11]); ctx.fpr[1] = psp_mul(ctx.fpr[9], ctx.fpr[6]); ctx.fpr[4] = float_at(rt, G[5] + 8u); ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[13]; ctx.fpr[2] = ctx.fpr[2] + ctx.fpr[12]; ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[0]; ctx.fpr[12] = psp_mul(ctx.fpr[6], ctx.fpr[11]); ctx.fpr[7] = psp_mul(ctx.fpr[7], ctx.fpr[4]); ctx.fpr[6] = psp_mul(ctx.fpr[6], ctx.fpr[4]); ctx.fpr[8] = psp_mul(ctx.fpr[8], ctx.fpr[4]); ctx.fpr[5] = ctx.fpr[5] - ctx.fpr[14]; ctx.fpr[0] = float_at(rt, G[6] + 8u); ctx.fpr[3] = ctx.fpr[3] - ctx.fpr[6]; ctx.fpr[2] = ctx.fpr[2] + ctx.fpr[7]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[8]; ctx.fpr[5] = ctx.fpr[5] - ctx.fpr[12]; ctx.fpr[4] = psp_mul(ctx.fpr[4], ctx.fpr[0]); ctx.fpr[11] = psp_mul(ctx.fpr[11], ctx.fpr[0]); ctx.fpr[9] = psp_mul(ctx.fpr[9], ctx.fpr[0]); ctx.fpr[10] = psp_mul(ctx.fpr[10], ctx.fpr[0]); ctx.fpr[5] = ctx.fpr[5] - ctx.fpr[4]; ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[11]; ctx.fpr[2] = ctx.fpr[2] - ctx.fpr[9]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[10]; put_float(rt, G[4] + 0xCu, ctx.fpr[5]); put_float(rt, G[4], ctx.fpr[3]); put_float(rt, G[4] + 4u, ctx.fpr[2]); put_float(rt, G[4] + 8u, ctx.fpr[1]); }
void func_08B9E3B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D70000u; G[18] = 0x08D75680u; G[3] = sext(load8(0x08D75680u), 8); G[4] = G[18]; if (G[3] == 0u) { call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { call_here(rt, ctx, 0x08B9E208u); G[17] = G[2]; call_here(rt, ctx, 0x08B9BCB8u); G[16] = G[2]; call_here(rt, ctx, 0x08B9BDE0u); G[3] = 0x08CA0148u; put(rt, G[16] + 0x30u, G[17]); put(rt, G[16] + 8u, G[3]); put(rt, G[16] + 0x2Cu, G[2]); call_here(rt, ctx, 0x08B9BCB8u); G[4] = G[2]; call_here(rt, ctx, 0x08B18DFCu); G[4] = G[18]; tail = true; } } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, 0x08B64494u); }
void func_08BBD828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[4] + 4u); G[4] += 0x34u; G[2] = word(rt, G[3] + 0x2Cu); G[5] = 0x08CA0000u; bool go = true; if (G[2] == 0u) { call_here(rt, ctx, 0x08906398u); G[5] = 0x08CA0000u; if (G[2] != 0u) { G[2] = 0u; go = false; } } if (go) { G[4] = G[17]; G[5] = 0x08CA0DBCu; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) G[2] = 0u; else { G[5] = word(rt, G[16] + 0x18u); G[7] = word(rt, G[18]); G[4] = G[18]; G[2] = word(rt, G[5] + 0x48u); G[3] = word(rt, G[7] + 0xCu); G[6] = 0u; G[5] = word(rt, G[2] + 0x18u); call_here(rt, ctx, G[3]); G[2] = 1u; } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C0E054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = G[4]; G[17] = G[6]; if (G[4] != G[5]) { do { G[16] = word(rt, G[18] + 4u); G[2] = word(rt, G[18]); put(rt, G[17] + 4u, 0u); G[4] = 0x10u; G[16] -= G[2]; G[16] &= ~0x1Fu; G[5] = G[16]; put(rt, G[17], 0u); put(rt, G[17] + 8u, 0u); call_here(rt, ctx, 0x08B35840u); G[16] = G[2] + G[16]; put(rt, G[17], G[2]); G[6] = G[2]; G[7] = frame.at(0u); put(rt, G[17] + 4u, G[2]); G[4] = word(rt, G[18]); G[5] = word(rt, G[18] + 4u); put(rt, G[17] + 8u, G[16]); G[18] += 0xCu; call_here(rt, ctx, 0x08C0D7F8u); put(rt, G[17] + 4u, G[2]); G[17] += 0xCu; } while (G[19] != G[18]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C1B60C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 0xCu); G[12] = 0x100u; G[7] = G[12] - G[3]; G[2] = G[6] < G[7] ? 1u : 0u; if (G[2] != 0u) G[7] = G[6]; G[10] = G[7]; if (G[7] == 0u) { G[2] = G[7]; return; } G[8] = word(rt, G[4] + 4u); G[9] = 0u; G[11] = G[7] + G[8]; G[2] = G[8] + 0x10u; G[3] = G[11] < 0x100u ? 1u : 0u; G[6] = G[4] + G[2]; bool tail = true; if (G[3] == 0u) { G[8] = G[12] - G[8]; if (G[8] != 0u) { G[3] = 0u; do { G[2] = load8(G[5]); G[3] += 1u; G[5] += 1u; store8(G[6], G[2]); G[6] += 1u; } while (G[8] != G[3]); } G[11] -= 0x100u; G[6] = G[4] + 0x10u; if (G[11] == 0u) tail = false; else { G[10] = G[11]; G[9] = 0u; } } if (tail) { do { G[2] = load8(G[5]); G[9] += 1u; G[5] += 1u; store8(G[6], G[2]); G[6] += 1u; } while (G[10] != G[9]); } G[2] = word(rt, G[4] + 0xCu); put(rt, G[4] + 4u, G[11]); G[2] = G[7] + G[2]; put(rt, G[4] + 0xCu, G[2]); G[2] = G[7]; }
void func_08C49480(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[16] = G[5] - G[4]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[19] = G[4]; G[2] = static_cast<std::int32_t>(G[2]) < 2 ? 1u : 0u; G[18] = G[5]; G[21] = word(rt, G[6]); G[20] = word(rt, G[6] + 4u); if (G[2] == 0u) { G[17] = G[16] - 2u; do { G[2] = load16(G[19]); G[18] -= 2u; G[7] = sext(load16(G[18]), 16); G[16] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); put(rt, frame.at(4u), G[20]); G[6] = G[16]; G[4] = G[19]; put(rt, frame.at(0u), G[21]); G[5] = 0u; G[8] = frame.at(0u); store16(G[18], G[2]); G[16] = static_cast<std::int32_t>(G[16]) < 2 ? 1u : 0u; call_here(rt, ctx, 0x08C4935Cu); G[17] -= 2u; } while (G[16] == 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C565F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[5] = G[4]; G[6] = 1u; G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); G[5] = 0xFFFFFFFFu; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] - 0xCu); G[2] = G[16] + G[2]; G[4] = word(rt, G[2] + 0x78u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); G[3] = 0xFFFFFFFFu; G[5] = 0u; if (G[2] == G[3]) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u); G[5] |= 1u; call_here(rt, ctx, 0x08C54CFCu); G[5] = 0xFFFFFFFFu; } } } G[2] = G[5]; } G[16] = s0; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_206
} // namespace gt::game

#define HOT206(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_206::name, gt::ReturnKind::kind)
// HOT206(0x08937BFCu, func_08937BFC, Word);  // no comparable synthetic case yet
HOT206(0x08A1C94Cu, func_08A1C94C, Word);
// HOT206(0x08A5E294u, func_08A5E294, Word);  // no comparable synthetic case yet
// HOT206(0x08A8B224u, func_08A8B224, Word);  // no comparable synthetic case yet
HOT206(0x08B7780Cu, func_08B7780C, Word);
// HOT206(0x08B854DCu, func_08B854DC, Word);  // no comparable synthetic case yet
HOT206(0x08BBD2DCu, func_08BBD2DC, Word);
// HOT206(0x08C3216Cu, func_08C3216C, Word);  // no comparable synthetic case yet
// HOT206(0x08A8B2C8u, func_08A8B2C8, Word);  // no comparable synthetic case yet
// HOT206(0x08A8B36Cu, func_08A8B36C, Word);  // no comparable synthetic case yet
// HOT206(0x08A8B5D4u, func_08A8B5D4, Word);  // no comparable synthetic case yet
// HOT206(0x08C322ACu, func_08C322AC, Word);  // no comparable synthetic case yet
// HOT206(0x08C3253Cu, func_08C3253C, Word);  // no comparable synthetic case yet
// HOT206(0x08937EBCu, func_08937EBC, Word);  // no comparable synthetic case yet
HOT206(0x08A37B88u, func_08A37B88, Word);
// HOT206(0x08A8350Cu, func_08A8350C, Word);  // no comparable synthetic case yet
HOT206(0x08B778B0u, func_08B778B0, Word);
// HOT206(0x08B94288u, func_08B94288, Word);  // no comparable synthetic case yet
HOT206(0x08C19348u, func_08C19348, Word);
HOT206(0x0880461Cu, func_0880461C, Word);
HOT206(0x0881BDD8u, func_0881BDD8, Word);
HOT206(0x0882B31Cu, func_0882B31C, Word);
// HOT206(0x08833954u, func_08833954, Word);  // no comparable synthetic case yet
HOT206(0x0885D720u, func_0885D720, Word);
HOT206(0x0886B9ACu, func_0886B9AC, Word);
// HOT206(0x0887F458u, func_0887F458, Word);  // no comparable synthetic case yet
HOT206(0x08880874u, func_08880874, Word);
HOT206(0x08891854u, func_08891854, Word);
// HOT206(0x088B4894u, func_088B4894, Word);  // no comparable synthetic case yet
HOT206(0x088B6908u, func_088B6908, Word);
HOT206(0x088DD8E0u, func_088DD8E0, Word);
HOT206(0x088DEC58u, func_088DEC58, Word);
// HOT206(0x088EB7C4u, func_088EB7C4, Word);  // no comparable synthetic case yet
// HOT206(0x088EC328u, func_088EC328, Word);  // no comparable synthetic case yet
HOT206(0x088ED4BCu, func_088ED4BC, Word);
HOT206(0x08901498u, func_08901498, Word);
// HOT206(0x0891AB20u, func_0891AB20, Word);  // no comparable synthetic case yet
HOT206(0x08929FD8u, func_08929FD8, Word);
HOT206(0x0894DCF8u, func_0894DCF8, Word);
HOT206(0x0897F134u, func_0897F134, Word);
HOT206(0x089BFCA8u, func_089BFCA8, Word);
HOT206(0x089E0F48u, func_089E0F48, Word);
HOT206(0x08A06ED8u, func_08A06ED8, Word);
// HOT206(0x08A22210u, func_08A22210, Word);  // no comparable synthetic case yet
HOT206(0x08A38A70u, func_08A38A70, Word);
// HOT206(0x08A69E50u, func_08A69E50, Word);  // no comparable synthetic case yet
// HOT206(0x08A69F94u, func_08A69F94, Word);  // no comparable synthetic case yet
// HOT206(0x08A6A0D8u, func_08A6A0D8, Word);  // no comparable synthetic case yet
// HOT206(0x08A8B858u, func_08A8B858, Word);  // no comparable synthetic case yet
HOT206(0x08A9AA30u, func_08A9AA30, Word);
HOT206(0x08AB70ECu, func_08AB70EC, Word);
// HOT206(0x08AC36E0u, func_08AC36E0, Word);  // no comparable synthetic case yet
HOT206(0x08AC6F3Cu, func_08AC6F3C, Float);
// HOT206(0x08AC7384u, func_08AC7384, Word);  // no comparable synthetic case yet
HOT206(0x08AC899Cu, func_08AC899C, Word);
HOT206(0x08ACD404u, func_08ACD404, Word);
HOT206(0x08AD343Cu, func_08AD343C, Word);
HOT206(0x08AD4FE8u, func_08AD4FE8, Word);
HOT206(0x08AD9FF0u, func_08AD9FF0, Word);
HOT206(0x08ADA644u, func_08ADA644, Word);
HOT206(0x08AEDA20u, func_08AEDA20, Word);
HOT206(0x08B0F780u, func_08B0F780, Word);
HOT206(0x08B1094Cu, func_08B1094C, Word);
HOT206(0x08B11258u, func_08B11258, Word);
HOT206(0x08B1B0F4u, func_08B1B0F4, Float);
HOT206(0x08B23E50u, func_08B23E50, Word);
// HOT206(0x08B26E14u, func_08B26E14, Word);  // no comparable synthetic case yet
// HOT206(0x08B28524u, func_08B28524, Word);  // no comparable synthetic case yet
// HOT206(0x08B2D4E0u, func_08B2D4E0, Word);  // no comparable synthetic case yet
HOT206(0x08B2F8A4u, func_08B2F8A4, Word);
HOT206(0x08B37D8Cu, func_08B37D8C, Word);
HOT206(0x08B4B7B4u, func_08B4B7B4, Word);
HOT206(0x08B9E3B8u, func_08B9E3B8, Word);
HOT206(0x08BBD828u, func_08BBD828, Word);
// HOT206(0x08C0E054u, func_08C0E054, Word);  // no comparable synthetic case yet
HOT206(0x08C1B60Cu, func_08C1B60C, Word);
HOT206(0x08C49480u, func_08C49480, Word);
HOT206(0x08C565F4u, func_08C565F4, Word);
