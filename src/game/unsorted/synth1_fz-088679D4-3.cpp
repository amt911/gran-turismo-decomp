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
namespace new_batch_main_235_s1 {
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
// --- 0x08BF5120 -------------------------------------------------------------------------------------------------------------
// (vector = a0 {begin +0, end +4, capacity +8}, position = a1, value = a2): the compiler's `vector<40-byte
// element>::insert(position, value)`. A copy of the last element is appended at the end slot, the elements from the
// position up are shifted one slot up (the last 8 bytes of each in a second copy), and the element built from `value` in
// the frame (vtable 0x08CCE6E0, its +4/+8 words and its seven floats) goes to the position; the frame temporary is then
// handed to 0x089D6684. With end == capacity the storage doubles (0x08A5BC20), 0x08BE6BD4 copies the two ranges around
// the new element, 0x08BE593C destroys the old ones and 0x08A5BC54 frees the old block.

// --- 0x0887B40C -------------------------------------------------------------------------------------------------------------
// (self = a0, first = a1, second = a2): builds a two-position element from self (0x089626C8's v0/v1 minus first /
// second) through 0x08962AC0, appends it to the 16-byte-element vector built at sp+0x3C (0x08B904D8(…, 1); a full
// vector goes through 0x08B8F81C with a1 = end) with both shared members' use counts raised, destroys the temporary,
// builds the second element and moves it into the frame element at sp+0x48 with 0x08B8F81C-free reference counting
// (up on the new block, 0x08B8ED98-style release with the virtual slots 8/0xC on the old), then hands the vector to
// self+0x10 (0x08B9A958), destroys the frame element and releases the vector (0x08B8FE44, 0x08B35254).

} // namespace
} // namespace new_batch_main_235_s1
} // namespace gt::game

#define NEWMAIN235(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_235_s1::name, gt::ReturnKind::kind)
