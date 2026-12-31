// Structured rewrites of functions from 08B0FAEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Has 0x08B0F264 fill a 60-byte structure, with the two words of `source` and two zero words as ranges and the low byte of
// `mode_word`, copies it to `out` (12 words, then the last 3) and returns `out`.
GT_FUNCTION(0x08B0FAECu, request_file_with_pair_ranges, Word, (Game &game, Ptr<Object_08B0FAEC> out, u32 key, Ptr<Object_08AC04B4_4> config, u32 pair, Ptr<Object_08B0FAEC_4> source, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08B0F264_4, ranges, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    ranges.first_start = source->first_start;
    ranges.first_end = source->f4;
    ranges.second_start = 0u;
    ranges.second_end = 0u;
    run_configured_file_request(game, frame.at(0x10u), key, config, pair, &ranges, mode);
    for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(game, out + offset, word(game, frame.at(0x10u) + offset));
    out->f30 = word(game, frame.at(0x40u));
    out->f34 = word(game, frame.at(0x44u));
    out->f38 = word(game, frame.at(0x48u));
    return out;
}

} // namespace gt::game
