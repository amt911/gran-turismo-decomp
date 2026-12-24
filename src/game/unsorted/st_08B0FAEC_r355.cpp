// Structured rewrites of functions from 08B0FAEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0FAEC_r355 {

using namespace gt::game::structured;

// (out, a1, a2, a3, t0 = a 2-word value, t1 = mode byte): stores the pair at t0 and two zero words in a 4-word block on the
// frame, calls 0x08B0F264 with (frame + 0x10, a1, a2, a3, block, t1 & 0xFF), copies the 0x50-byte record at frame + 0x10
// (13 words, then the last 3 words) to `out` and returns `out`.
void func_08B0FAEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 4);
    const u32 mode = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    put(rt, frame.at(0u), word(rt, source));
    put(rt, frame.at(4u), word(rt, source + 4u));
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08B0F264u, {frame.at(0x10u), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), frame.at(0u), mode});
    for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(rt, out + offset, word(rt, frame.at(0x10u) + offset));
    put(rt, out + 0x30u, word(rt, frame.at(0x40u)));
    put(rt, out + 0x34u, word(rt, frame.at(0x44u)));
    put(rt, out + 0x38u, word(rt, frame.at(0x48u)));
    give(ctx, out);
}

} // namespace st_08B0FAEC_r355
} // namespace gt::game

GT_DECOMP(0x08B0FAECu, gt::game::st_08B0FAEC_r355::func_08B0FAEC, gt::ReturnKind::Word);
