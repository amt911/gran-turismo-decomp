// Hot batch 196: thirty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_196 {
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
// The 64-bit total of the virtual `slot` of every object on the list at 0x08D7734C (node: next at +0, object at +4); v0 = low, v1 = high.
void total_over_list(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    GuestFrame frame(ctx, 0x10u);
    u32 low_total = 0u;
    u32 high_total = 0u;
    for (u32 node = word(rt, 0x08D7734Cu); node != 0u;) {
        const u32 object = word(rt, node + 4u);
        const u32 target = word(rt, word(rt, object) + slot);
        const u32 low = call_indirect(rt, ctx, target, {object});
        const u32 high = ctx.gpr[3];
        node = word(rt, node);
        const u32 sum = low_total + low;
        high_total = high_total + high + (sum < low_total ? 1u : 0u);
        low_total = sum;
    }
    ctx.gpr[2] = low_total;
    ctx.gpr[3] = high_total;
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

void func_08B5B3E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = 0x08CDAE40u; G[3] = 0x08D77498u; G[4] = word(rt, G[4] + 4u); G[17] = G[4] - 0xCu; put(rt, G[16], G[2]); if (G[17] != G[3]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08C74884u); } } G[4] = G[16]; call_here(rt, ctx, 0x08B640F4u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08B5E950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = 0x08CDAEE0u; G[3] = 0x08D77498u; G[4] = word(rt, G[4] + 4u); G[17] = G[4] - 0xCu; put(rt, G[16], G[2]); if (G[17] != G[3]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08C74884u); } } G[4] = G[16]; call_here(rt, ctx, 0x08B640F4u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08B5ED58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = 0x08CDAEC8u; G[3] = 0x08D77498u; G[4] = word(rt, G[4] + 4u); G[17] = G[4] - 0xCu; put(rt, G[16], G[2]); if (G[17] != G[3]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08C74884u); } } G[4] = G[16]; call_here(rt, ctx, 0x08B640F4u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08A709CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD860u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x18u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
void func_08A70A48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD860u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x18u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
void func_08AB4724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CD4A58u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x24u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B1E9F0u); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
void func_08C2C2F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[17] = G[6]; if (G[5] != 0u) { G[16] = G[4]; G[18] = 0u; do { G[4] = G[16]; G[5] = G[17]; G[18] += 1u; if (G[16] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[2] = word(rt, G[17] + 4u); G[4] = G[16] + 8u; G[5] = G[17] + 8u; put(rt, G[16] + 4u, G[2]); call_here(rt, ctx, 0x08A76ABCu); } G[16] += 0xCu; } while (G[19] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C2C3F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[17] = G[6]; if (G[5] != 0u) { G[16] = G[4]; G[18] = 0u; do { G[4] = G[16]; G[5] = G[17]; G[18] += 1u; if (G[16] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[2] = word(rt, G[17] + 4u); G[4] = G[16] + 8u; G[5] = G[17] + 8u; put(rt, G[16] + 4u, G[2]); call_here(rt, ctx, 0x08A76ABCu); } G[16] += 0xCu; } while (G[19] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BFEDA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; G[18] = G[5]; while (G[18] != 0u) { G[5] = word(rt, G[18] + 0xCu); G[4] = G[19]; G[16] = G[18] + 0x10u; call_here(rt, ctx, 0x08BFEDA4u); G[4] = G[18] + 0x14u; G[17] = word(rt, G[18] + 8u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A69D68u); G[4] = G[18]; G[5] = 0x18u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[18] = G[17]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C2AE10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; G[18] = G[5]; while (G[18] != 0u) { G[5] = word(rt, G[18] + 0xCu); G[4] = G[19]; G[16] = G[18] + 0x10u; call_here(rt, ctx, 0x08C2AE10u); G[4] = G[18] + 0x14u; G[17] = word(rt, G[18] + 8u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A69D68u); G[4] = G[18]; G[5] = 0x18u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[18] = G[17]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BBD8CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0xFFFFFFFFu; G[16] = G[5]; G[2] = word(rt, G[5] + 4u) - 1u; put(rt, G[5] + 4u, G[2]); if (G[2] == G[3]) { G[3] = word(rt, G[5]); G[2] = 0x08D77498u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08C74884u); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } } G[16] = s0; G[17] = s1; }
void func_08BBEB68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0xFFFFFFFFu; G[16] = G[5]; G[2] = word(rt, G[5] + 4u) - 1u; put(rt, G[5] + 4u, G[2]); if (G[2] == G[3]) { G[3] = word(rt, G[5]); G[2] = 0x08D75298u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } } G[16] = s0; G[17] = s1; }
void func_08B85948(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[2] = word(rt, G[4]); G[16] = word(rt, G[5]); G[4] = 0x08C97BA4u; G[19] = word(rt, G[2] + 0x88u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; G[6] = G[18]; G[25] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, G[25]); }
void func_08B89BB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[2] = word(rt, G[4]); G[16] = word(rt, G[5]); G[4] = 0x08C98D34u; G[19] = word(rt, G[2] + 0x88u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; G[6] = G[18]; G[25] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, G[25]); }
void func_08B7878C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[5] + 8u); G[7] = G[4]; G[3] = G[2] - 1u; put(rt, G[5] + 8u, G[3]); if (static_cast<std::int32_t>(G[3]) >= 0) { G[2] = word(rt, G[5]); store8(G[2], G[4]); G[3] = word(rt, G[5]); G[7] = load8(G[3]); G[2] = G[3] + 1u; put(rt, G[5], G[2]); G[2] = G[7]; return; } G[2] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) { G[3] = word(rt, G[5]); G[4] = 0xAu; store8(G[3], G[7]); G[2] = word(rt, G[5]); G[3] = load8(G[2]); G[8] = G[2] + 1u; G[2] = 0xAu; G[7] = G[3]; if (G[3] != G[2]) { G[2] = G[7]; put(rt, G[5], G[8]); return; } } jump(ctx, 0x08B80324u); }
void func_08B7A340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[5] + 8u); G[7] = G[4]; G[3] = G[2] - 1u; put(rt, G[5] + 8u, G[3]); if (static_cast<std::int32_t>(G[3]) >= 0) { G[2] = word(rt, G[5]); store8(G[2], G[4]); G[3] = word(rt, G[5]); G[7] = load8(G[3]); G[2] = G[3] + 1u; put(rt, G[5], G[2]); G[2] = G[7]; return; } G[2] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) { G[3] = word(rt, G[5]); G[4] = 0xAu; store8(G[3], G[7]); G[2] = word(rt, G[5]); G[3] = load8(G[2]); G[8] = G[2] + 1u; G[2] = 0xAu; G[7] = G[3]; if (G[3] != G[2]) { G[2] = G[7]; put(rt, G[5], G[8]); return; } } jump(ctx, 0x08B80324u); }
void func_08B0F06C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x110u); G[16] = G[4]; G[4] = frame.at(0u); G[17] = G[5] % 0x100u; call_here(rt, ctx, 0x08B0E0CCu); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08B0EA48u); G[16] = G[2]; G[3] = 0x9u; G[2] = 0x8u; if (G[17] == 0u) G[3] = G[2]; G[4] = G[16]; G[17] = 0x15u; if (G[16] != 0u) { put(rt, G[16] + 0x7Cu, G[3]); call_here(rt, ctx, 0x08B0DE3Cu); G[4] = G[16]; G[17] = word(rt, G[16] + 0xA8u); call_here(rt, ctx, 0x08B0EA58u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0DDF0u); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08B0F0E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x110u); G[16] = G[4]; G[4] = frame.at(0u); G[17] = G[5] % 0x100u; call_here(rt, ctx, 0x08B0E0CCu); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08B0EA48u); G[16] = G[2]; G[3] = 0xBu; G[2] = 0xAu; if (G[17] == 0u) G[3] = G[2]; G[4] = G[16]; G[17] = 0x15u; if (G[16] != 0u) { put(rt, G[16] + 0x7Cu, G[3]); call_here(rt, ctx, 0x08B0DE3Cu); G[4] = G[16]; G[17] = word(rt, G[16] + 0xA8u); call_here(rt, ctx, 0x08B0EA58u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0DDF0u); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08B0D580(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    total_over_list(rt, ctx, 0x48u);
}
void func_08B0D5FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    total_over_list(rt, ctx, 0x4Cu);
}
void func_088056F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x088057CCu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08805B1Cu); for (std::uint32_t fn : {0x08805774u, 0x08805B88u, 0x08805B90u, 0x08AC2BD8u, 0x088057A8u, 0x08805578u, 0x088057F8u, 0x08ABCE2Cu}) call_here(rt, ctx, fn); } G[16] = s0; G[17] = s1; jump(ctx, 0x08AC4398u); }
void func_0880AF30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBA3A0u; G[17] = G[4] + 0xE8u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBA5D8u; put(rt, G[4] + 0x38u, G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xE8u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0xE8u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x0896BC0Cu); G[4] = G[16]; G[5] = 0xF0u; G[6] = 4u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5BC54u); }
void func_08860500(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; G[19] = G[5]; G[5] = G[7] % 0x100u; G[18] = G[6] % 0x100u; G[17] = G[4]; G[3] = word(rt, G[4]); store8(G[3] + 0x3FDBu, G[2]); G[4] = word(rt, G[4]); G[16] = word(rt, G[3] + 0x5ACu); call_here(rt, ctx, 0x08860080u); G[7] = word(rt, G[17]); G[4] = G[16]; G[5] = G[19]; G[6] = G[18]; G[7] += 0x3E7Cu; call_here(rt, ctx, 0x088D7DFCu); G[3] = word(rt, G[17]); store8(G[3] + 0x3FDBu, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088723F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x130u; G[17] = G[4]; G[4] = G[18]; G[16] = G[5]; call_here(rt, ctx, 0x08B4E648u); G[4] = G[16]; G[2] = (word(rt, G[17] + 0x100u) >> 1) % 2u; G[5] = G[18]; if (G[2] != 0u) { G[6] = word(rt, G[17] + 0x104u); call_here(rt, ctx, 0x0886CBE8u); G[4] = G[18]; tail = G[2] != 0u; } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, 0x08B507B8u); }
void func_08872834(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x90u); G[18] = G[4]; G[17] = frame.at(0x40u); G[4] = G[17]; G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 0xCu); G[16] = G[5]; call_here(rt, ctx, G[2]); G[5] = G[17]; G[4] = G[18] + 0x80u; call_here(rt, ctx, 0x08B4E734u); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 8u); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = G[18] + 0xC0u; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B4E734u); G[2] = 1u; store8(G[18] + 0x74u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08879D98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[6] = G[5]; G[16] = G[4]; G[2] = sext(load8(G[5]), 8u); G[4] = frame.at(4u); if (G[2] != 0u) { G[5] = word(rt, G[16]); call_here(rt, ctx, 0x0886C798u); G[5] = word(rt, frame.at(4u)); G[4] = G[16]; call_here(rt, ctx, 0x08876850u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } } G[16] = s0; }
void func_0887B060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B9AB4Cu); G[5] = G[16]; G[4] = G[17] + 0x10u; call_here(rt, ctx, 0x08B9A958u); G[4] = frame.at(0x10u); call_here(rt, ctx, 0x08B8ED98u); G[4] = word(rt, frame.at(4u)); G[5] = word(rt, frame.at(8u)); G[6] = frame.at(0u); call_here(rt, ctx, 0x08B8FE44u); G[2] = word(rt, frame.at(4u)); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[4] = G[17]; call_here(rt, ctx, 0x0896275Cu); put(rt, G[17] + 0x30u, 0u); put(rt, G[17] + 0x2Cu, 0u); } G[16] = s0; G[17] = s1; }
void func_088819D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[2] = (word(rt, G[4] + 0x16ECu) >> 2) % 2u; G[4] = G[5]; bool zero = false; if (G[2] != 0u) { call_here(rt, ctx, 0x0886B120u); if (G[2] != 0u) zero = true; else { G[4] = G[17]; call_here(rt, ctx, 0x0886BAECu); G[3] = 0u; if (G[2] != 0u) { G[2] = G[3]; zero = true; } else { G[2] = word(rt, G[16] + 0x16ECu); G[2] = G[2] - (G[2] % 8u) + (G[2] % 4u); put(rt, G[16] + 0x16ECu, G[2]); } } } if (zero) G[3] = 0u; else { G[2] = word(rt, G[16] + 0x16F0u); G[3] = static_cast<std::int32_t>(G[2]) >= 0 ? 1u : 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
void func_088854DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[7] = 0u; G[16] = G[5]; if (static_cast<std::int32_t>(G[6]) >= 0) { G[2] = sext(load16(G[4] + 0x7Au), 16u); G[3] = (G[6] << 1) + G[4]; if (static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[2])) { G[4] = word(rt, G[4] + 0x48u); G[5] = sext(load16(G[3] + 0x7Cu), 16u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x34u); call_here(rt, ctx, G[2]); ctx.fpr[1] = float_at(rt, G[2] + 0x30u); G[7] = 1u; put_float(rt, G[16], ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[2] + 0x34u); put_float(rt, G[16] + 4u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[2] + 0x38u); put_float(rt, G[16] + 8u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[2] + 0x3Cu); put_float(rt, G[16] + 0xCu, ctx.fpr[0]); } } G[2] = G[7]; } G[16] = s0; }
void func_0888654C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[5]); G[18] = word(rt, G[4] + 8u); G[4] = G[5]; G[2] = word(rt, G[3] + 0x24u); G[17] = word(rt, G[16] + 4u); call_here(rt, ctx, G[2]); if (G[18] != 0u) { G[5] = G[2]; if (G[17] != 0u) { G[6] = G[18]; G[7] = G[17]; if (G[2] != 0u) { G[4] = word(rt, G[16] + 0xCu); tail = true; } } } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, 0x0888619Cu); }
void func_0888C03C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0xC0u); G[19] = G[7]; G[18] = G[5]; G[17] = G[6]; G[16] = G[4]; G[2] = word(rt, G[4] + 0x2Cu); G[4] = G[5]; G[5] = G[6]; if (G[2] != 0u) { G[6] = word(rt, G[16] + 0x30u); call_here(rt, ctx, G[2]); } G[4] = word(rt, G[16] + 0x18u); G[5] = frame.at(0u); G[2] = 0x1Du; put(rt, frame.at(8u), G[18]); put(rt, frame.at(0xCu), G[17]); put(rt, frame.at(0x10u), G[19]); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x088936A4u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08895B80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] + 0x20u; G[16] = G[4]; G[18] = word(rt, G[4] + 0x1Cu); put(rt, G[4] + 4u, G[6]); G[4] = G[18]; put(rt, G[16], G[5]); put(rt, G[16] + 8u, 0u); put(rt, G[16] + 0xCu, 0u); call_here(rt, ctx, 0x0892B440u); G[4] = G[18] + 0x20u; call_here(rt, ctx, 0x0892B440u); G[2] = G[16] + 0x28u; put(rt, G[18] + 0x40u, 0u); put(rt, G[16] + 0x24u, 0u); store8(G[16] + 0x18u, 0u); put(rt, G[16] + 0x28u, G[17]); put(rt, G[2] + 4u, G[17]); put(rt, G[2] + 0xCu, 0u); store8(G[2] + 8u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0889947C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[6]; G[4] = word(rt, G[4] + 0xCu); call_here(rt, ctx, 0x088F8D58u); G[4] = G[2]; G[6] = frame.at(0u); G[5] = frame.at(4u); G[3] = 0u; if (G[2] != 0u) { G[3] = word(rt, G[2]); G[2] = word(rt, G[3] + 0x78u); call_here(rt, ctx, G[2]); G[16] = G[2]; G[4] = G[17]; if (G[2] != 0u) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x089518F4u); G[5] = load8(frame.at(0u)); G[4] = G[17]; call_here(rt, ctx, 0x08951904u); } G[3] = G[16]; } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
void func_088A117C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 4u; G[16] = G[4]; G[4] = G[19]; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[16] + 0x38u); if (static_cast<std::int32_t>(G[2]) > 0) { G[18] = 0u; G[17] = 0u; do { G[4] = word(rt, G[16] + 0x3Cu); G[18] += 1u; G[4] += G[17]; call_here(rt, ctx, 0x088A1004u); G[2] = word(rt, G[16] + 0x38u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[17] += 0x7Cu; } while (G[2] != 0u); } G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
void func_088A6628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x088A6608u); G[4] = G[2]; G[2] = word(rt, G[16]); if (static_cast<std::int32_t>(G[2]) >= 0) store8(G[4] + 0x161u, G[2]); G[2] = word(rt, G[16] + 4u); if (static_cast<std::int32_t>(G[2]) >= 0) store8(G[4] + 0x162u, G[2]); G[2] = word(rt, G[16] + 8u); if (static_cast<std::int32_t>(G[2]) >= 0) store8(G[4] + 0x163u, G[2]); G[3] = word(rt, G[16] + 0xCu); if (static_cast<std::int32_t>(G[3]) >= 0) { G[2] = 0u; if (G[3] != 0u) { G[2] = 0xBu; G[2] -= G[3]; G[2] %= 0x100u; } store8(G[4] + 0x14Eu, G[2]); } G[5] = word(rt, G[16] + 0x10u); if (static_cast<std::int32_t>(G[5]) >= 0) store8(G[4] + 0x126u, G[5]); } G[16] = s0; }
void func_088D2C8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = G[4]; put(rt, frame.at(0x20u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x088DB5C4u); ctx.fpr[0] = 0.0f; if (G[2] != 0u) { G[4] = word(rt, G[16]); call_here(rt, ctx, 0x088DB5C4u); ctx.fpr[12] = ctx.fpr[20]; G[4] = frame.at(0u); G[5] = G[2]; G[6] = G[17]; call_here(rt, ctx, 0x088FAC80u); ctx.fpr[0] = float_at(rt, frame.at(4u)); ctx.fpr[1] = 0.0f; if (ctx.fpr[0] < ctx.fpr[1]) ctx.fpr[0] = ctx.fpr[1]; } } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; }
void func_088DA964(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x088D9F80u); G[4] = G[16] << 5; G[3] = G[16] << 7; G[3] -= G[4]; G[3] -= G[16]; G[3] <<= 3; if (G[2] != 0u) { G[4] = word(rt, G[17] + 0xC0u) + G[3]; call_here(rt, ctx, 0x088E89E4u); G[4] = word(rt, G[17] + 0x14Cu); G[5] = G[16]; call_here(rt, ctx, 0x088F8D58u); G[4] = G[2]; tail = G[2] != 0u; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x088F8924u); }
void func_088E43D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[16] = G[4]; G[4] = word(rt, G[4]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1Cu); G[17] = G[5]; call_here(rt, ctx, G[2]); G[2] = word(rt, G[16] + 4u); G[5] = G[17]; G[6] = G[18]; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 0x1Cu); target = G[25]; } } G[16] = s0; G[17] = s1; G[18] = s2; if (target != 0u) jump(ctx, target); }
void func_088E5300(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0xFFFFFFFFu; G[16] = G[4]; G[3] = word(rt, G[4]); G[5] = word(rt, G[3] + 0x548u); G[6] = 0u; if (G[5] != G[2]) { G[2] = word(rt, G[3] + 0x54Cu); G[4] = G[3]; if (G[5] == G[2]) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x38u); call_here(rt, ctx, G[2]); G[6] = 0u; if (G[2] != 0u) { G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x34u); call_here(rt, ctx, G[2]); G[6] = G[2] != 0u ? 1u : 0u; } } } G[2] = G[6]; } G[16] = s0; }
void func_088E6B84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[3] = 1u; G[16] = G[4]; G[2] = word(rt, G[4]); G[5] = sext(load8(G[2] + 0x52Du), 8u); G[4] = G[2] + 0xECu; if (G[5] == G[3]) { call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); if (G[2] != 0u) { store8(G[2] + 6u, 0u); G[2] = word(rt, G[16]); store8(G[2] + 0x52Du, 0u); } G[4] = word(rt, G[16]) + 0xECu; tail = true; } } G[16] = s0; if (tail) jump(ctx, 0x08B3457Cu); }
void func_088FDA84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x47636966u; G[17] = G[5]; G[3] = __builtin_bswap32(word(rt, G[4])); G[16] = G[4]; bool ok = false; if (G[3] == G[2]) { call_here(rt, ctx, 0x088FDA60u); G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { call_here(rt, ctx, 0x088FD9ACu); G[3] = __builtin_bswap32(word(rt, G[2] + 4u)); G[4] = G[17] << 2; G[3] += G[4]; G[2] = __builtin_bswap32(word(rt, G[3])); ok = true; } } if (!ok) G[2] = 0u; } G[16] = s0; G[17] = s1; }
void func_088FE99C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 0x10u; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; store8(G[17] + 0xBu, 0u); call_here(rt, ctx, 0x088FE6BCu); G[4] = G[17]; call_here(rt, ctx, 0x088FE308u); G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16]; call_here(rt, ctx, 0x08B28DC4u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[17]); call_here(rt, ctx, G[2]); put(rt, G[17], 0u); } put(rt, G[17] + 4u, 0u); } G[16] = s0; G[17] = s1; }
void func_08905A18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; for (std::uint32_t off = 4u; off <= 0x18u; off += 4u) { G[4] = word(rt, G[16] + off); call_here(rt, ctx, 0x08BD2D48u); } G[4] = word(rt, G[16] + 0x50u); call_here(rt, ctx, 0x08BD2C50u); G[4] = word(rt, G[16] + 0x54u); call_here(rt, ctx, 0x08BD2C50u); G[2] = word(rt, G[16] + 0x84u); G[4] = G[2]; tail = G[2] != 0u; } G[16] = s0; if (tail) jump(ctx, 0x08AF75A0u); }
void func_08905EB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[4] = word(rt, G[4] + 4u); call_here(rt, ctx, 0x08905E90u); for (std::uint32_t off = 8u; off <= 0x10u; off += 4u) { ctx.fpr[12] = ctx.fpr[20]; G[4] = word(rt, G[16] + off); G[5] = G[17]; call_here(rt, ctx, 0x08905E90u); } ctx.fpr[12] = ctx.fpr[20]; G[4] = word(rt, G[16] + 0x14u); G[5] = G[17]; } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x08905E90u); }
void func_08908DD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = load16(G[4] + 2u); G[1] = 0x7F7FFFFFu; ctx.fpr[6] = std::bit_cast<float>(G[1]); G[2] = word(rt, G[4] + 0xCu); if (static_cast<std::int32_t>(G[6]) > 0) { ctx.fpr[5] = float_at(rt, G[5] + 8u); ctx.fpr[4] = float_at(rt, G[5]); ctx.fpr[3] = float_at(rt, G[5] + 4u); G[3] = 0u; ctx.fpr[0] = float_at(rt, G[2]); for (;;) { ctx.fpr[1] = float_at(rt, G[2] + 4u); ctx.fpr[2] = float_at(rt, G[2] + 8u); ctx.fpr[0] = ctx.fpr[4] - ctx.fpr[0]; ctx.fpr[1] = ctx.fpr[3] - ctx.fpr[1]; ctx.fpr[2] = ctx.fpr[5] - ctx.fpr[2]; G[3] += 1u; ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[0]; ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[1]; ctx.fpr[2] = ctx.fpr[2] * ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[2]; G[2] += 0xCu; if (ctx.fpr[0] < ctx.fpr[6]) ctx.fpr[6] = ctx.fpr[0]; if (G[3] == G[6]) break; ctx.fpr[0] = float_at(rt, G[2]); } } ctx.fpr[0] = ctx.fpr[6]; }
void func_0891601C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[5]; G[19] = G[6] % 0x100u; G[2] = word(rt, G[4]); G[18] = G[4]; if (static_cast<std::int32_t>(G[2]) > 0) { G[16] = G[4]; G[17] = 0u; do { G[4] = word(rt, G[16] + 4u); G[5] = G[20]; G[6] = G[19]; call_here(rt, ctx, 0x08915E94u); G[2] = word(rt, G[18]); G[17] += 1u; G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[16] += 4u; } while (G[2] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_0891A7D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; std::uint32_t target; { GuestFrame frame(ctx, 0x10u); G[1] = 0x41C80000u; ctx.fpr[13] = std::bit_cast<float>(G[1]); G[1] = 0x40400000u; ctx.fpr[12] = std::bit_cast<float>(G[1]); G[16] = G[4]; put(rt, G[4] + 0x1FCu, G[5]); if (static_cast<std::int32_t>(G[5]) > 0) { G[4] = word(rt, G[4] + 0x1F8u); G[1] = 0x3F800000u; ctx.fpr[12] = std::bit_cast<float>(G[1]); G[1] = 0x40A00000u; ctx.fpr[13] = std::bit_cast<float>(G[1]); target = 0x0891A7CCu; } else { G[4] = word(rt, G[4] + 0x1F8u); call_here(rt, ctx, 0x0891A7CCu); G[16] = word(rt, G[16] + 0x1F8u); G[4] = G[16]; call_here(rt, ctx, 0x0891A698u); ctx.fpr[12] = ctx.fpr[0]; ctx.fpr[13] = 0.0f; G[4] = G[16]; target = 0x0891A6A0u; } } G[16] = s0; jump(ctx, target); }
void func_0891C7C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = G[4]; G[10] = G[4] + 0xCu; G[8] = 0u; G[11] = 3u; do { G[2] = G[8] << 2; G[4] = G[2] + G[6]; G[5] = G[2] + G[7]; ctx.fpr[2] = float_at(rt, G[4]); ctx.fpr[0] = float_at(rt, G[5]); G[3] = G[9] + G[2]; G[8] += 1u; ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[2]; G[2] = G[10] + G[2]; ctx.fpr[0] = ctx.fpr[12] * ctx.fpr[0]; ctx.fpr[2] = ctx.fpr[2] + ctx.fpr[0]; put_float(rt, G[3], ctx.fpr[2]); ctx.fpr[1] = float_at(rt, G[4] + 0xCu); ctx.fpr[0] = float_at(rt, G[5] + 0xCu); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[12] * ctx.fpr[0]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[2], ctx.fpr[1]); } while (G[8] != G[11]); ctx.fpr[1] = float_at(rt, G[6] + 0x18u); ctx.fpr[0] = float_at(rt, G[7] + 0x18u); G[2] = G[9]; ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[12]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[9] + 0x18u, ctx.fpr[1]); }
void func_0891C8A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4]); G[3] = word(rt, G[2] + 0x44u); G[16] = G[4]; call_here(rt, ctx, G[3]); G[2] = G[16] + 0x1F8u; G[1] = 0xC2B40000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[2] + 8u, ctx.fpr[0]); G[3] = G[16] + 0x204u; G[4] = G[16] + 0x210u; G[1] = 0x43B40000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); G[1] = 0x41200000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put(rt, G[2] + 4u, 0u); put_float(rt, G[3] + 8u, ctx.fpr[1]); put(rt, G[3] + 4u, 0u); put_float(rt, G[4] + 8u, ctx.fpr[0]); put(rt, G[4] + 4u, 0u); put(rt, G[16] + 0x1F8u, 0u); put(rt, G[16] + 0x204u, 0u); put(rt, G[16] + 0x23Cu, 0u); put(rt, G[16] + 0x210u, 0u); put(rt, G[16] + 0x238u, 0u); } G[16] = s0; }
void func_08927A0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08927120u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x24u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08B4E734u); G[2] = load8(G[17] + 0x2107u); G[1] = 0x3FC90FDBu; ctx.fpr[12] = std::bit_cast<float>(G[1]); G[4] = G[16]; tail = G[2] != 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B4F47Cu); }
void func_0893641C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = 0x08CE0000u; G[4] = word(rt, 0x08CDDDACu); G[3] = word(rt, 0x08CDDDB0u); G[2] = 0xFFFFFFFFu; if (G[4] == G[2]) { G[2] = G[3]; return; } G[7] = 0u; if (G[4] != G[5]) { G[6] = 0x08CDDDB4u; G[4] = word(rt, G[6]); for (;;) { G[2] = 0xFFFFFFFFu; G[6] += 8u; G[7] += 1u; if (G[4] == G[2]) { G[2] = G[3]; return; } if (G[4] == G[5]) break; G[4] = word(rt, G[6]); } } G[3] = 0x08CDDDACu; G[2] = (G[7] << 3) + G[3]; G[3] = word(rt, G[2] + 4u); G[2] = G[3]; }
void func_08939178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x90u); G[16] = frame.at(0x40u); G[6] = 1u; G[4] = G[16]; call_here(rt, ctx, 0x08B10204u); G[6] = frame.at(0u); G[7] = frame.at(0x70u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16]); G[4] = word(rt, G[16] + 4u); put(rt, G[6] + 8u, G[2]); put(rt, G[6], G[3]); put(rt, G[6] + 4u, G[4]); G[2] = word(rt, frame.at(0x20u)); } G[16] = s0; }
void func_089416D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] %= 0x100u; G[11] %= 0x100u; G[8] %= 0x100u; G[10] %= 0x100u; ctx.fpr[3] = static_cast<float>(static_cast<std::int32_t>(G[9])); ctx.fpr[5] = static_cast<float>(static_cast<std::int32_t>(G[11])); G[1] = 0x40A00000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[5] = ctx.fpr[5] * ctx.fpr[0]; ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(G[8])); ctx.fpr[3] = ctx.fpr[3] * ctx.fpr[0]; ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(G[10])); G[1] = 0x3C23D70Au; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[1] = 0x411CCCCDu; ctx.fpr[4] = std::bit_cast<float>(G[1]); ctx.fpr[5] = ctx.fpr[5] * ctx.fpr[4]; ctx.fpr[2] = ctx.fpr[2] * ctx.fpr[0]; ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[0]; ctx.fpr[3] = ctx.fpr[3] * ctx.fpr[4]; put_float(rt, G[4], ctx.fpr[1]); put_float(rt, G[5], ctx.fpr[3]); put_float(rt, G[6], ctx.fpr[2]); put_float(rt, G[7], ctx.fpr[5]); }
void func_08947C74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), bits_of(f21)); ctx.fpr[21] = ctx.fpr[12]; G[16] = G[4]; put(rt, frame.at(0x10u), bits_of(f20)); call_here(rt, ctx, 0x08947B98u); ctx.fpr[20] = ctx.fpr[0]; ctx.fpr[12] = ctx.fpr[21]; G[4] = G[16]; call_here(rt, ctx, 0x08947B50u); ctx.fpr[12] = ctx.fpr[20] + ctx.fpr[21]; G[2] = 0x08CF0000u; ctx.fpr[0] = float_at(rt, 0x08CF2EC4u); G[4] = G[16]; const bool c = ctx.fpr[0] < ctx.fpr[12]; ctx.fpr[1] = ctx.fpr[12] - ctx.fpr[0]; if (c) { ctx.fpr[21] = ctx.fpr[21] - ctx.fpr[1]; ctx.fpr[12] = ctx.fpr[0]; } call_here(rt, ctx, 0x08947B44u); ctx.fpr[0] = ctx.fpr[21]; } G[16] = s0; ctx.fpr[20] = f20; ctx.fpr[21] = f21; }
void func_089776D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[2] = 1u; G[3] = G[5]; if (G[4] != G[2]) return; G[4] = 0x08CF404Cu; G[5] = 0x08CA2F48u; G[7] = 0x08977228u; G[8] = 0x0897A238u; G[9] = 0x0897724Cu; G[2] = 0xFFFFu; G[6] = 0x210u; if (G[3] != G[2]) return; call_here(rt, ctx, 0x08A92114u); G[4] = 0x08CF4068u; G[5] = 0x08C8BDACu; G[6] = 2u; } jump(ctx, 0x08B2095Cu); }
void func_08986058(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCE1A8u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x30u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x089ECC78u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_0899C900(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[8]; G[18] = G[7]; G[17] = G[4]; G[16] = G[6]; call_here(rt, ctx, 0x089B9EA4u); G[2] = 0x08CBCAB0u; G[4] = G[16]; put(rt, G[17], G[2]); put(rt, G[17] + 0x20u, G[16]); if (G[16] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[5] = G[18]; G[4] = G[17] + 0x24u; call_here(rt, ctx, 0x08A76ABCu); G[4] = G[17] + 0x28u; G[5] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08A983E8u); }
void func_089BA9E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[17] = G[5]; call_here(rt, ctx, 0x089BA708u); G[18] = word(rt, G[16] + 0x44u); G[19] = word(rt, G[17] + 0x44u); while (G[18] != 0u) { G[16] = word(rt, G[18] + 0xCu); G[17] = word(rt, G[19] + 0xCu); while (G[16] != 0u) { G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089BA9E4u); G[16] = word(rt, G[16] + 0x54u); G[17] = word(rt, G[17] + 0x54u); } G[18] = word(rt, G[18] + 0x18u); G[19] = word(rt, G[19] + 0x18u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_089C4590(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x089B0EACu); G[2] = 0x08CCD190u; put(rt, G[16], G[2]); G[3] = 2u; G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x180u, G[2]); G[4] = G[16] + 0x188u; put(rt, G[16] + 0x184u, G[3]); call_here(rt, ctx, 0x08AFB4B4u); G[2] = 0x08CE0000u; put(rt, G[16] + 0x25Cu, 0u); G[3] = 0x08CE0000u; ctx.fpr[2] = float_at(rt, 0x08CDE760u); ctx.fpr[3] = float_at(rt, 0x08CDE764u); G[2] = 0x08CF0000u; ctx.fpr[0] = std::bit_cast<float>(trunc_w_s(ctx.fpr[2])); ctx.fpr[1] = std::bit_cast<float>(trunc_w_s(ctx.fpr[3])); G[3] = word(rt, 0x08CF68E8u); ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[0]))); ctx.fpr[3] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[1]))); put_float(rt, G[3] + 0xCu, ctx.fpr[2]); put_float(rt, G[3] + 8u, ctx.fpr[3]); } G[16] = s0; }
void func_089E7020(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CF575Cu; G[16] = G[5]; G[18] = G[6]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; if (static_cast<std::int32_t>(G[16]) >= 0) { call_here(rt, ctx, 0x089E6B00u); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = G[17]; G[5] = G[16]; if (G[2] != 0u) { call_here(rt, ctx, 0x089E5814u); store16(G[2] + 0x20u, G[18]); } } G[4] = 0x08CF575Cu; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
void func_08A004F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; put(rt, frame.at(0x14u), bits_of(f21)); ctx.fpr[21] = ctx.fpr[13]; put(rt, frame.at(0x10u), bits_of(f20)); G[16] = word(rt, G[4] + 0xF4u); ctx.fpr[20] = ctx.fpr[12]; while (G[16] != 0u) { G[3] = word(rt, G[16]); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = ctx.fpr[21]; G[2] = word(rt, G[3] + 0x22Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08968A38u); G[16] = G[2]; } ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = ctx.fpr[21]; G[4] = G[17]; } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; ctx.fpr[21] = f21; jump(ctx, 0x0896ABF4u); }
void func_08A014DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[17] = frame.at(4u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08A01338u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08969244u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA8B14u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, frame.at(4u)); G[4] = G[16]; call_here(rt, ctx, 0x08A003F8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
// 0x08A1FF94 (a0 = ?, a1 = a count, a2 = a holder): when the count is positive, 0x08AC32A4(a0) gives a value kept in s1 and the word at
// a2 becomes s0 (a null one reported by 0x08A5BB7C with 0x08CAA6B4); the object's virtual +0x54 then takes s0 and its f0 goes to f12 for
// the tail call 0x08AC337C(s1). Nothing happens when the count is not positive.
void func_08A1FF94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = ctx.gpr[6];
        if (static_cast<s32>(ctx.gpr[5]) > 0) {
            call_here(rt, ctx, 0x08AC32A4u);
            const u32 object = word(rt, ctx.gpr[16]);
            const u32 kept = ctx.gpr[2];
            ctx.gpr[16] = object;
            ctx.gpr[4] = 0x08CAA6B4u;
            ctx.gpr[17] = kept;
            if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[3] = word(rt, object);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x54u);
            ctx.gpr[4] = object;
            call_here(rt, ctx, ctx.gpr[2]);
            ctx.fpr[12] = ctx.fpr[0];
            ctx.gpr[4] = kept;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08AC337Cu);
}
// 0x08A2E7C4 (a0 = an object): stores the vtable 0x08CBE590 at its start, then, when the global 0x08CF6648 is set and its byte
// 0x08CF664C is set too, releases it (0x08B097AC then 0x08B64654) and clears both; tail-calls 0x08A780B0(a0).
void func_08A2E7C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        ctx.gpr[2] = 0x08CBE590u;
        put(rt, ctx.gpr[4], ctx.gpr[2]);
        const u32 self = ctx.gpr[4];
        const u32 held = word(rt, 0x08CF6648u);
        ctx.gpr[16] = held;
        ctx.gpr[17] = self;
        if (held != 0u) {
            ctx.gpr[2] = load8(0x08CF664Cu);
            ctx.gpr[4] = held;
            if (ctx.gpr[2] != 0u) {
                call_here(rt, ctx, 0x08B097ACu);
                ctx.gpr[4] = held;
                call_here(rt, ctx, 0x08B64654u);
                put(rt, 0x08CF6648u, 0u);
                store8(0x08CF664Cu, 0u);
            }
        }
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08A780B0u);
}
// 0x08A40A54 (a0 = ?, a1 = ?, a2 = a count, a3 = ?): when the count is positive, 0x08A3F76C(sp) runs, 0x08A6C410(sp + 4, a3) fills the
// second slot, the word at sp (a null one reported by 0x08A5BB7C with 0x08CADA50) is handed to 0x08A4094C(object, sp + 4) and both
// slots are dropped by 0x08A5B9EC.
void func_08A40A54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 first = frame.at(0u);
    const u32 second = frame.at(4u);
    ctx.gpr[4] = first;
    ctx.gpr[17] = second;
    ctx.gpr[16] = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call_here(rt, ctx, 0x08A3F76Cu);
        ctx.gpr[5] = ctx.gpr[16];
        ctx.gpr[4] = second;
        call_here(rt, ctx, 0x08A6C410u);
        const u32 object = word(rt, first);
        ctx.gpr[16] = object;
        ctx.gpr[4] = 0x08CADA50u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = object;
        ctx.gpr[5] = second;
        call_here(rt, ctx, 0x08A4094Cu);
        ctx.gpr[4] = second;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A4D308 (a0 = an object): releases the member at +0x98 (0x08B61FC0 when set), has 0x08A5058C drop the one at +0x78, frees that
