// Structured rewrites of functions from 08C49524 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C4.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C49524_r554 {

using namespace gt::game::structured;

} // namespace st_08C49524_r554
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C49524_r554;

// Partial sort of halfword indices, smallest key first: makes a heap of [first, middle), lets each smaller element of [middle, last)
// replace its top, then sorts it with 0x08C49480. The fourth argument is the comparer {column, table}.
GT_FUNCTION(0x08C49524u, partial_sort_indices_by_column, Void, (Game &game, Ptr<u16> first, Ptr<s16> middle, Ptr<u16> last, Ptr<Object_08C49524_3> comparer)) {
    GT_FRAME(0x60u);
    const s32 count = signed_of(middle - first) >> 1;
    const u32 column = comparer->column;
    const Ptr<Object_08C49524_table> table = comparer->table;
    put(game, frame.at(0x20u), last);
    put(game, frame.at(0xCu), table);
    put(game, frame.at(0x8u), column);
    if (count >= 2) {
        const s32 parent = (count - 2) / 2;
        Ptr<u16> cursor = address_of(first[parent]);
        for (s32 hole = parent; hole >= 0; --hole, --cursor) {
            const u32 value = static_cast<u32>(s16(*cursor));
            adjust_index_heap(game, first, static_cast<u32>(hole), static_cast<u32>(count), value, frame.at(0x8u));
        }
    }
    // The end of the range lives in the frame and is read again on every step.
    for (Ptr<s16> cursor = middle; cursor < word(game, frame.at(0x20u)); ++cursor) {
        const s32 index = *cursor;
        const s32 head = s16(*first);
        const u32 rows = table->rows;
        const float key = float_at(game, rows + static_cast<u32>(index) * 240u + column * 4u + 0x98u);
        const float head_key = float_at(game, rows + static_cast<u32>(head) * 240u + column * 4u + 0x98u);
        if (key < head_key) {
            const u32 value = static_cast<u32>(*cursor);
            put(game, frame.at(4u), table);
            put(game, frame.at(0u), column);
            *cursor = static_cast<u32>(head);
            adjust_index_heap(game, first, 0u, static_cast<u32>(count), value, frame.at(0u));
        }
    }
    put(game, frame.at(0x10u), column);
    put(game, frame.at(0x14u), table);
    sort_index_heap(game, first, middle, frame.at(0x10u));
}

} // namespace gt::game

