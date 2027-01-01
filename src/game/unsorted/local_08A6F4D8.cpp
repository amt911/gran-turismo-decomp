// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Appends a copy of the string in `source_cell` to the vector at +0x14 of the container held by `self`.
inline void append_copy(Game &game, u32 self, u32 copy_cell, u32 source_cell) {
    const u32 container = word(game, self);
    if (container == 0u) gt_core_null_object_check(game);
    const u32 vector = container + 0x14u;
    StringObject_make(game, copy_cell, source_cell);
    const u32 end = word(game, vector + 4u);
    const u32 capacity = word(game, vector + 8u);
    if (end == capacity) {
        insert_into_holder_vector(game, vector, word(game, container + 0x18u), copy_cell);
    } else {
        if (end != 0u) Holder_copy_3(game, end, copy_cell);
        put(game, vector + 4u, word(game, vector + 4u) + 4u);
    }
}

// Drops a reference to the string whose characters start at `data` (header 0xC bytes before); the shared empty one is left alone.
inline void release_cell(Game &game, u32 data) {
    if (data - 0xCu == &g_empty_string_sentinel) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(references) <= 0) String_free_block(game, data - 0xCu);
}

} // namespace

// Splits the text of `source` at every occurrence of the string in `separator_slot` and appends each piece, and the rest
// after the last separator, to the vector of strings of `self`.
GT_FUNCTION(0x08A6F4D8u, split_string, Void, (Game &game, Ptr<u32> self, Ptr<Object_08A6BFFC> source, Ptr<Object_08A6F4D8_2> separator_slot)) {
    GT_FRAME(0x50u);
    hArray_new_object(game, self);
    const Ptr<s8> separator = separator_slot->separator;
    const Ptr<s8> text = func_08A6BFFC(game, source);
    Ptr<s8> start = text;
    u32 found = find_substring(game, text, separator);
    if (found != 0u) {
        const u32 separator_length = word(game, separator - 0xCu);
        GT_LOCAL(u32, piece, 0x10u);
        GT_LOCAL(u32, copy, 8u);
        do {
            construct_substring_from_character_range(game, pointer_cast<Object_08C2486C>(&piece), pointer_cast<u8>(start), found, frame.at(3u));
            append_copy(game, self, address_of(copy), address_of(piece));
            start = found + separator_length;
            gt_core_holder_destroy(game, &copy);
            found = find_substring(game, start, separator);
            release_cell(game, piece);
        } while (found != 0u);
    }
    GT_LOCAL(u32, rest, 0xCu);
    GT_LOCAL(u32, copy, 4u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&rest), pointer_cast<u8>(start), frame.at(2u));
    append_copy(game, self, address_of(copy), address_of(rest));
    gt_core_holder_destroy(game, &copy);
    release_cell(game, rest);
}

} // namespace gt::game
