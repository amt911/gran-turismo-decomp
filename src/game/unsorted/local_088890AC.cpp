// Functions that share the helpers of this file.
#include "gt/functions/0888.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls the method at `slot` of `self` to fill the two words at `pair` (object, control block) for `index`, calls method 0x30
// of the object and releases the block. Returns what the original leaves in v0.
u32 release_entry(Game &game, u32 self, u32 pair, u32 index, u32 slot) {
    u32 left = call_virtual(game, self, slot, {pair, self, index}).v0;
    const u32 object = word(game, pair);
    u32 held = word(game, pair + 4u);
    if (object != 0u) {
        left = call_virtual(game, object, 0x30u, {object}).v0;
        held = word(game, pair + 4u);
    }
    if (held == 0u) return left;
    if (!count_down(game, held + 4u)) return 1u;
    left = call_virtual(game, held, 8u, {held}).v0;
    if (!count_down(game, held + 8u)) return 1u;
    return call_virtual(game, held, 0xCu, {held}).v0;
}

} // namespace

// For each of the entries counted by func_088884D4, takes the pairs given by methods 0x28 and 0x30 of `self` and releases them.
// Returns the count when it is not positive, else what the last release leaves.
GT_FUNCTION(0x088890ACu, release_all_entry_pairs, Word, (Game &game, u32 self)) {
    GT_FRAME(0x30u);
    const u32 pair = frame.at(0u);
    const u32 count = func_088884D4(game, self);
    if (static_cast<s32>(count) <= 0) return count;
    u32 left = count;
    for (u32 index = 0u; index != count; ++index) {
        release_entry(game, self, pair, index, 0x28u);
        left = release_entry(game, self, pair, index, 0x30u);
    }
    return left;
}

} // namespace gt::game
