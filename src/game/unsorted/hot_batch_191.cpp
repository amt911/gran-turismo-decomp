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
void func_088FB2D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = 0u; if (static_cast<std::int32_t>(G[6]) < 3) { G[2] = G[6] << 2; G[4] += G[2]; G[5] += G[2]; G[2] = 3u; do { ctx.fpr[1] = float_at(rt, G[5]); ctx.fpr[0] = float_at(rt, G[4]); G[3] <<= 2; if (ctx.fpr[1] < ctx.fpr[0]) G[3] |= 1u; else { ctx.fpr[0] = float_at(rt, G[4] + 0xCu); if (ctx.fpr[0] < ctx.fpr[1]) G[3] |= 2u; } G[6] += 1u; G[5] += 4u; G[4] += 4u; } while (G[6] != G[2]); } G[2] = G[3]; }
void func_0891635C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x38u; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[2] = G[16] + 0x28u; ctx.fpr[1] = float_at(rt, G[17]); G[4] = G[18]; put_float(rt, G[16] + 0x28u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[17] + 4u); put_float(rt, G[2] + 4u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[17] + 8u); put_float(rt, G[2] + 8u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[17] + 0xCu); put_float(rt, G[2] + 0xCu, ctx.fpr[0]); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
void func_08920064(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; G[17] = G[5]; G[5] = G[6]; G[16] = G[6]; if (static_cast<std::int32_t>(G[6]) >= 0) { call_here(rt, ctx, 0x088DC90Cu); G[3] = 1u; G[4] = G[17]; G[5] = G[16]; tail = G[2] == G[3]; } if (!tail) G[2] = 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x088DCD90u); }
void func_08938AA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, G[4] + 4u, G[5]); G[6] = G[4]; G[4] = G[5] + 0x10u; G[3] = word(rt, G[5] + 8u); put(rt, G[6] + 0xCu, G[4]); G[2] = G[3] << 3; G[7] = G[2] + G[4]; G[2] = load16(G[5] + 4u); G[8] = G[7] + 8u; G[2] %= 2u; G[9] = G[7] + 0x208u; if (G[2] != 0u) { put(rt, G[6] + 0x14u, G[8]); put(rt, G[6] + 0x18u, G[9]); put(rt, G[6] + 0x10u, G[7]); G[2] = word(rt, G[7]); G[2] = G[7] + G[2]; G[3] = G[2] + 8u; put(rt, G[6] + 0x1Cu, G[2]); put(rt, G[6] + 0x20u, G[3]); G[3] = word(rt, G[2]); G[2] += G[3]; put(rt, G[6] + 0x24u, G[2]); } else put(rt, G[6] + 0x24u, G[7]); }
void func_08939D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 4u); G[16] = G[4]; bool ok = false; if (G[2] == 0u) { call_here(rt, ctx, 0x08939178u); put(rt, G[16] + 4u, G[2]); if (G[2] != 0u) { G[3] = word(rt, G[2]); G[2] = 0x54535447u; G[4] = G[16]; if (G[3] == G[2]) { call_here(rt, ctx, 0x08939AE8u); G[4] = G[16]; call_here(rt, ctx, 0x08939BC0u); ok = true; } } } G[2] = ok ? 1u : 0u; } G[16] = s0; }
// 0x08968770: walks the chain 0x08965BCC() returns while the word at +0xE0 of a node has bit 0x1000 set, and returns
// the first node without it (0 when the chain ends).
void func_08968770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 node = call_set(rt, ctx, 0x08965BCCu, {ctx.gpr[4]});
    while (node != 0u && (word(rt, node + 0xE0u) & 0x1000u) != 0u) node = call_set(rt, ctx, 0x08965BCCu, {ctx.gpr[4]});
    ctx.gpr[2] = node;
}
void func_08989060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4] + 0xF0u; put(rt, frame.at(0x14u), bits_of(f21)); ctx.fpr[21] = ctx.fpr[13]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x0896ABF4u); G[2] = 1u; ctx.fpr[0] = float_at(rt, G[16] + 0x44u); ctx.fpr[1] = float_at(rt, G[16] + 0x40u); store8(G[16] + 0xC4u, G[2]); ctx.fpr[21] = ctx.fpr[21] * ctx.fpr[0]; ctx.fpr[20] = ctx.fpr[20] * ctx.fpr[1]; put_float(rt, G[16] + 0xC0u, ctx.fpr[21]); put_float(rt, G[16] + 0xBCu, ctx.fpr[20]); put_float(rt, G[16] + 0x40u, ctx.fpr[20]); put_float(rt, G[16] + 0x44u, ctx.fpr[21]); } G[16] = s0; ctx.fpr[20] = f20; ctx.fpr[21] = f21; }
void func_0898952C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0xF0u; G[2] = G[4]; G[4] = 0x08CA39B4u; put(rt, G[18] + 0xACu, 0u); G[16] = word(rt, G[2] + 0x1E0u); G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089CC2C4u); G[2] = 1u; store8(G[18] + 0xC4u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089A7E14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x089A717Cu); G[5] = G[17]; if (G[2] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x089A7C80u); G[17] = 2u; for (;;) { G[4] = G[16]; call_here(rt, ctx, 0x089A6EA4u); if (G[2] != G[17]) break; call_here(rt, ctx, 0x08B1A844u); G[4] = 1u; call_here(rt, ctx, 0x089C4558u); } } } G[16] = s0; G[17] = s1; }
void func_089BF568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x2B0u; G[16] = G[4]; G[4] = G[17]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B344E0u); ctx.fpr[12] = ctx.fpr[20]; G[2] = word(rt, G[16] + 0x264u); put_float(rt, G[16] + 0x244u, ctx.fpr[20]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x6Cu); call_here(rt, ctx, G[3]); } G[4] = G[17]; } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x08B3457Cu); }
void func_089C4BB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = word(rt, G[4] + 0x44u); G[18] = G[4]; while (G[17] != 0u) { G[16] = word(rt, G[17] + 0xCu); while (G[16] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x089C4BB0u); G[16] = word(rt, G[16] + 0x54u); } G[17] = word(rt, G[17] + 0x18u); } G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A7D24Cu); }
void func_089CD910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[5] = 0u; G[16] = G[4]; G[6] = 0u; G[7] = frame.at(0u); G[2] = word(rt, G[4] + 0x120u); G[8] = 0u; if (G[2] != 0u) { G[5] = 0u; G[6] = 0u; G[7] = 0u; G[8] = frame.at(0u); } call_here(rt, ctx, 0x0896A35Cu); ctx.fpr[0] = float_at(rt, G[16] + 0x124u); G[1] = 0xC0000000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[2] = float_at(rt, frame.at(0u)); ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[2] + ctx.fpr[0]; } G[16] = s0; }
void func_089EDEDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 1u; G[5] -= 1u; store8(G[4] + 0xA68u, G[2]); G[2] = G[4] + 0x268u; if (static_cast<std::int32_t>(G[5]) > 0) { G[3] = G[2]; G[6] = G[4]; G[7] = 0u; do { G[2] = G[3] + 8u; ctx.fpr[3] = float_at(rt, G[3] + 4u); ctx.fpr[0] = float_at(rt, G[3] + 8u); ctx.fpr[2] = float_at(rt, G[3]); ctx.fpr[1] = float_at(rt, G[2] + 4u); G[7] += 1u; ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[2]; ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[3]; G[3] = G[2]; ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[0]; ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; ctx.fpr[0] = __builtin_sqrtf(ctx.fpr[0]); put_float(rt, G[6] + 0xA6Cu, ctx.fpr[0]); G[6] += 4u; } while (G[5] != G[7]); } store8(G[4] + 0xA68u, 0u); }
void func_08A0D51C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[17] = G[6]; G[16] = G[4]; G[19] = G[8]; G[18] = G[7]; call_here(rt, ctx, 0x08A0D4B0u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08A0D4D4u); G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x08A0D4F8u); G[4] = G[16]; G[5] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08A0D024u); }
void func_08A1371C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x10u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[2] = 1u; G[3] = word(rt, G[16] + 0xCu); if (G[3] == G[2]) { G[2] = 2u; store8(G[16] + 0x40u, G[3]); } else { G[2] = 2u; if (G[3] == G[2]) { G[4] = G[16] + 0x200u; call_here(rt, ctx, 0x08B28C74u); } } G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B34B24u); }
void func_08A1C11C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B2D2B4u); G[16] = G[2]; G[3] = 2u; if (G[2] != 0u) { G[2] = 1u; G[3] = 0xFFFFFFFFu; if (G[16] == G[2]) { call_here(rt, ctx, 0x08B2D2C0u); G[4] = G[2]; G[3] = 0u; if (G[2] != G[16]) { G[2] = 5u; G[3] = 1u; if (G[4] != G[2] && G[4] != 0u) G[3] = 0xFFFFFFFEu; } } } G[2] = G[3]; } G[16] = s0; }
void func_08A23838(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 0x58u); G[16] = G[4]; if (G[2] != 0u) { G[2] = word(rt, G[4] + 0x5Cu); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08ABB678u); G[4] = word(rt, G[16] + 0x5Cu); call_here(rt, ctx, 0x08ABB5F0u); put(rt, G[16] + 0x5Cu, 0u); } G[2] = word(rt, G[16] + 0x60u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08ABB678u); G[4] = word(rt, G[16] + 0x60u); call_here(rt, ctx, 0x08ABB5F0u); put(rt, G[16] + 0x60u, 0u); } } } G[16] = s0; }
void func_08A2703C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 0u; G[2] = word(rt, G[4] + 0x30u); G[16] = G[4]; if (G[2] != 0u) { call_here(rt, ctx, G[2]); G[17] = G[2]; } G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; store8(G[16] + 0x2Du, G[17]); if (G[17] != 0u) { G[2] = 0xF4240u; put(rt, G[16] + 0x34u, G[2]); G[2] = 1u; store8(G[16] + 0x2Cu, G[2]); } } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
void func_08A341A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = word(rt, G[4] + 0x14u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B2E28Cu); G[2] = word(rt, G[16] + 0x18u); G[7] = word(rt, G[16] + 0x1Cu); G[6] = word(rt, G[16] + 0x20u); G[4] = frame.at(0u); G[5] = frame.at(8u); G[3] = 0x08A340DCu; put(rt, frame.at(0u), G[3]); put(rt, frame.at(4u), G[2]); put(rt, frame.at(0xCu), G[7]); put(rt, frame.at(8u), 0u); call_here(rt, ctx, 0x08B2E7DCu); put(rt, G[16] + 0x14u, G[2]); } G[16] = s0; }
void func_08A35594(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[17] = G[16] + 0x14u; G[2] = 0x08CCE588u; put(rt, G[16], G[2]); G[4] = G[17]; call_here(rt, ctx, 0x08A3AB20u); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08A3AB20u); G[5] = G[17]; G[4] = G[16] + 0x1Cu; call_here(rt, ctx, 0x08A3A91Cu); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[16] + 0x24u, ctx.fpr[0]); put(rt, G[16] + 0x20u, 0u); } G[16] = s0; G[17] = s1; }
void func_08A3AAB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBB9A0u; put(rt, G[16], G[2]); G[2] = 0xFFFFFFFFu; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put(rt, G[16] + 0x1Cu, G[2]); G[2] = 1u; G[4] = G[16] + 0x30u; put_float(rt, G[16] + 0x20u, ctx.fpr[0]); store8(G[16] + 0x24u, G[2]); put(rt, G[16] + 0x14u, 0u); put(rt, G[16] + 0x18u, 0u); put(rt, G[16] + 0x28u, 0u); store8(G[16] + 0x2Cu, 0u); call_here(rt, ctx, 0x08A76AA0u); G[4] = G[16] + 0x34u; } G[16] = s0; jump(ctx, 0x08A76AA0u); }
// 0x08A3D720 (a0 = the object, a1 and a2 = two arguments): calls 0x08B0B36C(a1, a2, sp, sp+4). A nonzero result goes to
// 0x08A44D9C(object, result, the word at sp+4, the byte at sp); zero goes to 0x08A44960(object, 0x08CF6ED8). Returns the object.
void func_08A3D720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    G[16] = object;
    const u32 found = call_set(rt, ctx, 0x08B0B36Cu, {G[5], G[6], frame.at(0u), frame.at(4u)});
    if (found != 0u) {
        call_set(rt, ctx, 0x08A44D9Cu, {object, found, word(rt, frame.at(4u)), load8(frame.at(0u))});
    } else {
        call_set(rt, ctx, 0x08A44960u, {object, 0x08CF6ED8u});
    }
    G[2] = object;
}
// 0x08A3DB74 (a0 = the object): sets its first word to 0x08CD13B0 and calls 0x08A3D718 with its +0x14 word. When the link at
// +0x14 +4 is set, its vtable's first method is called with (link, the +0x14 word); the link and the +0x14 word are then cleared.
// Tail-calls 0x08A780B0(object).
void func_08A3DB74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD13B0u; G[16] = G[4]; G[17] = G[4] + 0x14u; G[4] = word(rt, G[4] + 0x14u); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08A3D718u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x14u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A780B0u); }
// 0x08A41348 (a0 = the object, a1 = a pointer-sized argument): calls 0x08A4101C(sp), which fills the word at sp. A zero result calls
// 0x08A40C14(object, 0x08CF6ED8, 0); otherwise 0x08A41258(object, result, 0). Then 0x08A5B9EC(sp). Returns the object.
void func_08A41348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    G[16] = object;
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A4101Cu);
    const u32 result = word(rt, frame.at(0u));
    G[5] = 0x08CF6ED8u;
    G[4] = object;
    G[6] = 0u;
    if (result == 0u) {
        call_here(rt, ctx, 0x08A40C14u);
    } else {
        G[5] = result;
        call_here(rt, ctx, 0x08A41258u);
    }
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    G[2] = object;
}
// 0x08A4DFB4 (a1 = a pointer to a string pointer): reads up to eight hex digits from the string, advancing the pointer stored
// at *a1 after each byte, and returns their value (a non-hex byte contributes 0xF). Leaf; no frame.
void func_08A4DFB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 cursor = word(rt, G[5]);
    u32 value = 0u;
    for (unsigned digits = 0; digits < 8u; ++digits) {
        const u32 c = load8(cursor);
        cursor += 1u;
        put(rt, G[5], cursor);
        u32 nibble = 0xFu;
        if (c - 0x30u < 10u) nibble = (c - 0x30u) & 0xFu;
        else if (c - 0x61u < 6u) nibble = (c - 0x57u) & 0xFu;
        else if (c - 0x41u < 6u) nibble = (c - 0x37u) & 0xFu;
        value = (value << 4) | nibble;
    }
    G[7] = cursor;
    G[2] = value;
    G[3] = value;
}
// 0x08A4E01C (a1 = a pointer to a string pointer): reads three decimal digits (a non-digit adds 0) advancing the pointer stored at
// *a1 after each byte; returns the value masked to 16 bits, v1 = 2.
void func_08A4E01C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 cursor = word(rt, G[5]);
    u32 value = 0u;
    for (unsigned i = 0; i < 3u; ++i) {
        const u32 c = load8(cursor);
        const u32 digit = (c - 0x30u) < 10u ? c - 0x30u : 0u;
        value = digit + value * 10u;
        cursor += 1u;
        put(rt, G[5], cursor);
    }
    value &= 0xFFFFu;
    G[7] = cursor;
    G[2] = value;
    G[3] = 2u;
}
// 0x08A50634 (a0 = the object, a1 = a record whose halfword +4 chooses the link, a2 and a3 = two byte outputs): the link is the
// object's +0xC word when the halfword is nonzero, else its +0x10 word; the bytes are link+8 and +9 for +0xC, link+4 and +5 otherwise.
// A missing link falls back to the object's +8 word, read as link+4 and +5.
void func_08A50634(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    const bool wide = load16(G[5] + 4u) != 0u;
    const u32 link = word(rt, object + (wide ? 0xCu : 0x10u));
    if (link != 0u) {
        const u32 offset = wide ? 8u : 4u;
        G[2] = load8(link + offset);
        put(rt, G[6], G[2]);
        G[3] = link;
        G[2] = load8(link + offset + 1u);
        put(rt, G[7], G[2]);
        return;
    }
    const u32 fallback = word(rt, object + 8u);
    G[2] = load8(fallback + 4u);
    put(rt, G[6], G[2]);
    G[2] = fallback;
    G[3] = load8(fallback + 5u);
    put(rt, G[7], G[3]);
}
// 0x08A562F0 (a0 = an object, a1 = a record whose word +0x14 is a handle): when the handle is zero, calls 0x08A5BB7C(0x08CAF798)
// first. Then calls the handle's vtable +0x128 method with (handle, record) and object as its a0. Returns the object.
void func_08A562F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[4] = 0x08CAF798u; G[16] = word(rt, G[5] + 0x14u); G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[6] = G[17]; G[2] = word(rt, G[3] + 0x128u); G[4] = G[18]; call_here(rt, ctx, G[2]); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A60FB0 (a0 = an object): calls 0x08A60D90(buffer), whose word at the buffer is the handle (a zero handle first calls
// 0x08A5BB7C(0x08CB01D8)). Then 0x08A60BF4(handle); when its result is not the object, calls 0x08A5BAD8(object, word at the result).
// Last calls 0x08A5B9EC(buffer). The buffer is a 0x20-byte local frame.
void func_08A60FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A60D90u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CB01D8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A60BF4u); G[4] = G[17]; if (G[2] != G[17]) { G[5] = word(rt, G[2]); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// 0x08A76D00 (a0 = the object): calls the object's vtable +0x78 method. A nonzero result returns the word at 0x08CDF7CC; zero calls
// vtable +0x90 and returns the word at 0x08CDF804 if that is zero, else the word at 0x08CDF7C8.
void func_08A76D00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    G[16] = object;
    call_here(rt, ctx, word(rt, word(rt, object) + 0x78u));
    if (G[2] != 0u) {
        G[2] = word(rt, 0x08CDF7CCu);
    } else {
        G[4] = object;
        call_here(rt, ctx, word(rt, word(rt, object) + 0x90u));
        G[2] = word(rt, G[2] == 0u ? 0x08CDF804u : 0x08CDF7C8u);
    }
}
// 0x08AB370C (a0 = the object): f0 = 0. Takes the element at index +0x2C of the array at +0x28; when it is set and the index is below
// the object's +0x24 limit, its vtable +0x54 method is called. Then the index at +0x2C is incremented; v0 = the old index + 1.
void func_08AB370C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    G[16] = object;
    ctx.fpr[0] = 0.0f;
    u32 index = word(rt, object + 0x2Cu);
    const u32 element = word(rt, word(rt, object + 0x28u) + (index << 2));
    G[3] = element;
    if (element != 0u && static_cast<s32>(index) < static_cast<s32>(word(rt, object + 0x24u))) {
        G[4] = element;
        call_here(rt, ctx, word(rt, word(rt, element) + 0x54u));
        index = word(rt, object + 0x2Cu);
    }
    G[2] = index + 1u;
    put(rt, object + 0x2Cu, G[2]);
}
// 0x08ABD724: calls 0x08ABD78C, then 0x08B0E9B8 (with a0 = 0). Returns the pair (v0, v1) of the smaller result: the second call's
// result replaces the first when its v1 is lower, or equal with a lower v0 (unsigned compares).
void func_08ABD724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    call_here(rt, ctx, 0x08ABD78Cu);
    G[16] = G[2];
    G[17] = G[3];
    G[4] = 0u;
    call_here(rt, ctx, 0x08B0E9B8u);
    G[4] = G[2];
    G[5] = G[3];
    const bool keepFirst = G[3] < G[17] || (G[3] == G[17] && G[4] < G[16]);
    if (!keepFirst) {
        G[16] = G[4];
        G[17] = G[5];
    }
    G[2] = G[16];
    G[3] = G[17];
}
// 0x08ACBC10 (a0 = the object): region = object + 0xA8. Calls 0x08B34888(region); while the byte at +0xA4 is nonzero calls
// 0x08B34B2C(region). Then calls the object's vtable +0x20 method with the object, and tail-calls 0x08B34B24(region).
void func_08ACBC10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0xA8u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[16] + 0xA4u); while (G[2] != 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B34B2Cu); G[2] = load8(G[16] + 0xA4u); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x20u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B34B24u); }
// 0x08AD5834 (a0 = the object): for each of 32 words at +0x84, in order: when the word is not negative, calls 0x08ADBA04(word) and then
// stores -1 in it. v0 is the last word read (or the callee's v0 after its call).
void func_08AD5834(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x10u}});
    G[19] = 0xFFFFFFFFu;
    G[18] = 0x20u;
    G[17] = 0u;
    G[16] = G[4];
    for (unsigned i = 0; i < 32u; ++i) {
        G[17] = i + 1u;
        const u32 value = word(rt, G[16] + 0x84u);
        G[2] = value;
        if (static_cast<s32>(value) >= 0) {
            G[4] = value;
            call_here(rt, ctx, 0x08ADBA04u);
            put(rt, G[16] + 0x84u, G[19]);
        }
        G[16] += 4u;
    }
}
// 0x08AD98F0 (a0 = a flag word, a1 = a callback, a2 = an object, a3 = an argument): a nonzero a0 returns it with a0 = a2. Otherwise calls
// 0x08AE0968(a2) and, when its result has bit 0 set, calls the callback with (a2, a3); the result is then the callback's v0. A clear bit
// returns 0.
void func_08AD98F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = G[4];
    const u32 callback = G[5];
    const u32 object = G[6];
    const u32 argument = G[7];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    G[16] = object;
    G[17] = argument;
    G[18] = callback;
    G[2] = first;
    G[4] = object;
    if (first != 0u) return;
    call_here(rt, ctx, 0x08AE0968u);
    G[2] &= 1u;
    if (G[2] == 0u) return;
    G[4] = object;
    G[5] = argument;
    call_here(rt, ctx, callback);
}
// 0x08AE0CD8 (a0 = the object, a1 = an argument): calls 0x08ADDCD4(object, 0). A zero result returns 0. Otherwise the word at +0xD0 of
// that result is the next object: a zero one returns 0, a nonzero one tail-calls 0x08AD9A04(0, 0, it, object, argument) and returns its v0.
void func_08AE0CD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    const u32 argument = G[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    G[16] = object;
    G[17] = argument;
    G[5] = 0u;
    call_here(rt, ctx, 0x08ADDCD4u);
    if (G[2] == 0u) return;
    const u32 inner = word(rt, G[2] + 0xD0u);
    G[2] = inner;
    G[6] = inner;
    G[7] = object;
    G[8] = argument;
    G[4] = 0u;
    G[5] = 0u;
    if (inner == 0u) return;
    call_here(rt, ctx, 0x08AD9A04u);
}
// 0x08AE0F64 (a0 = a table of words, a1 = its count, a2 = an argument, f12 = a float): for each of the count entries in order, calls
// 0x08AE0EB0(entry, a2, f12, 0). The float is kept in f20 across the calls.
void func_08AE0F64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = G[4];
    const u32 count = G[5];
    const u32 argument = G[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}, {52u, 0x10u}});
    G[18] = argument;
    ctx.fpr[20] = ctx.fpr[12];
    if (static_cast<s32>(count) <= 0) return;
    G[17] = table;
    G[16] = count;
    do {
        G[4] = word(rt, G[17]);
        G[5] = G[18];
        ctx.fpr[12] = ctx.fpr[20];
        G[6] = 0u;
        G[16] -= 1u;
        call_here(rt, ctx, 0x08AE0EB0u);
        G[17] += 4u;
    } while (G[16] != 0u);
}
// 0x08AEEE50 (a0 = an object, a1 and a2 = two arguments): calls 0x08AEEEF4 with its arguments unchanged, then 0x08AEED10(object, 1,
// a1, a2, 0, 0, 0), then 0x08AEEFD4(object, 1). Returns the v0 of the last call.
void func_08AEEE50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08AEEEF4u); G[6] = G[16]; G[7] = G[17]; G[4] = G[18]; G[8] = 0u; G[9] = 0u; G[10] = 0u; G[5] = 1u; call_here(rt, ctx, 0x08AEED10u); G[4] = G[18]; G[5] = 1u; call_here(rt, ctx, 0x08AEEFD4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AF0910 (a0 = an argument): for each index i below the count word at +0x544 of the table at 0x08D41AD0 (read again after each
// call), calls 0x08AF07C8(i, argument). The count is read first, so none is called when it is not positive.
void func_08AF0910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D41AD0u; G[17] = G[4]; G[3] = word(rt, G[2] + 0x544u); G[16] = 0u; if (static_cast<std::int32_t>(G[3]) > 0) { G[18] = G[2]; G[4] = G[16]; do { G[5] = G[17]; call_here(rt, ctx, 0x08AF07C8u); G[2] = word(rt, G[18] + 0x544u); G[16] += 1u; G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = G[16]; } while (G[2] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AF4294 (a0 = an object, a1 = a record whose word +4 or +8 names a call target): when the word at +4 is nonzero, calls the vtable +8
// method of it with (object, it). Otherwise, when the word at +8 is nonzero, does the same with it; when both are zero, calls
// 0x08B4E648(buffer) and 0x08B4E734(object, buffer) with a 0x50-byte local buffer. Returns the object.
void func_08AF4294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x50u); G[2] = G[5]; G[5] = word(rt, G[5] + 4u); G[16] = G[4]; if (G[5] == 0u) G[5] = word(rt, G[2] + 8u); if (G[5] != 0u) { G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08B4E648u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B4E734u); } G[2] = G[16]; } G[16] = s0; }
// 0x08B09040 (a0 = a pointer to the object, a1 = a byte): takes the flag at *object + 0x1A8 when it is clear (set to 1), stores the byte
// into the word at *object, then clears the flag again when it is 1. The ll/sc pairs are plain loads and stores here, as the emitter
// has them. Returns 1 (v0); v1 is the flag address when the flag was taken, unchanged otherwise.
void func_08B09040(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    const u32 value = G[5] & 0xFFu;
    const u32 flag = word(rt, object) + 0x1A8u;
    G[2] = 1u;
    G[5] = value;
    G[6] = flag;
    G[7] = 1u;
    if (word(rt, flag) != 0u) return;
    put(rt, flag, 1u);
    put(rt, word(rt, object), value);
    G[3] = word(rt, object) + 0x1A8u;
    if (word(rt, G[3]) == 1u) put(rt, G[3], 0u);
}
void func_08B090A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (ctx.gpr[5] != 0u) return;
    const u32 object = ctx.gpr[4], half = ctx.gpr[6];
    const u32 lock = word(rt, object) + 0x1A8u;
    ctx.gpr[2] = 1u;
    if (word(rt, lock) != 0u) return;
    put(rt, lock, 1u);
    store16(word(rt, object) + 0x3Cu, half);
    const u32 again = word(rt, object) + 0x1A8u;
    if (word(rt, again) != 1u) return;
    put(rt, again, 0u);
}
void func_08AFA410(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], first = ctx.gpr[5], second = ctx.gpr[6], third = ctx.gpr[7], fourth = ctx.gpr[8];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x14u}});
        call_set(rt, ctx, 0x08AFA3F0u, {object, first, second, third, fourth});
        ctx.gpr[4] = object + 0x2Cu;
        ctx.gpr[5] = first;
        ctx.gpr[6] = second;
        ctx.gpr[7] = third;
        ctx.gpr[8] = fourth;
    }
    jump(ctx, 0x08B5293Cu);
}
void func_08B05788(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], entry = ctx.gpr[5], value = ctx.gpr[6];
    const s32 current = static_cast<std::int16_t>(load16(entry + 0xE4u));
    if (current >= 0) { ctx.gpr[2] = static_cast<u32>(current); return; }
    const u32 index = word(rt, object + 0x34u);
    put(rt, object + 0x34u, index + 1u);
    store16(entry + 0xE4u, index);
    store16(word(rt, object + 0x24u) + (index << 1), value);
    const u32 record = word(rt, object + 0xCu) + index * 24u;
    put(rt, record, 0u);
    put(rt, record + 0x4u, 0u);
    put(rt, record + 0x8u, 0u);
    put(rt, record + 0xCu, 0u);
    put(rt, record + 0x10u, 0u);
    put(rt, record + 0x14u, 0u);
    ctx.gpr[2] = index;
}
void func_08B16C5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], target = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        const u32 first_entry = word(rt, word(rt, object) + 0xA0u);
        const u32 created = call_set(rt, ctx, first_entry, {object});
        const u32 converted = call_set(rt, ctx, 0x08B17A98u, {created});
        const u32 second_entry = word(rt, word(rt, object) + 0xB0u);
        put(rt, target + 0xA8u, call_set(rt, ctx, second_entry, {object, converted}));
        ctx.gpr[4] = converted;
    }
    jump(ctx, 0x08B17AA8u);
}
void func_08B171D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        put(rt, object, 0x08CD91A0u);
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x19B0u});
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x1984u});
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x1958u});
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x192Cu});
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x1900u});
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x18D4u});
        call_set(rt, ctx, 0x08B17FD8u, {object});
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x08B64654u);
}
// 0x08B090A8 (a0 = an object, a1 = a bypass flag, a2 = a half word): with the flag set nothing happens and v0 is left alone. Otherwise it takes
// the lock word at *(a0) + 0x1A8 (`ll`/`sc` modelled as one attempt, which leaves a taken lock alone): the word becomes 1, the half goes to
// *(a0) + 0x3C, and when the lock still reads 1 it is cleared again; v0 = 1 on every path that reached the lock.
// 0x08AFA410 (a0 = an object, a1-a3 and t0 = four words): passes them to 0x08AFA3F0, then tail-calls 0x08B5293C with a0 = a0 + 0x2C and the
// same four words in a1-a3 and t0.
// 0x08B05788 (a0 = an object, a1 = an entry, a2 = a half word): with the signed half at a1 + 0xE4 already non-negative it is only returned.
// Otherwise the next index comes from a0 + 0x34 (which becomes one more) and is written into that half, the half at table[a0 + 0x24] + 2 * index
// is set to a2 and the 24-byte record at a0 + 0xC + 24 * index is cleared; v0 = the index.
// 0x08B16C5C (a0 = an object with a vtable, a1 = a target object): calls vtable entry 0xA0(object), hands its answer to 0x08B17A98, then calls
// vtable entry 0xB0(object, converted) and stores the answer at a1 + 0xA8; the tail call to 0x08B17AA8 gets the converted value in a0.
// 0x08B171D8 (a0 = an object): installs the vtable at 0x08CD91A0 and destroys the six members at a0 + 0x19B0, 0x1984, 0x1958, 0x192C, 0x1900
// and 0x18D4 through 0x08B28BE0; then calls 0x08B17FD8 on the object and tail-calls 0x08B64654 with a0 = the object.
// 0x08B174D4: registers 0x08D6112C through 0x08B1728C, then releases the two allocations at 0x08D62B40 and 0x08D62B3C through 0x08B1B99C,
// clearing each pointer as it is released.
void func_08B174D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = 0x08D6112Cu; call_here(rt, ctx, 0x08B1728Cu); G[2] = word(rt, 0x08D62B40u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B1B99Cu); put(rt, 0x08D62B40u, 0u); } G[2] = word(rt, 0x08D62B3Cu); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B1B99Cu); put(rt, 0x08D62B3Cu, 0u); } } G[16] = s0; G[17] = s1; }
// 0x08B238C0 (a0 = a string, a1 = forwarded to 0x08B1CB80): with the string non-empty, the last '/' from its last byte back to its second byte
// is overwritten with a zero byte; v0 = the string's end word and a1 = the byte count, or the slash address when one was found, for the tail call.
void func_08B238C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 text = ctx.gpr[4];
    const u32 begin = word(rt, text);
    const u32 end = begin + word(rt, text + 0x8u);
    ctx.gpr[2] = end;
    if (begin != end) {
        ctx.gpr[2] = 0x2Fu;
        const u32 last = end - 1u;
        if (load8(last) == 0x2Fu) {
            store8(last, 0u);
            ctx.gpr[5] = last;
            jump(ctx, 0x08B1CB80u);
            return;
        }
        const u32 count = last - begin;
        u32 cursor = last;
        for (u32 steps = 0u; steps != count; ++steps) {
            --cursor;
            if (load8(cursor) == 0x2Fu) {
                store8(cursor, 0u);
                ctx.gpr[5] = cursor;
                jump(ctx, 0x08B1CB80u);
                return;
            }
        }
        ctx.gpr[5] = count;
    }
    jump(ctx, 0x08B1CB80u);
}
// 0x08B2C780 (a0 = a descriptor, a1 = a candidate pointer, which must sit on a 16-byte boundary): v0 = 1 when the candidate is at or above the
// descriptor's first word and below its second, its own first word is below its second, and its words at +8 and +0xC are both -1.
void func_08B2C780(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 descriptor = ctx.gpr[4], candidate = ctx.gpr[5];
    u32 answer = 0u;
    if ((candidate & 0xFu) == 0u && word(rt, descriptor + 0x4u) <= candidate && candidate < word(rt, descriptor + 0x8u)
        && word(rt, candidate) < word(rt, candidate + 0x4u)) {
        const u32 marker = word(rt, candidate + 0x8u);
        if (marker == 0xFFFFFFFFu && word(rt, candidate + 0xCu) == marker) answer = 1u;
    }
    ctx.gpr[2] = answer;
}
// 0x08B2F70C (a0 = an object, a1 = a word): builds the six-word record at sp (a1 then zeros) and passes it, with the member at a0 + 0x8FC, to
// 0x08B344E0; then gives the record (a0 = sp) and *(a0 + 0x18) (a1) to the callback at *(a0 + 0x14) when there is one, and calls 0x08B3457C.
void func_08B2F70C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x24u}, {16u, 0x20u}, {31u, 0x28u}});
    const u32 member = object + 0x8FCu, record = frame.at(0u);
    put(rt, record, value);
    put(rt, record + 0x4u, 0u);
    put(rt, record + 0x8u, 0u);
    put(rt, record + 0xCu, 0u);
    put(rt, record + 0x10u, 0u);
    put(rt, record + 0x14u, 0u);
    call_set(rt, ctx, 0x08B344E0u, {member, value});
    const u32 callback = word(rt, object + 0x14u);
    if (callback != 0u) call_set(rt, ctx, callback, {record, word(rt, object + 0x18u)});
    call_set(rt, ctx, 0x08B3457Cu, {member});
}
// 0x08B319FC (no arguments; v0 = a state code): asks 0x08C7AEF0 for a state in a 0x20-byte frame; a negative answer maps to 3 when it is
// 0x80410B08 and 0 otherwise, and a non-negative one maps the frame's word to 1, 2, 0 or 4 when it is 1, 2, 0 or anything else.
void func_08B319FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08C7AEF0u); G[3] = G[2]; if (static_cast<std::int32_t>(G[2]) < 0) { G[2] = 0x80410B08u; G[4] = G[3] == G[2] ? 3u : 0u; } else { G[3] = word(rt, frame.at(0u)); G[2] = 1u; G[4] = 1u; if (G[3] != G[2]) { G[2] = 2u; G[4] = 2u; if (G[3] != G[2]) G[4] = G[3] != 0u ? 4u : 0u; } } G[2] = G[4]; } }
// 0x08B328E8 (a0 = an object): installs the vtable at 0x08CDA730, clears the words at +4 and +8, takes 0x2C00 bytes from 0x08B318E4 and stores
// the pointer at +0x18, and clears the eight flag bytes at +0xC.
void func_08B328E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDA730u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] = 0x2C00u; put(rt, G[16] + 4u, 0u); put(rt, G[16] + 8u, 0u); call_here(rt, ctx, 0x08B318E4u); G[3] = G[16] + 0xCu; store8(G[16] + 0xCu, 0u); put(rt, G[16] + 0x18u, G[2]); store8(G[3] + 8u, 0u); store8(G[3] + 1u, 0u); store8(G[3] + 2u, 0u); store8(G[3] + 3u, 0u); store8(G[3] + 4u, 0u); store8(G[3] + 5u, 0u); store8(G[3] + 6u, 0u); store8(G[3] + 7u, 0u); } G[16] = s0; }
// 0x08B3A710 (a0 = an object, a1 = a word): builds a 0x80-byte block, asking 0x08B3DFD0 for 1 entry of 0x40 bytes at sp + 0x30 into it, adds
// the object and a1 through 0x08B36358, takes 0x08B3E06C's answer through 0x08B3E028 and returns that answer.
void func_08B3A710(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x80u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x74u}, {16u, 0x70u}, {31u, 0x78u}});
    const u32 block = frame.at(0u);
    call_set(rt, ctx, 0x08B3DFD0u, {block, 1u, frame.at(0x30u), 0x40u});
    call_set(rt, ctx, 0x08B36358u, {block, object, value});
    const u32 answer = call_set(rt, ctx, 0x08B3E06Cu, {block});
    call_set(rt, ctx, 0x08B3E028u, {block});
    ctx.gpr[2] = answer;
}
// 0x08B3F360 (a0 = an object): v0 = the first word whose flag byte is set, the flags running from a0 + 0x20 for the count at a0 + 0x24; 0 when
// there is none or the count is zero.
void func_08B3F360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = word(rt, object + 0x24u);
    for (u32 index = 0u; index < count; ++index) {
        if (load8(object + 0x20u + index) != 0u) {
            ctx.gpr[2] = word(rt, object + (index << 2));
            return;
        }
    }
    ctx.gpr[2] = 0u;
}
// 0x08B426A8 (a0 = an object, a1 = a key, a2 = a word, a3 = a byte): looks the key up in the table at a0 + 0x8DC through 0x08B3EE18 and, only
// when it is found, passes the entry with the object, a2 and the byte to 0x08B42618 and returns its answer; otherwise v0 = 0.
void func_08B426A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], key = ctx.gpr[5], argument = ctx.gpr[6], flags = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {18u, 0x8u}, {17u, 0x4u}, {31u, 0xCu}});
    const u32 found = call_set(rt, ctx, 0x08B3EE18u, {object + 0x8DCu, key});
    u32 answer = 0u;
    if (found != 0u) answer = call_set(rt, ctx, 0x08B42618u, {object, found, argument, flags});
    ctx.gpr[2] = answer;
}
// 0x08B4D650 (a0 = a float array, a1 / a2 = element indices, f12 = a scale): adds the scaled element a2, its word at +3 and its word at +6 to
// the elements a1, a1 + 3 and a1 + 6; f0 ends as the last sum and v0 as the address of the a1 + 3 element.
void func_08B4D650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 source = (ctx.gpr[6] << 2) + base;
    const u32 target = (ctx.gpr[5] << 2) + base;
    const u32 third = ((ctx.gpr[5] + 3u) << 2) + base;
    const u32 sixth = ((ctx.gpr[5] + 6u) << 2) + base;
    ctx.fpr[1] = float_at(rt, source) * ctx.fpr[12];
    ctx.fpr[0] = float_at(rt, target);
    ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1];
    put_float(rt, target, ctx.fpr[0]);
    ctx.fpr[0] = float_at(rt, source + 0xCu);
    ctx.fpr[1] = float_at(rt, third);
    ctx.fpr[0] = ctx.fpr[12] * ctx.fpr[0];
    ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0];
    put_float(rt, third, ctx.fpr[1]);
    ctx.fpr[2] = float_at(rt, source + 0x18u);
    ctx.fpr[0] = float_at(rt, sixth);
    ctx.fpr[12] = ctx.fpr[12] * ctx.fpr[2];
    ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[12];
    put_float(rt, sixth, ctx.fpr[0]);
    ctx.gpr[2] = third;
}
// 0x08B5314C (a0 = an object with a 16-bit count at +4): walks the count entries from a0 + 0x20, 0x20 bytes apart, calling 0x08B52F58 on each
// with a1 = a0 - *(a0 + 0x1C), and finally stores a0 at a0 + 0x1C; v0 = the count when the walk is skipped and 0 after it.
void func_08B5314C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = load16(object + 0x4u);
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}});
    ctx.gpr[2] = count;
    if (static_cast<s32>(count) > 0) {
        u32 entry = object + 0x20u;
        s32 done = 0;
        u32 more = 1u;
        while (more != 0u) {
            call_set(rt, ctx, 0x08B52F58u, {entry, object - word(rt, object + 0x1Cu)});
            ++done;
            entry += 0x20u;
            more = done < static_cast<s32>(load16(object + 0x4u)) ? 1u : 0u;
        }
        ctx.gpr[2] = 0u;
    }
    put(rt, object + 0x1Cu, object);
}
// 0x08B5E1DC (a0 = an object): clears the object's first word, calls 0x08B5DE48 on it, records 0x08C7A888's answer at 0x08D6E134, calls
// 0x08B6085C(*(0x08D6E120), 1), copies *(0x08D6E120) to the object and finally calls 0x08C7A8A8 with 0x08D6E134's word.
void func_08B5E1DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; put(rt, G[4], 0u); call_here(rt, ctx, 0x08B5DE48u); call_here(rt, ctx, 0x08C7A888u); put(rt, 0x08D6E134u, G[2]); G[5] = 1u; G[4] = word(rt, 0x08D6E120u); call_here(rt, ctx, 0x08B6085Cu); G[2] = word(rt, 0x08D6E120u); G[4] = word(rt, 0x08D6E134u); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08C7A8A8u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08B64F08 (a0 = an object): installs the vtable at 0x08CDC170, initialises the member at a0 + 8 through 0x08B61BC8, releases the pointer at
// a0 + 0x18 through 0x08B61FC0 when the byte at a0 + 0xC is set and the pointer is there, calls 0x08B5C280 on the object and tail-calls
// 0x08B64654 with a0 = the object.
void func_08B64F08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
        put(rt, object, 0x08CDC170u);
        call_set(rt, ctx, 0x08B61BC8u, {object + 0x8u});
        if (load8(object + 0xCu) != 0u) {
            const u32 pointer = word(rt, object + 0x18u);
            if (pointer != 0u) call_set(rt, ctx, 0x08B61FC0u, {pointer});
        }
        call_set(rt, ctx, 0x08B5C280u, {object});
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x08B64654u);
}
// 0x08B6594C (a0 = an object, a1 = a structure, a2 = a word): passes the object and the structure's member at a1 + 0x6C to 0x08B5C450, that
// member and a2 to 0x08B5D1E0, and the structure with 1 to 0x08B6534C; v0 = a0.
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
// 0x08B85860 (a0 = an object, a1 = a pointer to a value): reads the value; when it is missing it reports through 0x08A5BB7C(0x08C97BA4),
// then has the value's vtable entry 0x5C fill the 0x20-byte buffer at sp, appends that buffer to a0 + 0x14 through 0x08A6A23C and releases it
// through 0x08A69D68.
void func_08B85860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x14u; G[4] = 0x08C97BA4u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A6A23Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; }
// 0x08B88374 (a0 = the object): stores the vtable word 0x08CBAF98 at +0, calls 0x08A5B9EC on the members at +0x34, +0x30, +0x2C,
// +0x28, +0x24, +0x20 and +0x14 (in that order, a0 = the member's address), then tail-calls 0x08A780B0 with a0 = the object.
void func_08B88374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        ctx.gpr[16] = object;
        ctx.gpr[2] = 0x08CBAF98u;
        put(rt, object, ctx.gpr[2]);
        for (const u32 offset : {0x34u, 0x30u, 0x2Cu, 0x28u, 0x24u, 0x20u, 0x14u}) {
            ctx.gpr[4] = object + offset;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x08A780B0u);
}
// 0x08B92A3C (a0 = one past the last slot of an ascending run of 8-byte (float key, word tag) pairs, a1 = the pair to insert):
// walks down from a0 - 8; each pair that sorts after the new one (larger key, or equal key and a larger signed tag) moves up one slot.
// The new pair goes into the hole: key as a float, tag at +4. v0, v1, a1 and f0 are left as the walk's last loads and compares set them.
void func_08B92A3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float key = float_at(rt, ctx.gpr[5]);
    const u32 tag = word(rt, ctx.gpr[5] + 4u);
    ctx.fpr[1] = key;
    ctx.gpr[6] = tag;
    u32 hole = ctx.gpr[4];
    u32 scan = hole - 8u;
    u32 scan_tag = ctx.gpr[5];
    u32 v0 = ctx.gpr[2];
    float scan_key = 0.0f;
    for (;;) {
        scan_key = float_at(rt, scan);
        bool stop = false;
        if (key < scan_key) {
            scan_tag = word(rt, scan + 4u);
            v0 = word(rt, scan);
        } else if (scan_key < key) {
            stop = true;
        } else {
            scan_tag = word(rt, scan + 4u);
            v0 = static_cast<s32>(tag) < static_cast<s32>(scan_tag) ? 1u : 0u;
            stop = v0 == 0u;
            if (!stop) v0 = word(rt, scan);
        }
        if (stop) {
            put_float(rt, hole, key);
            break;
        }
        put(rt, hole + 4u, scan_tag);
        put(rt, hole, v0);
        hole = scan;
        scan -= 8u;
    }
    put(rt, hole + 4u, tag);
    ctx.gpr[2] = v0;
    ctx.gpr[3] = scan;
    ctx.gpr[4] = hole;
    ctx.gpr[5] = scan_tag;
    ctx.fpr[0] = scan_key;
}
// 0x08BA6000 (a0 = an object, a1 = a callback): when bit 0 of the halfword at +0xE is set, v0 = the word at +0x68. Otherwise the
// callback is called on the result of 0x08AF802C(object), and the callback's result is tail-called into 0x08AF7FF8 with a0 = the object
// and a1 = that result.
void func_08BA6000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 callback = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = object;
        ctx.gpr[17] = callback;
        if ((load16(object + 0xEu) & 1u) != 0u) {
            ctx.gpr[2] = word(rt, object + 0x68u);
        } else {
            call_here(rt, ctx, 0x08AF802Cu);
            ctx.gpr[4] = ctx.gpr[2];
            call_here(rt, ctx, callback);
            ctx.gpr[5] = ctx.gpr[2];
            ctx.gpr[4] = object;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08AF7FF8u);
}
// 0x08BAC3C0 (a0 = first 0x20-byte slot, a1 = one past the last slot, a2 = a 0x20-byte source): copies the source into every slot from a0
// up to (not including) a1: seven words, then the byte at +0x1C. v0 = that byte and v1 = the source's word at +4 afterwards.
void func_08BAC3C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    if (end == first) return;
    u32 slot = first;
    do {
        u32 block[7];
        for (u32 i = 0; i < 7u; ++i) block[i] = word(rt, source + 4u * i);
        const u32 last = load8(source + 0x1Cu);
        for (u32 i = 0; i < 7u; ++i) put(rt, slot + 4u * i, block[i]);
        store8(slot + 0x1Cu, last);
        ctx.gpr[2] = last;
        ctx.gpr[3] = block[1];
        slot += 0x20u;
    } while (end != slot);
}
// 0x08BBA77C (a0 = first 0x20-byte slot, a1 = one past the last slot, a2 = a 0x20-byte source): copies the source's eight words into every
// slot from a0 up to (not including) a1. v1 = the source's first word and v0 = its last word afterwards.
void func_08BBA77C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[13] = G[5]; G[11] = G[6]; if (G[5] != G[4]) { G[10] = G[4]; G[12] = G[4]; do { G[3] = word(rt, G[11]); G[4] = word(rt, G[11] + 4u); G[5] = word(rt, G[11] + 8u); G[6] = word(rt, G[11] + 0xCu); G[7] = word(rt, G[11] + 0x10u); G[8] = word(rt, G[11] + 0x14u); G[9] = word(rt, G[11] + 0x18u); G[2] = word(rt, G[11] + 0x1Cu); put(rt, G[10], G[3]); put(rt, G[10] + 0x1Cu, G[2]); put(rt, G[10] + 4u, G[4]); put(rt, G[10] + 8u, G[5]); put(rt, G[10] + 0xCu, G[6]); put(rt, G[10] + 0x10u, G[7]); put(rt, G[10] + 0x14u, G[8]); put(rt, G[10] + 0x18u, G[9]); G[10] = G[12] + 0x20u; G[12] = G[10]; } while (G[13] != G[10]); } }
// 0x08C49E50 (a0 = the first 0x54-byte record, a1 = one past the last, a2 = the first destination record): for each record from a0 up to a1,
// its 0x54 bytes (five 16-byte blocks, then one word) are copied to the destination when that is not null; both advance by 0x54.
// v0 = the last destination pointer.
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
namespace {
// Shared body of 0x08C66D44 and 0x08C6843C: a1 points at a record (a word, then a byte at +4). The record is copied into the frame (the word
// at +8, the byte at +0xC) and the callee gets a1 = that copy, a3 = its low byte sign-extended, t0 = `t0`, t2 / t3 = the old t0 / t1.
// The callee's v0 is the answer; v1 becomes the frame's word at +4, whose low byte is the callee's v1 (stored at +0x14, byte copied to +4).
void record_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, u32 t0) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    ctx.gpr[10] = ctx.gpr[8];
    ctx.gpr[7] = sext(ctx.gpr[7], 8u);
    ctx.gpr[11] = ctx.gpr[9];
    ctx.gpr[8] = t0;
    const u32 record_byte = load8(ctx.gpr[5] + 4u);
    const u32 record_word = word(rt, ctx.gpr[5]);
    ctx.gpr[2] = record_byte;
    ctx.gpr[3] = record_word;
    store8(frame.at(0xCu), record_byte);
    put(rt, frame.at(8u), record_word);
    ctx.gpr[5] = frame.at(8u);
    call_here(rt, ctx, target);
    const u32 answer = ctx.gpr[2];
    put(rt, frame.at(0x14u), ctx.gpr[3]);
    store8(frame.at(4u), load8(frame.at(0x14u)));
    ctx.gpr[16] = answer;
    ctx.gpr[2] = answer;
    ctx.gpr[3] = word(rt, frame.at(4u));
}
} // namespace

