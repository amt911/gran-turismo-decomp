// Structured rewrites of functions from 08B452EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Final insertion sort of the 24-byte elements {word, word, vector of halfwords} in [first, last): insertion sort of up to 16,
// then a linear insert of each later one through a copy on the stack. Leaves the last allocation result in v0.
GT_FUNCTION(0x08B8B33Cu, func_08B8B33C, Void, (Game &game, u32 first, u32 last)) {
    Frame frame(game, 0x50u);
    const u32 count = static_cast<u32>(signed_of(last - first) >> 3) * 0xAAAAAAABu;
    if (signed_of(count) < 17) {
        func_08B8B0BC(game, first, last);
        return;
    }
    const u32 threshold = first + 0x180u;
    func_08B8B0BC(game, first, threshold);
    if (threshold == last) return;

    const u32 copy = frame.at(8u);
    const u32 vector = frame.at(0x10u);
    for (u32 element = threshold; element != last; element += 0x18u) {
        put(game, copy + 4u, word(game, element + 4u));
        const u32 first_word = word(game, element);
        put(game, copy, first_word);
        const u32 source_begin = word(game, element + 8u);
        const u32 bytes = (word(game, element + 0xCu) - source_begin) & ~1u;
        put(game, vector, 0u);
        put(game, vector + 4u, 0u);
        put(game, vector + 8u, 0u);
        const u32 storage = func_08A5BC20(game, bytes, 4u);
        const u32 capacity = storage + bytes;
        put(game, vector, storage);
        put(game, vector + 4u, storage);
        const u32 begin_again = word(game, element + 8u);
        const u32 end_again = word(game, element + 0xCu);
        put(game, vector + 8u, capacity);
        const u32 end = func_08B8A654(game, begin_again, end_again, storage);
        put(game, vector + 4u, end);
        func_08B8AFE8(game, element, copy);
        func_08B8A644(game, word(game, vector), word(game, vector + 4u));

        const u32 copied = word(game, vector);
        if (copied != 0u) func_08A5BC54(game, copied);
    }
}

} // namespace gt::game
