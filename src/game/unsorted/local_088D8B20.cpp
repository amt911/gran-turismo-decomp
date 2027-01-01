// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x088D8B20u, copy_four_fields, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088D8B20_1> source)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088D8B20_1> fields = self + 0x6A4u;
    fields->f0 = source->f0;
    const Ptr<Object_088D8B20_previous> previous = fields->first_previous.previous;
    assign_counted(game, fields + 4u, source->first_previous.previous, previous);
    const Ptr<Object_088D8B20_middle> middle = source->middle;
    const Ptr<Object_088D8B20_previous> previous_last = fields->second_previous.previous;
    fields->middle = middle;
    assign_counted(game, fields + 0xCu, source->second_previous.previous, previous_last);
}

} // namespace gt::game
