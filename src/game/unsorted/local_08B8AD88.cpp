// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copy-assigns the vector `other` to `self` (begin, end, end of storage; elements of 1 << shift bytes). `copy` builds elements
// into raw storage, `destroy` ends a range of them and `drop_tail` ends those left over after a shorter assignment.
template <typename Copy, typename Destroy, typename DropTail>
void vector_assign(Game &game, u32 self, u32 other, u32 shift, Copy copy, Destroy destroy, DropTail drop_tail) {
    GT_FRAME(0x40u);
    if (other == self) return;
    const u32 begin = word(game, self);
    const u32 capacity_end = word(game, self + 8u);
    const u32 other_begin = word(game, other);
    const u32 other_end = word(game, other + 4u);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> shift);
    const u32 bytes = other_end - other_begin;
    const u32 count = static_cast<u32>(signed_of(bytes) >> shift);
    const u32 count_bytes = count << shift;
    if (capacity < count) {
        const u32 block = allocate_memory(game, count_bytes, 4u);
        copy(game, other_begin, other_end, block);
        destroy(game, word(game, self), word(game, self + 4u));
        const u32 old_begin = word(game, self);
        if (old_begin != 0u) free_memory(game, old_begin);
        put(game, self + 8u, block + count_bytes);
        put(game, self, block);
    } else {
        const u32 size = static_cast<u32>(signed_of(word(game, self + 4u) - begin) >> shift);
        if (size >= count) {
            gt_libc_memmove(game, begin, other_begin, bytes);
            drop_tail(game, begin + bytes, word(game, self + 4u));
        } else {
            gt_libc_memmove(game, begin, other_begin, size << shift);
            const u32 this_end = word(game, self + 4u);
            const u32 this_begin = word(game, self);
            const u32 head = word(game, other);
            const u32 other_stop = word(game, other + 4u);
            const u32 done = (this_end - this_begin) & ~((1u << shift) - 1u);
            copy(game, head + done, other_stop, this_end);
        }
    }
    put(game, self + 4u, count_bytes + word(game, self));
}

} // namespace

// Copy assignment of a vector of 2-byte elements: `self` takes the contents of `other`.
GT_FUNCTION(0x08B8AD88u, assign_halfword_vector, Void, (Game &game, Ptr<Object_088219F8> self, Ptr<Object_088219F8> other)) {
    vector_assign(game, self, other, 1u, with_words<copy_halfwords>, func_08B8A644, func_08B8A7C0);
}

// Copy assignment of a vector of 4-byte elements: `self` takes the contents of `other`.
GT_FUNCTION(0x08BFBB38u, assign_word_vector, Void, (Game &game, Ptr<Object_088219F8> self, Ptr<Object_089AFA10_2> other)) {
    vector_assign(game, self, other, 2u, with_words<copy_word_range_for_assignment>, func_08BF8B48, func_08BF91D8);
}

} // namespace gt::game
