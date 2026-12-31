// Structured rewrites of functions from 08B452EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0882.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Final insertion sort of the 24-byte elements {word, word, vector of halfwords} in [first, last): insertion sort of up to 16,
// then a linear insert of each later one through a copy on the stack. Leaves the last allocation result in v0.
GT_FUNCTION(0x08B8B33Cu, final_insertion_sort_records, Void, (Game &game, Ptr<Object_08B8B0BC> first, Ptr<Object_08B8B33C_1> last)) {
    GT_FRAME(0x50u);
    const u32 count = static_cast<u32>(signed_of(last - first) >> 3) * 0xAAAAAAABu;
    if (signed_of(count) < 17) {
        insertion_sort_by_halfword_vector(game, first, last);
        return;
    }
    const Ptr<Object_08B8AFE8> threshold = address_of(first->threshold_entry);
    insertion_sort_by_halfword_vector(game, first, threshold);
    if (threshold == last) return;

    const u32 copy = frame.at(8u);
    const u32 vector = frame.at(0x10u);
    for (Ptr<Object_08B8AFE8> element = threshold; element != last; ++element) {
        put(game, copy + 4u, element->f4);
        const u32 first_word = element->f0;
        put(game, copy, first_word);
        const u32 source_begin = element->range.begin;
        const u32 bytes = (element->range.end - source_begin) & ~1u;
        put(game, vector, 0u);
        put(game, vector + 4u, 0u);
        put(game, vector + 8u, 0u);
        const u32 storage = allocate_memory(game, bytes, 4u);
        const u32 capacity = storage + bytes;
        put(game, vector, storage);
        put(game, vector + 4u, storage);
        const Ptr<u16> begin_again = pointer_cast<u16>(element->range.begin);
        const u32 end_again = element->range.end;
        put(game, vector + 8u, capacity);
        const u32 end = copy_halfwords(game, begin_again, end_again, storage);
        put(game, vector + 4u, end);
        insert_record_unguarded_2(game, element, copy);
        func_08B8A644(game, word(game, vector), word(game, vector + 4u));

        const u32 copied = word(game, vector);
        if (copied != 0u) free_memory(game, copied);
    }
}

} // namespace gt::game
