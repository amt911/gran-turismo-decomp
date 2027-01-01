// Functions that share the helpers of this file.
#include "gt/globals/08CA4.hpp"
#include "gt/types/08BF.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_words(Game &game, u32 to, u32 from, u32 words) {
    for (u32 index = 0u; index != words; ++index) put(game, to + 4u * index, word(game, from + 4u * index));
}

} // namespace

// 0x08BF1298 (a0 = vector, a1 = position, a2 = count, a3 = value): the libstdc++ vector<36-byte element>::_M_fill_insert
// (nothing for count 0). vector is {begin, end, capacity}. With room (spare elements from end to capacity >= count) the
// value is copied to a 36-byte frame temporary (sp + 0xC); when count is below the elements after `position` the last
// `count` elements are constructed past the end (copy_elements_2), the middle is copied backwards one element at a time and
// fill_elements fills the gap; else the surplus copies of the value are constructed at the end (fill_surplus_records_at_end), the tail
// moved there (move_record_tail_to_new_block) and the old range filled. Full: a block of size + max(size, count) elements
// (allocate_memory, the length check throw_length_error(0x08CA43C8) beyond 0x071C71C7) receives the prefix (copy_record_prefix_for_fill_insert),
// count copies of the value (fill_new_block_records) and the tail, the old range is destroyed (func_08BF0F4C) and freed
// (free_memory) and begin / end / capacity updated. v0 = the last call's answer, or block + bytes on the full path.
GT_FUNCTION(0x08BF1298u, fill_insert_records_2, Void, (Game &game, Ptr<Object_08BF0CD0> vector, u32 position, u32 count, Ptr<u32> value)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_8, 8u);
    put(game, frame.at(0x30u), count);
    if (count == 0u) return;
    constexpr u32 kElement = 0x24u;              // 36 bytes
    constexpr u32 kInverseNine = 0x38E38E39u;    // / 9 after an arithmetic >> 2, i.e. / 36 bytes
    const u32 end = vector->end;
    const u32 spare = static_cast<u32>(signed_of(vector->spare - end) >> 2) * kInverseNine;
    if (spare < count) {
        // The full path: a new block of size + max(size, count) elements.
        const Ptr<Object_08BF0E8C> begin = vector->begin;
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2) * kInverseNine;
        local_8 = size;
        if (0x071C71C7u - size < count) throw_length_error(game, text_08CA43C8);
        const u32 grow = count < size ? size : count;  // _M_check_len's max(size, count)
        const u32 length = size + grow;
        u32 bytes = 0u;
        Ptr<Object_08BF0E8C> block = 0u;
        Ptr<Object_08BF0E8C> front = begin;
        if (length < size) {
            bytes = 0xFFFFFFFCu;
            block = allocate_memory(game, bytes, 4u);
            front = vector->begin;
        } else if (length != 0u) {
            bytes = (length << 5) + (length << 2);  // 36 * length
            block = allocate_memory(game, bytes, 4u);
            front = vector->begin;
        }
        const Ptr<Object_08BF0E8C> prefix_end = copy_record_prefix_for_fill_insert(game, front, position, block);
        fill_new_block_records(game, address_of(prefix_end->f0), count, value);
        const u32 new_end =
            copy_record_prefix_for_fill_insert(game, position, vector->end, prefix_end + count * kElement);
        func_08BF0F4C(game, vector->begin, vector->end);
        const Ptr<Object_08BF0E8C> old = vector->begin;
        if (old != 0u) free_memory(game, old);
        vector->spare = block + bytes;
        vector->end = new_end;
        vector->begin = block;
        return;
    }
    // Room: the value goes to a frame temporary first.
    const u32 temporary = frame.at(0xCu);
    copy_words(game, temporary, value, 9u);
    const u32 after_units = static_cast<u32>(signed_of(end - position) >> 2);
    const u32 after = after_units * kInverseNine;
    if (count < after) {
        copy_elements_2(game, end - count * kElement, end, end);
        const u32 source_end = end - count * kElement;
        const u32 moved = static_cast<u32>(signed_of(source_end - position) >> 2) * kInverseNine;
        vector->end += count * kElement;
        if (signed_of(moved) > 0) {
            u32 from = source_end;
            u32 to = end;
            for (u32 index = 0u; index != moved; ++index) {
                from -= kElement;
                to -= kElement;
                copy_words(game, to, from, 9u);
            }
        }
          // 0x08BF1410
        fill_elements(game, position, position + count * kElement, temporary);
        return;
    }
    fill_surplus_records_at_end(game, end, count - after, temporary);
    vector->end += (count - after) * kElement;
    const u32 new_end = vector->end;
    move_record_tail_to_new_block(game, position, end, new_end);
    vector->end += (after_units << 2);
      // 0x08BF147C
    fill_elements(game, position, end, temporary);
}

} // namespace gt::game
