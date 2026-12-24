// Structured rewrites of functions from 08AA0CAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA0CAC_r3007 {

using namespace gt::game::structured;

// Mode switch on a1: mode 0 calls 0x08B77D5C(0) and then tests the a1 that call leaves; mode 1 takes the object
// at *a2 (calling 0x08A5BB7C when null), calls its virtual +0x3C and passes the answer to 0x08B77D5C.
// Any other mode returns 1 (give 1 before the return, as the original's addiu sets v0).
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
    VisibleRegisters registers(ctx);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (argument(ctx, 1) == 0u) call(rt, ctx, 0x08B77D5Cu, {0u});
    // Read after the call: the original tests whatever a1 holds by then.
    if (argument(ctx, 1) != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 object = word(rt, argument(ctx, 2));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB28D0u});
    const u32 answer = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08B77D5Cu, {answer});
}

} // namespace st_08AA0CAC_r3007
} // namespace gt::game

GT_DECOMP(0x08AA0CACu, gt::game::st_08AA0CAC_r3007::func_08AA0CAC, gt::ReturnKind::Word);