// 0x08C66D44: see record_call (the callee is 0x08C66844 with t0 = 0x4C).
void func_08C66D44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[10] = G[8]; G[7] = sext(G[7] % 0x100u, 8u); G[11] = G[9]; G[8] = 0x4Cu; G[2] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[5] = frame.at(8u); store8(frame.at(0xCu), G[2]); put(rt, frame.at(8u), G[3]); call_here(rt, ctx, 0x08C66844u); G[16] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[16]; G[17] = word(rt, frame.at(4u)); G[3] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08C6843C: the same as 0x08C66D44 (see record_call) with the callee 0x08C67F3C and t0 = 0.
void func_08C6843C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[10] = G[8]; G[7] = sext(G[7] % 0x100u, 8u); G[11] = G[9]; G[8] = 0u; G[2] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[5] = frame.at(8u); store8(frame.at(0xCu), G[2]); put(rt, frame.at(8u), G[3]); call_here(rt, ctx, 0x08C67F3Cu); G[16] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[16]; G[17] = word(rt, frame.at(4u)); G[3] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08C6FF80 (a0 = an object): calls 0x08B65660 on the sub-object at +4, then sets the object's vtable words (0x08CDBD94 at +0,
// 0x08CDBDA8 at +4) and clears the sub-object's fields at +0x70, +0x74, +0x75, +0x78, +0x7C, +0x80 and +0x84. v0 = 0x08CDBD94 on return.
void func_08C6FF80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 object = ctx.gpr[4];
    const u32 sub = object + 4u;
    ctx.gpr[16] = sub;
    ctx.gpr[17] = object;
    ctx.gpr[4] = sub;
    call_here(rt, ctx, 0x08B65660u);
    put(rt, object + 4u, 0x08CDBDA8u);
    ctx.gpr[2] = 0x08CDBD94u;
    store8(sub + 0x74u, 0u);
    put(rt, sub + 0x84u, 0u);
    put(rt, object, ctx.gpr[2]);
    put(rt, sub + 0x70u, 0u);
    store8(sub + 0x75u, 0u);
    put(rt, sub + 0x78u, 0u);
    put(rt, sub + 0x7Cu, 0u);
    put(rt, sub + 0x80u, 0u);
}
// 0x08C74B00 (a0 = an object, a1 = an argument): unless the object is 0x08D77498 (then v0 = that address and the call is skipped),
// calls 0x08B60804 on (object + 8, -1); if its result is positive it is returned, else the object and a1 are tail-called into 0x08C74884.
void func_08C74B00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[2] = 0x08D77498u;
        ctx.gpr[16] = object;
        ctx.gpr[4] = object + 8u;
        ctx.gpr[17] = argument;
        ctx.gpr[5] = 0xFFFFFFFFu;
        if (object != 0x08D77498u) {
            call_here(rt, ctx, 0x08B60804u);
            ctx.gpr[4] = object;
            ctx.gpr[5] = argument;
            tail = static_cast<s32>(ctx.gpr[2]) <= 0;
        }
    }
    if (tail) jump(ctx, 0x08C74884u);
}
// 0x08C76AFC (a0 = an object): when the byte at +0x80 is set, calls 0x08B61FC0 on the word at +0x78 (if not null) and clears +0x78 and +0x80.
// Then calls 0x08B61FC0 on the word at +0x94 (if not null) and clears +0xA0, +0x94, +0x98 and +0x9C. v0 = the word at +0x94 (or its call's result).
void func_08C76AFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 object = ctx.gpr[4];
    ctx.gpr[16] = object;
    if (load8(object + 0x80u) != 0u) {
        const u32 first = word(rt, object + 0x78u);
        ctx.gpr[4] = first;
        if (first != 0u) call_here(rt, ctx, 0x08B61FC0u);
        put(rt, object + 0x78u, 0u);
        store8(object + 0x80u, 0u);
    }
    const u32 second = word(rt, object + 0x94u);
    ctx.gpr[2] = second;
    ctx.gpr[4] = second;
    if (second != 0u) call_here(rt, ctx, 0x08B61FC0u);
    put(rt, object + 0xA0u, 0u);
    put(rt, object + 0x94u, 0u);
    put(rt, object + 0x98u, 0u);
    put(rt, object + 0x9Cu, 0u);
}
// 0x08C7978C (a0 = this, a1 = a source object with two base sub-objects): this+0 gets the source's first vtable word and the word at
// (source + 0xC) is stored at this + (that vtable's word at -0xC), then 0x08C786B4 is called on (this + 8, that word). Then the same for
// the source's second vtable (+4) and word (+8), with this+4 cleared.
void func_08C7978C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[5]); G[5] = word(rt, G[5] + 0xCu); G[3] = word(rt, G[2] - 0xCu); put(rt, G[4], G[2]); G[4] += 8u; G[3] = G[16] + G[3]; put(rt, G[3], G[5]); call_here(rt, ctx, 0x08C786B4u); G[2] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); G[3] = word(rt, G[2] - 0xCu); put(rt, G[16], G[2]); G[3] = G[16] + G[3]; put(rt, G[16] + 4u, 0u); put(rt, G[3], G[4]); } G[16] = s0; G[17] = s1; }
// 0x08C7A688 (a0 = this, a1 = a source object): this+0 gets the source's vtable word; this + (that vtable's word at -0xC) gets the source's
// word at +0x20; this+8 gets the source's word at +0x24; then 0x08C786B4 is called on (this + 0xC, the +0x20 word), and 0x08C553B0 on
// (this, source + 4). v0 and v1 are the last callee's.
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
