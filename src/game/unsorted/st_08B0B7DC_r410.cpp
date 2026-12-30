// Structured rewrites of functions from 08B0B7DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0B7DC_r410 {

using namespace gt::game::structured;

namespace {

// Copies the 0x4C-byte record at source (four 0x10-byte blocks plus three words at +0x40) to destination.
static void copy_record_627(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset != 0x40u; offset += 0x10u) {
        for (u32 i = 0u; i < 0x10u; i += 4u) put(rt, destination + offset + i, word(rt, source + offset + i));
    }
    put(rt, destination + 0x40u, word(rt, source + 0x40u));
    put(rt, destination + 0x44u, word(rt, source + 0x44u));
    put(rt, destination + 0x48u, word(rt, source + 0x48u));
}

} // namespace

} // namespace st_08B0B7DC_r410
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B0B7DC_r410;

// 0x08B0F840 with a zero two-word value, the given ranges and the low byte of `mode_word` as the mode.
GT_FUNCTION(0x08B0F8F0u, create_record_with_zero_value, Word, (Game &game, u32 first, u32 second, Ptr<Object_08B0F840_3> ranges, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B0F840_2, zero_value, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x10u}});
    zero_value.f0 = 0u;
    zero_value.f4 = 0u;
    return create_and_setup_record(game, first, second, &zero_value, ranges, mode);
}

} // namespace gt::game
