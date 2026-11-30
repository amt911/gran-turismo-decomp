// Hot batch 191: twenty-six-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_191 {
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
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Fill `count` slots (`step` bytes apart, from dest) with copies of `source` through `construct(dest, source)`; null slots skipped.
void construct_copies(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 construct, u32 step) {
    u32 dest = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) call(rt, ctx, construct, {dest, source});
        dest += step;
    } while (count != done);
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

void func_08B85A28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x08A76ABCu, 4u);
}
void func_08C02760(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x08A1A718u, 4u);
}
void func_08C0282C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x08A1A718u, 4u);
}
void func_08C067F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x0896418Cu, 0x10u);
}
void func_08C068C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x0896418Cu, 0x10u);
}
void func_08C123F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x089FA280u, 0x10u);
}
void func_08C1251C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x089FA280u, 0x10u);
}
void func_08C25104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x08A6972Cu, 4u);
}
void func_08C30D44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x08B88F44u, 4u);
}
void func_0886FAF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF840u; G[17] = G[4] + 0xCu; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[16] + 0xCu, 0u); put(rt, G[17] + 4u, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); } G[16] = s0; G[17] = s1; }
void func_0886FE50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF890u; G[17] = G[4] + 0xCu; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[16] + 0xCu, 0u); put(rt, G[17] + 4u, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); } G[16] = s0; G[17] = s1; }
void func_0886FFFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF8B8u; G[17] = G[4] + 0xCu; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[16] + 0xCu, 0u); put(rt, G[17] + 4u, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); } G[16] = s0; G[17] = s1; }
void func_088701A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF8E0u; G[17] = G[4] + 0xCu; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[16] + 0xCu, 0u); put(rt, G[17] + 4u, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); } G[16] = s0; G[17] = s1; }
void func_08880980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC12A0u; G[17] = G[4] + 0xCu; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[16] + 0xCu, 0u); put(rt, G[17] + 4u, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); } G[16] = s0; G[17] = s1; }
void func_08BBB0DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC3F38u; G[17] = G[4] + 0x8u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x8u); call_here(rt, ctx, G[2]); put(rt, G[16] + 0x8u, 0u); put(rt, G[17] + 4u, 0u); } G[2] = 0x08CBF518u; put(rt, G[16], G[2]); } G[16] = s0; G[17] = s1; }
void func_08B9FEE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x14u; call_here(rt, ctx, 0x08B62344u); G[17] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08B9FE44u); put(rt, G[17] + 0x10u, 0u); G[5] = G[17]; G[4] = G[16]; put(rt, G[16], 0u); G[6] = 0u; put(rt, G[16] + 4u, 0u); store8(G[16] + 8u, 0u); call_here(rt, ctx, 0x08B9D5B4u); G[2] = 1u; store8(G[16] + 8u, G[2]); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08BA029C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x8u; call_here(rt, ctx, 0x08B62344u); G[17] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08BA0210u); put(rt, G[17] + 0x4u, 0u); G[5] = G[17]; G[4] = G[16]; put(rt, G[16], 0u); G[6] = 0u; put(rt, G[16] + 4u, 0u); store8(G[16] + 8u, 0u); call_here(rt, ctx, 0x08B9E774u); G[2] = 1u; store8(G[16] + 8u, G[2]); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08BA3824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x400u; call_here(rt, ctx, 0x08B62344u); G[17] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x0887CDA4u); put(rt, G[17] + 0x3FCu, 0u); G[5] = G[17]; G[4] = G[16]; put(rt, G[16], 0u); G[6] = 0u; put(rt, G[16] + 4u, 0u); store8(G[16] + 8u, 0u); call_here(rt, ctx, 0x08B9BD70u); G[2] = 1u; store8(G[16] + 8u, G[2]); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08BBA134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x14u; call_here(rt, ctx, 0x08B62344u); G[17] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08BBA094u); put(rt, G[17] + 0x10u, 0u); G[5] = G[17]; G[4] = G[16]; put(rt, G[16], 0u); G[6] = 0u; put(rt, G[16] + 4u, 0u); store8(G[16] + 8u, 0u); call_here(rt, ctx, 0x08BB9718u); G[2] = 1u; store8(G[16] + 8u, G[2]); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08BBA268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x8u; call_here(rt, ctx, 0x08B62344u); G[17] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08BBA1DCu); put(rt, G[17] + 0x4u, 0u); G[5] = G[17]; G[4] = G[16]; put(rt, G[16], 0u); G[6] = 0u; put(rt, G[16] + 4u, 0u); store8(G[16] + 8u, 0u); call_here(rt, ctx, 0x08BB992Cu); G[2] = 1u; store8(G[16] + 8u, G[2]); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08A81838(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; G[4] = frame.at(0u); G[17] = G[7]; if (G[6] == G[2]) { call_here(rt, ctx, 0x08A810F4u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CB15FCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08A816C4u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_08A81E4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; G[4] = frame.at(0u); G[17] = G[7]; if (G[6] == G[2]) { call_here(rt, ctx, 0x08A810F4u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CB15FCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08A81C60u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_08A82014(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; G[4] = frame.at(0u); G[17] = G[7]; if (G[6] == G[2]) { call_here(rt, ctx, 0x08A810F4u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CB15FCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08A81F80u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_08A9AC60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; G[4] = frame.at(0u); G[17] = G[7]; if (G[6] == G[2]) { call_here(rt, ctx, 0x08A98674u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CB23CCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08A9ABA0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_08A69144(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[5] = 0x08CF6ED8u; G[17] = frame.at(4u); G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A71E18u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A690E4u); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_08AB2F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[5] = 0x08CF6ED8u; G[17] = frame.at(4u); G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A71E18u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08AB2F10u); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_08AB5A68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[5] = 0x08CF6ED8u; G[17] = frame.at(4u); G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A71E18u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08AB5A08u); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_08AB63AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[5] = 0x08CF6ED8u; G[17] = frame.at(4u); G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A71E18u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08AB634Cu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_08996250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[5] = 0x08C8C1C4u; G[16] = frame.at(4u); G[18] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B20920u); G[4] = G[16]; G[5] = word(rt, G[17] + 0x120u); call_here(rt, ctx, 0x08B20968u); G[5] = G[2]; G[4] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B85EB8u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089D75D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[5] = 0x08C8CFD8u; G[16] = frame.at(4u); G[18] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B20920u); G[4] = G[16]; G[5] = word(rt, G[17] + 0x8u); call_here(rt, ctx, 0x08B20968u); G[5] = G[2]; G[4] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B85EB8u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089D7640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[5] = 0x08C8CFE8u; G[16] = frame.at(4u); G[18] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B20920u); G[4] = G[16]; G[5] = word(rt, G[17] + 0x4u); call_here(rt, ctx, 0x08B20968u); G[5] = G[2]; G[4] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B85EB8u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089D8BB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[5] = 0x08C8D174u; G[16] = frame.at(4u); G[18] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B20920u); G[4] = G[16]; G[5] = word(rt, G[17] + 0x7Cu); call_here(rt, ctx, 0x08B20968u); G[5] = G[2]; G[4] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B85EB8u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0887E290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC0FE8u; G[17] = G[4] + 0x70u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x70u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x0886A858u); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_0887E2F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC1020u; G[17] = G[4] + 0x70u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x70u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x0886A858u); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_0887E360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC1058u; G[17] = G[4] + 0x70u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x70u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x0886A858u); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_0887E3C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC1090u; G[17] = G[4] + 0x70u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x70u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x0886A858u); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_0892B974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC6740u; G[17] = G[4] + 0x260u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x260u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x260u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08B22550u); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_089DA558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[4]); G[2] = load8(G[4] + 0x8Cu); G[18] = word(rt, G[3] + 0x1D0u); if (G[2] != 0u) { G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[17] = G[2] - 1u; } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, G[18]); ctx.fpr[0] = float_at(rt, G[2] + 0x14u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089DA768(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[4]); G[2] = load8(G[4] + 0x8Cu); G[18] = word(rt, G[3] + 0x1D0u); if (G[2] != 0u) { G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[17] = G[2] - 1u; } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, G[18]); ctx.fpr[0] = float_at(rt, G[2] + 0x18u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089DA7D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[4]); G[2] = load8(G[4] + 0x8Cu); G[18] = word(rt, G[3] + 0x1D0u); if (G[2] != 0u) { G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[17] = G[2] - 1u; } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, G[18]); ctx.fpr[0] = float_at(rt, G[2] + 0x1Cu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C3FE50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[5] <<= 3; G[17] = G[4] + G[5]; G[5] = G[17]; put(rt, frame.at(0u), G[6]); G[6] = frame.at(0u); bool found = false; if (G[4] != 0u) { call_here(rt, ctx, 0x08C3FDC4u); if (G[17] != G[2]) { G[16] = G[2]; G[4] = word(rt, G[2]); G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08B35FD8u); found = G[2] == 0u; } } if (found) G[2] = G[16]; else { G[16] = 0u; G[2] = 0u; } } G[16] = s0; G[17] = s1; }
void func_08C40D84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[5] <<= 3; G[17] = G[4] + G[5]; G[5] = G[17]; put(rt, frame.at(0u), G[6]); G[6] = frame.at(0u); bool found = false; if (G[4] != 0u) { call_here(rt, ctx, 0x08C40CF8u); if (G[17] != G[2]) { G[16] = G[2]; G[4] = word(rt, G[2]); G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08B35FD8u); found = G[2] == 0u; } } if (found) G[2] = G[16]; else { G[16] = 0u; G[2] = 0u; } } G[16] = s0; G[17] = s1; }
void func_08B89238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { do { G[4] = G[16]; G[5] = G[17]; if (G[16] != 0u) { call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[17] + 0x10u); put(rt, G[16] + 0x10u, G[2]); } G[17] += 0x20u; G[16] += 0x20u; } while (G[18] != G[17]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C0D9E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { do { G[4] = G[16]; G[5] = G[17]; if (G[16] != 0u) { call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[17] + 0x10u); put(rt, G[16] + 0x10u, G[2]); } G[17] += 0x20u; G[16] += 0x20u; } while (G[18] != G[17]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B08D84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[5] %= 0x100u; G[7] = 1u; G[6] = G[2] + 0x1A8u; G[8] = word(rt, G[6]); G[2] = G[7]; if (G[8] == 0u) { put(rt, G[6], G[2]); G[2] = 1u; } if (G[8] != 0u) return; G[2] = word(rt, G[4]); store8(G[2] + 0x8u, G[5]); G[3] = word(rt, G[4]) + 0x1A8u; G[2] = word(rt, G[3]); G[2] ^= 1u; G[2] = G[2] != 0u ? 1u : 0u; if (G[2] != 0u) return; put(rt, G[3], G[2]); G[2] = 1u; }
void func_08B08EB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[5] %= 0x100u; G[7] = 1u; G[6] = G[2] + 0x1A8u; G[8] = word(rt, G[6]); G[2] = G[7]; if (G[8] == 0u) { put(rt, G[6], G[2]); G[2] = 1u; } if (G[8] != 0u) return; G[2] = word(rt, G[4]); store8(G[2] + 0x9u, G[5]); G[3] = word(rt, G[4]) + 0x1A8u; G[2] = word(rt, G[3]); G[2] ^= 1u; G[2] = G[2] != 0u ? 1u : 0u; if (G[2] != 0u) return; put(rt, G[3], G[2]); G[2] = 1u; }
void func_089F7CB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0xA8u; G[16] = G[4]; G[2] = load8(G[4] + 0x8Cu); if (G[2] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 0xA4u); G[2] -= G[3]; G[3] = G[2] - 1u; } else G[3] = word(rt, G[4] + 0xA4u); G[2] = word(rt, G[17]); G[3] <<= 6; G[2] += G[3]; G[2] += 0x30u; } G[16] = s0; G[17] = s1; }
void func_089F7EFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0xA8u; G[16] = G[4]; G[2] = load8(G[4] + 0x8Cu); if (G[2] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 0xA4u); G[2] -= G[3]; G[3] = G[2] - 1u; } else G[3] = word(rt, G[4] + 0xA4u); G[2] = word(rt, G[17]); G[3] <<= 6; G[2] += G[3]; G[2] += 0x20u; } G[16] = s0; G[17] = s1; }
void func_089EFEB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] += 0x238u; call_here(rt, ctx, 0x08B855E0u); G[4] = frame.at(0u); G[5] = 0x08CF6ED8u; G[16] = G[17] + 0x240u; call_here(rt, ctx, 0x089E4C14u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, G[17] + 0x60u); G[2] = G[2] - (G[2] % 0x100u) + (G[2] % 0x80u); put(rt, G[17] + 0x60u, G[2]); } G[16] = s0; G[17] = s1; }
void func_089F0054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] += 0x23Cu; call_here(rt, ctx, 0x08B855E0u); G[4] = frame.at(0u); G[5] = 0x08CF6ED8u; G[16] = G[17] + 0x244u; call_here(rt, ctx, 0x089E4C14u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, G[17] + 0x60u); G[2] = G[2] - (G[2] % 0x100u) + (G[2] % 0x80u); put(rt, G[17] + 0x60u, G[2]); } G[16] = s0; G[17] = s1; }
void func_088EEEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 8u; G[17] = G[4]; G[4] = G[19]; G[18] = 0x240u; G[16] = 0u; call_here(rt, ctx, 0x08B344E0u); do { G[4] = word(rt, G[17] + 4u); G[4] += G[16]; G[16] += 0x90u; call_here(rt, ctx, 0x088EED18u); } while (G[16] != G[18]); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
void func_088EF0A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 8u; G[17] = G[4]; G[4] = G[19]; G[18] = 0x240u; G[16] = 0u; call_here(rt, ctx, 0x08B344E0u); do { G[4] = word(rt, G[17] + 4u); G[4] += G[16]; G[16] += 0x90u; call_here(rt, ctx, 0x088EEDD8u); } while (G[16] != G[18]); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
void func_0885E430(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08916474u); G[4] = G[2]; call_here(rt, ctx, 0x08916194u); call_here(rt, ctx, 0x088C7F64u); G[4] = G[2]; call_here(rt, ctx, 0x088C78B4u); G[2] = word(rt, G[16]); G[5] = 1u; G[4] = word(rt, G[2] + 0x5ACu); call_here(rt, ctx, 0x088D7214u); G[3] = word(rt, G[16]); G[5] = 0u; G[4] = word(rt, G[3] + 0x5ACu); call_here(rt, ctx, 0x088DAFBCu); G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x3F50u); G[4] = word(rt, G[3] + 0x7Cu); } G[16] = s0; jump(ctx, 0x088D4D24u); }
void func_08869D70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; call_here(rt, ctx, 0x08869CCCu); G[5] = 0u; G[4] = G[16]; call_here(rt, ctx, 0x08869CE8u); G[4] = word(rt, G[16] + 4u); G[17] = 4u; G[4] += 0x4238u; call_here(rt, ctx, 0x0886BFC0u); G[4] = word(rt, G[16] + 4u); G[5] = 0u; G[4] += 0x4238u; call_here(rt, ctx, 0x0886BF44u); do { G[17] -= 1u; call_here(rt, ctx, 0x0886B600u); } while (G[17] != 0u); } G[16] = s0; G[17] = s1; }
void func_08875658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[7]; if (static_cast<std::int32_t>(G[7]) > 0) { G[16] = G[5]; G[17] = 0u; do { G[4] = G[19]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B77BFCu); G[17] += 1u; put(rt, G[16], G[2]); G[16] += 4u; } while (G[18] != G[17]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0887E9B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC10C8u; G[5] = 2u; G[17] = G[4] + 0x70u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x0886AA0Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x70u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0886A858u); }
void func_08885E48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC16E8u; G[17] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x0888598Cu); G[16] = word(rt, G[17] + 0xCu); G[4] = G[16]; if (G[16] != 0u) { call_here(rt, ctx, 0x08885CECu); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[2] = 0x08CBF428u; put(rt, G[17] + 0xCu, 0u); G[4] = G[17]; put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_08894E24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x20u; G[16] = G[4]; G[4] = word(rt, G[4]); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 8u, 0u); call_here(rt, ctx, 0x08894B60u); G[3] = word(rt, G[2] + 0x14u); G[17] = word(rt, G[16] + 0x1Cu); G[3] = __builtin_bswap32(G[3]); put(rt, G[16] + 0x14u, G[3]); G[4] = G[17]; call_here(rt, ctx, 0x0892B440u); G[4] = G[17] + 0x20u; call_here(rt, ctx, 0x0892B440u); put(rt, G[17] + 0x40u, 0u); store8(G[16] + 0x18u, 0u); put(rt, G[16] + 0x24u, 0u); } G[16] = s0; G[17] = s1; }
// 0x088984E4 (a0 = the object, a1 = a second argument, a2 = an 8-byte source, a3 = a byte): the bytes 3, 0, 6, 7 and 5 of the source and a3 are
// laid out in the 12-byte structure at sp as three four-byte groups — (source[3], source[3], source[3], 0), (source[0], source[0], source[0], 0)
// and (source[6], source[7], a3, source[5]) — and the object's virtual +0x14 is called with (object, a1, sp, a3).
void func_088984E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], second = ctx.gpr[5], source = ctx.gpr[6], alpha = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    // every byte is read before the first store, as the asm does
    const u32 byte3 = load8(source + 0x3u), byte0 = load8(source);
    const u32 byte5 = load8(source + 0x5u), byte6 = load8(source + 0x6u), byte7 = load8(source + 0x7u);
    const u32 built = frame.at(0u);
    for (unsigned group = 0; group < 2u; ++group) {
        const u32 base = built + 0x4u * group;
        const u32 value = group == 0u ? byte3 : byte0;
        store8(base + 0x0u, value);
        store8(base + 0x1u, value);
        store8(base + 0x2u, value);
        store8(base + 0x3u, 0u);
    }
    store8(built + 0x8u, byte6);
    store8(built + 0x9u, byte7);
    store8(built + 0xAu, alpha);
    store8(built + 0xBu, byte5);
    const u32 handler = word(rt, word(rt, object) + 0x14u);
    call_set(rt, ctx, handler, {object, second, built, alpha});
}
void func_08899AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[2] = word(rt, G[4] + 0xB88u); G[16] = G[5]; if (G[2] != G[5]) { G[5] = 0x08CA0880u; G[4] = G[16]; if (G[16] != 0u) { call_here(rt, ctx, 0x08AF94CCu); G[5] = 0x08CA088Cu; put(rt, G[17] + 0xB8Cu, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08AF94CCu); put(rt, G[17] + 0xB90u, G[2]); } put(rt, G[17] + 0xB88u, G[16]); } } G[16] = s0; G[17] = s1; }
void func_088A5D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x18u; call_here(rt, ctx, 0x08B62344u); G[4] = G[2]; G[17] = G[2]; call_here(rt, ctx, 0x0892F820u); G[2] = sext(load8(G[16] + 8u), 8u); put(rt, G[16] + 0x4C0u, G[17]); G[4] = G[2] << 9; G[2] <<= 7; G[4] -= G[2]; G[4] += G[16]; G[4] += 0x38u; call_here(rt, ctx, 0x08932558u); G[6] = G[2]; G[4] = G[17]; G[7] = G[3]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0892FCE0u); }
void func_088AFB3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 0xCu; G[3] = word(rt, G[4] + 0x14u); G[5] = G[3]; if (G[3] != G[16]) for (;;) { G[2] = word(rt, G[3] + 0x18u); G[4] = G[3]; if (G[2] == 0u) { G[16] = G[5]; break; } G[2] = word(rt, G[2] + 4u); if (G[2] == 0u) { G[16] = G[5]; break; } call_here(rt, ctx, 0x08B5F100u); G[5] = G[2]; G[3] = G[2]; if (G[2] == G[16]) break; } G[2] = G[16]; } G[16] = s0; }
void func_088D4508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[18] = G[4]; G[17] = 3u; G[16] = G[4]; do { G[4] = G[16]; G[17] -= 1u; call_here(rt, ctx, 0x08B09F98u); G[16] += 0x28u; } while (G[17] != 0u); G[4] = G[18]; call_here(rt, ctx, 0x088D43E4u); G[4] = G[18]; G[5] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x088D44BCu); }
void func_088D6294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x088D4D88u); if (G[2] != 0u) { G[3] = G[2]; G[4] = 0u; G[5] = 4u; G[2] = load16(G[3]); for (;;) { G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(__builtin_bswap32(G[2])) >> 16); const bool hit = G[16] == G[2]; G[3] += 2u; if (hit) { G[16] = G[4]; break; } G[4] += 1u; if (G[4] == G[5]) { G[16] = 0xFFFFFFFFu; break; } G[2] = load16(G[3]); } } G[2] = G[16]; } G[16] = s0; }
void func_088D6AD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4] + 0x640u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x088E5218u); if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x130u); G[2] = load8(G[3] + 0x1Bu) + 1u; store8(G[3] + 0x1Bu, G[2]); } G[2] = word(rt, G[16] + 0x130u); G[4] = word(rt, G[16] + 0x640u); G[5] = load8(G[2] + 0x1Bu); tail = true; } } G[16] = s0; if (tail) jump(ctx, 0x088E51D0u); }
void func_088D6D58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[17] = G[5]; call_here(rt, ctx, 0x088D9F80u); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x088DAA8Cu); G[17] <<= 3; G[18] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[18]) ? 1u : 0u; G[17] += G[16]; G[2] = 1u; if (G[18] != 0u) { G[3] = word(rt, G[17] + 0x5Cu); G[2] = word(rt, G[17] + 0x58u); G[2] |= G[3]; G[2] = G[2] != 0u ? 1u : 0u; } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088E0C50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 0x5D0u); G[16] = G[4]; if (G[2] != 0u) { G[2] = word(rt, G[16] + 0x5D4u); G[17] = G[4] + 0x5E8u; G[4] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 0x5D4u); call_here(rt, ctx, 0x088F9F00u); G[4] = G[17]; tail = true; } } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B3457Cu); }
void func_088E65E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5] % 0x100u; G[16] = G[4]; call_here(rt, ctx, 0x088E511Cu); G[4] = G[16]; if (G[2] != 0u) { call_here(rt, ctx, 0x088E6548u); G[4] = word(rt, G[16]); G[5] = G[17]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x68u); G[6] = G[18]; call_here(rt, ctx, G[2]); } G[2] = 1u; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088E855C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[4] + 0x2E4u); G[12] = 0xFFFFFFFFu; G[10] = word(rt, G[4] + 0x2D8u); G[11] = word(rt, G[4] + 0x2DCu); if (G[5] != 0u) { G[3] = word(rt, G[4] + 0x1Cu); G[2] = 1u; if (G[3] == G[2]) { G[10] = word(rt, G[5] + 0x18u); G[11] = word(rt, G[5] + 0x1Cu); } } G[8] = G[6] - G[10]; if (G[10] == G[12]) { G[2] = 0xFFFFFFFFu; G[3] = 0xFFFFFFFFu; if (G[11] == G[12]) return; } G[2] = G[6] < G[8] ? 1u : 0u; G[9] = G[7] - G[11]; G[9] -= G[2]; G[3] = G[9]; G[2] = G[8]; if (static_cast<std::int32_t>(G[9]) >= 0) return; G[2] = 0u; G[3] = 0u; }
void func_088EC3C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] << 2; G[17] = G[6]; G[16] += G[17]; call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; G[5] = word(rt, G[16] + 0x5A8u); G[17] += 0xECu; G[6] = word(rt, G[5] + 0x38u); G[5] += 0xBu; call_here(rt, ctx, 0x08B0A340u); G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x598u, G[2]); G[4] = G[17]; put(rt, G[16] + 0x5A8u, 0u); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
// 0x088FB2D0 (a0 = float array A, a1 = float array B, a2 = first index, below 3): a leaf that builds a 2-bit code over the indices
// from a2 up to 2. Per index: bit 0 when B[i] < A[i], else bit 1 when A[i + 3] < B[i]; the code is shifted left by 2 per index.
// Returns the code in v0 and v1.
void func_088FB2D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[6];
    u32 code = 0u;
    if (static_cast<s32>(first) < 3) {
        u32 a = ctx.gpr[4] + (first << 2);
        u32 b = ctx.gpr[5] + (first << 2);
        u32 index = first;
        do {
            const float b_value = float_at(rt, b);
            const float a_value = float_at(rt, a);
            code <<= 2;
            if (b_value < a_value) {
                code |= 1u;
            } else if (float_at(rt, a + 0xCu) < b_value) {
                code |= 2u;
            }
            ++index;
            a += 4u;
            b += 4u;
        } while (index != 3u);
    }
    ctx.gpr[2] = code;
    ctx.gpr[3] = code;
}
// 0x0891635C (a0 = the object, a1 = a float[4] source): calls 0x08B344E0 on the object's +0x38 sub-object, then copies the four
// floats of the source to the object's +0x28 vector; v0 = that vector. Tail-calls 0x08B3457C.
void func_0891635C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 vector = object + 0x28u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = object + 0x38u;
        call_here(rt, ctx, 0x08B344E0u);
        for (u32 i = 0u; i < 4u; ++i) put_float(rt, vector + 4u * i, float_at(rt, source + 4u * i));
        ctx.gpr[2] = vector;
    }
    jump(ctx, 0x08B3457Cu);
}
// 0x08920064 (a1 = the object, a2 = an index): when the index is not negative, calls 0x088DC90C(object, index); when that returns 1,
// tail-calls 0x088DCD90(object, index). Otherwise (or when it returns anything else) returns 0.
void func_08920064(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 index = ctx.gpr[6];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = object;
        ctx.gpr[5] = index;
        if (static_cast<s32>(index) >= 0) {
            call_here(rt, ctx, 0x088DC90Cu);
            ctx.gpr[3] = 1u;
            tail = ctx.gpr[2] == 1u;
        }
    }
    if (tail) {
        jump(ctx, 0x088DCD90u);
    } else {
        ctx.gpr[2] = 0u;
    }
}
// 0x08938AA4 (a0 = the object, a1 = a record): stores the record at obj+4 and its base (record + 0x10) at obj+0xC, then the entry at
// base + 8 * word(record + 8). When bit 0 of the record's half-word at +4 is set, obj+0x10..0x20 get the entry pointers and the
// chained address (v0 = entry + word(entry), then + word of that, stored at +0x24); otherwise v0 = 0 and obj+0x24 = the entry.
void func_08938AA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    put(rt, object + 4u, record);
    const u32 base = record + 0x10u;
    const u32 count = word(rt, record + 8u);
    put(rt, object + 0xCu, base);
    const u32 entry = base + (count << 3);
    if ((load16(record + 4u) & 1u) != 0u) {
        put(rt, object + 0x14u, entry + 8u);
        put(rt, object + 0x18u, entry + 0x208u);
        put(rt, object + 0x10u, entry);
        const u32 chain = entry + word(rt, entry);
        put(rt, object + 0x1Cu, chain);
        put(rt, object + 0x20u, chain + 8u);
        ctx.gpr[3] = word(rt, chain);
        ctx.gpr[2] = chain + ctx.gpr[3];
        put(rt, object + 0x24u, ctx.gpr[2]);
    } else {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = count;
        put(rt, object + 0x24u, entry);
    }
}
// 0x08939D50 (a0 = the object): when its +4 pointer is empty, takes a block from 0x08939178 into +4 and, when the block's first
// word is the 0x54535447 tag, runs 0x08939AE8(object) and 0x08939BC0(object). v0 = 1 when they ran, else 0.
void func_08939D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    bool done = false;
    if (word(rt, object + 4u) == 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08939178u);
        put(rt, object + 4u, ctx.gpr[2]);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[3] = word(rt, ctx.gpr[2]);
            if (ctx.gpr[3] == 0x54535447u) {
                ctx.gpr[4] = object;
                call_here(rt, ctx, 0x08939AE8u);
                ctx.gpr[4] = object;
                call_here(rt, ctx, 0x08939BC0u);
                done = true;
            }
        }
    }
    ctx.gpr[2] = done ? 1u : 0u;
}
// 0x08968770: walks the chain 0x08965BCC() returns while the word at +0xE0 of a node has bit 0x1000 set, and returns
// the first node without it (0 when the chain ends).
void func_08968770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 node = call_set(rt, ctx, 0x08965BCCu, {ctx.gpr[4]});
    while (node != 0u && (word(rt, node + 0xE0u) & 0x1000u) != 0u) node = call_set(rt, ctx, 0x08965BCCu, {ctx.gpr[4]});
    ctx.gpr[2] = node;
}
// 0x08989060 (a0 = the object, f12 / f13 = two scale factors x, y): calls 0x0896ABF4 (the object and the factors as they stand),
// then stores x * obj+0x40 and y * obj+0x44 back at +0x40 / +0x44 and also at +0xBC / +0xC0, and sets obj+0xC4 = 1; v0 = 1.
void func_08989060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4] + 0xF0u; put(rt, frame.at(0x14u), bits_of(f21)); ctx.fpr[21] = ctx.fpr[13]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x0896ABF4u); G[2] = 1u; ctx.fpr[0] = float_at(rt, G[16] + 0x44u); ctx.fpr[1] = float_at(rt, G[16] + 0x40u); store8(G[16] + 0xC4u, G[2]); ctx.fpr[21] = ctx.fpr[21] * ctx.fpr[0]; ctx.fpr[20] = ctx.fpr[20] * ctx.fpr[1]; put_float(rt, G[16] + 0xC0u, ctx.fpr[21]); put_float(rt, G[16] + 0xBCu, ctx.fpr[20]); put_float(rt, G[16] + 0x40u, ctx.fpr[20]); put_float(rt, G[16] + 0x44u, ctx.fpr[21]); } G[16] = s0; ctx.fpr[20] = f20; ctx.fpr[21] = f21; }
// 0x0898952C (a0 = the object, a1 = a second argument): clears the word at obj+0x19C, then calls 0x089CC2C4(p, a1) with
// p = word(obj+0x1E0); when p is null it first calls 0x08A5BB7C(0x08CA39B4, a1). Sets the byte at obj+0x1B4 = 1; v0 = 1.
void func_0898952C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 sub = object + 0xF0u;
    put(rt, sub + 0xACu, 0u);
    const u32 pointer = word(rt, object + 0x1E0u);
    if (pointer == 0u) {
        ctx.gpr[4] = 0x08CA39B4u;
        ctx.gpr[5] = second;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = pointer;
    ctx.gpr[5] = second;
    call_here(rt, ctx, 0x089CC2C4u);
    ctx.gpr[2] = 1u;
    store8(sub + 0xC4u, 1u);
}
// 0x089A7E14 (a0 = the object, a1 = an argument): when 0x089A717C(object, a1) is nonzero, calls 0x089A7C80(object, a1); then
// calls 0x089A6EA4(object) and, while it returns 2, 0x08B1A844() and 0x089C4558(1) and calls it again. v0 = its last result.
void func_089A7E14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    call_here(rt, ctx, 0x089A717Cu);
    ctx.gpr[5] = second;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x089A7C80u);
        for (;;) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x089A6EA4u);
            if (ctx.gpr[2] != 2u) break;
            call_here(rt, ctx, 0x08B1A844u);
            ctx.gpr[4] = 1u;
            call_here(rt, ctx, 0x089C4558u);
        }
    }
}
// 0x089BF568 (a0 = the object, f12 = a value): calls 0x08B344E0 on the object's +0x2B0 sub-object with f12 and stores the value
// at +0x244; when the pointer at +0x264 is set, calls its vtable slot +0x6C with that pointer (and f12). Tail-calls 0x08B3457C.
void func_089BF568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x2B0u; G[16] = G[4]; G[4] = G[17]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B344E0u); ctx.fpr[12] = ctx.fpr[20]; G[2] = word(rt, G[16] + 0x264u); put_float(rt, G[16] + 0x244u, ctx.fpr[20]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x6Cu); call_here(rt, ctx, G[3]); } G[4] = G[17]; } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x08B3457Cu); }
// 0x089C4BB0 (a0 = the object): calls 0x089C4BB0 (itself) on every item of every group in the object's +0x44 list (groups link
// through +0x18, the items of a group start at its +0xC and link through +0x54), then tail-calls 0x08A7D24C(object).
void func_089C4BB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        for (u32 group = word(rt, object + 0x44u); group != 0u; group = word(rt, group + 0x18u)) {
            for (u32 item = word(rt, group + 0xCu); item != 0u; item = word(rt, item + 0x54u)) {
                ctx.gpr[4] = item;
                call_here(rt, ctx, 0x089C4BB0u);
            }
        }
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x08A7D24Cu);
}
// 0x089CD910 (a0 = the object): calls 0x0896A35C(object, 0, 0, a3, t0) with the frame's first word as the out pointer: a3 when
// word(obj+0x120) is zero, t0 otherwise (the other one is 0). Returns out + (-2.0f) * float(obj+0x124) as a float (f0).
void func_089CD910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = ctx.gpr[4];
    const u32 out = frame.at(0u);
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0u;
    if (word(rt, object + 0x120u) == 0u) {
        ctx.gpr[7] = out;
        ctx.gpr[8] = 0u;
    } else {
        ctx.gpr[7] = 0u;
        ctx.gpr[8] = out;
    }
    call_here(rt, ctx, 0x0896A35Cu);
    ctx.fpr[0] = float_at(rt, object + 0x124u);
    ctx.fpr[1] = std::bit_cast<float>(0xC0000000u);
    ctx.fpr[2] = float_at(rt, out);
    ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[1];
    ctx.fpr[0] = ctx.fpr[2] + ctx.fpr[0];
}
// 0x089EDEDC (a0 = the object, a1 = a point count): sets the byte at obj+0xA68 to 1, then for each pair of neighbouring 8-byte
// points from obj+0x268 (count - 1 pairs) stores the distance between them at obj+0xA6C + 4 * i; then clears the byte.
// v0 = the address of the last point (obj+0x268 when there are no pairs).
void func_089EDEDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const s32 pairs = static_cast<s32>(ctx.gpr[5]) - 1;
    store8(object + 0xA68u, 1u);
    const u32 base = object + 0x268u;
    ctx.gpr[2] = base;
    if (pairs > 0) {
        u32 point = base;
        u32 dest = object + 0xA6Cu;
        for (s32 i = 0; i < pairs; ++i) {
            const u32 next = point + 8u;
            const float x0 = float_at(rt, point);
            const float y0 = float_at(rt, point + 4u);
            const float dx = float_at(rt, next) - x0;
            const float dy = float_at(rt, next + 4u) - y0;
            const float dx_sq = dx * dx;
            const float dy_sq = dy * dy;
            ctx.fpr[0] = __builtin_sqrtf(dx_sq + dy_sq);
            put_float(rt, dest, ctx.fpr[0]);
            point = next;
            dest += 4u;
        }
        ctx.gpr[2] = point;
        ctx.gpr[3] = point;
    }
    store8(object + 0xA68u, 0u);
}
// 0x08A0D51C (a0 = the object, a1 / a2 / a3 / t0 = four arguments): calls 0x08A0D4B0(object, a1), 0x08A0D4D4(object, a2) and
// 0x08A0D4F8(object, a3), then tail-calls 0x08A0D024(object, t0).
void func_08A0D51C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const u32 fourth = ctx.gpr[8];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[4] = object;
        ctx.gpr[5] = first;
        call_here(rt, ctx, 0x08A0D4B0u);
        ctx.gpr[4] = object;
        ctx.gpr[5] = second;
        call_here(rt, ctx, 0x08A0D4D4u);
        ctx.gpr[4] = object;
        ctx.gpr[5] = third;
        call_here(rt, ctx, 0x08A0D4F8u);
    }
    ctx.gpr[4] = object;
    ctx.gpr[5] = fourth;
    jump(ctx, 0x08A0D024u);
}
// 0x08A1371C (a0 = the object): calls 0x08B34888(object + 0x10). When word(obj+0xC) is 1, stores that 1 at obj+0x40; when it is 2,
// calls 0x08B28C74(object + 0x200). Tail-calls 0x08B34B24(object + 0x10).
void func_08A1371C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 sub = object + 0x10u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = sub;
        call_here(rt, ctx, 0x08B34888u);
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = word(rt, object + 0xCu);
        if (ctx.gpr[3] == ctx.gpr[2]) {
            store8(object + 0x40u, ctx.gpr[3]);
        } else {
            ctx.gpr[2] = 2u;
            if (ctx.gpr[3] == 2u) {
                ctx.gpr[4] = object + 0x200u;
                call_here(rt, ctx, 0x08B28C74u);
            }
        }
    }
    ctx.gpr[4] = sub;
    jump(ctx, 0x08B34B24u);
}
// 0x08A1C11C (a0 = the object): classifies 0x08B2D2B4(): 0 gives 2, any other value except 1 gives -1; for 1, calls 0x08B2D2C0()
// and gives 0 when it returns 1, 1 when it returns 5 or 0, and -2 otherwise. The result is returned in v0 and v1.
void func_08A1C11C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08B2D2B4u);
    const u32 first = ctx.gpr[2];
    s32 value;
    if (first == 0u) {
        value = 2;
    } else if (first != 1u) {
        value = -1;
    } else {
        call_here(rt, ctx, 0x08B2D2C0u);
        const u32 second = ctx.gpr[2];
        ctx.gpr[4] = second;
        if (second == 1u) {
            value = 0;
        } else if (second == 5u || second == 0u) {
            value = 1;
        } else {
            value = -2;
        }
    }
    ctx.gpr[2] = static_cast<u32>(value);
    ctx.gpr[3] = static_cast<u32>(value);
}
// 0x08A23838 (a0 = the object): when the pointer at obj+0x58 is set, and the one at obj+0x5C is set, calls 0x08ABB678(p) and
// 0x08ABB5F0(p) with p = that pointer, then clears it. The same for the pointer at obj+0x60. v0 = the last value read.
void func_08A23838(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    ctx.gpr[2] = word(rt, object + 0x58u);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[2] = word(rt, object + 0x5Cu);
        ctx.gpr[4] = ctx.gpr[2];
        if (ctx.gpr[2] != 0u) {
            call_here(rt, ctx, 0x08ABB678u);
            ctx.gpr[4] = word(rt, object + 0x5Cu);
            call_here(rt, ctx, 0x08ABB5F0u);
            put(rt, object + 0x5Cu, 0u);
        }
        ctx.gpr[2] = word(rt, object + 0x60u);
        ctx.gpr[4] = ctx.gpr[2];
        if (ctx.gpr[2] != 0u) {
            call_here(rt, ctx, 0x08ABB678u);
            ctx.gpr[4] = word(rt, object + 0x60u);
            call_here(rt, ctx, 0x08ABB5F0u);
            put(rt, object + 0x60u, 0u);
        }
    }
}
// 0x08A2703C (a0 = the object): status = the result of the callback at obj+0x30 (called with the object) when it is set, else 0.
// Calls 0x08B344E0(object), stores status as a byte at obj+0x2D; when status is nonzero sets the word at obj+0x34 to 1000000.
// Sets the byte at obj+0x2C to 1 and tail-calls 0x08B3457C.
void func_08A2703C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 0u; G[2] = word(rt, G[4] + 0x30u); G[16] = G[4]; if (G[2] != 0u) { call_here(rt, ctx, G[2]); G[17] = G[2]; } G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; store8(G[16] + 0x2Du, G[17]); if (G[17] != 0u) { G[2] = 0xF4240u; put(rt, G[16] + 0x34u, G[2]); G[2] = 1u; store8(G[16] + 0x2Cu, G[2]); } } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
// 0x08A341A4 (a0 = the object): when word(obj+0x14) is set, calls 0x08B2E28C(that). Then builds a 16-byte record at sp:
// (0x08A340DC, word(obj+0x18), 0, word(obj+0x1C)); calls 0x08B2E7DC(sp, sp+8, word(obj+0x20), word(obj+0x1C)) and stores
// its result at obj+0x14 (v0 = that result).
void func_08A341A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = ctx.gpr[4];
    ctx.gpr[2] = word(rt, object + 0x14u);
    ctx.gpr[4] = ctx.gpr[2];
    if (ctx.gpr[2] != 0u) call_here(rt, ctx, 0x08B2E28Cu);
    ctx.gpr[2] = word(rt, object + 0x18u);
    ctx.gpr[7] = word(rt, object + 0x1Cu);
    ctx.gpr[6] = word(rt, object + 0x20u);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = frame.at(8u);
    put(rt, frame.at(0u), 0x08A340DCu);
    put(rt, frame.at(4u), ctx.gpr[2]);
    put(rt, frame.at(0xCu), ctx.gpr[7]);
    put(rt, frame.at(8u), 0u);
    call_here(rt, ctx, 0x08B2E7DCu);
    put(rt, object + 0x14u, ctx.gpr[2]);
}
// 0x08A35594 (a0 = the object): calls 0x08A76ACC(object), stores the word 0x08CCE588 at obj+0, calls 0x08A3AB20(obj+0x14) and
// 0x08A3AB20(obj+0x18), calls 0x08A3A91C(obj+0x1C, obj+0x14), then stores 1.0f at obj+0x24 and 0 at obj+0x20.
void func_08A35594(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 sub = object + 0x14u;
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, object, 0x08CCE588u);
    ctx.gpr[4] = sub;
    call_here(rt, ctx, 0x08A3AB20u);
    ctx.gpr[4] = object + 0x18u;
    call_here(rt, ctx, 0x08A3AB20u);
    ctx.gpr[4] = object + 0x1Cu;
    ctx.gpr[5] = sub;
    call_here(rt, ctx, 0x08A3A91Cu);
    ctx.fpr[0] = std::bit_cast<float>(0x3F800000u);
    put_float(rt, object + 0x24u, ctx.fpr[0]);
    put(rt, object + 0x20u, 0u);
}
// 0x08A3AAB8 (a0 = the object): calls 0x08A76ACC(object), then stores the word 0x08CBB9A0 at obj+0, -1 at obj+0x1C, 1.0f at
// obj+0x20, the byte 1 at obj+0x24, zeros at obj+0x14, obj+0x18, obj+0x28 and the byte at obj+0x2C; calls 0x08A76AA0(obj+0x30),
// then tail-calls 0x08A76AA0(obj+0x34).
void func_08A3AAB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08A76ACCu);
        put(rt, object, 0x08CBB9A0u);
        put(rt, object + 0x1Cu, 0xFFFFFFFFu);
        ctx.fpr[0] = std::bit_cast<float>(0x3F800000u);
        put_float(rt, object + 0x20u, ctx.fpr[0]);
        store8(object + 0x24u, 1u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x28u, 0u);
        store8(object + 0x2Cu, 0u);
        ctx.gpr[4] = object + 0x30u;
        call_here(rt, ctx, 0x08A76AA0u);
        ctx.gpr[4] = object + 0x34u;
    }
    jump(ctx, 0x08A76AA0u);
}
void func_08A3D720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[7] = frame.at(4u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B0B36Cu); G[5] = G[2]; G[4] = G[16]; if (G[2] != 0u) { G[6] = word(rt, frame.at(4u)); G[7] = load8(frame.at(0u)); call_here(rt, ctx, 0x08A44D9Cu); } else { G[5] = 0x08CF6ED8u; G[4] = G[16]; call_here(rt, ctx, 0x08A44960u); } G[2] = G[16]; } G[16] = s0; }
void func_08A3DB74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD13B0u; G[16] = G[4]; G[17] = G[4] + 0x14u; G[4] = word(rt, G[4] + 0x14u); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08A3D718u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x14u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A780B0u); }
void func_08A41348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A4101Cu); G[2] = word(rt, frame.at(0u)); G[5] = 0x08CF6ED8u; G[4] = G[16]; G[6] = 0u; if (G[2] == 0u) call_here(rt, ctx, 0x08A40C14u); else { G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A41258u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[16]; } G[16] = s0; }
void func_08A4DFB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[5]); G[3] = 0u; G[9] = 8u; do { G[6] = load8(G[7]); G[2] = G[7] + 1u; G[7] = G[2]; G[4] = G[6] - 0x30u; G[10] = G[3] << 4; G[2] = G[4] < 0xAu ? 1u : 0u; G[3] = G[6] - 0x61u; G[9] -= 1u; G[3] = G[3] < 6u ? 1u : 0u; put(rt, G[5], G[7]); if (G[2] == 0u) { G[2] = G[6] - 0x41u; G[2] = G[2] < 6u ? 1u : 0u; G[8] = G[6] - 0x37u; G[4] = G[6] - 0x57u; if (G[3] == 0u) { G[4] = 0xFu; if (G[2] != 0u) G[4] = G[8]; } } G[2] = G[4] % 0x10u; G[3] = G[10] | G[2]; } while (G[9] != 0u); G[2] = G[3]; }
void func_08A4E01C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[6] = word(rt, G[5]); G[10] = G[5]; G[3] = 0u; G[7] = 3u; do { G[2] = load8(G[6]); G[5] = G[3] << 3; G[4] = G[3] << 1; G[2] -= 0x30u; G[3] = sext(G[2] % 0x10000u, 16u); G[2] = G[2] < 0xAu ? 1u : 0u; if (G[2] == 0u) G[3] = 0u; G[4] += G[5]; G[2] = G[6] + 1u; G[3] += G[4]; G[7] -= 1u; G[6] = G[2]; put(rt, G[10], G[2]); G[3] %= 0x10000u; } while (G[7] != 0u); G[2] = G[3]; G[9] = 2u; G[3] = G[9]; } }
void func_08A50634(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = load16(G[5] + 4u); bool tail = false; if (G[2] != 0u) { G[2] = word(rt, G[4] + 0xCu); if (G[2] == 0u) { G[2] = word(rt, G[4] + 8u); tail = true; } else { G[2] = load8(G[2] + 8u); put(rt, G[6], G[2]); G[3] = word(rt, G[4] + 0xCu); G[2] = load8(G[3] + 9u); put(rt, G[7], G[2]); return; } } else { G[2] = word(rt, G[4] + 0x10u); if (G[2] == 0u) { G[2] = word(rt, G[4] + 8u); tail = true; } else { G[2] = load8(G[2] + 4u); put(rt, G[6], G[2]); G[3] = word(rt, G[4] + 0x10u); G[2] = load8(G[3] + 5u); put(rt, G[7], G[2]); return; } } if (tail) { G[3] = load8(G[2] + 4u); put(rt, G[6], G[3]); G[2] = word(rt, G[4] + 8u); G[3] = load8(G[2] + 5u); put(rt, G[7], G[3]); } }
void func_08A562F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[4] = 0x08CAF798u; G[16] = word(rt, G[5] + 0x14u); G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[6] = G[17]; G[2] = word(rt, G[3] + 0x128u); G[4] = G[18]; call_here(rt, ctx, G[2]); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A60FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A60D90u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CB01D8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A60BF4u); G[4] = G[17]; if (G[2] != G[17]) { G[5] = word(rt, G[2]); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_08A76D00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x78u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[4] = G[16]; if (G[2] != 0u) G[2] = word(rt, 0x08CDF7CCu); else { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x90u); call_here(rt, ctx, G[2]); G[2] = word(rt, G[2] == 0u ? 0x08CDF804u : 0x08CDF7C8u); } } G[16] = s0; }
void func_08AB370C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); ctx.fpr[0] = 0.0f; G[5] = word(rt, G[4] + 0x2Cu); G[2] = word(rt, G[4] + 0x28u); G[3] = G[5] << 2; G[2] += G[3]; G[3] = word(rt, G[2]); G[16] = G[4]; if (G[3] != 0u) { G[2] = word(rt, G[16] + 0x24u); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = G[3]; if (G[2] != 0u) { G[2] = word(rt, G[3]); G[3] = word(rt, G[2] + 0x54u); call_here(rt, ctx, G[3]); G[5] = word(rt, G[16] + 0x2Cu); } } G[2] = G[5] + 1u; put(rt, G[16] + 0x2Cu, G[2]); } G[16] = s0; }
void func_08ABD724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08ABD78Cu); G[4] = 0u; G[17] = G[3]; G[16] = G[2]; call_here(rt, ctx, 0x08B0E9B8u); G[4] = G[2]; G[2] = G[3] < G[17] ? 1u : 0u; G[5] = G[3]; bool take = false; if (G[2] == 0u) { if (G[3] != G[17]) take = true; else { G[2] = G[4] < G[16] ? 1u : 0u; if (G[2] == 0u) take = true; } } if (take) { G[16] = G[4]; G[17] = G[5]; } G[2] = G[16]; G[3] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08ACBC10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0xA8u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[16] + 0xA4u); while (G[2] != 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B34B2Cu); G[2] = load8(G[16] + 0xA4u); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x20u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B34B24u); }
void func_08AD5834(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0xFFFFFFFFu; G[18] = 0x20u; G[17] = 0u; G[16] = G[4]; do { G[2] = word(rt, G[16] + 0x84u); G[17] += 1u; G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08ADBA04u); put(rt, G[16] + 0x84u, G[19]); } G[16] += 4u; } while (G[17] != G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AD98F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = G[4]; G[4] = G[6]; G[18] = G[5]; G[17] = G[7]; G[16] = G[6]; if (G[2] == 0u) { call_here(rt, ctx, 0x08AE0968u); G[2] %= 2u; G[4] = G[16]; if (G[2] != 0u) { G[5] = G[17]; call_here(rt, ctx, G[18]); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AE0CD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[5] = 0u; G[16] = G[4]; call_here(rt, ctx, 0x08ADDCD4u); if (G[2] != 0u) { G[2] = word(rt, G[2] + 0xD0u); G[7] = G[16]; G[8] = G[17]; G[6] = G[2]; G[4] = 0u; G[5] = 0u; if (G[2] != 0u) call_here(rt, ctx, 0x08AD9A04u); } } G[16] = s0; G[17] = s1; }
void func_08AE0F64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; if (static_cast<std::int32_t>(G[5]) > 0) { G[17] = G[4]; G[16] = G[5]; do { G[4] = word(rt, G[17]); G[5] = G[18]; ctx.fpr[12] = ctx.fpr[20]; G[6] = 0u; G[16] -= 1u; call_here(rt, ctx, 0x08AE0EB0u); G[17] += 4u; } while (G[16] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_08AEEE50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08AEEEF4u); G[6] = G[16]; G[7] = G[17]; G[4] = G[18]; G[8] = 0u; G[9] = 0u; G[10] = 0u; G[5] = 1u; call_here(rt, ctx, 0x08AEED10u); G[4] = G[18]; G[5] = 1u; call_here(rt, ctx, 0x08AEEFD4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AF0910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D41AD0u; G[17] = G[4]; G[3] = word(rt, G[2] + 0x544u); G[16] = 0u; if (static_cast<std::int32_t>(G[3]) > 0) { G[18] = G[2]; G[4] = G[16]; do { G[5] = G[17]; call_here(rt, ctx, 0x08AF07C8u); G[2] = word(rt, G[18] + 0x544u); G[16] += 1u; G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = G[16]; } while (G[2] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AF4294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x50u); G[2] = G[5]; G[5] = word(rt, G[5] + 4u); G[16] = G[4]; if (G[5] == 0u) G[5] = word(rt, G[2] + 8u); if (G[5] != 0u) { G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08B4E648u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B4E734u); } G[2] = G[16]; } G[16] = s0; }
void func_08B09040(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] %= 0x100u; G[7] = 1u; G[6] = word(rt, G[4]) + 0x1A8u; G[8] = word(rt, G[6]); G[2] = G[7]; if (G[8] == 0u) { put(rt, G[6], G[2]); G[2] = 1u; } if (G[8] != 0u) return; G[2] = word(rt, G[4]); put(rt, G[2], G[5]); G[3] = word(rt, G[4]) + 0x1A8u; G[2] = word(rt, G[3]); G[2] ^= 1u; G[2] = G[2] != 0u ? 1u : 0u; if (G[2] != 0u) return; put(rt, G[3], G[2]); G[2] = 1u; }
void func_08B090A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { if (G[5] != 0u) { G[7] = 1u; return; } G[7] = 1u; G[5] = word(rt, G[4]) + 0x1A8u; G[8] = word(rt, G[5]); G[2] = G[7]; if (G[8] == 0u) { put(rt, G[5], G[2]); G[2] = 1u; } if (G[8] != 0u) return; G[2] = word(rt, G[4]); store16(G[2] + 0x3Cu, G[6]); G[3] = word(rt, G[4]) + 0x1A8u; G[2] = word(rt, G[3]); G[2] ^= 1u; G[2] = G[2] != 0u ? 1u : 0u; if (G[2] != 0u) return; put(rt, G[3], G[2]); G[2] = 1u; }
void func_08AFA410(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[8]; G[19] = G[7]; G[18] = G[6]; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08AFA3F0u); G[4] = G[16] + 0x2Cu; G[5] = G[17]; G[6] = G[18]; G[7] = G[19]; G[8] = G[20]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08B5293Cu); }
void func_08B05788(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = sext(load16(G[5] + 0xE4u), 16u); G[3] = G[5]; G[8] = G[4]; if (static_cast<std::int32_t>(G[7]) < 0) { G[7] = word(rt, G[4] + 0x34u); G[2] = G[7] + 1u; put(rt, G[4] + 0x34u, G[2]); G[4] = G[7] << 1; G[5] = G[7] << 3; store16(G[3] + 0xE4u, G[7]); G[3] = G[7] << 5; G[3] -= G[5]; G[2] = word(rt, G[8] + 0x24u); G[4] += G[2]; store16(G[4], G[6]); G[2] = word(rt, G[8] + 0xCu); G[2] += G[3]; G[4] = G[2] + 0xCu; put(rt, G[2] + 0xCu, 0u); put(rt, G[2], 0u); put(rt, G[2] + 4u, 0u); put(rt, G[2] + 8u, 0u); put(rt, G[4] + 8u, 0u); put(rt, G[4] + 4u, 0u); } G[2] = G[7]; }
void func_08B16C5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA0u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[4] = G[2]; G[17] = G[2]; call_here(rt, ctx, 0x08B17A98u); G[3] = word(rt, G[16]); G[5] = G[2]; G[2] = word(rt, G[3] + 0xB0u); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[18] + 0xA8u, G[2]); G[4] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B17AA8u); }
void func_08B171D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD91A0u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 0x19B0u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16] + 0x1984u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16] + 0x1958u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16] + 0x192Cu; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16] + 0x1900u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16] + 0x18D4u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; call_here(rt, ctx, 0x08B17FD8u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B64654u); }
void func_08B174D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = 0x08D6112Cu; call_here(rt, ctx, 0x08B1728Cu); G[2] = word(rt, 0x08D62B40u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B1B99Cu); put(rt, 0x08D62B40u, 0u); } G[2] = word(rt, 0x08D62B3Cu); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B1B99Cu); put(rt, 0x08D62B3Cu, 0u); } } G[16] = s0; G[17] = s1; }
void func_08B238C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[4]); G[2] = word(rt, G[4] + 8u); G[2] = G[7] + G[2]; if (G[7] != G[2]) { G[3] = sext(load8(G[2] - 1u), 8u); G[5] = G[2] - 1u; G[2] = 0x2Fu; G[6] = G[5]; if (G[3] == G[2]) store8(G[5], 0u); else { G[7] = G[5] - G[7]; G[5] = 0u; for (;;) { const bool more = G[5] != G[7]; G[6] -= 1u; if (!more) break; G[3] = sext(load8(G[6]), 8u); G[2] = 0x2Fu; const bool slash = G[3] == G[2]; G[5] += 1u; if (slash) { G[5] = G[6]; store8(G[5], 0u); break; } } } } jump(ctx, 0x08B1CB80u); }
void func_08B2C780(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[5] % 0x10u; G[3] = 0u; if (G[2] != 0u) { G[2] = G[3]; return; } G[2] = word(rt, G[4] + 4u); G[2] = G[5] < G[2] ? 1u : 0u; if (G[2] != 0u) { G[2] = G[3]; return; } G[2] = word(rt, G[4] + 8u); G[2] = G[5] < G[2] ? 1u : 0u; if (G[2] == 0u) { G[2] = G[3]; return; } G[2] = word(rt, G[5]); G[3] = word(rt, G[5] + 4u); G[2] = G[2] < G[3] ? 1u : 0u; G[3] = 0u; if (G[2] == 0u) { G[2] = G[3]; return; } G[4] = word(rt, G[5] + 8u); G[2] = 0xFFFFFFFFu; G[3] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[5] + 0xCu); if (G[2] == G[4]) { G[2] = G[3]; return; } } G[3] = 0u; G[2] = G[3]; }
void func_08B2F70C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[4] + 0x8FCu; G[16] = G[4]; G[4] = G[17]; put(rt, frame.at(0u), G[5]); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); put(rt, frame.at(0xCu), 0u); put(rt, frame.at(0x10u), 0u); put(rt, frame.at(0x14u), 0u); call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[16] + 0x14u); G[4] = frame.at(0u); if (G[2] != 0u) { G[5] = word(rt, G[16] + 0x18u); call_here(rt, ctx, G[2]); } G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); } G[16] = s0; G[17] = s1; }
void func_08B319FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08C7AEF0u); G[3] = G[2]; if (static_cast<std::int32_t>(G[2]) < 0) { G[2] = 0x80410B08u; G[4] = G[3] == G[2] ? 3u : 0u; } else { G[3] = word(rt, frame.at(0u)); G[2] = 1u; G[4] = 1u; if (G[3] != G[2]) { G[2] = 2u; G[4] = 2u; if (G[3] != G[2]) G[4] = G[3] != 0u ? 4u : 0u; } } G[2] = G[4]; } }
void func_08B328E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDA730u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] = 0x2C00u; put(rt, G[16] + 4u, 0u); put(rt, G[16] + 8u, 0u); call_here(rt, ctx, 0x08B318E4u); G[3] = G[16] + 0xCu; store8(G[16] + 0xCu, 0u); put(rt, G[16] + 0x18u, G[2]); store8(G[3] + 8u, 0u); store8(G[3] + 1u, 0u); store8(G[3] + 2u, 0u); store8(G[3] + 3u, 0u); store8(G[3] + 4u, 0u); store8(G[3] + 5u, 0u); store8(G[3] + 6u, 0u); store8(G[3] + 7u, 0u); } G[16] = s0; }
void func_08B3A710(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x80u); G[7] = 0x40u; G[6] = frame.at(0x30u); G[17] = G[5]; G[5] = 1u; G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B3DFD0u); G[5] = G[16]; G[6] = G[17]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B36358u); G[4] = frame.at(0u); G[16] = G[2]; call_here(rt, ctx, 0x08B3E06Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B3E028u); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08B3F360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = word(rt, G[4] + 0x24u); if (G[6] == 0u) { G[2] = 0u; return; } G[2] = load8(G[4] + 0x20u); G[7] = 0u; G[5] = G[4]; G[3] = 0u; if (G[2] != 0u) { G[2] = word(rt, (G[7] << 2) + G[4]); return; } for (;;) { G[3] += 1u; if (G[3] == G[6]) { G[2] = 0u; return; } G[2] = load8(G[5] + 0x21u); G[5] += 1u; if (G[2] == 0u) continue; G[7] = G[3]; if (static_cast<std::int32_t>(G[3]) >= 0) { G[2] = word(rt, (G[7] << 2) + G[4]); return; } G[2] = 0u; return; } }
void func_08B426A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] += 0x8DCu; G[18] = G[7] % 0x100u; G[17] = G[6]; call_here(rt, ctx, 0x08B3EE18u); G[5] = G[2]; G[4] = G[16]; G[6] = G[17]; G[7] = G[18]; G[3] = 0u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B42618u); G[3] = G[2]; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B4D650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = (G[6] << 2) + G[4]; ctx.fpr[1] = float_at(rt, G[6]); G[3] = (G[5] << 2) + G[4]; ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[12]; ctx.fpr[0] = float_at(rt, G[3]); G[2] = ((G[5] + 3u) << 2) + G[4]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; G[5] = ((G[5] + 6u) << 2) + G[4]; put_float(rt, G[3], ctx.fpr[0]); ctx.fpr[0] = float_at(rt, G[6] + 0xCu); ctx.fpr[1] = float_at(rt, G[2]); ctx.fpr[0] = ctx.fpr[12] * ctx.fpr[0]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[2], ctx.fpr[1]); ctx.fpr[2] = float_at(rt, G[6] + 0x18u); ctx.fpr[0] = float_at(rt, G[5]); ctx.fpr[12] = ctx.fpr[12] * ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[12]; put_float(rt, G[5], ctx.fpr[0]); }
void func_08B5314C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = load16(G[4] + 4u); G[16] = G[4]; if (static_cast<std::int32_t>(G[2]) > 0) { G[18] = 0u; G[17] = G[4] + 0x20u; do { G[5] = word(rt, G[16] + 0x1Cu); G[4] = G[17]; G[18] += 1u; G[5] = G[16] - G[5]; call_here(rt, ctx, 0x08B52F58u); G[2] = load16(G[16] + 4u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[17] += 0x20u; } while (G[2] != 0u); } put(rt, G[16] + 0x1Cu, G[16]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B5E1DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; put(rt, G[4], 0u); call_here(rt, ctx, 0x08B5DE48u); call_here(rt, ctx, 0x08C7A888u); put(rt, 0x08D6E134u, G[2]); G[5] = 1u; G[4] = word(rt, 0x08D6E120u); call_here(rt, ctx, 0x08B6085Cu); G[2] = word(rt, 0x08D6E120u); G[4] = word(rt, 0x08D6E134u); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08C7A8A8u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B64F08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDC170u; G[17] = G[4]; put(rt, G[4], G[2]); G[4] += 8u; call_here(rt, ctx, 0x08B61BC8u); G[2] = load8(G[17] + 0xCu); if (G[2] != 0u) { G[4] = word(rt, G[17] + 0x18u); if (G[4] != 0u) call_here(rt, ctx, 0x08B61FC0u); } G[4] = G[17]; call_here(rt, ctx, 0x08B5C280u); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_08B6594C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5] + 0x6Cu; G[18] = G[5]; G[5] = G[16]; G[17] = G[6]; G[19] = G[4]; call_here(rt, ctx, 0x08B5C450u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B5D1E0u); G[4] = G[18]; G[5] = 1u; call_here(rt, ctx, 0x08B6534Cu); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08B82EC4 (a0 = an index, a1 / a2 = two unsigned bounds; v0 = a state word): with the index above 3, or either bound above 0x8000, the answer is
// the constant 0x80440010 (index out of range) or 0x8044000A; otherwise the entry of the table at 0x08D740EC indexed by a0 is passed to
// 0x08C7ABD0 and its result is the answer.
void func_08B82EC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4], first_bound = ctx.gpr[5], second_bound = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 result = 0x80440010u;
    if (index < 4u) {
        result = 0x8044000Au;
        if (first_bound <= 0x8000u && second_bound <= 0x8000u) result = call_set(rt, ctx, 0x08C7ABD0u, {word(rt, 0x08D740ECu + 4u * index)});
    }
    ctx.gpr[2] = result;
}
// 0x08B82F94 (a0 = an index, a1 / a2 = two unsigned bounds; v0 = a state word): with the index above 3, or either bound above 0x8000, the answer is
// the constant 0x80440010 (index out of range) or 0x8044000A; otherwise the entry of the table at 0x08D740EC indexed by a0 is passed to
// 0x08C7ABA8 and its result is the answer.
void func_08B82F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4], first_bound = ctx.gpr[5], second_bound = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 result = 0x80440010u;
    if (index < 4u) {
        result = 0x8044000Au;
        if (first_bound <= 0x8000u && second_bound <= 0x8000u) result = call_set(rt, ctx, 0x08C7ABA8u, {word(rt, 0x08D740ECu + 4u * index)});
    }
    ctx.gpr[2] = result;
}
void func_08B85860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x14u; G[4] = 0x08C97BA4u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A6A23Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; }
void func_08B88374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBAF98u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 0x34u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x30u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x2Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x28u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x24u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x20u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A780B0u); }
void func_08B92A3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[1] = float_at(rt, G[5]); G[6] = word(rt, G[5] + 4u); G[3] = G[4] - 8u; for (;;) { ctx.fpr[0] = float_at(rt, G[3]); if (ctx.fpr[1] < ctx.fpr[0]) { G[5] = word(rt, G[3] + 4u); G[2] = word(rt, G[3]); } else if (ctx.fpr[0] < ctx.fpr[1]) { put_float(rt, G[4], ctx.fpr[1]); break; } else { G[5] = word(rt, G[3] + 4u); G[2] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; if (G[2] == 0u) { put_float(rt, G[4], ctx.fpr[1]); break; } G[2] = word(rt, G[3]); } put(rt, G[4] + 4u, G[5]); put(rt, G[4], G[2]); G[4] = G[3]; G[3] -= 8u; } put(rt, G[4] + 4u, G[6]); }
void func_08BA6000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[2] = load16(G[4] + 0xEu) % 2u; G[16] = G[4]; if (G[2] != 0u) G[2] = word(rt, G[4] + 0x68u); else { call_here(rt, ctx, 0x08AF802Cu); G[4] = G[2]; call_here(rt, ctx, G[17]); G[5] = G[2]; G[4] = G[16]; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08AF7FF8u); }
void func_08BAC3C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[12] = G[5]; G[10] = G[6]; if (G[5] != G[4]) { G[9] = G[4]; G[11] = G[4]; do { G[2] = word(rt, G[10]); G[3] = word(rt, G[10] + 4u); G[4] = word(rt, G[10] + 8u); G[5] = word(rt, G[10] + 0xCu); G[6] = word(rt, G[10] + 0x10u); G[7] = word(rt, G[10] + 0x14u); G[8] = word(rt, G[10] + 0x18u); put(rt, G[9], G[2]); put(rt, G[9] + 4u, G[3]); put(rt, G[9] + 8u, G[4]); put(rt, G[9] + 0xCu, G[5]); put(rt, G[9] + 0x10u, G[6]); put(rt, G[9] + 0x14u, G[7]); put(rt, G[9] + 0x18u, G[8]); G[2] = load8(G[10] + 0x1Cu); store8(G[9] + 0x1Cu, G[2]); G[9] = G[11] + 0x20u; G[11] = G[9]; } while (G[12] != G[9]); } }
void func_08BBA77C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[13] = G[5]; G[11] = G[6]; if (G[5] != G[4]) { G[10] = G[4]; G[12] = G[4]; do { G[3] = word(rt, G[11]); G[4] = word(rt, G[11] + 4u); G[5] = word(rt, G[11] + 8u); G[6] = word(rt, G[11] + 0xCu); G[7] = word(rt, G[11] + 0x10u); G[8] = word(rt, G[11] + 0x14u); G[9] = word(rt, G[11] + 0x18u); G[2] = word(rt, G[11] + 0x1Cu); put(rt, G[10], G[3]); put(rt, G[10] + 0x1Cu, G[2]); put(rt, G[10] + 4u, G[4]); put(rt, G[10] + 8u, G[5]); put(rt, G[10] + 0xCu, G[6]); put(rt, G[10] + 0x10u, G[7]); put(rt, G[10] + 0x14u, G[8]); put(rt, G[10] + 0x18u, G[9]); G[10] = G[12] + 0x20u; G[12] = G[10]; } while (G[13] != G[10]); } }
void func_08C49E50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = G[4]; G[11] = G[5]; G[9] = G[6]; if (G[4] != G[5]) for (;;) { G[6] = G[8]; if (G[9] != 0u) { G[7] = G[9]; G[10] = G[8] + 0x50u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[10]); G[2] = word(rt, G[6]); put(rt, G[7], G[2]); } G[8] += 0x54u; G[9] += 0x54u; if (G[11] == G[8]) break; } G[2] = G[9]; }
// 0x08C4F62C (a0 = the source object, a1 = a one-byte result, a2 = the growable array): clears the byte at a1, then appends the word at a0 + 8 to
// the array: with the current element (a2 + 4) equal to the end (a2 + 8) the append goes through 0x08C4F48C(array, current, sp, value) with the
// value twice in an 8-byte slot on the frame; otherwise the word and a copy of it are stored at the current element (before it and at +4) and the
// array's current pointer becomes either that element + 8, or 8 when the element is null (the branch-likely's delay slot adds 8 to the null).
void func_08C4F62C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], appended = ctx.gpr[5], array = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 value = word(rt, object + 0x8u);
    const u32 slot = frame.at(0u);
    store8(appended, 0u);
    const u32 current = word(rt, array + 0x4u), end = word(rt, array + 0x8u);
    put(rt, slot, value);
    put(rt, slot + 0x4u, value);
    if (current == end) {
        call_set(rt, ctx, 0x08C4F48Cu, {array, current, slot, value});
        return;
    }
    u32 next;
    if (current == 0u) {
        next = current + 0x8u;
    } else {
        put(rt, current + 0x4u, value);
        put(rt, current, value);
        next = word(rt, array + 0x4u) + 0x8u;
    }
    put(rt, array + 0x4u, next);
    // the asm returns with v0 still holding the array's end word
    ctx.gpr[2] = end;
}
void func_08C66D44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[10] = G[8]; G[7] = sext(G[7] % 0x100u, 8u); G[11] = G[9]; G[8] = 0x4Cu; G[2] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[5] = frame.at(8u); store8(frame.at(0xCu), G[2]); put(rt, frame.at(8u), G[3]); call_here(rt, ctx, 0x08C66844u); G[16] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[16]; G[17] = word(rt, frame.at(4u)); G[3] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08C6843C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[10] = G[8]; G[7] = sext(G[7] % 0x100u, 8u); G[11] = G[9]; G[8] = 0u; G[2] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[5] = frame.at(8u); store8(frame.at(0xCu), G[2]); put(rt, frame.at(8u), G[3]); call_here(rt, ctx, 0x08C67F3Cu); G[16] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[16]; G[17] = word(rt, frame.at(4u)); G[3] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08C6FF80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 4u; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B65660u); G[2] = 0x08CDBDA8u; put(rt, G[17] + 4u, G[2]); G[2] = 0x08CDBD94u; store8(G[16] + 0x74u, 0u); put(rt, G[16] + 0x84u, 0u); put(rt, G[17], G[2]); put(rt, G[16] + 0x70u, 0u); store8(G[16] + 0x75u, 0u); put(rt, G[16] + 0x78u, 0u); put(rt, G[16] + 0x7Cu, 0u); put(rt, G[16] + 0x80u, 0u); } G[16] = s0; G[17] = s1; }
void func_08C74B00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D77498u; G[16] = G[4]; G[4] += 8u; G[17] = G[5]; G[5] = 0xFFFFFFFFu; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = G[17]; tail = static_cast<std::int32_t>(G[2]) <= 0; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08C74884u); }
void func_08C76AFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = load8(G[4] + 0x80u); G[16] = G[4]; if (G[2] != 0u) { G[2] = word(rt, G[4] + 0x78u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); put(rt, G[16] + 0x78u, 0u); store8(G[16] + 0x80u, 0u); } G[2] = word(rt, G[16] + 0x94u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); put(rt, G[16] + 0xA0u, 0u); put(rt, G[16] + 0x94u, 0u); put(rt, G[16] + 0x98u, 0u); put(rt, G[16] + 0x9Cu, 0u); } G[16] = s0; }
void func_08C7978C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[5]); G[5] = word(rt, G[5] + 0xCu); G[3] = word(rt, G[2] - 0xCu); put(rt, G[4], G[2]); G[4] += 8u; G[3] = G[16] + G[3]; put(rt, G[3], G[5]); call_here(rt, ctx, 0x08C786B4u); G[2] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); G[3] = word(rt, G[2] - 0xCu); put(rt, G[16], G[2]); G[3] = G[16] + G[3]; put(rt, G[16] + 4u, 0u); put(rt, G[3], G[4]); } G[16] = s0; G[17] = s1; }
void func_08C7A688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x24u); G[5] = word(rt, G[5] + 0x20u); G[2] = word(rt, G[3] - 0xCu); put(rt, G[4], G[3]); G[2] = G[4] + G[2]; put(rt, G[2], G[5]); G[4] += 0xCu; put(rt, G[16] + 8u, G[6]); call_here(rt, ctx, 0x08C786B4u); G[4] = G[16]; G[5] = G[17] + 4u; call_here(rt, ctx, 0x08C553B0u); } G[16] = s0; G[17] = s1; G[18] = s2; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_191
} // namespace gt::game

