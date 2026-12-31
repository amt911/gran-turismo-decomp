// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The forward element copies at 0x08C3EB40 / 0x08C4B040 and their twins: 8-byte elements (copied as two words, the
// second first) or 4-byte ones (two halves) from a0 while a0 != a1, into a2 unless it is null. Both leave the registers
// where the loop's blocks do: a0 and the cursor a2 end at a1, a3 and v0 at the destination's end; with nothing to copy
// a0 stays a1, a2 and a3 keep the destination and v0 is that destination.
u32 copy_word_elements(Game &game, u32 source, u32 end, u32 dest) {
    u32 cursor = dest;
    if (source != end) {
        do {
            cursor = source + 8u;
            if (dest != 0u) {
                const u32 high = word(game, source + 4u);
                const u32 low = word(game, source);
                put(game, dest + 4u, high);
                put(game, dest, low);
            }
            source = cursor;
            dest += 8u;
        } while (cursor != end);
    }
    return dest;
}

// The forward element copies at 0x08C3EB40 / 0x08C4B040 and their twins: 8-byte elements (copied as two words, the
// second first) or 4-byte ones (two halves) from a0 while a0 != a1, into a2 unless it is null. Both leave the registers
// where the loop's blocks do: a0 and the cursor a2 end at a1, a3 and v0 at the destination's end; with nothing to copy
// a0 stays a1, a2 and a3 keep the destination and v0 is that destination.
void copy_word_elements_void(Game &game, u32 source, u32 end, u32 dest) {
    u32 cursor = dest;
    if (source != end) {
        do {
            cursor = source + 8u;
            if (dest != 0u) {
                const u32 high = word(game, source + 4u);
                const u32 low = word(game, source);
                put(game, dest + 4u, high);
                put(game, dest, low);
            }
            source = cursor;
            dest += 8u;
        } while (cursor != end);
    }
}

u32 copy_half_elements(Game &game, u32 source, u32 end, u32 dest) {
    u32 cursor = dest;
    if (source != end) {
        do {
            cursor = source + 4u;
            if (dest != 0u) {
                const u32 high = u16_at(game, source + 2u);
                const u32 low = u16_at(game, source);
                put16(game, dest + 2u, high);
                put16(game, dest, low);
            }
            source = cursor;
            dest += 4u;
        } while (cursor != end);
    }
    return dest;
}

void copy_half_elements_void(Game &game, u32 source, u32 end, u32 dest) {
    u32 cursor = dest;
    if (source != end) {
        do {
            cursor = source + 4u;
            if (dest != 0u) {
                const u32 high = u16_at(game, source + 2u);
                const u32 low = u16_at(game, source);
                put16(game, dest + 2u, high);
                put16(game, dest, low);
            }
            source = cursor;
            dest += 4u;
        } while (cursor != end);
    }
}

} // namespace

// 0x08C3EB40: copies the 8-byte elements of [a0, a1) to a2 (null skips the stores); answers the destination's end.
GT_FUNCTION(0x08C3EB40u, copy_eight_byte_elements, Word, (Game &game, Ptr<Object_08BD319C> source, Ptr<Object_08C3EB40_1> end, Ptr<Object_08BD319C> dest)) {
    return copy_word_elements(game, source, end, dest);
}

// 0x08C4B040: copies the 4-byte elements of [a0, a1) to a2, each as its two halves (second first); null skips the
// stores, and the answer is the destination's end.
GT_FUNCTION(0x08C4B040u, copy_tail_four_byte_elements, Void, (Game &game, Ptr<Object_08C4B040> source, Ptr<Object_08BF0C9C_1> end, Ptr<Object_08C4B040> dest)) {
    copy_half_elements_void(game, source, end, dest);
}

// 0x08C4B23C: the same 4-byte copy as 0x08C4B040 (only the loop's equality test is spelled the other way round).
GT_FUNCTION(0x08C4B23Cu, copy_halfword_pairs, Word, (Game &game, Ptr<Object_08C4B23C> source, u32 end, Ptr<Object_08C4B23C> dest)) {
    return copy_half_elements(game, source, end, dest);
}

// 0x08C4F134: copies the 8-byte elements of [a0, a1) to a2; answers the destination's end.
GT_FUNCTION(0x08C4F134u, copy_word_pairs, Void, (Game &game, Ptr<Object_08C4F134> source, u32 end, Ptr<Object_08C4F134> dest)) {
    copy_word_elements_void(game, source, end, dest);
}

// 0x08C4F17C: the same 8-byte copy as 0x08C4F134.
GT_FUNCTION(0x08C4F17Cu, copy_word_pairs_2, Word, (Game &game, Ptr<Object_08BD319C> source, u32 end, Ptr<Object_08BD319C> dest)) {
    return copy_word_elements(game, source, end, dest);
}

} // namespace gt::game
