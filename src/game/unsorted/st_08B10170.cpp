// Structured rewrites of functions from 08B10170 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D69.hpp"
#include "gt/types/08B1.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B10170 {

using namespace gt::game::structured;

namespace {

// The successor of `code` when it counts from its top bit downwards, `bit` being that top bit.
static u32 next_reversed_r356(u32 code, s32 bit) {
    while ((code & static_cast<u32>(bit)) != 0u) {
        code ^= static_cast<u32>(bit);
        bit >>= 1;
    }
    return code ^ static_cast<u32>(bit);
}

} // namespace

} // namespace st_08B10170
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B10170;

// Builds a record at frame+0x10 with 0x08B100D0(record, attribute, &{first, second}, mode & 0xFF), copies its 0x3C
// bytes to target and returns target.
GT_FUNCTION(0x08B10170u, build_file_record_with_empty_ranges, Void, (Game &game, Ptr<Object_08B10170> target, u32 attribute, u32 first, u32 second, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x60u);
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), second);
    request_file_with_empty_ranges_2(game, frame.at(0x10u), attribute, frame.at(0u), mode);
    u32 from = frame.at(0x10u);
    Ptr<Object_08B10170> to = target;
    for (; from != frame.at(0x40u); from += 0x10u, ++to) {
        const u32 word_0 = word(game, from);
        const u32 word_1 = word(game, from + 4u);
        const u32 word_2 = word(game, from + 8u);
        const u32 word_3 = word(game, from + 0xCu);
        to->f0 = word_0;
        to->f4 = word_1;
        to->f8 = word_2;
        to->fC = word_3;
    }
    const u32 last_2 = word(game, from + 8u);
    const u32 last_0 = word(game, from);
    const u32 last_1 = word(game, from + 4u);
    to->f8 = last_2;
    to->f0 = last_0;
    to->f4 = last_1;
}

// One-shot state machine on the word at 0x08D69168: state 1 runs 0x08B32350, state 2 runs 0x08B32460, and the
// word is cleared to 0 in every case. A non-zero state leaves 2 in v0 unless the callee changes it.
GT_FUNCTION(0x08B324CCu, terminate_by_network_state, Void, (Game &game, Ptr<Object_08B31950> self)) {
    GT_FRAME(0x10u);
    const u32 state = g_network_mode;
    if (state != 0u) {
        if (state == 1u) {
            terminate_network_2(game);
        } else if (state == 2u) {
            terminate_adhoc(game, self);
        }
    }
    g_network_mode = 0u;
}

} // namespace gt::game
