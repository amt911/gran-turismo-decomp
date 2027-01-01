// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/0898.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 get_char(Game &game, u32 source) {
    return read_next_character(game, source);
}

} // namespace

GT_FUNCTION(0x089865DCu, skip_comments_and_directives, Word, (Game &game, Ptr<Object_08970758_1> source)) {
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    constexpr u32 kEndOfInput = 0xFFFFFFFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, string_slot, 4u);

    u32 current = get_char(game, source);
    if (current != 0x2Fu) {
        if (current != 0x23u) {
            return current;
        }
        // '#': collect the line into a std::string.
        string_slot = kEmptyRep + 0xCu;
        for (;;) {
            Ptr<u8> characters = string_slot;
            const u32 next_length = word(game, characters - 0xCu) + 1u;
            if (word(game, characters - 8u) < next_length || static_cast<s32>(word(game, characters - 4u)) > 0) {
                reserve_byte_string_capacity(game, &string_slot, next_length);
                characters = string_slot;
            }
            put8(game, characters + word(game, characters - 0xCu), static_cast<u8>(current));
            characters = string_slot;
            put(game, characters - 0xCu, next_length);
            put(game, characters - 4u, 0u);
            characters[next_length] = 0u;
            current = get_char(game, source);
            if (current == kEndOfInput || current == 0x0Au) break;
        }
        parse_numbered_quoted_text(game, source, pointer_cast<Object_089861BC_1>(&string_slot));
        const Ptr<Object_089865DC_rep> rep = string_slot - 0xCu;
        if (rep != kEmptyRep) {
            const u32 count = exchange_and_add(game, address_of(rep->reference_count), kEndOfInput);
            if (static_cast<s32>(count) <= 0) String_free_block(game, rep);
        }
        return current;
    }

    const u32 second = get_char(game, source);
    if (second == 0x2Fu) {
        // "//": skip to the end of the line.
        do {
            current = get_char(game, source);
        } while (current != kEndOfInput && current != 0x0Au);
        return current;
    }
    if (second != 0x2Au) {
        push_back_character(game, source, second);
        return 0x2Fu;
    }

    // "/*": the end of input inside the first two characters gives everything back.
    const u32 first = get_char(game, source);
    if (first == kEndOfInput) {
        push_back_character(game, source, kEndOfInput);
        push_back_character(game, source, 0x2Au);
        return 0x2Fu;
    }
    u32 previous = first;
    current = get_char(game, source);
    if (current == kEndOfInput) {
        push_back_character(game, source, kEndOfInput);
        push_back_character(game, source, previous);
        push_back_character(game, source, 0x2Au);
        return 0x2Fu;
    }
    s32 depth = 1;
    for (;;) {
        if (previous == 0x2Au && current == 0x2Fu) depth -= 1;
        if (previous == 0x2Fu && current == 0x2Au) depth += 1;
        previous = current;
        current = get_char(game, source);
        if (current == kEndOfInput || depth == 0) break;
    }
    return current;
}

} // namespace gt::game
