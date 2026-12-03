// Hot batch 298: seventy-seven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (a vector insert, a four-value setter, list unlinking, a buffer fill and a selection sort).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_298 {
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

// 0x08975C10: pushes a 0x30-byte element into the container at a0's +0xA8: with 0 <= a1 < the vtable's +0x1C8 count it goes at a1's
// slot (0x08BED6FC reads it from the frame-built element), otherwise it is copied into the free slot (or 0x08BED390 appends it first) and
// the write pointer grows by 0x30, then 0x089D6684 releases the frame copy.
void func_08975C10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x34u), G[17]); put(rt, frame.at(0x30u), G[16]); put(rt, frame.at(0x38u), G[31]); G[17] = G[4]; G[16] = G[5]; bool in_range = false; if (static_cast<std::int32_t>(G[5]) >= 0) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; in_range = G[2] != 0u; } if (in_range) { G[5] = word(rt, G[17] + 0xA8u); G[2] = G[16] << 6; G[3] = G[16] << 4; G[2] -= G[3]; G[5] += G[2]; G[4] = G[17] + 0xA8u; G[6] = G[5]; call_here(rt, ctx, 0x08BED6FCu); } else { G[16] = G[17] + 0xA8u; G[4] = frame.at(0u); call_here(rt, ctx, 0x089D76A8u); G[5] = word(rt, G[16] + 4u); G[2] = word(rt, G[16] + 8u); G[17] = 0x08CD0000u; G[4] = 0x08CCDE00u; put(rt, frame.at(0u), G[4]); put(rt, frame.at(0x20u), 0u); put(rt, frame.at(0x24u), 0u); put(rt, frame.at(0x28u), 0u); put(rt, frame.at(0x2Cu), 0u); if (G[5] != G[2]) { if (G[5] != 0u) { G[2] = word(rt, frame.at(4u)); G[3] = word(rt, frame.at(8u)); put(rt, G[5] + 4u, G[2]); put(rt, G[5] + 8u, G[3]); put(rt, G[5], G[4]); F[0] = float_at(rt, frame.at(0xCu)); put_float(rt, G[5] + 0xCu, F[0]); F[0] = float_at(rt, frame.at(0x10u)); put_float(rt, G[5] + 0x10u, F[0]); F[0] = float_at(rt, frame.at(0x14u)); put_float(rt, G[5] + 0x14u, F[0]); F[0] = float_at(rt, frame.at(0x18u)); put_float(rt, G[5] + 0x18u, F[0]); F[0] = float_at(rt, frame.at(0x1Cu)); put_float(rt, G[5] + 0x1Cu, F[0]); F[0] = float_at(rt, frame.at(0x20u)); put_float(rt, G[5] + 0x20u, F[0]); F[0] = float_at(rt, frame.at(0x24u)); put_float(rt, G[5] + 0x24u, F[0]); F[0] = float_at(rt, frame.at(0x28u)); put_float(rt, G[5] + 0x28u, F[0]); F[0] = float_at(rt, frame.at(0x2Cu)); put_float(rt, G[5] + 0x2Cu, F[0]); } G[5] = word(rt, G[16] + 4u); G[5] += 0x30u; put(rt, G[16] + 4u, G[5]); } else { G[4] = G[16]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08BED390u); } G[2] = 0x08CCDE00u; G[4] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x089D6684u); } G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); }  } } }

