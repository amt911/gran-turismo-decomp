// Structured rewrites of functions from 08B0FAEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (out, a1, a2, a3, t0 = a 2-word value, t1 = mode byte): stores the pair at t0 and two zero words in a 4-word block on the
// frame, calls 0x08B0F264 with (frame + 0x10, a1, a2, a3, block, t1 & 0xFF), copies the 0x50-byte record at frame + 0x10
// (13 words, then the last 3 words) to `out` and returns `out`.
GT_FUNCTION(0x08B0FAECu, func_08B0FAEC, Word, (Game &game, Ptr<Object_08B0FAEC> out, u32 a1, Ptr<Object_08AC04B4_4> a2, u32 a3, Ptr<Object_08B0FAEC_4> source, u32 a5)) {
    const u32 mode = a5 & 0xFFu;
    Frame frame(game, 0x60u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    put(game, frame.at(0u), source->f0);
    put(game, frame.at(4u), source->f4);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    func_08B0F264(game, frame.at(0x10u), a1, a2, a3, frame.at(0u), mode);
    for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(game, out + offset, word(game, frame.at(0x10u) + offset));
    out->f30 = word(game, frame.at(0x40u));
    out->f34 = word(game, frame.at(0x44u));
    out->f38 = word(game, frame.at(0x48u));
    return out;
}

} // namespace gt::game
