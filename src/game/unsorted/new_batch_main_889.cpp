// New batch main-889 (draft-only, main session 889): structured C from tools.disasm, hand-written.
// Three shapes repeat: a six-strong getter family that fills a scratch block on the frame (0x089327DC),
// a sixteen-strong "call X then tail call Y" wrapper (0x08809E50), and small constructors/epilogues.
// Unverified until the gate runs them; the input shapes live in shapes_main889.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_889 {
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

enum class Slot { Half, UnsignedByte };

// The 0x089327DC family: 0x089363FC answers the container (it reads a global word, a0 is not used); the pair of words
// at `pair` of the object and a scratch block on the 0x30 frame go to 0x08936584, which fills the block (a1 is not
// read by it); v0 = the halfword or byte at `slot` of that block.
void pair_into_scratch(Runtime &rt, AllegrexContext &ctx, u32 pair, u32 slot, Slot kind) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 container = call(rt, ctx, 0x089363FCu, {self});
    const u32 low = word(rt, self + pair);
    const u32 high = word(rt, self + pair + 4u);
    call(rt, ctx, 0x08936584u, {container, ctx.gpr[5], low, high, frame.at(0u)});
    ctx.gpr[2] = kind == Slot::Half ? static_cast<u32>(rt.memory().load16(frame.at(slot)))
                                     : static_cast<u32>(rt.memory().load8(frame.at(slot)));
}

// The 0x08809E50 family: X(this, &D_08CF6ED8) runs first (a2/a3 pass through), then the body continues in a tail call
// Y(this, arg) with v0 still holding X's answer; s0/s1 only carry the two arguments across the first call.
void dispatch_pair(Runtime &rt, AllegrexContext &ctx, u32 first, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, first, {self, 0x08CF6ED8u, ctx.gpr[6], ctx.gpr[7]});
    }
    ctx.gpr[2] = result;
    tail_call(ctx, tail, {self, argument});
}

} // namespace
} // namespace new_batch_main_889
} // namespace gt::game

#define NEW889(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_889::name, gt::ReturnKind::kind)
