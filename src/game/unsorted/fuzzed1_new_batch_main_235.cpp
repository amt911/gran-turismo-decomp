// New batch main 235 (main session): functions the recompiler emitted that no src/ file defines or registers. Written by
// hand from `tools.disasm` as structured C; a draft batch, not verified by the differential gate yet.
//
// Drafted: 0x0897C134, 0x08B19A8C, 0x08BF5120, 0x08839A44 (config/symbol_addrs.txt: MRaceSpec::getShuffleParams),
// 0x0887B40C, 0x088679D4. Skipped: 0x08A91AEC — a smart-pointer container walk (a std::map-like tree of intrusive
// reference-counted nodes, a virtual dispatch on the node's key, an insert through 0x08A9032C and a control-block
// release with a custom deleter at -0xC/-0x4 of the pointer); the argument registers of several calls there are set
// only by an earlier callee's leftovers and the destructor sequence's lifetime rules could not be pinned down by hand.
//
// The input shapes the synthetic generator needs are in /tmp/claude-1000/shapes_main235.txt (as requested for this
// batch); `config/synth_shapes.txt` takes one struct per address, so the exact register values some of these need
// (0x08B19A8C's a0 = 1 / a1 = 0xFFFF) are recorded there as corpus recipes instead.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_235_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;

// --- calls -------------------------------------------------------------------------------------------------------------------
void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call that leaves v0/v1/f0 as the callee left them (several of these read the callee's v1 next).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    take(ctx, result);
    return result;
}
// --- 0x088679D4 --------------------------------------------------------------------------------------------------------------
// (self = a0, point = a1 a float[3], text = a2, out = a3, f12 = f29, f13 = f24, f14 = f26): transforms the point through
// self's two matrices at +0x4390 / +0x4290, sets the graphics state block (0x08CF68E8) up for a text run and walks the
// text, one byte per glyph, until the accumulated width passes 10.7; the four bytes -0x1E/-0x80/-0xA6/0 go where the run
// overflowed and the run is handed to 0x08A4DB50(self's state, the transformed point, f12 = the width).

// --- 0x08BF5120 -------------------------------------------------------------------------------------------------------------
// (vector = a0 {begin +0, end +4, capacity +8}, position = a1, value = a2): the compiler's `vector<40-byte
// element>::insert(position, value)`. A copy of the last element is appended at the end slot, the elements from the
// position up are shifted one slot up (the last 8 bytes of each in a second copy), and the element built from `value` in
// the frame (vtable 0x08CCE6E0, its +4/+8 words and its seven floats) goes to the position; the frame temporary is then
// handed to 0x089D6684. With end == capacity the storage doubles (0x08A5BC20), 0x08BE6BD4 copies the two ranges around
// the new element, 0x08BE593C destroys the old ones and 0x08A5BC54 frees the old block.

} // namespace
} // namespace new_batch_main_235_f1
} // namespace gt::game

#define NEWMAIN235(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_235_f1::name, gt::ReturnKind::kind)
