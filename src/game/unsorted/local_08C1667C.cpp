// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_record_2C(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x2Cu; offset += 4u) put(game, to + offset, word(game, from + offset));
}

} // namespace

// 0x08C1667C (a0 = first record, a1 = end, a2 = reference, a3 = key): a partition of 0x2C-byte records. left (s1) advances while
// 0x08A15D54(key, left, reference) is non-zero; right (s0) steps back once and then while 0x08A15D54(key, reference, right) is
// non-zero; while left < right the two records swap (through the stack record at sp) and left moves on. v0 = left.
GT_FUNCTION(0x08C1667Cu, partition_entries, Word, (Game &game, Ptr<Object_08A15800_1> left, u32 right, Ptr<Object_08A15800_1> reference, Ptr<Object_08A15534> key)) {
    GT_FRAME(0x50u);
    for (;;) {
        while (compare_entries_by_mode(game, key, left, reference) != 0u) ++left;
        do {
            right -= 0x2Cu;
        } while (compare_entries_by_mode(game, key, reference, right) != 0u);
        if (!(left < right)) break;
        copy_record_2C(game, frame.at(0u), left);
        copy_record_2C(game, left, right);
        copy_record_2C(game, right, frame.at(0u));
        ++left;
    }
    return left;
}

} // namespace gt::game
