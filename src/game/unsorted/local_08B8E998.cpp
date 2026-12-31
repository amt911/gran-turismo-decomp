// Functions that share the helpers of this file.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// reserve(count) for a vector of 8-byte elements {begin, end, capacity end}. Returns the new end, or 0 when nothing changed.
// The stack bytes at +0 and +1 are empty tag objects handed to the element helpers.
template <typename Move, typename Destroy>
u32 vector_reserve(Game &game, u32 self, u32 count, u32 length_message, Move move_elements, Destroy destroy_elements) {
    GT_FRAME(0x30u);
    u32 vector = self;
    if (0x1FFFFFFFu < count) {
        throw_length_error(game, length_message);
        vector = length_message; // the original goes on with a0 as the call left it
    }
    const u32 begin = word(game, vector);
    const u32 capacity = static_cast<u32>(static_cast<s32>(word(game, vector + 8u) - begin) >> 3);
    if (!(capacity < count)) return 0u;
    const u32 end = word(game, vector + 4u);
    const u32 old_count = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    u32 bytes = 0u;
    u32 block = 0u;
    if (count != 0u) {
        bytes = count << 3;
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    move_elements(game, begin, end, block, frame.at(0u));
    destroy_elements(game, word(game, self), word(game, self + 4u), frame.at(1u));
    const u32 old_begin = word(game, self);
    if (old_begin != 0u) gt_libc_free(game, old_begin);
    put(game, self + 8u, block + bytes);
    put(game, self + 4u, block + (old_count << 3));
    put(game, self, block);
    return block + (old_count << 3);
}

} // namespace

// Reserves room for `count` 8-byte elements in the vector.
GT_FUNCTION(0x08B8E998u, reserve_eight_byte_elements, Void, (Game &game, u32 vector, u32 count)) {
    vector_reserve(
        game, vector, count, text_08C9F59C,
        [](Game &g, u32 first, u32 last, u32 out, u32) { copy_eight_byte_records(g, first, last, out); },
        [](Game &g, u32 first, u32 last, u32) { func_08B8E584(g, first, last); });
}

// Reserves room for `count` 8-byte elements in the vector.
GT_FUNCTION(0x08BA8600u, reserve_elements, Word, (Game &game, Ptr<Object_08BA7D2C> vector, u32 count)) {
    return vector_reserve(
        game, vector, count, text_08CA0708,
        [](Game &g, u32 first, u32 last, u32 out, u32) { copy_shared_pointers_for_reserve(g, first, last, out); },
        [](Game &g, u32 first, u32 last, u32 tag) { release_shared_handle_range(g, first, last, tag); });
}

// Reserves room for `count` 8-byte elements in the vector.
GT_FUNCTION(0x08BA9CC4u, reserve_elements_2, Word, (Game &game, u32 vector, u32 count)) {
    return vector_reserve(
        game, vector, count, text_08CA0730,
        [](Game &g, u32 first, u32 last, u32 out, u32) { copy_shared_pairs_for_vector(g, first, last, out); },
        [](Game &g, u32 first, u32 last, u32 tag) { release_shared_handle_range_2(g, first, last, tag); });
}

} // namespace gt::game
