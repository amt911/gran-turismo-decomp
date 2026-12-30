// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

// The shared body of get_second_tagged_float / get_first_tagged_float -> a float of a block tagged 'Gcif' (big-endian at +0): -1.0 unless the
// tag matches and index < get_current_entry_first_word(block); otherwise the byte-swapped word at +field of get_table_word_by_index_2(block, index).
float tagged_float(Game &game, u32 block, u32 index, u32 field) {
    constexpr u32 kTag = 0x47636966u;
    if (__builtin_bswap32(word(game, block)) != kTag) {
        return -1.0f;
    }
    GT_FRAME(0x10u);
    const u32 count = get_current_entry_first_word(game, block);
    if (!(signed_of(index) < signed_of(count))) {
        return -1.0f;
    }
    const u32 entry = get_table_word_by_index_2(game, block, index);
    return std::bit_cast<float>(__builtin_bswap32(word(game, entry + field)));
}

} // namespace

// get_second_tagged_float(block, index) -> tagged_float over +4.
GT_FUNCTION(0x088FDB9Cu, get_second_tagged_float, Float, (Game &game, Ptr<Object_088FD9AC> block, u32 index)) {
    return tagged_float(game, block, index, 4u);
}

// get_first_tagged_float(block, index) -> tagged_float over +0.
GT_FUNCTION(0x088FDC78u, get_first_tagged_float, Float, (Game &game, Ptr<Object_088FD9AC> block, u32 index)) {
    return tagged_float(game, block, index, 0u);
}

} // namespace gt::game
