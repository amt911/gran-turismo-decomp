// Functions that share the helpers of this file.
#include "gt/types/0887.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// 0x0887D5F4 (a0 = this): 0x0887D3BC(this) runs, the holder at +0x5C is released (ll/sc count at +4, virtual +8, weak
// count at +8, virtual +0xC) and the holder at +0x54 is released the same way, its last virtual left as the tail call
// (`jr $t9`). Returns the last value left in v0.
GT_FUNCTION(0x0887D5F4u, func_0887D5F4, Word, (Game &game, Ptr<Object_0887D38C> self)) {
    GT_FRAME(0x10u);
    u32 result = release_shared_blocks(game, self);
    const Ptr<Object_08BA3C2C> first = pointer_cast<Object_08BA3C2C>(self->slot.control);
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
    const Ptr<Object_0887D3BC_block> second = self->block;
    if (second == 0u) return result;
    if (!count_down(game, second + 4u)) return 1u;
    call_virtual(game, second, 8u, {second});
    if (!count_down(game, second + 8u)) return 1u;
    const Ptr<Object_0887D5F4_table> table = second->table;
    const u32 destroy = table->destroy;
    low_word_before(game, table);
    frame.close();
    low_word_before(game, table);
    return call_address(game, destroy, {second}).v0;
}

// 0x08909EB0 (a0 = this): the object at +8 is passed to 0x08AF8AB0(object, 0) when nonzero, the holder at +0xC is
// released and the holder at +4 released with its last virtual left as the tail call.
GT_FUNCTION(0x08909EB0u, release_resources_3, Void, (Game &game, Ptr<Object_08909EB0> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088853F0_1> extra = self->extra;
    if (extra != 0u) release_loaded_resources(game, extra);
    const u32 first = self->fC;
    if (first != 0u) release_block(game, first);
    const Ptr<Object_08909EB0_second> second = self->f4;
    if (second == 0u) return;
    if (!count_down(game, second + 4u)) return;
    call_virtual(game, second, 8u, {second});
    if (!count_down(game, second + 8u)) return;
    const Ptr<Object_08909EB0_table> table = second->f0;
    const u32 destroy = table->destroy;
    low_word_before(game, table);
    frame.close();
    call_address(game, destroy, {second});
}

} // namespace gt::game
