// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies `object`'s source bytes into `destination` two at a time, trims the length word at object + 4 by the paired distance,
// then calls `callee` with the destination past the copy and the old length word.
void copy_pairs_and_trim(Game &game, u32 object, u32 destination, u32 source_start, u32 callee) {
    GT_FRAME(0x20u);
    const s32 pairs = static_cast<s32>(word(game, object + 4u) - source_start) >> 1;
    u32 source = source_start;
    u32 out = destination;
    if (pairs > 0) {
        for (s32 i = 0; i < pairs; ++i) {
            put8(game, out, u8_at(game, source));
            put8(game, out + 1u, u8_at(game, source + 1u));
            source += 2u;
            out += 2u;
        }
    }
    call_address(game, callee, {out, word(game, object + 4u)});
    const u32 remaining = word(game, object + 4u) - ((source_start - destination) & ~1u);
    put(game, object + 4u, remaining);
}

} // namespace

// Copies the source a2 into a1 two bytes at a time and trims the length at a0 (see copy_pairs_and_trim), callee 0x08B8CF98.
GT_FUNCTION(0x08BDDAD8u, copy_pairs_and_trim_2, Void, (Game &game, u32 object, u32 destination, u32 source)) {
    copy_pairs_and_trim(game, object, destination, source, 0x08B8CF98u);
}

// As 0x08BDDAD8, callee 0x08B8CFE0.
GT_FUNCTION(0x08BDDBA0u, copy_pairs_and_trim_3, Void, (Game &game, Ptr<Object_0892A2C0> object, u32 destination, Ptr<Object_08BDDBA0_2> source)) {
    copy_pairs_and_trim(game, object, destination, source, 0x08B8CFE0u);
}

} // namespace gt::game
