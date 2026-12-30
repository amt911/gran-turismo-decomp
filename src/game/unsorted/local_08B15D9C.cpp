// Functions that share the helpers of this file.
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls fetch_record_for_source to fill a 0x60-byte stack block, copies its result to `out`, and returns `out`.
u32 fill_and_copy(Game &game, u32 out, u32 source, u32 first_word, u32 second_word) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08B15CB8_2, local_0, 0u);
    local_0.f0 = first_word;
    local_0.f4 = second_word;
    fetch_record_for_source(game, frame.at(0x10u), source, &local_0);
    for (u32 block = 0; block < 0x30u; block += 0x10u) {
        for (u32 w = 0; w < 0x10u; w += 4u) {
            put(game, out + block + w, word(game, frame.at(0x10u + block + w)));
        }
    }
    put(game, out + 0x30u, word(game, frame.at(0x40u)));
    put(game, out + 0x34u, word(game, frame.at(0x44u)));
    put(game, out + 0x38u, word(game, frame.at(0x48u)));
    return out;
}

} // namespace

// Copies the block produced by fetch_record_for_source into `out` using `source` and the two words `first_word`/`second_word`.
GT_FUNCTION(0x08B15D9Cu, build_and_copy_block, Word, (Game &game, Ptr<Object_08B15D9C> out, u32 source, u32 first_word, u32 second_word)) {
    return fill_and_copy(game, out, source, first_word, second_word);
}

// Copies the block produced by fetch_record_for_source into `out` using `source` and two zero words.
GT_FUNCTION(0x08B15E2Cu, build_and_copy_block_zeroed, Word, (Game &game, Ptr<Object_08B15D9C> out, u32 source)) {
    return fill_and_copy(game, out, source, 0u, 0u);
}

} // namespace gt::game
