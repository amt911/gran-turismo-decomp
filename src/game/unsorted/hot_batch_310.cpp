// Hot batch 310: ninety-seven to one-hundred-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bindings with method tables, record field accessors, a string search,
// a packet builder, a flagged one-time setup, an object constructor and a request allocator).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_310 {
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

void func_0884EFAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x38u), G[31]); put(rt, frame.at(0x2Cu), G[19]); G[20] = frame.at(0xCu); G[21] = G[4]; G[4] = G[20]; G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x0884D660u); G[16] = word(rt, frame.at(0xCu)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9D198u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0884D3D8u); G[4] = G[20]; G[19] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[17]) > 0) { G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9D158u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(0x10u); call_here(rt, ctx, G[2]); G[4] = G[19]; call_here(rt, ctx, 0x08896FB0u); G[5] = word(rt, frame.at(0x10u)); G[4] = G[2] + 0x80u; G[6] = 0x8u; call_here(rt, ctx, 0x08B7C830u); G[4] = word(rt, frame.at(0x10u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); } } } else { G[4] = G[19]; call_here(rt, ctx, 0x08896FB0u); G[16] = frame.at(4u); G[5] = G[2] + 0x80u; G[4] = G[16]; G[17] = frame.at(8u); G[6] = frame.at(2u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = word(rt, frame.at(8u)); if (G[21] != G[17]) { G[4] = G[21]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } } G[20] = word(rt, frame.at(0x30u)); G[21] = word(rt, frame.at(0x34u)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x2Cu)); }  } }
void func_0884F138(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x38u), G[31]); put(rt, frame.at(0x2Cu), G[19]); G[20] = frame.at(0xCu); G[21] = G[4]; G[4] = G[20]; G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x0884D660u); G[16] = word(rt, frame.at(0xCu)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9D198u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0884D3D8u); G[4] = G[20]; G[19] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[17]) > 0) { G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9D158u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(0x10u); call_here(rt, ctx, G[2]); G[4] = G[19]; call_here(rt, ctx, 0x08896FB0u); G[5] = word(rt, frame.at(0x10u)); G[4] = G[2] + 0x0u; G[6] = 0x80u; call_here(rt, ctx, 0x08B7C830u); G[4] = word(rt, frame.at(0x10u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); } } } else { G[4] = G[19]; call_here(rt, ctx, 0x08896FB0u); G[16] = frame.at(4u); G[5] = G[2] + 0x0u; G[4] = G[16]; G[17] = frame.at(8u); G[6] = frame.at(2u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = word(rt, frame.at(8u)); if (G[21] != G[17]) { G[4] = G[21]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } } G[20] = word(rt, frame.at(0x30u)); G[21] = word(rt, frame.at(0x34u)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x2Cu)); }  } }
void func_08A75738(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[21] = G[7]; G[20] = G[4]; G[19] = G[5]; G[18] = 0x08CB0000u; G[17] = frame.at(4u); G[16] = G[6]; call_here(rt, ctx, 0x08A98220u); G[2] = 0x08CD3AE8u; G[7] = 0x08CB0D94u; put(rt, G[20], G[2]); G[5] = G[16]; G[6] = 0u; G[16] = frame.at(8u); G[4] = G[17]; call_here(rt, ctx, 0x08A7F8E8u); G[5] = G[17]; G[4] = G[16]; call_here(rt, ctx, 0x08B88F44u); G[6] = 2u; G[4] = G[16]; G[5] = 0x08CB0D94u; call_here(rt, ctx, 0x08BEED1Cu); G[3] = word(rt, G[19]); G[17] = frame.at(0xCu); G[5] = G[16]; G[18] = word(rt, G[3] + 4u); G[4] = G[17]; call_here(rt, ctx, 0x08B88F44u); G[4] = G[18]; call_here(rt, ctx, 0x08B35F60u); G[16] = G[20] + 0x14u; G[4] = G[17]; G[5] = G[18]; G[6] = G[2]; call_here(rt, ctx, 0x08BEED1Cu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08A69654u); G[2] = 0x08D70000u; G[17] = 0x08D74FD0u; G[3] = word(rt, frame.at(0xCu)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x2u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, frame.at(0x8u)); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, frame.at(0x4u)); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[20] + 0x18u; G[5] = G[21]; call_here(rt, ctx, 0x08A76ABCu); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_08A9C340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[2] = load8(G[4] + 0x7Cu); G[18] = G[4]; if (G[2] == 0u) { G[2] = 1u; store8(G[4] + 0x7Cu, G[2]); G[4] = 0u; call_here(rt, ctx, 0x08A920E0u); G[17] = G[2]; if (G[2] != 0u) { G[16] = G[2]; do { G[2] = word(rt, G[16] + 4u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16] + 0x10u); } while (G[16] != 0u); G[16] = G[17]; do { G[2] = word(rt, G[16] + 8u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16] + 0x10u); } while (G[16] != 0u); } G[16] = frame.at(8u); G[17] = G[18] + 0x34u; G[4] = G[16]; call_here(rt, ctx, 0x08AA0AA4u); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = 4u; G[4] = 0x38u; call_here(rt, ctx, 0x08A5BC20u); G[5] = 0x08CF6F0Cu; G[4] = G[2]; G[17] = frame.at(4u); G[16] = G[2]; G[19] = G[18] + 0x38u; call_here(rt, ctx, 0x08A7E914u); G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); G[5] = word(rt, frame.at(4u)); if (G[19] != G[17]) { G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18] + 0x38u); if (G[16] == 0u) { G[4] = 0x08CB2570u; call_here(rt, ctx, 0x08A5BB7Cu); } G[5] = word(rt, G[18] + 0x34u); G[4] = G[16]; call_here(rt, ctx, 0x08A7BE18u); G[16] = word(rt, G[18] + 0x34u); if (G[16] == 0u) { G[4] = 0x08CB2570u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[6] = 0x08CF6F38u; G[5] = G[18] + 0x3Cu; call_here(rt, ctx, 0x08A7BFD0u); G[16] = word(rt, G[18] + 0x34u); if (G[16] == 0u) { G[4] = 0x08CB2570u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[18] + 0x40u; G[6] = 0x08CF6FECu; call_here(rt, ctx, 0x08A7BFD0u); } G[18] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_088E6E14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { bool tail = true; { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[18] = G[5]; G[5] = 0xFFFFFFFFu; G[17] = G[4]; G[2] = word(rt, G[4]); G[16] = word(rt, G[2] + 0xACu); call_here(rt, ctx, 0x088E6D90u); G[7] = G[3]; G[6] = G[2]; G[5] = 0x50u; G[4] = G[16]; call_here(rt, ctx, 0x088EF438u); call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B09974u); G[6] = G[2]; G[5] = 3u; G[4] = G[16]; call_here(rt, ctx, 0x088EF430u); G[2] = word(rt, G[17]); G[4] = word(rt, G[2] + 0xA8u); call_here(rt, ctx, 0x08B08A88u); G[3] = 0u; G[6] = G[2]; G[7] = 0u; G[5] = 0x18u; G[4] = G[16]; call_here(rt, ctx, 0x088EF438u); G[2] = word(rt, G[17]); G[4] = word(rt, G[2] + 0xA8u); call_here(rt, ctx, 0x08B08A70u); G[3] = sra(G[2], 31); G[6] = G[2]; G[7] = G[3]; G[4] = G[16]; G[5] = 5u; call_here(rt, ctx, 0x088EF438u); G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x550u); G[6] = G[2]; G[7] = sra(G[6], 31); G[4] = G[16]; G[5] = 0x6u; call_here(rt, ctx, 0x088EF438u); G[4] = word(rt, G[17]); G[2] = 0xFFFFFFFFu; G[3] = word(rt, G[4] + 0x548u); if (G[3] == G[2]) { G[4] = 0u; } else { G[2] = word(rt, G[4] + 0x54Cu); G[4] = G[3] == G[2] ? 1u : 0u; } G[6] = G[4]; G[7] = 0u; G[4] = G[16]; G[5] = 4u; call_here(rt, ctx, 0x088EF438u); G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x548u); G[6] = G[2]; G[7] = sra(G[6], 31); G[4] = G[16]; G[5] = 0x1u; call_here(rt, ctx, 0x088EF438u); G[2] = word(rt, G[17]); G[4] = word(rt, G[2] + 0xA8u); call_here(rt, ctx, 0x08B08AA0u); G[6] = G[2]; G[4] = G[16]; G[5] = 0x2Eu; call_here(rt, ctx, 0x088EF430u); G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x54Cu); G[6] = G[2]; G[7] = sra(G[6], 31); G[4] = G[16]; G[5] = 0x2u; call_here(rt, ctx, 0x088EF438u); G[6] = G[18]; G[7] = sra(G[6], 31); G[4] = G[16]; G[5] = 0x17u; call_here(rt, ctx, 0x088EF438u); G[4] = G[16]; G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  if (tail) jump(ctx, 0x088EF440u); } } }
void func_088E5E60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); G[2] = 1u; G[21] = G[5]; G[20] = G[6]; G[17] = G[4]; G[4] = word(rt, G[4]); G[3] = word(rt, G[4] + 0x534u); G[19] = G[7]; if (G[3] == G[2]) { G[2] = 0u; } else { G[4] += 0xECu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = word(rt, G[4] + 0x548u); call_here(rt, ctx, G[2]); G[4] = word(rt, G[17]); G[18] = G[2]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); G[16] = G[2]; if (G[18] != 0u && G[2] != 0u) { G[3] = word(rt, G[18] + 0x28u); G[2] = word(rt, G[2] + 0x28u); if (G[3] != G[2]) { G[16] = 0u; } else { G[3] = word(rt, G[18] + 0x2Cu); G[2] = word(rt, G[16] + 0x2Cu); if (G[3] != G[2]) G[16] = 0u; } } G[4] = word(rt, G[17]); G[4] += 0xECu; call_here(rt, ctx, 0x08B3457Cu); G[2] = 0u; if (G[16] != 0u) { G[4] = word(rt, G[17]); G[4] += 0xC4u; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17] + 4u); if (G[4] != 0u) { G[4] += 0xC4u; call_here(rt, ctx, 0x08B344E0u); } G[4] = word(rt, G[17]); G[5] = 1u; call_here(rt, ctx, 0x088ED374u); G[16] = G[2]; if (G[2] != 0u) { G[7] = 1u; put(rt, G[2], G[21]); put(rt, G[2] + 4u, G[20]); store8(G[2] + 8u, G[7]); store8(G[2] + 9u, 0u); if (G[19] != 0u) { G[6] = word(rt, G[19] + 0x10u); G[2] = word(rt, G[19]); G[3] = word(rt, G[19] + 4u); G[4] = word(rt, G[19] + 8u); G[5] = word(rt, G[19] + 0xCu); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 0x10u, G[3]); put(rt, G[16] + 0x14u, G[4]); put(rt, G[16] + 0x18u, G[5]); put(rt, G[16] + 0x1Cu, G[6]); store8(G[16] + 9u, G[7]); } } G[4] = word(rt, G[17] + 4u); if (G[4] != 0u) { G[4] += 0xC4u; call_here(rt, ctx, 0x08B3457Cu); } G[4] = word(rt, G[17]); G[4] += 0xC4u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16] != 0u ? 1u : 0u; } } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); }  } }
// Allocates a 0x38-byte record (func_08A5BC20, size 4), hands it to func_08A7E914 and func_08A76AB4 (the object in a0 and the
// frame's +4), then runs six checked calls on the object's word (func_08B86FB0 with a1 / a2 constants; a zero word is
// reported first through func_08A5BB7C). v0 = the object (a0) on every path.
void func_08AA4468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t out = ctx.gpr[4];
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = 0x08CB2CDCu;
    call_here(rt, ctx, 0x08A69B3Cu);
    ctx.gpr[4] = 0x38u;
    ctx.gpr[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const std::uint32_t record = ctx.gpr[2];
    ctx.gpr[4] = record;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A7E914u);
    ctx.gpr[4] = out;
    ctx.gpr[5] = frame.at(4u);
    put(rt, frame.at(4u), record);  // the delay slot of the jal below
    call_here(rt, ctx, 0x08A76AB4u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A69D68u);

    const auto checked = [&rt, &ctx, out](std::uint32_t a1, std::uint32_t a2) {
        const std::uint32_t object = word(rt, out);
        if (object == 0u) {
            ctx.gpr[4] = 0x08CB2CE4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = object;
        ctx.gpr[5] = a1;
        ctx.gpr[6] = a2;
        call_here(rt, ctx, 0x08B86FB0u);
    };
    checked(0x08CB2CECu, 0x08AA575Cu);
    checked(0x08CB2CF8u, 0x08AA53C4u);
    checked(0x08CB2D04u, 0x08AA4B5Cu);
    checked(0x08CB2D10u, 0x08AA4A54u);
    checked(0x08CB2D1Cu, 0x08AA49B8u);
    checked(0x08CB2D2Cu, 0x08AA48E0u);
    ctx.gpr[2] = out;
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_310
} // namespace gt::game

#define HOT310(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_310::name, gt::ReturnKind::kind)
// HOT310(0x0884EFACu, func_0884EFAC, Word);  // no comparable synthetic case yet
// HOT310(0x0884F138u, func_0884F138, Word);  // no comparable synthetic case yet
// HOT310(0x08A75738u, func_08A75738, Word);  // no comparable synthetic case yet
// HOT310(0x08A9C340u, func_08A9C340, Word);  // left unregistered: routes reach this one-time setup, and registering it un-verifies ~390 callees (docs/FINDINGS.md)
// HOT310(0x088E6E14u, func_088E6E14, Word);  // no comparable synthetic case yet
// HOT310(0x088E5E60u, func_088E5E60, Word);  // no comparable synthetic case yet
HOT310(0x08AA4468u, func_08AA4468, Word);
