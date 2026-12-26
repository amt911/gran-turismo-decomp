// Structured rewrites of functions from 08B10170 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08B10170u, func_08B10170, Void, (Game &game, u32 target, u32 attribute, u32 first, u32 second, u32 a4)) {
    const u32 mode = a4 & 0xFFu;
    Frame frame(game, 0x60u);
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), second);
    func_08B100D0(game, frame.at(0x10u), attribute, frame.at(0u), mode);
    u32 from = frame.at(0x10u);
    u32 to = target;
    for (; from != frame.at(0x40u); from += 0x10u, to += 0x10u) {
        const u32 word_0 = word(game, from), word_1 = word(game, from + 4u);
        const u32 word_2 = word(game, from + 8u), word_3 = word(game, from + 0xCu);
        put(game, to, word_0);
        put(game, to + 4u, word_1);
        put(game, to + 8u, word_2);
        put(game, to + 0xCu, word_3);
    }
    const u32 last_2 = word(game, from + 8u);
    const u32 last_0 = word(game, from);
    const u32 last_1 = word(game, from + 4u);
    put(game, to + 8u, last_2);
    put(game, to, last_0);
    put(game, to + 4u, last_1);
}

// One-shot state machine on the word at 0x08D69168: state 1 runs 0x08B32350, state 2 runs 0x08B32460, and the
// word is cleared to 0 in every case. A non-zero state leaves 2 in v0 unless the callee changes it.
GT_FUNCTION(0x08B324CCu, func_08B324CC, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 state = word(game, 0x08D69168u);
    if (state != 0u) {
        if (state == 1u) {
            func_08B32350(game);
        } else if (state == 2u) {
            func_08B32460(game, a0);
        }
    }
    put(game, 0x08D69168u, 0u);
}

} // namespace gt::game