// member (its +0x14 passed with its +8 word to 0x08C1CC2C, then 0x08B64654), clears +0x78 and has 0x08B2EE2C release 0x08CF68F0;
// tail-calls 0x08A50AB0(a0).
void func_08A4D308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[2] = word(rt, G[4] + 0x98u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[4] = word(rt, G[17] + 0x78u); call_here(rt, ctx, 0x08A5058Cu); G[16] = word(rt, G[17] + 0x78u); G[4] = G[16] + 0x14u; if (G[16] != 0u) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C1CC2Cu); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[4] = 0x08CF68F0u; put(rt, G[17] + 0x78u, 0u); call_here(rt, ctx, 0x08B2EE2Cu); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A50AB0u); }
// 0x08A619FC (a0 = a selector, a1 = a mode): only the pair (1, 0xFFFF) does anything — 0x08A92114(0x08CFF1E0, 0x08CB0214, 0x5C,
// 0x08A615E4) with t0 = 0x08A62170 and t1 = 0x08A61608, then the tail call 0x08B1A8E4(0x08CFF1FC, 0x08A61614, 0). v0 = 1 / 0xFFFF on the
// two early returns, v1 = a1.
void func_08A619FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = ctx.gpr[5];
        if (ctx.gpr[4] != 1u) return;
        ctx.gpr[4] = 0x08CFF1E0u;
        ctx.gpr[5] = 0x08CB0214u;
        ctx.gpr[7] = 0x08A615E4u;
        ctx.gpr[8] = 0x08A62170u;
        ctx.gpr[9] = 0x08A61608u;
        ctx.gpr[2] = 0xFFFFu;
        ctx.gpr[6] = 0x5Cu;
        if (ctx.gpr[3] != 0xFFFFu) return;
        call_here(rt, ctx, 0x08A92114u);
        ctx.gpr[4] = 0x08CFF1FCu;
        ctx.gpr[5] = 0x08A61614u;
        ctx.gpr[6] = 0u;
    }
    jump(ctx, 0x08B1A8E4u);
}
// 0x08A75ED8 (a0 = a range with begin at +0, end at +4 and capacity at +8, 4-byte elements): when it holds exactly one element, a
// second one is appended — at capacity the range is grown by 0x08C25730(a0, end, begin), otherwise 0x08A6972C(end, begin) runs when end
// is set and end is advanced one element. v0 = the element count.
void func_08A75ED8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 self = ctx.gpr[4];
        const u32 begin = word(rt, self);
        const u32 end = word(rt, self + 4u);
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        ctx.gpr[3] = 1u;
        ctx.gpr[2] = count;
        ctx.gpr[16] = self;
        if (count == 1u) {
            const u32 capacity = word(rt, self + 8u);
            ctx.gpr[2] = capacity;
            ctx.gpr[5] = end;
            ctx.gpr[6] = begin;
            if (end == capacity) {
                tail = true;
            } else {
                u32 next = end;
                ctx.gpr[4] = end;
                ctx.gpr[5] = begin;
                if (end != 0u) {
                    call_here(rt, ctx, 0x08A6972Cu);
                    next = word(rt, self + 4u);
                }
                next += 4u;
                put(rt, self + 4u, next);
            }
        }
    }
    if (tail) jump(ctx, 0x08C25730u);
}
// 0x08A7FCD0 (a0 = a container): 0x08A5BC20(0x38, 4) allocates an element initialised by 0x08A7E914(element, 0x08CF6FDC), stored in the
// frame slot at sp; 0x08A76AB4(sp + 4, sp) fills the temporary at sp + 4, the container takes it (0x08A5BAD8 when it differs from
// sp + 4) and the temporary is dropped by 0x08A5B9EC.
void func_08A7FCD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1C}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[17] = self;
    ctx.gpr[4] = 0x38u;
    ctx.gpr[5] = 4u;
    const u32 slot = frame.at(4u);
    ctx.gpr[18] = slot;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 element = ctx.gpr[2];
    ctx.gpr[16] = element;
    ctx.gpr[4] = element;
    ctx.gpr[5] = 0x08CF6FDCu;
    call_here(rt, ctx, 0x08A7E914u);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = frame.at(0u);
    put(rt, frame.at(0u), element);
    call_here(rt, ctx, 0x08A76AB4u);
    ctx.gpr[4] = self;
    if (self != slot) {
        ctx.gpr[5] = word(rt, frame.at(4u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08A983F0 (a0 = a container, a1 = an object holding a range at +0x14): an empty range makes an empty value (0x08A76AA0); otherwise
// 0x08A76ABC(sp) builds the last element, end is stepped back one element and that element is dropped (0x08A5B9EC), the container takes
// the value (0x08A76ABC(container, sp)) and the temporary is dropped. v0 = the container.
void func_08A983F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[17] = self;
    const u32 range = ctx.gpr[5] + 0x14u;
    ctx.gpr[16] = range;
    const u32 begin = word(rt, ctx.gpr[5] + 0x14u);
    const u32 end = word(rt, range + 4u);
    ctx.gpr[3] = begin;
    ctx.gpr[2] = end;
    ctx.gpr[5] = end - 4u;
    if (begin == end) {
        call_here(rt, ctx, 0x08A76AA0u);
    } else {
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A76ABCu);
        const u32 stepped = word(rt, range + 4u) - 4u;
        ctx.gpr[4] = stepped;
        put(rt, range + 4u, stepped);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self;
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, 0x08A76ABCu);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[2] = self;
}
// 0x08AAC6BC (a0 = a container, a2 = an object): takes the object at +0x1C or, when that is null, the one at +0x18 (a null one reported
// by 0x08A5BB7C with 0x08CB32D4) and its +0xC word, then 0x08A97A6C(sp, first byte != 0) builds a value the container takes
// (0x08A76ABC) and the temporary is dropped by 0x08A5B9EC. v0 = the container.
void func_08AAC6BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[6];
    ctx.gpr[3] = object;
    ctx.gpr[16] = self;
    u32 source = word(rt, object + 0x1Cu);
    ctx.gpr[2] = source;
    ctx.gpr[6] = source;
    if (source == 0u) {
        const u32 fallback = word(rt, object + 0x18u);
        ctx.gpr[17] = fallback;
        ctx.gpr[4] = 0x08CB32D4u;
        if (fallback == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        source = word(rt, fallback + 0xCu);
        ctx.gpr[6] = source;
    }
    const u32 byte = sext(load8(source), 8u);
    ctx.gpr[5] = byte;
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = byte != 0u ? 1u : 0u;
    call_here(rt, ctx, 0x08A97A6Cu);
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = self;
}
// 0x08AB2B50 (a0 = an object): 0x08A7107C(a0) gives a code; when it is 0xD a second call gives another one and, unless that is 0xA,
// 0x08A70D40(a0, code, 0xA) runs; when the resulting code is 0xA the counter at +0x24 is incremented. v0 = the code (0xA after a 0xD).
void func_08AB2B50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_here(rt, ctx, 0x08A7107Cu);
    const u32 first = ctx.gpr[2];
    ctx.gpr[6] = first;
    ctx.gpr[2] = 0xDu;
    ctx.gpr[4] = self;
    u32 result = first;
    if (first == 0xDu) {
        call_here(rt, ctx, 0x08A7107Cu);
        const u32 second = ctx.gpr[2];
        ctx.gpr[3] = 0xAu;
        ctx.gpr[5] = second;
        ctx.gpr[4] = self;
        ctx.gpr[6] = 0xAu;
        result = 0xAu;
        if (second != 0xAu) {
            call_here(rt, ctx, 0x08A70D40u);
            ctx.gpr[6] = 0xAu;
        }
    }
    if (result == 0xAu) {
        const u32 count = word(rt, self + 0x24u) + 1u;
        ctx.gpr[2] = count;
        put(rt, self + 0x24u, count);
    }
    ctx.gpr[2] = result;
}
// 0x08ABF7EC (a0 = a list header with its node index at +0xC, a1 = the node array, 8-byte nodes): unlinks the node at that index in
// both directions — a null link at +0x18 / +0x1C means an end, so the header's +0x4 / +0x8 takes the other link — and then clears the
// node's own two links.
void func_08ABF7EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[4] + 0xCu); G[3] = G[7] << 3; G[6] = G[3] + G[5]; G[2] = word(rt, G[6] + 0x18u); G[3] += G[2]; if (G[2] != 0u) { G[2] = word(rt, G[6] + 0x1Cu); put(rt, G[3] + 0x1Cu, G[2]); G[7] = word(rt, G[4] + 0xCu); } else { G[2] = word(rt, G[6] + 0x1Cu); put(rt, G[4] + 4u, G[2]); } G[3] = G[7] << 3; G[6] = G[3] + G[5]; G[2] = word(rt, G[6] + 0x1Cu); G[3] += G[2]; if (G[2] != 0u) { G[2] = word(rt, G[6] + 0x18u); put(rt, G[3] + 0x18u, G[2]); G[7] = word(rt, G[4] + 0xCu); } else { G[2] = word(rt, G[6] + 0x18u); put(rt, G[4] + 8u, G[2]); } G[2] = (G[7] << 3) + G[5]; put(rt, G[2] + 0x18u, 0u); G[3] = (word(rt, G[4] + 0xCu) << 3) + G[5]; put(rt, G[3] + 0x1Cu, 0u); }
// 0x08AC3FD4 (a0 = an object, a1 = an id): when 0x08B35F60(id) gives a value below 0x80, 0x08AC3030(a0 + 0xC94) runs, 0x08B7BB6C
// (a0 + 0xCAC, id) builds a name, and 0x08AC3DDC(a0 + 0x9DC, name) decides: v0 = 1 when it returns non-zero, 0 otherwise (and 0 when
// the id is not below 0x80).
void func_08AC3FD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const u32 id = ctx.gpr[5];
    const u32 name = self + 0xCACu;
    ctx.gpr[18] = name;
    ctx.gpr[17] = id;
    ctx.gpr[16] = self;
    ctx.gpr[4] = id;
    call_here(rt, ctx, 0x08B35F60u);
    const bool below = ctx.gpr[2] < 0x80u;
    ctx.gpr[4] = self + 0xC94u;
    u32 result = 0u;
    ctx.gpr[3] = 0u;
    if (below) {
        call_here(rt, ctx, 0x08AC3030u);
        ctx.gpr[5] = id;
        ctx.gpr[4] = name;
        call_here(rt, ctx, 0x08B7BB6Cu);
        ctx.gpr[4] = self + 0x9DCu;
        ctx.gpr[5] = name;
        call_here(rt, ctx, 0x08AC3DDCu);
        result = ctx.gpr[2] != 0u ? 1u : 0u;
        ctx.gpr[3] = result;
    }
    ctx.gpr[2] = result;
}
// 0x08ACC070 (a0 = an object): when 0x08B319A4(0x08D69170) is set, or 0x08B327AC(0x08D69170, 1) is, runs 0x08ACB910(object, sp) and,
// when that gives non-zero, 0x08ACBC78(object, sp) with the word at sp + 0x30 cleared first. v0 = 0 on every path that does not reach
// 0x08ACBC78, its result otherwise.
void func_08ACC070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x60u); G[17] = G[4]; G[4] = 0x08D69170u; call_here(rt, ctx, 0x08B319A4u); G[4] = 0x08D69170u; G[5] = 1u; bool go = G[2] != 0u; if (!go) { call_here(rt, ctx, 0x08B327ACu); go = G[2] != 0u; if (!go) G[2] = 0u; } if (go) { G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08ACB910u); G[4] = G[17]; G[5] = frame.at(0u); if (G[2] == 0u) G[2] = 0u; else { put(rt, frame.at(0x30u), 0u); call_here(rt, ctx, 0x08ACBC78u); } } } G[16] = s0; G[17] = s1; }
// 0x08AD1E98 (a0 = an object, a1 = a record): sets the record's byte +0x5B, and when its signed halfword at +0xA is clear, runs
// 0x08B344E0(a0 + 0x40B0) and 0x08C3DBEC(a0 + 0x2A4, record) before the tail call 0x08B3457C(a0 + 0x40B0). v0 = 1 when it does.
void func_08AD1E98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 self = ctx.gpr[4];
        const u32 record = ctx.gpr[5];
        const u32 member = self + 0x40B0u;
        ctx.gpr[2] = 1u;
        ctx.gpr[18] = member;
        ctx.gpr[17] = self;
        ctx.gpr[4] = member;
        ctx.gpr[16] = record;
        const u32 count = sext(load16(record + 0xAu), 16u);
        ctx.gpr[3] = count;
        store8(record + 0x5Bu, 1u);
        if (count == 0u) {
            call_here(rt, ctx, 0x08B344E0u);
            ctx.gpr[4] = self + 0x2A4u;
            ctx.gpr[5] = record;
            call_here(rt, ctx, 0x08C3DBECu);
            ctx.gpr[4] = member;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B3457Cu);
}
// 0x08AE2434 (a0 = an object, a1 = a first value, a2 = a second one): clamps both to [-0x80, 0x80], converts them with 0x08ADFC5C
// (the first result kept in s0) and hands them to 0x08AE22E8(object, first, second).
void func_08AE2434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const s32 first = static_cast<s32>(ctx.gpr[5]);
    const s32 second = static_cast<s32>(ctx.gpr[6]);
    ctx.gpr[2] = 0x80u;
    ctx.gpr[3] = first < -0x80 ? 1u : 0u;
    ctx.gpr[18] = self;
    ctx.gpr[17] = second < 0x80 ? ctx.gpr[6] : 0x80u;
    if (second < -0x80) ctx.gpr[17] = 0xFFFFFF80u;
    ctx.gpr[5] = first < 0x80 ? ctx.gpr[5] : 0x80u;
    if (first < -0x80) ctx.gpr[5] = 0xFFFFFF80u;
    ctx.gpr[4] = ctx.gpr[5];
    call_here(rt, ctx, 0x08ADFC5Cu);
    ctx.gpr[4] = ctx.gpr[17];
    ctx.gpr[16] = ctx.gpr[2];
    call_here(rt, ctx, 0x08ADFC5Cu);
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = ctx.gpr[16];
    call_here(rt, ctx, 0x08AE22E8u);
}
// 0x08AE87F8 (a0 = a record of 12-byte entries starting at +0x1A, a1 = a float array, f12 = a scale): for the four entries (index 3
// down to 0) whose halfword at +6 is set, adds scale * (s16)+8 * 0x08CB6140 * 0x08CB6144 / (s16)+0xA to the float at a1 and stores its
// fractional part back; a1 advances one float per entry.
void func_08AE87F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0x08CB0000u; ctx.fpr[6] = float_at(rt, 0x08CB6140u); G[3] = 0x08CB0000u; ctx.fpr[5] = float_at(rt, 0x08CB6144u); G[4] += 0x1Au; G[3] = 3u; do { G[2] = sext(load16(G[4] + 6u), 16u); G[3] -= 1u; if (G[2] != 0u) { G[2] = sext(load16(G[4] + 8u), 16u); ctx.fpr[2] = float_at(rt, G[5]); ctx.fpr[1] = std::bit_cast<float>(G[2]); G[2] = sext(load16(G[4] + 0xAu), 16u); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[1]))); ctx.fpr[3] = std::bit_cast<float>(G[2]); ctx.fpr[0] = ctx.fpr[12] * ctx.fpr[0]; ctx.fpr[4] = static_cast<float>(static_cast<std::int32_t>(G[2])); ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[6]; ctx.fpr[1] = ctx.fpr[0] * ctx.fpr[5]; ctx.fpr[0] = ctx.fpr[1] / ctx.fpr[4]; ctx.fpr[2] = ctx.fpr[2] + ctx.fpr[0]; ctx.fpr[0] = std::bit_cast<float>(trunc_w_s(ctx.fpr[2])); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[0]))); ctx.fpr[2] = ctx.fpr[2] - ctx.fpr[1]; put_float(rt, G[5], ctx.fpr[2]); } G[4] += 0xCu; G[5] += 4u; } while (static_cast<std::int32_t>(G[3]) >= 0); }
// 0x08AEDC78 (a0 = ?, v0 = a flag word): 0x08AEDA20(a0, 0) gives an object (none: 0). Its byte +0x38 must be set and its byte +0x3A clear (else 0);
// then the signed bytes +0x39, +0x3B, +0x3C and +0x3D build the answer: bit 0 always, bit 1 when +0x39 is set, bit 2 when +0x3B is set, bit 4 when
// +0x3C is set and +0x39 clear, bit 5 when +0x3D is set.
void func_08AEDC78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 found = call_set(rt, ctx, 0x08AEDA20u, {ctx.gpr[4], 0u});
    u32 flags = 0u;
    if (found != 0u && load8(found + 0x38u) != 0u) {
        if (load8(found + 0x3Au) != 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        const u32 first = signed_byte(rt, found + 0x39u);
        flags = first != 0u ? 0x3u : 0x1u;
        if (signed_byte(rt, found + 0x3Bu) != 0u) flags |= 0x4u;
        if (signed_byte(rt, found + 0x3Cu) != 0u && first == 0u) flags |= 0x10u;
        if (signed_byte(rt, found + 0x3Du) != 0u) flags |= 0x20u;
    }
    ctx.gpr[2] = flags;
}
// 0x08AF1124 (a0 = a range with begin at +0 and end at +4, 8-byte elements): when it is not empty, 0x08C3EEE0(begin, end) runs with a2
// set to the exponent of two nearest the element count (2 * floor(log2(count)), 0 when count is 1), then the tail call
// 0x08C3E9B0(begin, end). v0 = end - begin.
void func_08AF1124(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = word(rt, G[4] + 4u); G[16] = word(rt, G[4]); G[2] = G[17] - G[16]; if (G[16] != G[17]) { G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); G[2] = 1u; G[6] = 0u; if (G[3] != G[2]) { do { G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[6] += 1u; } while (G[3] != G[2]); G[6] <<= 1; } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08C3EEE0u); G[4] = G[16]; G[5] = G[17]; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08C3E9B0u); }
// 0x08AF4504 (a0 = a result, a1 = a source): fills the result from the source — +0x4 = 0x08B65F0C(1 / source[+0x14]) * 0x42E52EE0,
// +0x10 = source[+0x14] / source[0], +0x8 = 0x08AF49B4(source) and +0xC = 0x08AF49D0(source).
void func_08AF4504(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    ctx.gpr[17] = self;
    ctx.gpr[16] = source;
    ctx.fpr[12] = 1.0f / float_at(rt, source + 0x14u);
    call_here(rt, ctx, 0x08B65F0Cu);
    put_float(rt, self + 4u, ctx.fpr[0] * std::bit_cast<float>(0x42E52EE0u));
    ctx.gpr[4] = source;
    put_float(rt, self + 0x10u, float_at(rt, source + 0x14u) / float_at(rt, source));
    call_here(rt, ctx, 0x08AF49B4u);
    ctx.gpr[4] = source;
    put_float(rt, self + 8u, ctx.fpr[0]);
    call_here(rt, ctx, 0x08AF49D0u);
    put_float(rt, self + 0xCu, ctx.fpr[0]);
}
// 0x08AF5CE4 (a0 = a result, a1 = a source record, a2 = three floats): 0x08AF56D8(sp, source + 0x40, three floats + 0xC, byte
// source[+0xC]) fills four floats at sp, copied to the result; then the three floats follow at +0x10, +0x14 and +0x18 and the byte at
// +0x1C is cleared.
void func_08AF5CE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 offsets = ctx.gpr[6];
    ctx.gpr[17] = offsets;
    ctx.gpr[6] = offsets + 0xCu;
    ctx.gpr[16] = self;
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[7] = load8(source + 0xCu);
    ctx.gpr[5] = source + 0x40u;
    call_here(rt, ctx, 0x08AF56D8u);
    const float w = float_at(rt, frame.at(0u));
    const float x = float_at(rt, frame.at(4u));
    const float y = float_at(rt, frame.at(8u));
    const float z = float_at(rt, frame.at(0xCu));
    put_float(rt, self, w);
    put_float(rt, self + 4u, x);
    put_float(rt, self + 8u, y);
    put_float(rt, self + 0xCu, z);
    put_float(rt, self + 0x10u, float_at(rt, offsets));
    put_float(rt, self + 0x14u, float_at(rt, offsets + 4u));
    store8(self + 0x1Cu, 0u);
    put_float(rt, self + 0x18u, float_at(rt, offsets + 8u));
}
// 0x08AF802C (a0 = a record): when its signed halfword at +0x2E is not positive, recomputes it as 0x30 + 4 * (count at +0x1E + value at
// +0x20) + 4 * the largest (width + height) over the `count` 8-byte entries at +0x58 (0 when there are none). v0 = the new halfword,
// sign extended.
void func_08AF802C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 stored = load16(self + 0x2Eu);
    ctx.gpr[3] = stored;
    ctx.gpr[2] = sext(stored, 16u);
    ctx.gpr[9] = self;
    if (static_cast<s32>(ctx.gpr[2]) > 0) return;
    const u32 count = load16(self + 0x1Eu);
    ctx.gpr[8] = count;
    ctx.gpr[2] = (load16(self + 0x20u) + count) << 2;
    ctx.gpr[3] = 0u;
    const u32 base = ctx.gpr[2] + 0x30u;
    ctx.gpr[10] = base;
    u32 largest = 0u;
    if (count != 0u) {
        u32 entry = word(rt, self + 0x58u);
        ctx.gpr[5] = entry;
        u32 index = 0u;
        do {
            const u32 sum = load16(entry + 6u) + load16(entry + 4u);
            index += 1u;
            ctx.gpr[6] = index;
            largest = static_cast<s32>(largest) > static_cast<s32>(sum) ? largest : sum;
            ctx.gpr[7] = largest;
            entry += 8u;
            ctx.gpr[5] = entry;
        } while (index < count);
    }
    const u32 result = (largest << 2) + base;
    ctx.gpr[3] = result;
    store16(self + 0x2Eu, result);
    ctx.gpr[2] = sext(result, 16u);
}
void func_08AFA974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4] + 0x2Cu; G[16] = G[4]; G[6] = word(rt, G[4] + 0x14u); G[5] = word(rt, G[4] + 0x10u); G[7] = word(rt, G[4] + 0x18u); G[8] = word(rt, G[4] + 0x1Cu); G[4] = G[17]; call_here(rt, ctx, 0x08B52CE4u); put(rt, G[18], G[17]); ctx.fpr[0] = float_at(rt, G[16] + 4u); ctx.fpr[1] = float_at(rt, G[16] + 8u); ctx.fpr[3] = float_at(rt, G[16] + 0xD8u); ctx.fpr[4] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[0]))); ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[1]))); ctx.fpr[0] = float_at(rt, G[16] + 0xDCu); put_float(rt, G[18] + 4u, ctx.fpr[3]); put_float(rt, G[18] + 0x10u, ctx.fpr[2]); put_float(rt, G[18] + 8u, ctx.fpr[0]); put_float(rt, G[18] + 0xCu, ctx.fpr[4]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AFCED4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[3] = G[4]; G[4] = G[2]; if (G[2] == 0u) return; ctx.fpr[0] = float_at(rt, G[3] + 0x14u); ctx.fpr[2] = float_at(rt, G[3] + 0x18u); ctx.fpr[5] = float_at(rt, G[3] + 0x10u); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[0]))); ctx.fpr[3] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[2]))); ctx.fpr[4] = float_at(rt, G[3] + 0xCu); ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[5]))); ctx.fpr[6] = ctx.fpr[1] * ctx.fpr[12]; ctx.fpr[5] = ctx.fpr[3] * ctx.fpr[13]; ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[4]))); ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[14]; ctx.fpr[3] = ctx.fpr[3] * ctx.fpr[15]; ctx.fpr[2] = ctx.fpr[2] + ctx.fpr[5]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[6]; ctx.fpr[1] = std::bit_cast<float>(trunc_w_s(ctx.fpr[1])); ctx.fpr[3] = std::bit_cast<float>(trunc_w_s(ctx.fpr[3])); ctx.fpr[2] = std::bit_cast<float>(trunc_w_s(ctx.fpr[2])); ctx.fpr[0] = std::bit_cast<float>(trunc_w_s(ctx.fpr[0])); G[2] = word(rt, G[2]); G[7] = bits_of(ctx.fpr[1]); G[6] = bits_of(ctx.fpr[2]); G[5] = bits_of(ctx.fpr[0]); G[25] = word(rt, G[2] + 0x34u); G[8] = bits_of(ctx.fpr[3]); jump(ctx, G[25]); }
void func_08B0A13C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x48u; G[16] = G[4]; G[4] = G[18]; G[17] = 0u; call_here(rt, ctx, 0x08B344E0u); G[3] = word(rt, G[16] + 4u); G[5] = word(rt, G[16]); if (G[3] != G[5]) { do { G[2] = (G[3] << 2) + G[16]; G[4] = load8(G[2] + 8u); G[3] += 1u; G[2] = G[17] << 8; G[3] %= 0x10u; G[17] = G[2] | G[4]; } while (G[3] != G[5]); } G[4] = G[18]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B10B38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 0x14u; G[18] = G[5] + 4u; G[17] = G[4]; G[4] = G[19]; G[16] = G[5]; call_here(rt, ctx, 0x08B34888u); G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[5] = G[16] + 0x3Cu; G[4] = G[17] + 0x4Cu; call_here(rt, ctx, 0x08B1FCD4u); G[4] = G[18]; put(rt, G[16] + 0xA4u, 0u); call_here(rt, ctx, 0x08B34B24u); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x08B10A7Cu); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B34B24u); }
void func_08B1728C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x130u); G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0CC04u); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x19F8u, G[2]); G[4] = G[16] + 0x18D4u; put(rt, G[16] + 0x19E0u, frame.at(0u)); store8(G[16] + 0x19DCu, 0u); put(rt, G[16] + 0x19FCu, 0u); put(rt, G[16] + 0x19F0u, 0u); put(rt, G[16] + 0x19ECu, 0u); call_here(rt, ctx, 0x08B28C74u); for (std::uint32_t off : {0x1900u, 0x192Cu, 0x1958u, 0x1984u, 0x19B0u}) { G[4] = G[16] + off; call_here(rt, ctx, 0x08B28C74u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0C808u); } G[16] = s0; }
void func_08B2DFB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0xFFFFFFFFu; G[18] = 0xFFFFFFFFu; for (;;) { call_here(rt, ctx, 0x08B2DEE4u); G[16] = G[2]; G[17] = G[3]; call_here(rt, ctx, 0x08B2DF58u); G[6] = G[16] - G[2]; G[4] = G[16] < G[6] ? 1u : 0u; G[7] = G[17] - G[3]; G[7] -= G[4]; if (G[18] == G[6]) { G[2] = G[18]; if (G[19] == G[7]) break; } G[18] = G[6]; G[19] = G[7]; } G[3] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B30F84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[2] = load8(G[4] + 5u); G[16] = G[4]; if (G[2] != 0u) { store8(G[4] + 6u, 0u); call_here(rt, ctx, 0x08B2E05Cu); G[6] = 0xF4240u; G[4] = G[2]; G[5] = G[3]; G[7] = 0u; call_here(rt, ctx, 0x08B6F518u); G[4] = G[16] + 0x10000u; put(rt, G[4] - 0x69C8u, G[2]); G[5] = frame.at(0u); G[6] = 8u; put(rt, G[4] - 0x69C4u, G[3]); G[7] = 5u; G[4] = G[16]; G[8] = 1u; G[9] = 1u; put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[3]); call_here(rt, ctx, 0x08B308FCu); } } G[16] = s0; }
void func_08B323E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; call_here(rt, ctx, 0x08B2E0B0u); G[19] = G[2]; call_here(rt, ctx, 0x08B35214u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08B344E0u); call_here(rt, ctx, 0x08C7AF08u); G[4] = 0x2C00u; G[17] = G[2]; call_here(rt, ctx, 0x08B318E4u); put(rt, G[18], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[19]; call_here(rt, ctx, 0x08B2E0A4u); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B325E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x60u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[4] = G[16]; G[5] = 2u; bool go = G[2] != 0u; if (!go) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x58u); call_here(rt, ctx, G[2]); G[3] = 0u; go = G[2] != 0u; } if (go) { G[2] = word(rt, G[16] + 4u); G[3] = 1u; if (G[2] == G[3]) G[3] = 0u; else { put(rt, G[16] + 4u, G[3]); call_here(rt, ctx, 0x08C7AEC8u); G[3] = 1u; if (static_cast<std::int32_t>(G[2]) < 0) { G[3] = 0u; put(rt, G[16] + 4u, 0u); } } } G[2] = G[3]; } G[16] = s0; }
void func_08B40D54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[2] = 0xCu; G[17] = G[7]; G[16] = G[4]; G[4] += 0x8DCu; if (G[8] == G[2]) { G[5] = load16(G[7] + 0xAu); call_here(rt, ctx, 0x08B3EE8Cu); G[3] = G[2]; G[4] = G[16]; if (G[2] != 0u) { G[2] = 1u; store8(G[3] + 4u, G[2]); call_here(rt, ctx, 0x08B402ACu); G[25] = word(rt, G[16] + 0x14u); if (G[25] != 0u) { G[4] = load16(G[17] + 0xAu); G[5] = word(rt, G[16] + 0x18u); target = G[25]; } } } } G[16] = s0; G[17] = s1; if (target != 0u) jump(ctx, target); }
void func_08B464E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x14u); G[16] = G[5]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x30u); if (G[3] == 0u) G[16] = 0u; else for (;;) { G[4] = word(rt, G[3]); G[2] = word(rt, G[4]); if (G[16] == G[2]) { G[16] = load8(G[4] + 0x32u); break; } G[3] = word(rt, G[3] + 8u); if (G[3] == 0u) { G[16] = 0u; break; } } G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x18u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08B59194(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x5Cu); G[3] = G[5] << 24; G[5] += 1u; G[11] = G[4]; put(rt, G[2], G[3]); G[8] = G[5] << 24; G[7] = G[2] + 4u; G[9] = 0u; G[10] = 4u; do { G[2] = word(rt, G[6]) >> 8; G[3] = word(rt, G[6] + 4u) >> 8; G[4] = word(rt, G[6] + 8u) >> 8; G[5] = word(rt, G[6] + 0xCu) >> 8; G[2] |= G[8]; G[3] |= G[8]; G[4] |= G[8]; G[5] |= G[8]; G[9] += 1u; put(rt, G[7], G[2]); G[6] += 0x10u; put(rt, G[7] + 4u, G[3]); put(rt, G[7] + 8u, G[4]); put(rt, G[7] + 0xCu, G[5]); G[7] += 0x10u; } while (G[9] != G[10]); put(rt, G[11] + 0x5Cu, G[7]); }
void func_08B59C14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = G[4]; G[2] = G[4]; G[3] = 2u; G[4] = 0x20u; do { store8(G[2] + 0x13u, G[3]); G[3] += 1u; store8(G[2] + 0x10u, 0u); G[2] += 0x10u; } while (G[3] != G[4]); G[5] = word(rt, G[6] + 0x210u); G[3] = word(rt, G[6] + 0x20Cu); G[2] = 0xFFFFFFFFu; G[4] = 1u; store8(G[6] + 0x204u, G[2]); put(rt, G[6] + 8u, G[3]); store8(G[6] + 0x206u, G[4]); store16(G[6] + 0x208u, G[5]); store8(G[6] + 0x1F0u, 0u); store8(G[6] + 0x1F3u, G[2]); store8(G[6], G[4]); store8(G[6] + 2u, G[2]); store8(G[6] + 3u, G[2]); store8(G[6] + 4u, G[2]); store8(G[6] + 5u, G[2]); store16(G[6] + 6u, G[5]); store8(G[6] + 0x201u, 0u); store8(G[6] + 0x200u, 0u); store8(G[6] + 0x203u, G[2]); store8(G[6] + 0x202u, G[2]); store8(G[6] + 0x205u, G[2]); }
void func_08B6F300(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[6] = 0u; G[7] = 0u; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08B71BD0u); G[4] = G[16]; G[5] = G[17]; if (static_cast<std::int32_t>(G[2]) >= 0) tail = true; else { G[2] = 0x80000000u; G[7] = G[17] ^ G[2]; G[4] = G[16]; G[5] = G[7]; call_here(rt, ctx, 0x08B6F1B8u); G[2] = 0u - G[2]; G[6] = G[2] != 0u ? 1u : 0u; G[3] = 0u - G[3]; G[3] -= G[6]; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B6F1B8u); }
void func_08B767D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; if (G[4] != 0u) { G[2] = word(rt, G[4]); G[5] = 0xFFFFFFFFu; G[3] = 0x7F8u; if (G[2] != 0u) { put(rt, G[16] + 0xCu, G[4]); put(rt, G[16] + 0x10u, G[3]); put(rt, G[16], G[5]); put(rt, G[16] + 4u, G[6]); put(rt, G[16] + 8u, G[7]); call_here(rt, ctx, 0x08C7A888u); G[5] = 0x08D70000u; G[3] = word(rt, 0x08D72CF8u); G[4] = G[2]; put(rt, G[16] + 0x14u, G[3]); G[3] = 0x08D70000u; put(rt, 0x08D72CF8u, G[16]); put(rt, 0x08D72CECu, G[2]); tail = true; } } } G[16] = s0; if (tail) jump(ctx, 0x08C7A8A8u); }
void func_08B8F7A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[4] != G[5]) { do { G[6] = G[4]; if (G[7] != 0u) { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[6] + 8u); put(rt, G[7] + 8u, G[2]); G[2] = word(rt, G[6] + 0xCu); put(rt, G[7] + 0xCu, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } } G[4] = G[6] + 0x10u; G[7] += 0x10u; } while (G[4] != G[5]); } G[2] = G[7]; }
void func_08B8FFA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[4] != G[5]) { do { G[6] = G[4]; if (G[7] != 0u) { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[6] + 8u); put(rt, G[7] + 8u, G[2]); G[2] = word(rt, G[6] + 0xCu); put(rt, G[7] + 0xCu, G[2]); if (G[2] != 0u) { G[4] = G[2] + 4u; G[2] = word(rt, G[4]) + 1u; put(rt, G[4], G[2]); G[2] = 1u; } } G[4] = G[6] + 0x10u; G[7] += 0x10u; } while (G[4] != G[5]); } G[2] = G[7]; }
void func_08B9045C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[4] != G[5]) { for (;;) { if (G[7] != 0u) { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[4] + 8u); put(rt, G[7] + 8u, G[2]); G[2] = word(rt, G[4] + 0xCu); put(rt, G[7] + 0xCu, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } } G[4] += 0x10u; G[7] += 0x10u; if (G[5] == G[4]) break; } } G[2] = G[7]; }
void func_08B9ECB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x78u; call_here(rt, ctx, 0x08B62344u); G[7] = G[2]; G[2] = 0x08CC07F8u; G[8] = G[16] + 0x74u; put(rt, G[7], G[2]); G[16] += 4u; G[6] = G[7] + 4u; do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[8]); G[3] = word(rt, G[16]); G[2] = G[7]; put(rt, G[6], G[3]); } G[16] = s0; }
void func_08BE4008(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0xCu; G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17] + 4u); while (G[4] != 0u) { G[16] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08B64654u); G[4] = G[16]; } G[4] = word(rt, G[17] + 8u); put(rt, G[17] + 4u, 0u); while (G[4] != 0u) { G[16] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08B64654u); G[4] = G[16]; } put(rt, G[17] + 8u, 0u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
void func_08BE5F04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[4]; if (G[5] == G[4]) return; G[9] = G[6] + 0x20u; G[8] = G[6] + 0x28u; do { ctx.fpr[0] = float_at(rt, G[6] + 0xCu); ctx.fpr[1] = float_at(rt, G[6] + 0x10u); G[2] = word(rt, G[6] + 4u); G[3] = word(rt, G[6] + 8u); ctx.fpr[2] = float_at(rt, G[6] + 0x14u); ctx.fpr[3] = float_at(rt, G[6] + 0x18u); ctx.fpr[4] = float_at(rt, G[6] + 0x1Cu); put(rt, G[4] + 4u, G[2]); G[7] += 0x30u; put(rt, G[4] + 8u, G[3]); put_float(rt, G[4] + 0xCu, ctx.fpr[0]); put_float(rt, G[4] + 0x10u, ctx.fpr[1]); put_float(rt, G[4] + 0x14u, ctx.fpr[2]); put_float(rt, G[4] + 0x18u, ctx.fpr[3]); put_float(rt, G[4] + 0x1Cu, ctx.fpr[4]); ctx.fpr[0] = float_at(rt, G[6] + 0x20u); put_float(rt, G[4] + 0x20u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[9] + 4u); put_float(rt, G[4] + 0x24u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[6] + 0x28u); put_float(rt, G[4] + 0x28u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[8] + 4u); put_float(rt, G[4] + 0x2Cu, ctx.fpr[1]); G[4] = G[7]; } while (G[5] != G[7]); }
void func_08BE6BD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[4] != G[5]) { G[8] = 0x08CCE6E0u; G[6] = G[4]; for (;;) { G[4] += 0x28u; if (G[7] != 0u) { ctx.fpr[0] = float_at(rt, G[6] + 0xCu); ctx.fpr[1] = float_at(rt, G[6] + 0x10u); G[2] = word(rt, G[6] + 4u); G[3] = word(rt, G[6] + 8u); ctx.fpr[2] = float_at(rt, G[6] + 0x14u); ctx.fpr[3] = float_at(rt, G[6] + 0x18u); ctx.fpr[4] = float_at(rt, G[6] + 0x1Cu); put(rt, G[7] + 4u, G[2]); put(rt, G[7] + 8u, G[3]); put_float(rt, G[7] + 0xCu, ctx.fpr[0]); put_float(rt, G[7] + 0x10u, ctx.fpr[1]); put_float(rt, G[7] + 0x14u, ctx.fpr[2]); put_float(rt, G[7] + 0x18u, ctx.fpr[3]); put_float(rt, G[7] + 0x1Cu, ctx.fpr[4]); ctx.fpr[1] = float_at(rt, G[6] + 0x24u); ctx.fpr[0] = float_at(rt, G[6] + 0x20u); put(rt, G[7], G[8]); put_float(rt, G[7] + 0x20u, ctx.fpr[0]); put_float(rt, G[7] + 0x24u, ctx.fpr[1]); } G[6] = G[4]; G[7] += 0x28u; if (G[4] == G[5]) break; } } G[2] = G[7]; }
void func_08BE9EEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B88F44u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08AA2D50u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08C20AD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[3] = word(rt, G[4] + 8u); G[16] = G[4]; if (static_cast<std::int32_t>(G[3]) > 0) { G[5] = G[3]; G[4] = G[17]; call_here(rt, ctx, 0x08A6159Cu); G[3] = word(rt, G[16] + 8u); G[5] = G[3]; if (static_cast<std::int32_t>(G[3]) > 0) { G[2] = G[3] + 1u; G[5] = G[3]; } } else G[5] = G[3]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_08C24A70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[18] = G[5]; G[17] = G[6] - G[18]; G[16] = word(rt, G[4] + 4u); G[4] = G[5]; G[5] = G[6]; G[16] -= G[6]; G[6] = G[16]; call_here(rt, ctx, 0x08B79BACu); G[5] = word(rt, G[19] + 4u); G[4] = G[16] + G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C24A18u); G[3] = word(rt, G[19] + 4u); G[2] = G[18]; G[3] -= G[17]; put(rt, G[19] + 4u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C3564C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[18] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { G[17] = G[4]; do { G[4] = G[16] + 4u; G[5] = G[18] + 4u; G[17] += 0xCu; if (G[16] != 0u) { G[2] = word(rt, G[18]); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08AAE214u); G[2] = load8(G[18] + 8u); store8(G[16] + 8u, G[2]); } G[18] = G[17]; G[16] += 0xCu; } while (G[19] != G[17]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C596A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDBAD8u; G[16] = G[4]; G[3] = load8(G[4] + 0x64u); put(rt, G[4], G[2]); if (G[3] != 0u) { for (std::uint32_t off : {0x8u, 0x14u, 0x1Cu}) { G[2] = word(rt, G[16] + off); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); } } G[4] = G[16]; call_here(rt, ctx, 0x08B5C280u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B64654u); }
void func_08C78744(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDC454u; G[16] = G[4]; G[3] = 0x08CDC468u; put(rt, G[4], G[2]); G[2] = 0x08CDC47Cu; put(rt, G[16] + 0xB0u, G[2]); G[4] += 0xCu; put(rt, G[16] + 8u, G[3]); call_here(rt, ctx, 0x08C786B4u); G[5] = 0x08CDC424u; G[4] = G[16]; call_here(rt, ctx, 0x08C553B0u); G[2] = 0x08CDB088u; G[4] = G[16] + 0xB0u; put(rt, G[16] + 0xB0u, G[2]); call_here(rt, ctx, 0x08B6543Cu); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_08C79828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDC314u; G[17] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CDC328u; put(rt, G[17] + 0xACu, G[2]); G[4] += 8u; call_here(rt, ctx, 0x08C786B4u); G[2] = 0x08CDC2F8u; G[4] = word(rt, G[2] + 4u); G[5] = word(rt, G[2] + 8u); G[2] = 0x08CDB088u; G[3] = word(rt, G[4] - 0xCu); put(rt, G[17], G[4]); G[3] = G[17] + G[3]; G[4] = G[17] + 0xACu; put(rt, G[3], G[5]); put(rt, G[17] + 4u, 0u); put(rt, G[17] + 0xACu, G[2]); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B6543Cu); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_196
} // namespace gt::game

