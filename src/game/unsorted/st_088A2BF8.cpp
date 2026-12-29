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
GT_FUNCTION(0x088A2BF8u, func_088A2BF8, Void, (Game &game, Ptr<Object_088A11F8> object, u32 count)) {
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x14u}, {17u, 0x4u}, {16u, 0x0u}});
    object->f0 = pointer_cast<Object_089590A4_table>(methods_08CC27E8);
    const Ptr<Object_088A2BF8_block> block = static_cast<u32>(func_08B6461C(game, count * 0x7Cu + 4u));
    block->f0 = count;
    const Ptr<Object_088A0EB4> items = address_of(block->f4);
    for (u32 i = 0u; i != count; ++i) func_088A0F44(game, items + i * 0x7Cu);
    object->f4 = items;
    const Ptr<Object_088A10B4> table = static_cast<u32>(func_08B62344(game, 0x40u));
    func_088A10B4(game, table, count, object->f4);
    object->f8 = table;
    const Ptr<s8> bytes = static_cast<u32>(func_08B6461C(game, count));
    object->fC = bytes;
    if (signed_of(count) <= 0) return;
    Ptr<u8> last = 0u;
    for (u32 i = 0u; i != count; ++i) {
        last = object->fC + i;
        *last = 0xFFu;
    }
}

} // namespace gt::game
