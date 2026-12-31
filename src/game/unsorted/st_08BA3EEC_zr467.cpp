// Structured rewrites of functions from 08BA3EEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC1.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Allocates 0x1C bytes (0x08AF1060); on success fills them with vtable 0x08CC1710, the pointer at *owner (a0) at
// +4/+8/+0xC, its words +0x40/+0x44 at +0x10/+0x14 and the count 1 at +0x18. Returns the block (or 0).
GT_FUNCTION(0x08BA6614u, create_owner_record, Word, (Game &game, Ptr<Object_08BA6614> owner)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BA61DC> block = func_08AF1060(game, 0x1Cu);
    if (block != 0u) {
        const Ptr<Object_088737EC> source = owner->source;
        block->method_table = methods_08CC1710;
        block->source = source;
        block->slot.matrix = source;
        block->slot.context.held_object = source;
        block->slot.context.f4 = source->container.f8[0u];
        const Ptr<Object_08AF7FF8_1> field_44 = bits(source->container.fC);
        block->slot.context.fC = 1u;
        block->slot.context.f8 = field_44;
    }
    return block;
}

} // namespace gt::game
