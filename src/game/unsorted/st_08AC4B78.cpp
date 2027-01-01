// Structured rewrites of functions from 08AC4B78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AC.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08AF.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls the virtual slot +0x2C of the object with (object, argument, low byte of the flag, 0) and the two floats followed by 0.0.
GT_FUNCTION(0x08AC6C48u, func_08AC6C48, Word, (Game &game, Ptr<Object_08AC6A10> object, u32 argument, u32 flag_argument, float first, float second)) {
    const Ptr<Object_08AC6C48_table> table = object->method_table;
    const u32 target = table->f2C;
    low_word_before(game, table);
    return call_address(game, target, {object, argument, flag_argument & 0xFFu, 0u}, {first, second, 0.0f}).v0;
}

// Walks from the node at self+4 while its +8 word is non-negative, calling 0x08AE6DCC on it; v0 = 1 when the loop ends.
GT_FUNCTION(0x08AE6E4Cu, release_all_fade_nodes, Void, (Game &game, Ptr<Object_08AE6DCC> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    for (;;) {
        const Ptr<Object_08AE6DCC> node = self->next;
        if (static_cast<s32>(node->f8) < 0) break;
        release_fade_node(game, node);
    }
}

// (object): tail-jumps to the virtual method at slot +8 of the object's vtable, with the same argument; v0 keeps the table.
GT_FUNCTION(0x08AF26B0u, func_08AF26B0, Word, (Game &game, Ptr<Object_08AF26B0> object)) {
    const Ptr<Object_08AF26B0_table> table = object->table;
    const u32 target = table->target;
    low_word_before(game, table);
    return call_address(game, target, {object}).v0;
}

} // namespace gt::game
