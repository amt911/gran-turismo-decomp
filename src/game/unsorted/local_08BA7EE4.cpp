// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The word-pair copy of 0x08BA7EE4 / 0x08BA8114 / 0x08BA8164 / 0x08BC099C (a0 = first pair, a1 = one past the last,
// a2 = the target pair): each 8-byte pair is copied and the word at +4 of the source pair, when not null, has its
// count at +4 raised by one (`ll`/`sc`, single-threaded here). A null target advances without writing, and the null
// test is made again for every pair. v0 = the target after the last pair.
u32 copy_counted_pairs(Game &game, u32 source, u32 last, u32 target) {
    while (source != last) {
        if (target != 0u) {
            put(game, target, word(game, source));
            const u32 counted = word(game, source + 4u);
            put(game, target + 4u, counted);
            if (counted != 0u) put(game, counted + 4u, word(game, counted + 4u) + 1u);
        }
        source += 8u;
        target += 8u;
    }
    return target;
}

// The word-pair copy of 0x08BA7EE4 / 0x08BA8114 / 0x08BA8164 / 0x08BC099C (a0 = first pair, a1 = one past the last,
// a2 = the target pair): each 8-byte pair is copied and the word at +4 of the source pair, when not null, has its
// count at +4 raised by one (`ll`/`sc`, single-threaded here). A null target advances without writing, and the null
// test is made again for every pair. v0 = the target after the last pair.
void copy_counted_pairs_void(Game &game, u32 source, u32 last, u32 target) {
    while (source != last) {
        if (target != 0u) {
            put(game, target, word(game, source));
            const u32 counted = word(game, source + 4u);
            put(game, target + 4u, counted);
            if (counted != 0u) put(game, counted + 4u, word(game, counted + 4u) + 1u);
        }
        source += 8u;
        target += 8u;
    }
}

} // namespace

GT_FUNCTION(0x08BA7EE4u, copy_shared_pairs, Void, (Game &game, Ptr<Object_08BA76B8_1> source, Ptr<Object_08BA76B8_1> last, Ptr<Object_08BA7EE4_2> target)) {
    copy_counted_pairs_void(game, source, last, target);
}

GT_FUNCTION(0x08BC099Cu, copy_counted_pairs_2, Word, (Game &game, Ptr<Object_08BC099C> source, Ptr<Object_08BC08E4_1> last, Ptr<Object_08BC08E4> target)) {
    return copy_counted_pairs(game, source, last, target);
}

} // namespace gt::game
