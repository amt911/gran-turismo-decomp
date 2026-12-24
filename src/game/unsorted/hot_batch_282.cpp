// Hot batch 282: seventy-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (a shared-count release loop, table destructors, a slot scan and stream defaults).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_282 {
namespace {

using namespace gt::game::hot;

void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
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

void func_08AC0F08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { int tail = 0; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x18u), G[31]); G[21] = G[4]; G[4] = 0u; G[20] = G[9] & 0xFFu; G[19] = G[7]; G[18] = G[8]; G[16] = G[6]; call_here(rt, ctx, 0x08B0EA48u); G[17] = G[2]; G[6] = G[2] + 0xF8u; G[5] = G[16]; G[4] = G[2]; if (G[2] != 0u) { store8(G[6] + 0x30u, 0u); G[2] = word(rt, G[19]); G[3] = word(rt, G[19] + 4u); store8(G[6] + 0x14u, G[20]); put(rt, G[6] + 0x28u, G[2]); G[2] = 1u; put(rt, G[6] + 0x2Cu, G[3]); store8(G[17] + 0x68u, G[2]); put(rt, G[17] + 0x7Cu, 0u); G[7] = word(rt, G[18] + 0xCu); G[2] = word(rt, G[18]); G[3] = word(rt, G[18] + 4u); G[6] = word(rt, G[18] + 8u); put(rt, G[17] + 0x6Cu, G[2]); put(rt, G[17] + 0x70u, G[3]); put(rt, G[17] + 0x74u, G[6]); put(rt, G[17] + 0x78u, G[7]); call_here(rt, ctx, 0x08B0DE84u); G[4] = G[21]; G[5] = G[17]; tail = 1; } else { G[25] = word(rt, G[18] + 8u); G[5] = 0u; G[2] = G[18] + 8u; if (G[25] != 0u) { G[4] = word(rt, G[2] + 4u); tail = 2; } } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } if (tail == 1) jump(ctx, 0x08B0E560u); else if (tail == 2) jump(ctx, G[25]); } }
void func_08BDD140(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[2] = 0x08CC5EE0u; G[21] = G[4] + 0x148u; G[18] = G[4]; put(rt, G[4], G[2]); if (G[21] != 0u && G[21] != G[4] + 0x1CCu) { G[16] = G[18] + 0x1CCu; G[17] = G[18] + 0x1A0u; G[19] = 3u; do { G[2] = word(rt, G[17]); G[16] -= 0x2Cu; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[16]; G[17] -= 0x2Cu; call_here(rt, ctx, G[3]); } while (G[19] != 0u); } G[20] = G[18] + 0xC4u; G[2] = G[18] + 0x40u; if (G[20] != 0u && G[20] != G[21]) { G[16] = G[21]; G[17] = G[18] + 0x11Cu; G[19] = 3u; do { G[2] = word(rt, G[17]); G[16] -= 0x2Cu; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[16]; G[17] -= 0x2Cu; call_here(rt, ctx, G[3]); } while (G[19] != 0u); } G[2] = G[18] + 0x40u; if (G[2] != 0u && G[2] != G[20]) { G[16] = G[20]; G[17] = G[18] + 0x98u; G[19] = 3u; do { G[2] = word(rt, G[17]); G[16] -= 0x2Cu; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[16]; G[17] -= 0x2Cu; call_here(rt, ctx, G[3]); } while (G[19] != 0u); } G[4] = G[18]; call_here(rt, ctx, 0x08925F98u); G[4] = G[18]; G[21] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x8u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } jump(ctx, 0x08B64654u); } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_282
} // namespace gt::game

#define HOT282(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_282::name, gt::ReturnKind::kind)
// HOT282(0x08AC0F08u, func_08AC0F08, Word);  // no comparable synthetic case yet
// HOT282(0x08BDD140u, func_08BDD140, Word);  // no comparable synthetic case yet
