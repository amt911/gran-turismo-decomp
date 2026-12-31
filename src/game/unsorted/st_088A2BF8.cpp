// Structured rewrites of functions from 088A2BF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds the object (vtable 0x08CC27E8) for `count` items: counted 0x7C-byte items at +4, a table from 0x08B62344 filled by
// 0x088A10B4 at +8 and a `count`-byte array set to 0xFF at +0xC. Arguments: object, count.
GT_FUNCTION(0x088A2BF8u, Class_08CC27E8_construct_2, Void, (Game &game, Ptr<Object_088A11F8> object, u32 count)) {
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x14u}, {17u, 0x4u}, {16u, 0x0u}});
    object->method_table = pointer_cast<Object_089590A4_table>(methods_08CC27E8);
    const Ptr<Object_088A2BF8_block> block = static_cast<u32>(operator_new_array(game, count * 0x7Cu + 4u));
    block->count = count;
    const Ptr<Object_088A0EB4> items = address_of(block->items);
    for (u32 i = 0u; i != count; ++i) construct_without_result(game, items + i * 0x7Cu);
    object->records = items;
    const Ptr<Object_088A10B4> table = static_cast<u32>(operator_new(game, 0x40u));
    Class_08CC27D0_construct(game, table, count, object->records);
    object->table = table;
    const Ptr<s8> bytes = static_cast<u32>(operator_new_array(game, count));
    object->links = bytes;
    if (signed_of(count) <= 0) return;
    for (u32 i = 0u; i != count; ++i) {
        Ptr<u8> last = object->links + i;
        *last = 0xFFu;
    }
}

} // namespace gt::game
