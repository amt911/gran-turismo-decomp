// Functions that share the helpers of this file.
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
GT_FUNCTION(0x088AAAE8u, func_088AAAE8, Void, (Game &game, u32 holder, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 base = word(game, holder);
    const u32 previous = word(game, base + 0x14u);
    put(game, base + 0x10u, word(game, source));
    assign_counted(game, base + 0x14u, word(game, source + 4u), previous);
    const u32 middle = word(game, source + 8u);
    const u32 previous_last = word(game, base + 0x1Cu);
    put(game, base + 0x18u, middle);
    assign_counted(game, base + 0x1Cu, word(game, source + 0xCu), previous_last);
}

// Stores value at base+0x48, then copies four words from source into base, assigning counted pointers at base+4 and base+0xC.
GT_FUNCTION(0x088AAC74u, func_088AAC74, Void, (Game &game, u32 holder, u32 source, u32 value)) {
    Frame frame(game, 0x20u);
    put(game, word(game, holder) + 0x48u, value);
    const u32 base = word(game, holder);
    const u32 first = word(game, source);
    const u32 previous = word(game, base + 4u);
    put(game, base, first);
    assign_counted(game, base + 4u, word(game, source + 4u), previous);
    const u32 middle = word(game, source + 8u);
    const u32 previous_last = word(game, base + 0xCu);
    put(game, base + 8u, middle);
    assign_counted(game, base + 0xCu, word(game, source + 0xCu), previous_last);
}

} // namespace gt::game
