// Functions that share the helpers of this file.
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shares `replacement` into the counted pointer at `slot`, whose pointer was `previous`: nothing when both are equal, otherwise the new
// block is retained, the one in the slot released and the new one stored.
void assign_counted(Game &game, u32 slot, u32 replacement, u32 previous) {
    if (replacement == previous) return;
    retain_block(game, replacement);
    release_block(game, word(game, slot));
    put(game, slot, replacement);
}

} // namespace

// Copies four words of `source` to self + 0x6A4: the first and third plain, the second and fourth as counted pointers.
GT_FUNCTION(0x088D8B20u, func_088D8B20, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 fields = self + 0x6A4u;
    put(game, fields, word(game, source));
    const u32 previous = word(game, fields + 4u);
    assign_counted(game, fields + 4u, word(game, source + 4u), previous);
    const u32 middle = word(game, source + 8u);
    const u32 previous_last = word(game, fields + 0xCu);
    put(game, fields + 8u, middle);
    assign_counted(game, fields + 0xCu, word(game, source + 0xCu), previous_last);
}

} // namespace gt::game
