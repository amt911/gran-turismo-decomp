// Big function 0x08C206DC: draft repaired against the asm by earlier agents, now with synthetic shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace big_08C206DC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A `lw v0, slot(vtable); jalr v0` call, keeping v1 / f0 / a1 as well.
GuestResult call_indirect_result(Runtime &rt, AllegrexContext &ctx, u32 target,
                                 std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// 0x08C206DC (a0 = object, a1 = output): 0x08A98C1C fills sp from the object's +8, 0x08A6159C builds a list of that
// many entries, and the object at sp runs its virtual +0x88 once per entry; 0x08A61584 hands the list back and the
// temporary at sp is destroyed.
void func_08C206DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A98C1Cu, {frame.at(0u), word(rt, self + 8u)});
    const u32 list = call(rt, ctx, 0x08A6159Cu, {out, word(rt, self + 8u)});
    if (static_cast<s32>(word(rt, self + 8u)) > 0) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const u32 object = word(rt, frame.at(0u));
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0294u});
            call_indirect_result(rt, ctx, word(rt, word(rt, object) + 0x88u), {object, index, list + offset});
            ++index;
            offset += 4u;
        } while (static_cast<s32>(index) < static_cast<s32>(word(rt, self + 8u)));  // slt: signed
    }
    call(rt, ctx, 0x08A61584u, {out, frame.at(0u)});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace
} // namespace big_08C206DC
} // namespace gt::game

GT_DECOMP(0x08C206DCu, gt::game::big_08C206DC::func_08C206DC, gt::ReturnKind::Word);
