// A decompiled function (hand-written from `tools.disasm 0889A01C`; no game bytes) that stores a callee's float result:
// a vtable-slot float getter, `*out = holder->vtable[0x6C](holder, object)`. The float passes through the callee's $f0
// and a memory word untouched, so a NaN keeps its bits: used by test_equiv_real.py.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <cstdint>
namespace gt::game::fixture_float {
using namespace gt::game::hot;
void func_0889A01C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const std::uint32_t out = ctx.gpr[4];
    put(rt, frame.at(0x4u), ctx.gpr[31]);
    put(rt, frame.at(0x0u), ctx.gpr[16]);
    ctx.gpr[16] = out;
    const std::uint32_t holder = word(rt, ctx.gpr[5] + 0xB04u);
    const std::uint32_t object = word(rt, holder);
    call_indirect(rt, ctx, word(rt, object + 0x6Cu), {holder, object});
    put_float(rt, ctx.gpr[16], ctx.fpr[0]);  // FIXTURE_STORED
    ctx.gpr[16] = word(rt, frame.at(0x0u));
}
}  // namespace gt::game::fixture_float
GT_DECOMP(0x0889A01Cu, gt::game::fixture_float::func_0889A01C, gt::ReturnKind::Float);
