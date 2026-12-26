// Structured rewrites of functions from 088DD870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Counts the records (0x2F8 bytes each, from word(self + 0xC0)) among the 0x088D9F80(self) entries whose word at +4 is 1
// and whose signed word at +0x1FC is at least -1; returns that count.
GT_FUNCTION(0x088DD870u, func_088DD870, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const s32 count = signed_of(func_088D9F80(game, self));
    u32 matched = 0u;
    for (s32 index = 0; index < count; ++index) {
        const u32 entry = word(game, self + 0xC0u) + static_cast<u32>(index) * 0x2F8u;
        if (word(game, entry + 4u) == 1u && s32_at(game, entry + 0x1FCu) >= -1) ++matched;
    }
    return matched;
}

// Tallies the records (0x2F8 bytes each, from word(block + 0xC0)) among the 0x088D9F80(block) entries by kind (+4) and
// zero flag (+0x1C): kind 1 adds to +0x5A4 and, with flag 0, to +0x5AC; every kind but 3 adds to +0x5A0 and, with flag 0,
// to +0x5A8. v0 is 0.
GT_FUNCTION(0x088DD8E0u, func_088DD8E0, Void, (Game &game, u32 block)) {
    Frame frame(game, 0x10u);
    const s32 count = signed_of(func_088D9F80(game, block));
    u32 kind_one = 0u, kind_one_zero = 0u, not_three = 0u, not_three_zero = 0u;
    for (s32 index = 0; index < count; ++index) {
        const u32 entry = word(game, block + 0xC0u) + static_cast<u32>(index) * 0x2F8u;
        const u32 kind = word(game, entry + 4u);
        if (kind == 1u) {
            kind_one += 1u;
            if (word(game, entry + 0x1Cu) == 0u) kind_one_zero += 1u;
        }
        if (kind != 3u) {
            not_three += 1u;
            if (word(game, entry + 0x1Cu) == 0u) not_three_zero += 1u;
        }
    }
    put(game, block + 0x5ACu, kind_one_zero);
    put(game, block + 0x5A0u, not_three);
    put(game, block + 0x5A4u, kind_one);
    put(game, block + 0x5A8u, not_three_zero);
}

} // namespace gt::game