void func_08978248(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[16] = static_cast<std::int32_t>(G[6]) < 4 ? 1u : 0u; G[4] = frame.at(0u); G[17] = G[7]; put_float(rt, frame.at(0x28u), F[22]); put_float(rt, frame.at(0x24u), F[21]); put_float(rt, frame.at(0x20u), F[20]); call_here(rt, ctx, 0x08978000u); G[18] = word(rt, frame.at(0u)); if (G[16] == 0u) { if (G[18] == 0u) { G[4] = 0x08CA2F94u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[17] + 0x0u); if (G[16] == 0u) { G[4] = 0x08CA2F84u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); F[22] = F[0]; G[16] = word(rt, G[17] + 0x4u); if (G[16] == 0u) { G[4] = 0x08CA2F84u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); F[21] = F[0]; G[16] = word(rt, G[17] + 0x8u); if (G[16] == 0u) { G[4] = 0x08CA2F84u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); F[20] = F[0]; G[16] = word(rt, G[17] + 0xCu); if (G[16] == 0u) { G[4] = 0x08CA2F84u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); F[15] = F[0]; F[12] = F[22]; F[13] = F[21]; F[14] = F[20]; G[4] = G[18]; call_here(rt, ctx, 0x089772E0u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); F[22] = float_at(rt, frame.at(0x28u)); F[21] = float_at(rt, frame.at(0x24u)); F[20] = float_at(rt, frame.at(0x20u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); }  } } }
// 0x089B8A6C: removes the chain a1..a2 from the list a0: notifies each node through its vtable's +0x18C, relinks the neighbours'
// +0x50 / +0x54 pointers, drops the count at +0x8 per node under 0x08CF4C2C (0x089BA6CC), then clears each node's links and releases
// it through 0x08A7BCC0, 0x08A7DE18 and 0x08A5B970.
void func_089B8A6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); G[2] = G[5] | G[6]; G[20] = G[6]; G[19] = G[4]; G[17] = G[5]; if (G[2] != 0u) { G[16] = G[5]; if (G[5] != 0u) { while (true) { G[4] = word(rt, G[19] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x18Cu); G[5] = G[16]; call_here(rt, ctx, G[2]); if (G[16] == G[20]) break; G[16] = word(rt, G[16] + 0x54u); if (G[16] == 0u) break; } } G[18] = 0x08CF0000u; G[4] = 0x08CF4C2Cu; call_here(rt, ctx, 0x08B344ECu); G[3] = word(rt, G[17] + 0x50u); G[2] = word(rt, G[20] + 0x54u); if (G[3] != 0u) put(rt, G[3] + 0x54u, G[2]); else put(rt, G[19] + 0xCu, G[2]); if (G[2] == 0u) put(rt, G[19] + 0x10u, G[3]); else put(rt, G[2] + 0x50u, G[3]); G[16] = G[17]; while (true) { G[4] = G[16]; G[5] = 0u; call_here(rt, ctx, 0x089BA6CCu); G[2] = word(rt, G[19] + 8u); G[2] -= 1u; put(rt, G[19] + 8u, G[2]); if (G[20] == G[16]) break; G[16] = word(rt, G[16] + 0x54u); if (G[16] == 0u) break; } G[4] = 0x08CF4C2Cu; call_here(rt, ctx, 0x08B34584u); while (true) { put(rt, G[17] + 0x50u, 0u); G[4] = G[17]; G[18] = word(rt, G[17] + 0x54u); put(rt, G[17] + 0x54u, 0u); G[16] = word(rt, G[19] + 4u); call_here(rt, ctx, 0x08A7BCC0u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A7DE18u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B970u); if (G[20] == G[17]) break; if (G[18] == 0u) break; G[17] = G[18]; } } G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); }  } }

void func_089CDC0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); G[2] = G[6]; G[16] = frame.at(8u); G[7] = 0u; G[6] = 0u; G[20] = frame.at(4u); G[19] = frame.at(0xCu); G[18] = G[5]; G[5] = G[2]; G[17] = G[4]; G[4] = G[16]; if (G[2] != 0u) { call_here(rt, ctx, 0x089BB6C0u); G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x08969244u); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, frame.at(0xCu)); G[4] = 0x08CA6984u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = 1u; call_here(rt, ctx, 0x0896A7B0u); G[4] = G[17]; G[5] = G[18]; G[6] = G[19]; call_here(rt, ctx, 0x089CDA4Cu); G[4] = G[20]; G[5] = G[17]; call_here(rt, ctx, 0x089CD49Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA6984u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[8] = G[17] + 0x15Cu; G[4] = G[16]; G[5] = 0u; G[6] = 0u; G[7] = G[17] + 0x158u; call_here(rt, ctx, 0x0896A35Cu); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[5] = 0x08CF6ED8u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08969188u); G[4] = G[17]; G[5] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x089CDA4Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = word(rt, frame.at(0x10u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); }  } }
// 0x08A2CCC8: with a1 > 0, fills the 0x30-byte record at sp+0xC from a2's object (its vtable's +0xC), takes the weight from the
// second object's +0x54 virtual when a1 >= 2 (0 otherwise), builds the value with 0x08C1A4B8 / 0x08C1A13C / 0x08C1A39C, hands it to
// a0 (0x08A5BAD8) and releases the temporaries; the string at sp+8 is dropped unless it is the shared empty one.
void func_08A2CCC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x60u); put(rt, frame.at(0x3Cu), G[19]); put(rt, frame.at(0x38u), G[18]); put(rt, frame.at(0x34u), G[17]); put(rt, frame.at(0x40u), G[31]); put(rt, frame.at(0x30u), G[16]); G[19] = G[4]; G[18] = G[6]; G[17] = G[5]; put_float(rt, frame.at(0x50u), F[20]); if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = word(rt, G[6]); if (G[16] == 0u) { G[4] = 0x08CAC140u; call_here(rt, ctx, 0x08A5BB7Cu); } G[2] = word(rt, G[16]); G[5] = G[16]; G[3] = word(rt, G[2] + 0xCu); G[4] = frame.at(8u); call_here(rt, ctx, G[3]); G[2] = static_cast<std::int32_t>(G[17]) < 2 ? 1u : 0u; F[0] = 0.0f; if (G[2] == 0u) { G[16] = word(rt, G[18] + 4u); if (G[16] == 0u) { G[4] = 0x08CAC140u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); } F[12] = F[0]; G[5] = word(rt, frame.at(8u)); G[16] = frame.at(0xCu); G[4] = G[16]; call_here(rt, ctx, 0x08C1A4B8u); G[4] = G[16]; call_here(rt, ctx, 0x08C1A13Cu); F[20] = F[0]; G[4] = G[16]; call_here(rt, ctx, 0x08C1A39Cu); G[16] = frame.at(4u); F[12] = F[20]; G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[4] = G[16]; if (G[19] != G[16]) { G[5] = word(rt, frame.at(4u)); G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(8u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } } F[20] = float_at(rt, frame.at(0x50u)); G[19] = word(rt, frame.at(0x3Cu)); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); }  } } }

