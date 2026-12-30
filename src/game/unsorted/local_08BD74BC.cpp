// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08BD74BC and 0x08BD787C (same body, a0 = self): takes a counted object at +0x2C (bumping the count at its +4), clears the
// byte at +0xE and the word at +0x1C, calls the array entry at (table + size/2, with one indirection through +0x30 when the size
// is odd) and then releases the counted object (counts at +4 and +8, each release at one calls its virtual +8 or +0xC).
// v0 = the word at +0x1C after the call.
u32 release_counted_and_dispatch(Game &game, u32 self) {
    GT_FRAME(0x10u);
    const u32 counted = word(game, self + 0x2Cu);
    if (counted != 0u) put(game, counted + 4u, word(game, counted + 4u) + 1u);
    const u32 size = word(game, self + 0x34u);
    put8(game, self + 0xEu, 0u);
    put(game, self + 0x1Cu, 0u);
    const u32 at = word(game, self + 0x28u) + static_cast<u32>(static_cast<s32>(size) >> 1);
    const u32 target = (size & 1u) != 0u ? word(game, word(game, at) + word(game, self + 0x30u)) : word(game, self + 0x30u);
    call_pointer(game, target, {at});
    const u32 result = word(game, self + 0x1Cu);
    if (counted != 0u) {
        const bool last = word(game, counted + 4u) == 1u;
        put(game, counted + 4u, word(game, counted + 4u) - 1u);
        if (last) {
            call_pointer(game, word(game, word(game, counted) + 8u), {counted});
            const bool last_second = word(game, counted + 8u) == 1u;
            put(game, counted + 8u, word(game, counted + 8u) - 1u);
            if (last_second) call_pointer(game, word(game, word(game, counted) + 0xCu), {counted});
        }
    }
    return result;
}

} // namespace

GT_FUNCTION(0x08BD74BCu, release_counted_and_dispatch_2, Word, (Game &game, Ptr<Object_08BD74BC> self)) {
    return release_counted_and_dispatch(game, self);
}

GT_FUNCTION(0x08BD787Cu, release_counted_and_dispatch_3, Word, (Game &game, Ptr<Object_08BD74BC> self)) {
    return release_counted_and_dispatch(game, self);
}

} // namespace gt::game
