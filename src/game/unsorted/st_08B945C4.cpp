// Structured rewrites of functions from 08B945C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/types/08B9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B945C4 {

using namespace gt::game::structured;

} // namespace st_08B945C4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B945C4;

// Allocates a 0x400-byte object (0x08B62344) with vtable 0x08CBFF58 and copies the 0x3FC bytes at `source` (a2) to
// its +4; stores it at *slot (a1) and, when an old object was there, tail-calls its vtable +4 with it.
GT_FUNCTION(0x08B9C078u, Class_08CBFF28_replace_with_block_copy, Word, (Game &game, u32, Ptr<Object_08B9C078_1> slot, Ptr<Object_08B9C078_2> source)) {
    Ptr<Object_08B9C770> old = 0u;
    u32 method = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B9C770> block = static_cast<u32>(operator_new(game, 0x400u));
        block->method_table = pointer_cast<Object_08B9C078_table>(methods_08CBFF58);
        const Ptr<Object_08B9C078_copy> copy = address_of(block->block_copy);
        for (u32 offset = 0u; offset < 0x3F0u; offset += 16u) {
            // Four words are read before any is written: the two ranges may overlap.
            const u32 first = word(game, source + offset);
            const u32 second = word(game, source + offset + 4u);
            const u32 third = word(game, source + offset + 8u);
            const u32 fourth = word(game, source + offset + 0xCu);
            put(game, copy + offset, first);
            put(game, copy + offset + 4u, second);
            put(game, copy + offset + 8u, third);
            put(game, copy + offset + 0xCu, fourth);
        }
        const u32 middle = source->f3F4;
        const u32 last = source->f3F8;
        const u32 head = source->f3F0;
        copy->f3F4 = middle;
        copy->f3F8 = last;
        copy->f3F0 = head;
        old = slot->f0;
        slot->f0 = block;
        if (old == 0u) {
            return last;
        }
        const Ptr<Object_08B9C078_table> table = old->method_table;
        low_word_before(game, table);
        method = table->f4;
    }
    return call_address(game, method, {old}).v0;
}

} // namespace gt::game

