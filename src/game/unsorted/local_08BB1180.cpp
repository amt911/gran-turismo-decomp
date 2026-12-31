// Functions that share the helpers of this file.
#include "gt/types/08C3.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Linear search of [first, last) in steps of 1 << shift bytes, unrolled by four: the first element that matches, else last.
template <class Match>
u32 search_unrolled(u32 first, u32 last, u32 shift, Match matches) {
    const s32 blocks = static_cast<s32>(last - first) >> (shift + 2u);
    u32 cursor = first;
    for (s32 block = 0; block < blocks; ++block) {
        for (u32 lane = 0u; lane < 4u; ++lane) {
            if (matches(cursor)) return cursor;
            cursor += 1u << shift;
        }
    }
    const s32 remaining = static_cast<s32>(last - cursor) >> shift;
    for (s32 index = 0; index < remaining && index < 3; ++index) {
        if (matches(cursor)) return cursor;
        cursor += 1u << shift;
    }
    return last;
}

} // namespace

// The first word in [first, last) equal to the word at value_address, else last.
GT_FUNCTION(0x08BB1180u, find_word, Word, (Game &game, u32 first, u32 last, Ptr<u32> value_address)) {
    return search_unrolled(first, last, 2u, [&](u32 element) { return word(game, element) == u32(*value_address); });
}

// The first element of 8 bytes in [first, last) whose word at the offset (word +4 of key) equals the first word of key, else last.
GT_FUNCTION(0x08C3FC14u, find_by_word_at_offset, Word, (Game &game, u32 first, u32 last, Ptr<Object_08C3FC14_2> key)) {
    const u32 wanted = key->wanted_value;
    const u32 offset = key->offset;
    return search_unrolled(first, last, 3u, [&](u32 element) { return word(game, element + offset) == wanted; });
}

} // namespace gt::game
