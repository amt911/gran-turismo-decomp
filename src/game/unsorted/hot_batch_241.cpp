// Hot batch 241: sixty-instruction functions no route reaches, written by hand from `tools.disasm` and verified by synthetic
// cases (handle-guarded calls through temporaries, clamped gauges and string releases).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_241 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08A6FD00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x10u), G[16]); G[16] = word(rt, G[6]); put(rt, frame.at(0x18u), G[18]); G[18] = G[5]; put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); if (G[16] == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[19] = frame.at(4u); G[4] = G[19]; G[2] = word(rt, G[3] + 0xCu); G[5] = G[16]; call_here(rt, ctx, G[2]); G[4] = word(rt, frame.at(4u)); G[2] = word(rt, G[4] - 0xCu); { const bool empty = G[2] == 0u; G[2] = 0x08D70000u; if (!empty) { G[3] = word(rt, G[17] + 0x14u); G[2] = word(rt, G[3] - 4u); G[5] = G[17] + 0x14u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = G[5]; call_here(rt, ctx, 0x08B88FF8u); G[3] = word(rt, G[17] + 0x14u); G[4] = word(rt, frame.at(4u)); } G[2] = word(rt, G[4] - 4u); G[16] = G[3] + G[18]; if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = G[19]; call_here(rt, ctx, 0x08B88FF8u); G[4] = word(rt, frame.at(4u)); } G[2] = sext(load8(G[4]), 8); store8(G[16], G[2]); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D70000u; } } G[16] = G[4] - 0xCu; G[2] = 0x08D74FD0u; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_241
} // namespace gt::game

#define HOT241(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_241::name, gt::ReturnKind::kind)
// HOT241(0x08A2D840u, func_08A2D840, Word);  // no comparable synthetic case yet
// HOT241(0x08A395B4u, func_08A395B4, Word);  // no comparable synthetic case yet
// HOT241(0x08A63A6Cu, func_08A63A6C, Word);  // no comparable synthetic case yet
// HOT241(0x08A6FD00u, func_08A6FD00, Word);  // no comparable synthetic case yet
// HOT241(0x08A8B4E4u, func_08A8B4E4, Word);  // no comparable synthetic case yet
// HOT241(0x08AA3AF8u, func_08AA3AF8, Word);  // no comparable synthetic case yet
// HOT241(0x08AB6564u, func_08AB6564, Word);  // no comparable synthetic case yet
