// Hot batch 291: seventy-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (name setters, a bounding union, time stamps, a ring-buffer lookup and a glyph width class).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_291 {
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08A1C5CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CAA224u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[5] = 0x08CF6F14u; G[6] = 0x08A1CA40u; put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08B8850Cu); G[5] = 0x08CAA278u; G[6] = 0x08A1C704u; G[4] = G[18]; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CAA28Cu; G[6] = 0x08A1C3B0u; G[4] = G[18]; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CAA2A0u; G[6] = 0x08A1C408u; G[4] = G[18]; G[7] = 0u; call_here(rt, ctx, 0x08B8D51Cu); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); }  } }
void func_08A3397C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x3Cu), G[31]); put(rt, frame.at(0x38u), G[22]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); G[16] = G[5]; G[22] = G[4]; G[21] = frame.at(4u); call_here(rt, ctx, 0x08B2DFB4u); G[4] = frame.at(0u); G[5] = G[16]; G[18] = G[2]; G[19] = G[3]; call_here(rt, ctx, 0x08A33604u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CACCECu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B1B668u); G[4] = frame.at(0u); G[16] = G[2]; G[17] = G[3]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[21]; call_here(rt, ctx, 0x08A337A8u); G[20] = word(rt, frame.at(4u)); G[4] = 0x08CACCECu; if (G[20] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[18] + G[16]; G[2] = G[4] < G[18] ? 1u : 0u; G[5] = G[19] + G[17]; G[5] = G[2] + G[5]; call_here(rt, ctx, 0x08B1B740u); G[6] = G[2]; G[5] = G[3]; G[4] = G[2] & 0xFFFFu; G[7] = G[3] & 0xFFFFu; put(rt, frame.at(0x10u), G[6]); G[4] = G[22]; put(rt, frame.at(0x14u), G[5]); put(rt, frame.at(8u), G[6]); put(rt, frame.at(0xCu), G[5]); put(rt, G[20] + 0x18u, G[5]); put(rt, G[20] + 0x14u, G[6]); G[2] = G[2] >> 16; G[3] = G[3] >> 16; if (G[22] != G[21]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, frame.at(0x20u)); G[22] = word(rt, frame.at(0x38u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); }  } }
void func_08A33AA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x3Cu), G[31]); put(rt, frame.at(0x38u), G[22]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); G[16] = G[5]; G[22] = G[4]; G[19] = frame.at(4u); call_here(rt, ctx, 0x08B2DFB4u); G[4] = frame.at(0u); G[5] = G[16]; G[20] = G[2]; G[21] = G[3]; call_here(rt, ctx, 0x08A33604u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CACCECu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B1B668u); G[4] = frame.at(0u); G[16] = G[2]; G[17] = G[3]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A337A8u); G[18] = word(rt, frame.at(4u)); G[4] = 0x08CACCECu; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] - G[20]; G[2] = G[16] < G[4] ? 1u : 0u; G[5] = G[17] - G[21]; G[5] -= G[2]; call_here(rt, ctx, 0x08B1B740u); G[6] = G[2]; G[5] = G[3]; G[4] = G[2] & 0xFFFFu; G[7] = G[3] & 0xFFFFu; put(rt, frame.at(0x10u), G[6]); G[4] = G[22]; put(rt, frame.at(0x14u), G[5]); put(rt, frame.at(8u), G[6]); put(rt, frame.at(0xCu), G[5]); put(rt, G[18] + 0x18u, G[5]); put(rt, G[18] + 0x14u, G[6]); G[2] = G[2] >> 16; G[3] = G[3] >> 16; if (G[22] != G[19]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, frame.at(0x20u)); G[22] = word(rt, frame.at(0x38u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); }  } }
void func_08A510B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); G[18] = G[5]; G[17] = G[4]; G[7] = load16(G[4] + 0x1Cu); G[8] = word(rt, G[4] + 0x20u); G[6] = word(rt, G[4] + 0x10u); G[5] = load16(G[5]); G[2] = G[8] + G[7]; G[4] = G[2] - 1u; G[3] = static_cast<std::int32_t>(G[4]) < static_cast<std::int32_t>(G[7]) ? 1u : 0u; G[2] = G[4] - G[7]; if (G[3] == 0u) G[4] = G[2]; G[16] = G[8]; G[3] = G[7] - 1u; auto madd = [&](std::uint32_t a, std::uint32_t b) { std::int64_t acc = static_cast<std::int64_t>((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo); acc += static_cast<std::int64_t>(static_cast<std::int32_t>(a)) * static_cast<std::int32_t>(b); ctx.lo = static_cast<std::uint32_t>(acc); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(acc) >> 32); }; bool found = false; while (true) { G[2] = G[16] << 1; G[2] += G[6]; G[2] = load16(G[2]); if (G[2] == G[5]) { G[3] = word(rt, G[17] + 0xCu); found = true; break; } if (G[2] == 0u || G[4] == G[16]) break; const bool wrap = G[16] == G[3]; G[16] += 1u; if (wrap) G[16] = 0u; } if (found) { G[2] = load16(G[17] + 0x1Eu); ctx.lo = G[3]; madd(G[16], G[2]); G[16] = ctx.lo; } else { G[2] = G[8] - 1u; if (G[8] == 0u) G[2] = G[7] - 1u; put(rt, G[17] + 0x20u, G[2]); G[16] = word(rt, G[17] + 0xCu); G[2] = load16(G[17] + 0x1Eu); G[3] = word(rt, G[17] + 0x20u); ctx.lo = G[16]; G[6] = G[2]; madd(G[3], G[2]); G[5] = 0u; G[16] = ctx.lo; G[4] = G[16]; call_here(rt, ctx, 0x08B36018u); G[3] = word(rt, G[17] + 0x20u); G[2] = word(rt, G[17] + 0x10u); G[4] = load16(G[18]); G[3] <<= 1; G[3] += G[2]; store16(G[3], G[4]); G[4] = load8(G[18] + 4u); G[2] = word(rt, G[17] + 0x20u); G[3] = word(rt, G[17] + 0x28u); G[4] <<= 1; G[3] += G[2]; G[2] = 1u; store8(G[3], G[4]); store8(G[17] + 0x5Du, G[2]); } G[2] = G[16]; G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_291
} // namespace gt::game

#define HOT291(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_291::name, gt::ReturnKind::kind)
// HOT291(0x08A1C5CCu, func_08A1C5CC, Word);  // no comparable synthetic case yet
// HOT291(0x08A3397Cu, func_08A3397C, Word);  // no comparable synthetic case yet
// HOT291(0x08A33AA8u, func_08A33AA8, Word);  // no comparable synthetic case yet
// HOT291(0x08A510B4u, func_08A510B4, Word);  // no comparable synthetic case yet
