// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_words(Runtime &rt, u32 to, u32 from, u32 words) {
    for (u32 index = 0u; index != words; ++index) put(rt, to + 4u * index, word(rt, from + 4u * index));
}

} // namespace

// 0x08BF1298 (a0 = vector, a1 = position, a2 = count, a3 = value): the libstdc++ vector<36-byte element>::_M_fill_insert
// (nothing for count 0). vector is {begin, end, capacity}. With room (spare elements from end to capacity >= count) the
// value is copied to a 36-byte frame temporary (sp + 0xC); when count is below the elements after `position` the last
// `count` elements are constructed past the end (func_08BF0F5C), the middle is copied backwards one element at a time and
// func_08BF0E34 fills the gap; else the surplus copies of the value are constructed at the end (func_08BF0FB4), the tail
// moved there (func_08BF100C) and the old range filled. Full: a block of size + max(size, count) elements
// (func_08A5BC20, the length check func_08B5ADDC(0x08CA43C8) beyond 0x071C71C7) receives the prefix (func_08BF0E8C),
// count copies of the value (func_08BF0EF0) and the tail, the old range is destroyed (func_08BF0F4C) and freed
// (func_08A5BC54) and begin / end / capacity updated. v0 = the last call's answer, or block + bytes on the full path.
GT_FUNCTION(0x08BF1298u, func_08BF1298, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0x70u);
    put(game, frame.at(0x30u), count);
    if (count == 0u) return;
    constexpr u32 kElement = 0x24u;              // 36 bytes
    constexpr u32 kInverseNine = 0x38E38E39u;    // / 9 after an arithmetic >> 2, i.e. / 36 bytes
    const u32 end = word(game, vector + 4u);
    const u32 spare = static_cast<u32>(signed_of(word(game, vector + 8u) - end) >> 2) * kInverseNine;
    if (spare < count) {
        // The full path: a new block of size + max(size, count) elements.
        const u32 begin = word(game, vector);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2) * kInverseNine;
        put(game, frame.at(8u), size);
        if (0x071C71C7u - size < count) func_08B5ADDC(game, 0x08CA43C8u);
        const u32 grow = count < size ? size : count;  // _M_check_len's max(size, count)
        const u32 length = size + grow;
        u32 bytes = 0u;
        u32 block = 0u;
        u32 front = begin;
        if (length < size) {
            bytes = 0xFFFFFFFCu;
            block = func_08A5BC20(game, bytes, 4u);
            front = word(game, vector);
        } else if (length != 0u) {
            bytes = (length << 5) + (length << 2);  // 36 * length
            block = func_08A5BC20(game, bytes, 4u);
            front = word(game, vector);
        }
        const u32 prefix_end = func_08BF0E8C(game, front, position, block);
        func_08BF0EF0(game, prefix_end, count, value);
        const u32 new_end =
            func_08BF0E8C(game, position, word(game, vector + 4u), prefix_end + count * kElement);
        func_08BF0F4C(game, word(game, vector), word(game, vector + 4u));
        const u32 old = word(game, vector);
        if (old != 0u) func_08A5BC54(game, old);
        put(game, vector + 8u, block + bytes);
        put(game, vector + 4u, new_end);
        put(game, vector, block);
        return;
    }
    // Room: the value goes to a frame temporary first.
    const u32 temporary = frame.at(0xCu);
    copy_words(game, temporary, value, 9u);
    const u32 after_units = static_cast<u32>(signed_of(end - position) >> 2);
    const u32 after = after_units * kInverseNine;
    if (count < after) {
        func_08BF0F5C(game, end - count * kElement, end, end);
        const u32 source_end = end - count * kElement;
        const u32 moved = static_cast<u32>(signed_of(source_end - position) >> 2) * kInverseNine;
        put(game, vector + 4u, word(game, vector + 4u) + count * kElement);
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
        func_08BF0E34(game, position, position + count * kElement, temporary);
        return;
    }
    func_08BF0FB4(game, end, count - after, temporary);
    put(game, vector + 4u, word(game, vector + 4u) + (count - after) * kElement);
    const u32 new_end = word(game, vector + 4u);
    func_08BF100C(game, position, end, new_end);
    put(game, vector + 4u, word(game, vector + 4u) + (after_units << 2));
      // 0x08BF147C
    func_08BF0E34(game, position, end, temporary);
}

} // namespace gt::game
