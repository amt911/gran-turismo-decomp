// New batch main 2064 (draft only): two functions drafted before that mismatched the original in the gate, rewritten
// by hand from `tools.disasm` as structured C (named locals, `G[n]` only at the call boundary, v0 as the original
// leaves it on every exit path, delay slots before the call / branch, callee-saved registers untouched so they come
// back as they went in). Draft batch, not verified: nothing here is claimed done until the differential gate passes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2064 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 unsigned_byte(Runtime &rt, u32 a) { return rt.memory().load8(a); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The original's atomic shared-count release (`ll`/`sc`, single-threaded here so the `sc` always lands) over a node
// whose counter sits at +4 (destructor pair at vtable +8) and whose second counter sits at +8 (vtable +0xC): the
// vtable's +8 slot only runs when the first counter drops to zero, and +0xC only when the second one does too.
// v0 is the asm's on every exit: 1 from the `addiu v0, zero, 1` in the decrement's branch-delay slot (that is also
// the value `bne a0, v0` compares), or the last virtual call's answer when the chain went that far — the batch-2042
// gate saw the original answer 1 through a count-0 call where the old draft left 0.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 node) {
    const u32 before = word(rt, node + 0x04u);
    put(rt, node + 0x04u, before - 1u);
    ctx.gpr[2] = 1u;
    if (before != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, node) + 0x08u), {node});
    const u32 before_second = word(rt, node + 0x08u);
    put(rt, node + 0x08u, before_second - 1u);
    ctx.gpr[2] = 1u;
    if (before_second != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, node) + 0x0Cu), {node});
}

// 0x08917300 (a0 = container, a1 = count): clears +0/+4/+8 and the bytes +0x18/+0x19 of the container, resets it
// through 08BDC338 (a0 = container, a1 = 0, a2 = count, a3 = the two-word temporary on the frame) and releases the
// node that call stored at frame +0xC. Then it fills the array at container+0 with `count` 8-byte pairs: an object
// from alloc(0x18) (kept from the allocation, not from 08916A50's answer) built by 08916A50, and a 0x10 node
// (vtable 0x08CC5890, counters 1/1, +0xC = the object) handed to 08B8E380 together with the object twice; the pair
// is swapped into place and the node it replaced is released. Each object chains the previous one at +0 and the
// container's +0xC / +0x10 / +0x14 end up pointing at the last object (0 when count <= 0). v0 ends as
// &array[count-1], or as the release chain left it when the loop never ran (`count <= 0`: 1 from the decrement's
// delay slot, the virtual answer when it went further, or 08BDC338's answer when there was no node to release).

}  // namespace
}  // namespace new_batch_main_2064
}  // namespace gt::game

#define NEW2064(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2064::name, gt::ReturnKind::kind)