#define HOT191(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_191::name, gt::ReturnKind::kind)
HOT191(0x08B85A28u, func_08B85A28, Word);
HOT191(0x08C02760u, func_08C02760, Word);
HOT191(0x08C0282Cu, func_08C0282C, Word);
HOT191(0x08C067F4u, func_08C067F4, Word);
HOT191(0x08C068C0u, func_08C068C0, Word);
HOT191(0x08C123F0u, func_08C123F0, Word);
HOT191(0x08C1251Cu, func_08C1251C, Word);
HOT191(0x08C25104u, func_08C25104, Word);
HOT191(0x08C30D44u, func_08C30D44, Word);
HOT191(0x0886FAF8u, func_0886FAF8, Word);
HOT191(0x0886FE50u, func_0886FE50, Word);
HOT191(0x0886FFFCu, func_0886FFFC, Word);
HOT191(0x088701A8u, func_088701A8, Word);
HOT191(0x08880980u, func_08880980, Word);
HOT191(0x08BBB0DCu, func_08BBB0DC, Word);
HOT191(0x08B9FEE4u, func_08B9FEE4, Word);
HOT191(0x08BA029Cu, func_08BA029C, Word);
HOT191(0x08BA3824u, func_08BA3824, Word);
HOT191(0x08BBA134u, func_08BBA134, Word);
HOT191(0x08BBA268u, func_08BBA268, Word);
HOT191(0x08A81838u, func_08A81838, Word);
HOT191(0x08A81E4Cu, func_08A81E4C, Word);
HOT191(0x08A82014u, func_08A82014, Word);
HOT191(0x08A9AC60u, func_08A9AC60, Word);
HOT191(0x08A69144u, func_08A69144, Word);
HOT191(0x08AB2F70u, func_08AB2F70, Word);
HOT191(0x08AB5A68u, func_08AB5A68, Word);
HOT191(0x08AB63ACu, func_08AB63AC, Word);
HOT191(0x08996250u, func_08996250, Word);
HOT191(0x089D75D8u, func_089D75D8, Word);
HOT191(0x089D7640u, func_089D7640, Word);
HOT191(0x089D8BB8u, func_089D8BB8, Word);
HOT191(0x0887E290u, func_0887E290, Word);
HOT191(0x0887E2F8u, func_0887E2F8, Word);
HOT191(0x0887E360u, func_0887E360, Word);
HOT191(0x0887E3C8u, func_0887E3C8, Word);
// HOT191(0x0892B974u, func_0892B974, Word);  // no comparable synthetic case yet
// HOT191(0x089DA558u, func_089DA558, Float);  // no comparable synthetic case yet
// HOT191(0x089DA768u, func_089DA768, Float);  // no comparable synthetic case yet
HOT191(0x089DA7D0u, func_089DA7D0, Float);
HOT191(0x08C3FE50u, func_08C3FE50, Word);
HOT191(0x08C40D84u, func_08C40D84, Word);
// HOT191(0x08B89238u, func_08B89238, Word);  // no comparable synthetic case yet
HOT191(0x08C0D9E0u, func_08C0D9E0, Word);
HOT191(0x08B08D84u, func_08B08D84, Word);
HOT191(0x08B08EB4u, func_08B08EB4, Word);
HOT191(0x089F7CB4u, func_089F7CB4, Word);
HOT191(0x089F7EFCu, func_089F7EFC, Word);
HOT191(0x089EFEB4u, func_089EFEB4, Word);
HOT191(0x089F0054u, func_089F0054, Word);
// HOT191(0x088EEEB8u, func_088EEEB8, Word);  // no comparable synthetic case yet
HOT191(0x088EF0A8u, func_088EF0A8, Word);
// HOT191(0x0885E430u, func_0885E430, Word);  // no comparable synthetic case yet
// HOT191(0x08869D70u, func_08869D70, Word);  // no comparable synthetic case yet
HOT191(0x08875658u, func_08875658, Word);
HOT191(0x0887E9B4u, func_0887E9B4, Word);
// HOT191(0x08885E48u, func_08885E48, Word);  // no comparable synthetic case yet
HOT191(0x08894E24u, func_08894E24, Word);
HOT191(0x088984E4u, func_088984E4, Word);
HOT191(0x08899AB0u, func_08899AB0, Word);
HOT191(0x088A5D50u, func_088A5D50, Word);
HOT191(0x088AFB3Cu, func_088AFB3C, Word);
HOT191(0x088D4508u, func_088D4508, Word);
HOT191(0x088D6294u, func_088D6294, Word);
HOT191(0x088D6AD0u, func_088D6AD0, Word);
HOT191(0x088D6D58u, func_088D6D58, Word);
HOT191(0x088E0C50u, func_088E0C50, Word);
HOT191(0x088E65E0u, func_088E65E0, Word);
HOT191(0x088E855Cu, func_088E855C, DoubleWord);
HOT191(0x088EC3C4u, func_088EC3C4, Word);
HOT191(0x088FB2D0u, func_088FB2D0, Word);
HOT191(0x0891635Cu, func_0891635C, Word);
HOT191(0x08920064u, func_08920064, Word);
HOT191(0x08938AA4u, func_08938AA4, Word);
HOT191(0x08939D50u, func_08939D50, Word);
HOT191(0x08968770u, func_08968770, Word);
HOT191(0x08989060u, func_08989060, Word);
HOT191(0x0898952Cu, func_0898952C, Word);
HOT191(0x089A7E14u, func_089A7E14, Word);
// HOT191(0x089BF568u, func_089BF568, Word);  // no comparable synthetic case yet
HOT191(0x089C4BB0u, func_089C4BB0, Word);
HOT191(0x089CD910u, func_089CD910, Float);
HOT191(0x089EDEDCu, func_089EDEDC, Word);
HOT191(0x08A0D51Cu, func_08A0D51C, Word);
HOT191(0x08A1371Cu, func_08A1371C, Word);
HOT191(0x08A1C11Cu, func_08A1C11C, Word);
HOT191(0x08A23838u, func_08A23838, Word);
// HOT191(0x08A2703Cu, func_08A2703C, Word);  // no comparable synthetic case yet
HOT191(0x08A341A4u, func_08A341A4, Word);
HOT191(0x08A35594u, func_08A35594, Word);
HOT191(0x08A3AAB8u, func_08A3AAB8, Word);
HOT191(0x08A3D720u, func_08A3D720, Word);
// HOT191(0x08A3DB74u, func_08A3DB74, Word);  // no comparable synthetic case yet
HOT191(0x08A41348u, func_08A41348, Word);
HOT191(0x08A4DFB4u, func_08A4DFB4, Word);
HOT191(0x08A4E01Cu, func_08A4E01C, DoubleWord);
HOT191(0x08A50634u, func_08A50634, Word);
// HOT191(0x08A562F0u, func_08A562F0, Word);  // no comparable synthetic case yet
// HOT191(0x08A60FB0u, func_08A60FB0, Word);  // no comparable synthetic case yet
HOT191(0x08A76D00u, func_08A76D00, Word);
HOT191(0x08AB370Cu, func_08AB370C, Word);
HOT191(0x08ABD724u, func_08ABD724, DoubleWord);
HOT191(0x08ACBC10u, func_08ACBC10, Word);
HOT191(0x08AD5834u, func_08AD5834, Word);
HOT191(0x08AD98F0u, func_08AD98F0, Word);
HOT191(0x08AE0CD8u, func_08AE0CD8, Word);
HOT191(0x08AE0F64u, func_08AE0F64, Word);
// HOT191(0x08AEEE50u, func_08AEEE50, Word);  // no comparable synthetic case yet
// HOT191(0x08AF0910u, func_08AF0910, Word);  // no comparable synthetic case yet
// HOT191(0x08AF4294u, func_08AF4294, Word);  // no comparable synthetic case yet
HOT191(0x08B09040u, func_08B09040, Word);
HOT191(0x08B090A8u, func_08B090A8, Word);
HOT191(0x08AFA410u, func_08AFA410, Word);
HOT191(0x08B05788u, func_08B05788, Word);
HOT191(0x08B16C5Cu, func_08B16C5C, Word);
HOT191(0x08B171D8u, func_08B171D8, Word);
// HOT191(0x08B174D4u, func_08B174D4, Word);  // no comparable synthetic case yet
HOT191(0x08B238C0u, func_08B238C0, Word);
HOT191(0x08B2C780u, func_08B2C780, Word);
HOT191(0x08B2F70Cu, func_08B2F70C, Word);
// HOT191(0x08B319FCu, func_08B319FC, Word);  // no comparable synthetic case yet
HOT191(0x08B328E8u, func_08B328E8, Word);
HOT191(0x08B3A710u, func_08B3A710, Word);
HOT191(0x08B3F360u, func_08B3F360, Word);
HOT191(0x08B426A8u, func_08B426A8, Word);
HOT191(0x08B4D650u, func_08B4D650, Word);
HOT191(0x08B5314Cu, func_08B5314C, Word);
HOT191(0x08B5E1DCu, func_08B5E1DC, Word);
HOT191(0x08B64F08u, func_08B64F08, Word);
// HOT191(0x08B6594Cu, func_08B6594C, Word);  // no comparable synthetic case yet
HOT191(0x08B82EC4u, func_08B82EC4, Word);
HOT191(0x08B82F94u, func_08B82F94, Word);
// HOT191(0x08B85860u, func_08B85860, Word);  // no comparable synthetic case yet
HOT191(0x08B88374u, func_08B88374, Word);
HOT191(0x08B92A3Cu, func_08B92A3C, Word);
HOT191(0x08BA6000u, func_08BA6000, Word);
HOT191(0x08BAC3C0u, func_08BAC3C0, Word);
HOT191(0x08BBA77Cu, func_08BBA77C, Word);
HOT191(0x08C49E50u, func_08C49E50, Word);
HOT191(0x08C4F62Cu, func_08C4F62C, Word);
// HOT191(0x08C66D44u, func_08C66D44, DoubleWord);  // no comparable synthetic case yet
// HOT191(0x08C6843Cu, func_08C6843C, DoubleWord);  // no comparable synthetic case yet
HOT191(0x08C6FF80u, func_08C6FF80, Word);
HOT191(0x08C74B00u, func_08C74B00, Word);
HOT191(0x08C76AFCu, func_08C76AFC, Word);
// HOT191(0x08C7978Cu, func_08C7978C, Word);  // no comparable synthetic case yet
// HOT191(0x08C7A688u, func_08C7A688, Word);  // no comparable synthetic case yet
