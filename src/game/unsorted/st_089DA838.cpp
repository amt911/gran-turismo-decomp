// Structured rewrites of functions from 089DA838 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/089D.hpp"
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sum of the three floats at +0xC, +0x10 and +0x14 of the item vtable[0x1D0](self, index); with the byte at self+0x8C
// set the index counts from the end (count is vtable[0x1C8](self)). Returns the sum in f0.
GT_FUNCTION(0x089DA838u, get_part_total_length, Float, (Game &game, Ptr<Object_089DA838> self, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089DA838_table> table = self->method_table;
    const u32 reversed = self->reverse_flag;
    const u32 item_at = table->item_at_method;
    if (reversed != 0u) {
        const u32 count = call_pointer(game, table->count_method, {self}).v0;
        index = count - index - 1u;
    }
    const Ptr<Object_089DA838_item> item = call_pointer(game, item_at, {self, index}).v0;
    const float x = item->x;
    const float y = item->y;
    const float z = item->f14;
    return (x + y) + z;
}

} // namespace gt::game
