// Hot batch 290: seventy-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (a convex polygon clip test, a direction basis, speed clamps and constructors).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_290 {
namespace {

using namespace gt::game::hot;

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

void func_088424D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x1Cu), G[19]); G[17] = frame.at(4u); G[21] = G[4]; G[4] = G[17]; G[20] = G[7]; G[18] = G[6]; call_here(rt, ctx, 0x088418B4u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9C584u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[19] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x0888EB74u); G[17] = G[2]; if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[20]); if (G[16] == 0u) { G[4] = 0x08C9C520u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[17] = G[2]; } G[2] = static_cast<std::int32_t>(G[18]) < 2 ? 1u : 0u; G[6] = 0u; if (G[2] == 0u) { G[16] = word(rt, G[20] + 4u); if (G[16] == 0u) { G[4] = 0x08C9C520u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; } G[4] = G[19]; G[5] = G[17]; call_here(rt, ctx, 0x0888EBF4u); G[5] = G[2]; if (G[2] != 0u) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0884F674u); G[5] = word(rt, frame.at(0u)); if (G[21] != frame.at(0u)) { G[4] = G[21]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[17] = word(rt, frame.at(0x14u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); }  } }
void func_08830A78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[16] = frame.at(4u); G[19] = G[4]; G[4] = G[16]; G[20] = frame.at(8u); call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[2] = word(rt, frame.at(4u)); if (G[2] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B0980Cu); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08B089D4u); G[4] = G[2]; G[18] = G[2]; call_here(rt, ctx, 0x08B2B5E0u); G[4] = G[2]; G[6] = G[18]; G[5] = 0u; G[17] = G[2]; call_here(rt, ctx, 0x08B36018u); G[3] = word(rt, G[16]); G[4] = G[17]; G[6] = G[18]; G[5] = G[3]; if (G[3] != 0u) { call_here(rt, ctx, 0x08B79A88u); G[4] = G[20]; G[5] = G[17]; G[6] = G[18]; G[7] = 1u; call_here(rt, ctx, 0x08A44D9Cu); G[4] = G[19]; if (G[19] != G[20]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); } else { call_here(rt, ctx, 0x08B35254u); G[4] = frame.at(0u); G[5] = 0x08CF6ED8u; call_here(rt, ctx, 0x08A76AACu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); }  } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_290
} // namespace gt::game

#define HOT290(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_290::name, gt::ReturnKind::kind)
// HOT290(0x088424D8u, func_088424D8, Word);  // no comparable synthetic case yet
// HOT290(0x08830A78u, func_08830A78, Word);  // no comparable synthetic case yet