#define HOT196(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_196::name, gt::ReturnKind::kind)
HOT196(0x08B5B3E4u, func_08B5B3E4, Word);
HOT196(0x08B5E950u, func_08B5E950, Word);
HOT196(0x08B5ED58u, func_08B5ED58, Word);
HOT196(0x08A709CCu, func_08A709CC, Word);
// HOT196(0x08A70A48u, func_08A70A48, Word);  // no comparable synthetic case yet
// HOT196(0x08AB4724u, func_08AB4724, Word);  // no comparable synthetic case yet
HOT196(0x08C2C2F0u, func_08C2C2F0, Word);
HOT196(0x08C2C3F0u, func_08C2C3F0, Word);
HOT196(0x08BFEDA4u, func_08BFEDA4, Word);
HOT196(0x08C2AE10u, func_08C2AE10, Word);
HOT196(0x08BBD8CCu, func_08BBD8CC, Word);
HOT196(0x08BBEB68u, func_08BBEB68, Word);
// HOT196(0x08B85948u, func_08B85948, Word);  // no comparable synthetic case yet
// HOT196(0x08B89BB0u, func_08B89BB0, Word);  // no comparable synthetic case yet
HOT196(0x08B7878Cu, func_08B7878C, Word);
HOT196(0x08B7A340u, func_08B7A340, Word);
HOT196(0x08B0F06Cu, func_08B0F06C, Word);
HOT196(0x08B0F0E8u, func_08B0F0E8, Word);
HOT196(0x08B0D580u, func_08B0D580, DoubleWord);
HOT196(0x08B0D5FCu, func_08B0D5FC, DoubleWord);
// HOT196(0x088056F8u, func_088056F8, Word);  // no comparable synthetic case yet
// HOT196(0x0880AF30u, func_0880AF30, Word);  // no comparable synthetic case yet
// HOT196(0x08860500u, func_08860500, Word);  // no comparable synthetic case yet
HOT196(0x088723F4u, func_088723F4, Word);
HOT196(0x08872834u, func_08872834, Word);
HOT196(0x08879D98u, func_08879D98, Word);
// HOT196(0x0887B060u, func_0887B060, Word);  // no comparable synthetic case yet
HOT196(0x088819D0u, func_088819D0, Word);
HOT196(0x088854DCu, func_088854DC, Word);
HOT196(0x0888654Cu, func_0888654C, Word);
HOT196(0x0888C03Cu, func_0888C03C, Word);
HOT196(0x08895B80u, func_08895B80, Word);
HOT196(0x0889947Cu, func_0889947C, Word);
// HOT196(0x088A117Cu, func_088A117C, Word);  // no comparable synthetic case yet
HOT196(0x088A6628u, func_088A6628, Word);
// HOT196(0x088D2C8Cu, func_088D2C8C, Word);  // no comparable synthetic case yet
HOT196(0x088DA964u, func_088DA964, Word);
// HOT196(0x088E43D0u, func_088E43D0, Word);  // no comparable synthetic case yet
HOT196(0x088E5300u, func_088E5300, Word);
HOT196(0x088E6B84u, func_088E6B84, Word);
HOT196(0x088FDA84u, func_088FDA84, Word);
// HOT196(0x088FE99Cu, func_088FE99C, Word);  // no comparable synthetic case yet
HOT196(0x08905A18u, func_08905A18, Word);
HOT196(0x08905EB4u, func_08905EB4, Word);
HOT196(0x08908DD0u, func_08908DD0, Float);
HOT196(0x0891601Cu, func_0891601C, Word);
HOT196(0x0891A7D8u, func_0891A7D8, Word);
HOT196(0x0891C7C4u, func_0891C7C4, Word);
HOT196(0x0891C8A4u, func_0891C8A4, Word);
// HOT196(0x08927A0Cu, func_08927A0C, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
HOT196(0x0893641Cu, func_0893641C, Word);
HOT196(0x08939178u, func_08939178, Word);
HOT196(0x089416D4u, func_089416D4, Word);
HOT196(0x08947C74u, func_08947C74, Float);
HOT196(0x089776D8u, func_089776D8, Word);
// HOT196(0x08986058u, func_08986058, Word);  // no comparable synthetic case yet
HOT196(0x0899C900u, func_0899C900, Word);
HOT196(0x089BA9E4u, func_089BA9E4, Word);
HOT196(0x089C4590u, func_089C4590, Word);
HOT196(0x089E7020u, func_089E7020, Word);
HOT196(0x08A004F8u, func_08A004F8, Word);
HOT196(0x08A014DCu, func_08A014DC, Word);
HOT196(0x08A1FF94u, func_08A1FF94, Word);
HOT196(0x08A2E7C4u, func_08A2E7C4, Word);
HOT196(0x08A40A54u, func_08A40A54, Word);
// HOT196(0x08A4D308u, func_08A4D308, Word);  // no comparable synthetic case yet
HOT196(0x08A619FCu, func_08A619FC, Word);
HOT196(0x08A75ED8u, func_08A75ED8, Word);
HOT196(0x08A7FCD0u, func_08A7FCD0, Word);
HOT196(0x08A983F0u, func_08A983F0, Word);
HOT196(0x08AAC6BCu, func_08AAC6BC, Word);
HOT196(0x08AB2B50u, func_08AB2B50, Word);
HOT196(0x08ABF7ECu, func_08ABF7EC, Word);
HOT196(0x08AC3FD4u, func_08AC3FD4, Word);
// HOT196(0x08ACC070u, func_08ACC070, Word);  // no comparable synthetic case yet
HOT196(0x08AD1E98u, func_08AD1E98, Word);
HOT196(0x08AE2434u, func_08AE2434, Word);
HOT196(0x08AE87F8u, func_08AE87F8, Word);
HOT196(0x08AEDC78u, func_08AEDC78, Word);
// HOT196(0x08AF1124u, func_08AF1124, Word);  // no comparable synthetic case yet
HOT196(0x08AF4504u, func_08AF4504, Word);
HOT196(0x08AF5CE4u, func_08AF5CE4, Word);
HOT196(0x08AF802Cu, func_08AF802C, Word);
HOT196(0x08AFA974u, func_08AFA974, Word);
HOT196(0x08AFCED4u, func_08AFCED4, Word);
// HOT196(0x08B0A13Cu, func_08B0A13C, Word);  // no comparable synthetic case yet
// HOT196(0x08B10B38u, func_08B10B38, Word);  // no comparable synthetic case yet
// HOT196(0x08B1728Cu, func_08B1728C, Word);  // no comparable synthetic case yet
// HOT196(0x08B2DFB4u, func_08B2DFB4, Word);  // no comparable synthetic case yet
HOT196(0x08B30F84u, func_08B30F84, Word);
// HOT196(0x08B323E4u, func_08B323E4, Word);  // no comparable synthetic case yet
HOT196(0x08B325E0u, func_08B325E0, Word);
HOT196(0x08B40D54u, func_08B40D54, Word);
HOT196(0x08B464E0u, func_08B464E0, Word);
HOT196(0x08B59194u, func_08B59194, Word);
HOT196(0x08B59C14u, func_08B59C14, Word);
HOT196(0x08B6F300u, func_08B6F300, DoubleWord);
HOT196(0x08B767D0u, func_08B767D0, Word);
HOT196(0x08B8F7A0u, func_08B8F7A0, Word);
HOT196(0x08B8FFA8u, func_08B8FFA8, Word);
HOT196(0x08B9045Cu, func_08B9045C, Word);
HOT196(0x08B9ECB4u, func_08B9ECB4, Word);
// HOT196(0x08BE4008u, func_08BE4008, Word);  // no comparable synthetic case yet
HOT196(0x08BE5F04u, func_08BE5F04, Word);
HOT196(0x08BE6BD4u, func_08BE6BD4, Word);
HOT196(0x08BE9EECu, func_08BE9EEC, Word);
// HOT196(0x08C20AD0u, func_08C20AD0, Word);  // no comparable synthetic case yet
// HOT196(0x08C24A70u, func_08C24A70, Word);  // no comparable synthetic case yet
HOT196(0x08C3564Cu, func_08C3564C, Word);
HOT196(0x08C596A4u, func_08C596A4, Word);
HOT196(0x08C78744u, func_08C78744, Word);
// HOT196(0x08C79828u, func_08C79828, Word);  // no comparable synthetic case yet
