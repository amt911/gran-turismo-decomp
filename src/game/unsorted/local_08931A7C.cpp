// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Clears the 0x20 entries of 0xA4 bytes at `table` and the word after them (+0x1480). Gives what the last memset gave.
u32 clear_entries(Game &game, u32 table) {
    GT_FRAME(0x20u);
    u32 entry = table;
    u32 left = 0u;
    for (u32 i = 0u; i != 0x20u; ++i) {
        left = gt_libc_memset(game, entry, 0u, 0xA4u);
        entry += 0xA4u;
    }
    put(game, table + 0x1480u, 0u);
    return left;
}

// Looks up the record of the 64-bit code at object+0x10 in table 0x22 of the database: its first word, or its byte at
// +0x14 when `byte_result`; -1 when not found.
u32 query_pair(Game &game, u32 object, bool byte_result) {
    GT_FRAME(0x30u);
    const u32 first = SpecDB_instance(game);
    const u32 low = word(game, object + 0x10u);
    const u32 high = word(game, object + 0x14u);
    const u32 key = func_08936578(game, first, 0u, low, high);
    const u32 second = SpecDB_instance(game);
    const u32 found = load_resource_from_indexed_table(game, second, key, 0x22u, frame.at(0u));
    if (found == 0u) return 0xFFFFFFFFu;
    return byte_result ? u8_at(game, frame.at(0x14u)) : word(game, frame.at(0u));
}

} // namespace

// The first word of the record found for the code of `object`, or -1.
GT_FUNCTION(0x08931A7Cu, find_record_first_word, Word, (Game &game, Ptr<Object_08931A7C> object)) {
    return query_pair(game, object, false);
}

// The byte at +0x14 of the record found for the code of `object`, or -1.
GT_FUNCTION(0x089321E8u, find_record_byte, Word, (Game &game, Ptr<Object_08931A7C> object)) {
    return query_pair(game, object, true);
}

// Clears the entry table at `table`.
GT_FUNCTION(0x08AB7924u, clear_entry_table, Word, (Game &game, Ptr<Object_08AB7924> table)) {
    return clear_entries(game, table);
}

// Clears the entry table at `table`.
GT_FUNCTION(0x08AB7D88u, clear_entry_table_2, Word, (Game &game, Ptr<Object_08AB7924> table)) {
    return clear_entries(game, table);
}

// Clears the entry table at `table`.
GT_FUNCTION(0x08AB7DECu, clear_entry_table_3, Word, (Game &game, Ptr<Object_08AB7924> table)) {
    return clear_entries(game, table);
}

} // namespace gt::game
