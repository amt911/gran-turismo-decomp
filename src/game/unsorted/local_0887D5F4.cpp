// Functions that share the helpers of this file.
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// 0x0887D5F4 (a0 = this): 0x0887D3BC(this) runs, the holder at +0x5C is released (ll/sc count at +4, virtual +8, weak
// count at +8, virtual +0xC) and the holder at +0x54 is released the same way, its last virtual left as the tail call
// (`jr $t9`). Returns the last value left in v0.
GT_FUNCTION(0x0887D5F4u, func_0887D5F4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = func_0887D3BC(game, self);
    const u32 first = word(game, self + 0x5Cu);
    if (first != 0u) {
        if (count_down(game, first + 4u)) {
            call_virtual(game, first, 8u, {first});
            if (count_down(game, first + 8u))
                result = call_virtual(game, first, 0xCu, {first}).v0;
            else
                result = 1u;
        } else {
            result = 1u;
        }
    }
    const u32 second = word(game, self + 0x54u);
    if (second == 0u) return result;
    if (!count_down(game, second + 4u)) return 1u;
    call_virtual(game, second, 8u, {second});
    if (!count_down(game, second + 8u)) return 1u;
    const u32 table = word(game, second);
    const u32 destroy = word(game, table + 0xCu);
    low_word_before(game, table);
    frame.close();
    low_word_before(game, table);
    return call_address(game, destroy, {second}).v0;
}

// 0x08909EB0 (a0 = this): the object at +8 is passed to 0x08AF8AB0(object, 0) when nonzero, the holder at +0xC is
// released and the holder at +4 released with its last virtual left as the tail call.
GT_FUNCTION(0x08909EB0u, func_08909EB0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 extra = word(game, self + 8u);
    if (extra != 0u) func_08AF8AB0(game, extra);
    const u32 first = word(game, self + 0xCu);
    if (first != 0u) release_block(game, first);
    const u32 second = word(game, self + 4u);
    if (second == 0u) return;
    if (!count_down(game, second + 4u)) return;
    call_virtual(game, second, 8u, {second});
    if (!count_down(game, second + 8u)) return;
    const u32 table = word(game, second);
    const u32 destroy = word(game, table + 0xCu);
    low_word_before(game, table);
    frame.close();
    call_address(game, destroy, {second});
}

} // namespace gt::game
