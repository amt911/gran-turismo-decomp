// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- erase-shaped move: a0 = a vector (end pointer at +4), a1 = the destination iterator, a2 = the source iterator; the
// elements from a2 to the end are copied down one by one with `copy`, `finish(end, frame)` closes the range, and the end
// pointer drops by the moved span (rounded down to whole words); v0 = the destination.
void vector_move_down(Game &game, u32 vector, u32 destination, u32 source, u32 copy, u32 finish) {
    Frame frame(game, 0x40u);
    const s32 count = static_cast<s32>(word(game, vector + 4u) - source) >> 2;
    u32 to = destination;
    u32 from = source;
    if (count > 0) {
        for (s32 index = 0; index != count;) {
            call_address(game, copy, {to, from});
            ++index;
            from += 4u;
            to += 4u;
        }
    }
    call_address(game, finish, {to, word(game, vector + 4u), frame.at(0)});
    const u32 span = (source - destination) & ~3u;
    put(game, vector + 4u, word(game, vector + 4u) - span);
}

} // namespace

GT_FUNCTION(0x08C311E0u, func_08C311E0, Void, (Game &game, Ptr<Object_08C30F28> vector, u32 destination, u32 source)) {
    vector_move_down(game, vector, destination, source, 0x08B855E0u, 0x08C309E8u);
}

} // namespace gt::game
