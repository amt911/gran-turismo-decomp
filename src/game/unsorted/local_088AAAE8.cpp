// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

inline void assign_counted(Game &game, u32 slot, u32 replacement, u32 previous) {
    if (replacement == previous) return;
    if (replacement != 0u) count_up(game, replacement + 4u);
    const u32 block = word(game, slot);
    if (block != 0u && count_down(game, block + 4u)) {
        (void)call_virtual(game, block, 8u, {block});
        if (count_down(game, block + 8u)) (void)call_virtual(game, block, 0xCu, {block});
    }
    put(game, slot, replacement);
}

} // namespace

// Copies four words from source into the block based at holder[0], assigning two counted pointers at base+0x14 and base+0x1C.
GT_FUNCTION(0x088AAAE8u, assign_values_and_counted_pointers, Void, (Game &game, Ptr<Object_088AA698> holder, Ptr<Object_088A37B0_4> source)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0889C2C0_2> base = holder->owner;
    const u32 previous = base->f14;
    base->f10 = source->f0;
    assign_counted(game, base + 0x14u, source->f4, previous);
    const u32 middle = source->middle;
    const u32 previous_last = base->f1C;
    base->f18 = middle;
    assign_counted(game, base + 0x1Cu, source->fC, previous_last);
}

// Stores value at base+0x48, then copies four words from source into base, assigning counted pointers at base+4 and base+0xC.
GT_FUNCTION(0x088AAC74u, assign_shared_pairs_and_value, Void, (Game &game, Ptr<Object_088AA698> holder, Ptr<Object_088A37B0_2> source, u32 value)) {
    GT_FRAME(0x20u);
    holder->owner->f48 = value;
    const Ptr<Object_0889C2C0_2> base = holder->owner;
    const Ptr<Object_088737EC_result> first = source->f0;
    const Ptr<Object_08873ADC_node> previous = base->first_counted;
    base->f0 = first;
    assign_counted(game, base + 4u, source->f4, previous);
    const u32 middle = source->middle;
    const Ptr<Object_08873ADC_node> previous_last = base->second_counted;
    base->f8 = middle;
    assign_counted(game, base + 0xCu, source->fC, previous_last);
}

} // namespace gt::game
