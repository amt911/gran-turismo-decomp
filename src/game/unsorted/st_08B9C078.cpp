// Structured rewrites of functions from 08B9C078 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AF.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns the cached word at self+0x94; when it is zero, tail-calls the virtual method at slot +0x20 of self.
GT_FUNCTION(0x08BA5EECu, Class_08CC17C0_get_cached_or_virtual_value, Word, (Game &game, Ptr<Object_08AF8590> self)) {
    const u32 cached = self->cached_value;
    if (cached != 0u) {
        return cached;
    }
    const Ptr<Object_08BA5EEC_table> table = self->method_table;
    const u32 target = table->target;
    return call_pointer(game, target, {self}).v0;
}

// Erases [a1, a2) from the pair vector a0 (end pointer at +4): assigns the following pairs down, destroys the leftover ones
// with 0x08BA7C74 and moves the end back. Returns a1.
GT_FUNCTION(0x08BA7D2Cu, erase_shared_holder_pair_range, Void, (Game &game, Ptr<Object_08BA7D2C> vector, Ptr<Object_08BA7C74> position, Ptr<Object_08BA7D2C_2> from)) {
    GT_FRAME(0x50u);
    const Saved saved(game.rt, game.ctx, frame, {{30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {17u, 0x24u}, {31u, 0x44u},
                                       {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}});
    Ptr<Object_08BA7C74> destination = position;
    const s32 count = signed_of(vector->end - from) >> 3;
    put(game, frame.at(0x10u), from);
    if (count > 0) {
        Ptr<Object_08BA7D2C_2> source = from;
        for (s32 index = 0; index != count; ++index, ++source, ++destination) {
            destination->f0 = source->f0;
            const u32 previous = destination->previous;
            const u32 block = source->f4;
            if (block == previous) continue;
            retain_block(game, block);
            release_block(game, destination->previous);
            destination->previous = block;
        }
    }
    release_erased_pair_range(game, destination, vector->end, frame.at(0u));
    const u32 removed = (word(game, frame.at(0x10u)) - position) & ~7u;
    vector->end = vector->end - removed;
}

// Tail call to the virtual method at slot 0x80 of the object at *self with argument 1.
GT_FUNCTION(0x08BADF04u, func_08BADF04, Word, (Game &game, Ptr<Object_08BADF04> self)) {
    const Ptr<Object_08BADF04_object> object = self->f0;
    const u32 target = object->target;
    low_word_before(game, object);
    return call_address(game, target, {self, 1u}).v0;
}

} // namespace gt::game
