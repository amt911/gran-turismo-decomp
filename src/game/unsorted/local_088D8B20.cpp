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
GT_FUNCTION(0x088D8B20u, func_088D8B20, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088D8B20_1> source)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_088D8B20_1> fields = self + 0x6A4u;
    fields->f0 = source->f0;
    const Ptr<Object_088D8B20_previous> previous = fields->f4.f0;
    assign_counted(game, fields + 4u, source->f4.f0, previous);
    const Ptr<Object_088D8B20_middle> middle = source->f8;
    const Ptr<Object_088D8B20_previous> previous_last = fields->fC.f0;
    fields->f8 = middle;
    assign_counted(game, fields + 0xCu, source->fC.f0, previous_last);
}

} // namespace gt::game
