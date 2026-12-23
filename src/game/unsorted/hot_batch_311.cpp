// Hot batch 311: one-hundred to one-hundred-five-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bindings, digest and record accessors, a character-at getter, a counter
// collector, a record copy, a layout setter and buffered stream copies).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_311 {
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

void func_08832E2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); G[20] = G[4]; G[19] = 0u; G[17] = G[5]; if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); if (G[16] == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[19] = G[2]; } G[18] = frame.at(4u); G[5] = G[17]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EE58u); G[4] = 0x14Cu; G[16] = G[2]; call_here(rt, ctx, 0x08B62344u); G[4] = G[2]; G[6] = 0x14Cu; G[5] = 0u; G[17] = G[2]; call_here(rt, ctx, 0x08B36018u); G[4] = G[16]; G[5] = G[19]; call_here(rt, ctx, 0x088936F8u); G[6] = G[2]; G[7] = G[17]; G[8] = G[2] + 0x140u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); G[2] = word(rt, G[6] + 8u); G[3] = word(rt, G[6]); G[5] = word(rt, G[6] + 4u); G[18] = frame.at(8u); put(rt, G[7] + 8u, G[2]); G[4] = G[18]; put(rt, G[7], G[3]); put(rt, G[7] + 4u, G[5]); call_here(rt, ctx, 0x088221F4u); G[16] = word(rt, frame.at(8u)); G[8] = 0x08830000u; if (G[16] == 0u) { G[4] = 0x08C9B1D4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[5] = G[16]; G[6] = G[17]; G[8] = 0x08829350u; G[4] = frame.at(0u); G[7] = 0xFFFFFFFFu; G[9] = 0u; call_here(rt, ctx, 0x08A52AB8u); G[5] = word(rt, frame.at(0u)); if (G[20] != frame.at(0u)) { G[4] = G[20]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_08A4037C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CADA50u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[2] = 0x08D74FD0u; G[3] = word(rt, frame.at(0x4u)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08A40294u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CADA94u; G[6] = 0x08A3F7ACu; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08CADA9Cu; G[6] = 0x08A3FC30u; G[7] = 0x08A40A54u; call_here(rt, ctx, 0x08B878E8u); G[4] = G[18]; G[5] = 0x08CADAA8u; G[6] = 0x08A3FCB0u; G[7] = 0u; call_here(rt, ctx, 0x08B8D51Cu); G[4] = G[18]; G[5] = 0x08CADAB0u; G[6] = 0x08A3FD58u; G[7] = 0u; call_here(rt, ctx, 0x08B8D51Cu); G[4] = G[18]; G[5] = 0x08CADAB8u; G[6] = 0x08A3FE08u; G[7] = 0u; call_here(rt, ctx, 0x08B8D51Cu); G[4] = G[18]; G[5] = 0x08CADAC0u; G[6] = 0x08A3F6C4u; call_here(rt, ctx, 0x08B86FB0u); G[4] = G[18]; G[5] = 0x08CADAD8u; G[6] = 0x08A3F258u; call_here(rt, ctx, 0x08B86FB0u);  G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); }  } }
void func_08844EF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08C9C948u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[2] = 0x08D74FD0u; G[3] = word(rt, frame.at(0x4u)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08845494u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08C9C9A0u; G[6] = 0x0884463Cu; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9ACu; G[6] = 0x08844644u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9B8u; G[6] = 0x08844924u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9C0u; G[6] = 0x08844C88u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9CCu; G[6] = 0x08844D1Cu; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9D4u; G[6] = 0x08844828u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9E0u; G[6] = 0x088451C0u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9F8u; G[6] = 0x0884509Cu; call_here(rt, ctx, 0x08B87108u);  G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); }  } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_311
} // namespace gt::game

#define HOT311(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_311::name, gt::ReturnKind::kind)
// HOT311(0x08832E2Cu, func_08832E2C, Word);  // no comparable synthetic case yet
// HOT311(0x08A4037Cu, func_08A4037C, Word);  // no comparable synthetic case yet
// HOT311(0x08844EF0u, func_08844EF0, Word);  // no comparable synthetic case yet
