// Functions that share the helpers of this file.
#include "gt/globals/08C98.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Makes room in the vector at `self` (begin, end, end of storage) for `count` elements of 1 << shift bytes. A count above `maximum`
// raises the length error. A larger block is allocated, the elements are copied to it, the old ones destroyed and the old block freed.
void vector_reserve(Game &game, u32 self, u32 count, u32 maximum, u32 shift, void (*copy)(Game &, u32, u32, u32),
                    void (*destroy)(Game &, u32, u32)) {
    GT_FRAME(0x30u);
    if (maximum < count) {
        throw_length_error(game, text_08C986E4);
        return;
    }
    const u32 begin = word(game, self);
    const u32 capacity = static_cast<u32>(signed_of(word(game, self + 8u) - begin) >> shift);
    if (capacity >= count) return;
    const u32 end = word(game, self + 4u);
    const u32 bytes = count << shift;
    const u32 size = static_cast<u32>(signed_of(end - begin) >> shift);
    const u32 block = allocate_memory(game, bytes, 4u);
    copy(game, begin, end, block);
    const u32 old_begin = word(game, self);
    const u32 old_end = word(game, self + 4u);
    destroy(game, old_begin, old_end);
    const u32 old = word(game, self);
    if (old != 0u) free_memory(game, old);
    put(game, self + 8u, block + bytes);
    put(game, self + 4u, block + (size << shift));
    put(game, self, block);
}

} // namespace

// Reserves room for `count` 32-byte elements in the vector at `self`.
GT_FUNCTION(0x08B893E8u, reserve_elements_3, Void, (Game &game, Ptr<Object_08B893E8> self, u32 count)) {
    vector_reserve(game, self, count, 0x07FFFFFFu, 5u, with_words<copy_vec4_elements_with_word>, func_08B891AC);
}

// Reserves room for `count` 16-byte elements in the vector at `self`.
GT_FUNCTION(0x08B894E4u, reserve_16byte_vector_elements, Void, (Game &game, Ptr<Object_08B89338> self, u32 count)) {
    vector_reserve(game, self, count, 0x0FFFFFFFu, 4u, with_words<copy_sixteen_byte_records>, func_08B891BC);
}

} // namespace gt::game