// 0x08A2CDFC: the record build of 0x08A2CCC8 with the third argument taken from the second object's +0x3C virtual when a1 is not 1 (0
// when it is), the value made by 0x08C1A538 / 0x08C19BEC / 0x08C1A348 and 0x08A85B1C, handed to a0 and released; the string at sp+8 is
// dropped unless it is the shared empty one.
void func_08A2CDFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x3Cu}, {18u, 0x38u}, {17u, 0x34u}, {31u, 0x40u}, {16u, 0x30u}});
    const u32 out = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    ctx.gpr[19] = out;
    ctx.gpr[18] = holder;
    ctx.gpr[17] = count;
    if (static_cast<s32>(count) <= 0) return;
    u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) {
        ctx.gpr[4] = 0x08CAC140u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 vtable = word(rt, object);
    const u32 fill = word(rt, vtable + 0xCu);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = fill;
    ctx.gpr[5] = object;
    ctx.gpr[4] = frame.at(8u);
    call_here(rt, ctx, fill);
    ctx.gpr[2] = 1u;
    ctx.gpr[6] = 0u;
    if (count != 1u) {
        object = word(rt, holder + 4u);
        ctx.gpr[16] = object;
        if (object == 0u) {
            ctx.gpr[4] = 0x08CAC140u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 flag_vtable = word(rt, object);
        const u32 flag_of = word(rt, flag_vtable + 0x3Cu);
        ctx.gpr[3] = flag_vtable;
        ctx.gpr[2] = flag_of;
        ctx.gpr[4] = object;
        call_here(rt, ctx, flag_of);
        ctx.gpr[6] = ctx.gpr[2] != 0u ? 1u : 0u;
    }
    const u32 record = frame.at(0xCu);
    ctx.gpr[16] = record;
    ctx.gpr[5] = word(rt, frame.at(8u));
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08C1A538u);
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08C19BECu);
    ctx.gpr[17] = ctx.gpr[2];
    const u32 value_slot = frame.at(4u);
    ctx.gpr[16] = value_slot;
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08C1A348u);
    ctx.gpr[5] = ctx.gpr[17];
    ctx.gpr[4] = value_slot;
    call_here(rt, ctx, 0x08A85B1Cu);
    if (out != value_slot) {
        ctx.gpr[5] = word(rt, frame.at(4u));
        ctx.gpr[4] = out;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = value_slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    const u32 text = word(rt, frame.at(8u));
    ctx.gpr[4] = text;
    const u32 representation = text - 0xCu;
    ctx.gpr[16] = representation;
    const u32 empty = 0x08D74FD0u;
    ctx.gpr[2] = empty;
    if (representation != empty) {
        ctx.gpr[4] = text - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = representation;
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
}

// 0x08A554BC: writes the tail of the byte buffer a0 (its length at +0x38) from the item a2: the item's +0xD8 position (or the +0xC
// of the object at a1's +0x18 when a1's +0x1C is null), read again through +0xD8 when it is below the length, the item's +0xDC size,
// the copy 0x08B79A88 and a tail call to 0x08B36018 with (0, length - position) for the rest.
void func_08A554BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { bool tail = false; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[19] = G[4]; G[18] = G[6]; G[2] = word(rt, G[5] + 0x1Cu); G[20] = G[2]; if (G[2] == 0u) { G[16] = word(rt, G[5] + 0x18u); if (G[16] == 0u) { G[4] = 0x08CAF634u; call_here(rt, ctx, 0x08A5BB7Cu); } G[20] = word(rt, G[16] + 0xCu); } G[2] = word(rt, G[19] + 0x38u); if (G[2] != 0u) { G[4] = word(rt, G[18]); G[17] = G[2] - 1u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[19] + 0x38u); G[2] = G[2] < G[3] ? 1u : 0u; G[16] = word(rt, G[18]); if (G[2] != 0u) { if (G[16] == 0u) { G[4] = 0x08CAF60Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[17] = G[2]; G[16] = word(rt, G[18]); } if (G[16] == 0u) { G[4] = 0x08CAF60Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[20]; G[6] = G[17]; call_here(rt, ctx, 0x08B79A88u); G[6] = word(rt, G[19] + 0x38u); G[4] = G[20] + G[17]; G[6] -= G[17]; G[5] = 0u; tail = true; } } G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } if (tail) jump(ctx, 0x08B36018u); } }

