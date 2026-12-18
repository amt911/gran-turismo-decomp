// Big function 0x088187AC: draft repaired against the asm by earlier agents, now with synthetic shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace big_088187AC {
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

// A `lw v0, slot(vtable); jalr v0` call: keeps v1 and f0 as well (a caller reads the callee's f0).
GuestResult call_indirect_result(Runtime &rt, AllegrexContext &ctx, u32 target,
                                 std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// 0x088187AC (a0 = output, a1 = a count, a2 = pointer to a source word): with a positive count the source's virtual
// +0x3C, less 5, is taken modulo 7 (the original's 0x92492493 magic division, then value - 7 * quotient) into the field
// 0x08A85B1C builds at sp+4; otherwise the constant 0x08CF6ED8 fills sp. The temporary is assigned to a0 when a0 is not
// it and destroyed. v0 = the last destroy's.
void func_088187AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);  // blez: signed
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    if (count > 0) {
        const u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98D34u});
        const s32 kind = static_cast<s32>(call_indirect_result(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object}).v0);
        const s32 remainder = (kind - 5) % 7;
        call(rt, ctx, 0x08A85B1Cu, {frame.at(4u), static_cast<u32>(remainder)});
        if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
        ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        return;
    }
    call(rt, ctx, 0x08A76AACu, {frame.at(0u), 0x08CF6ED8u});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace
} // namespace big_088187AC
} // namespace gt::game

GT_DECOMP(0x088187ACu, gt::game::big_088187AC::func_088187AC, gt::ReturnKind::Word);
