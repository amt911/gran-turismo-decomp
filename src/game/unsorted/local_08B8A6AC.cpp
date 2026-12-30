// Functions that share the helpers of this file.
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Copy-construct `[first, last)` into `dest` (null destination slots are skipped, not written) with `unit` bytes per element;
// returns the end of the destination.
void uninitialized_copy(Game &game, u32 first, u32 last, u32 dest, u32 unit) {
    u32 answer = 0u;
    if (first != last) {
        do {
            if (dest != 0u) {
                if (unit == 4u) { answer = word(game, first);  }
                else { answer = u16_at(game, first);  }
                if (unit == 4u) put(game, dest, answer);
                else put16(game, dest, answer);
            }
            first += unit;
            dest += unit;
        } while (last != first);
    }
}

} // namespace

GT_FUNCTION(0x08B8A6ACu, uninitialized_copy_halfwords, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    uninitialized_copy(game, first, last, dest, 2u);
}

GT_FUNCTION(0x08B8E87Cu, uninitialized_copy_four_byte_elements, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    uninitialized_copy(game, first, last, dest, 4u);
}

GT_FUNCTION(0x08BF8DBCu, uninitialized_copy_word_elements, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    uninitialized_copy(game, first, last, dest, 4u);
}

GT_FUNCTION(0x08BF91ACu, uninitialized_copy_words, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    uninitialized_copy(game, first, last, dest, 4u);
}

GT_FUNCTION(0x08C1FBD4u, uninitialized_copy_words_2, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    uninitialized_copy(game, first, last, dest, 4u);
}

GT_FUNCTION(0x08C49904u, uninitialized_copy_words_3, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    uninitialized_copy(game, first, last, dest, 4u);
}

GT_FUNCTION(0x08C499C0u, uninitialized_copy_halfwords_2, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    uninitialized_copy(game, first, last, dest, 2u);
}

GT_FUNCTION(0x08C499FCu, uninitialized_copy_word_range, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    uninitialized_copy(game, first, last, dest, 4u);
}

} // namespace gt::game