void func_08B3E908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[8] = G[4] + 0x320u; G[6] = G[4]; G[16] = G[4]; G[7] = G[8]; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); G[25] = word(rt, G[16] + 0x644u); G[2] = G[25] - 1u; G[18] = G[2]; if (static_cast<std::int32_t>(G[2]) > 0) { G[24] = G[16]; G[6] = 0u; while (true) { G[12] = word(rt, G[24] + 0x320u); G[15] = G[6] + 1u; G[2] = static_cast<std::int32_t>(G[15]) < static_cast<std::int32_t>(G[25]) ? 1u : 0u; G[13] = word(rt, G[24] + 0x324u); G[17] = G[24] + 0x320u; G[11] = G[12]; if (G[2] == 0u) { G[3] = G[6]; G[4] = G[12]; G[5] = sra(G[12], 31); } else { G[2] = G[15] << 3; G[2] += 0x320u; G[9] = G[16] + G[2]; G[3] = G[6]; G[8] = G[15]; G[10] = sra(G[12], 31); G[14] = G[25]; G[7] = word(rt, G[9] + 4u); while (true) { G[6] = word(rt, G[9]); G[4] = G[11]; G[2] = static_cast<std::int32_t>(G[10]) < static_cast<std::int32_t>(G[7]) ? 1u : 0u; G[5] = G[10]; G[9] += 8u; bool take = G[2] != 0u; if (!take && G[10] == G[7]) { G[2] = G[11] < G[6] ? 1u : 0u; take = G[2] != 0u; } else if (!take) G[2] = G[11] < G[6] ? 1u : 0u; if (take) { G[10] = sra(G[6], 31); G[11] = G[6]; G[4] = G[6]; G[5] = G[10]; G[3] = G[8]; } G[8] += 1u; if (G[8] == G[14]) break; G[7] = word(rt, G[9] + 4u); } } G[2] = G[3] << 3; G[2] += G[16]; G[3] = static_cast<std::int32_t>(G[15]) < static_cast<std::int32_t>(G[18]) ? 1u : 0u; G[6] = G[15]; put(rt, G[2] + 0x320u, G[12]); G[24] += 8u; put(rt, G[2] + 0x324u, G[13]); put(rt, G[17], G[4]); put(rt, G[17] + 4u, G[5]); if (G[3] == 0u) break; } } G[16] = word(rt, frame.at(0x0u)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_298
} // namespace gt::game

#define HOT298(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_298::name, gt::ReturnKind::kind)
HOT298(0x08975C10u, func_08975C10, Word);
// HOT298(0x08978248u, func_08978248, Word);  // no comparable synthetic case yet
HOT298(0x089B8A6Cu, func_089B8A6C, Word);
// HOT298(0x089CDC0Cu, func_089CDC0C, Word);  // no comparable synthetic case yet
HOT298(0x08A2CCC8u, func_08A2CCC8, Word);
HOT298(0x08A2CDFCu, func_08A2CDFC, Word);
HOT298(0x08A554BCu, func_08A554BC, Word);
// HOT298(0x08B3E908u, func_08B3E908, Word);  // no comparable synthetic case yet
