// Structured rewrites of functions from 089341A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF2.hpp"
#include "gt/types/0893.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089341A0 {

using namespace gt::game::structured;

} // namespace st_089341A0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089341A0;

// Looks up the record of the 64-bit id (a0, a1); when its first pair names another existing record, creates a 0xD0-byte
// object at 0x08CF2968 and fills it from that record. Answers 1 then, else 0.
GT_FUNCTION(0x08934F78u, create_linked_record_copy, Void, (Game &game, u32 id_low, u32 id_high)) {
    constexpr u32 kObject = &g_session_object;
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> holder = SpecDB_instance(game);
    if (has_key_for_ids(game, holder, 0u, id_low, id_high) == 0u) {
        return;
    }
    const Ptr<Object_089364AC> again = SpecDB_instance(game);
    load_record_by_key(game, again, 0u, id_low, id_high, frame.at(0u));
    if (word(game, frame.at(0u)) == 0xFFFFFFFFu && word(game, frame.at(4u)) == 0xFFFFFFFFu) {
        return;
    }
    const Ptr<Object_089364AC> third = SpecDB_instance(game);
    if (has_key_for_ids(game, third, 0u, word(game, frame.at(0u)), word(game, frame.at(4u))) == 0u) {
        return;
    }
    put(game, kObject, static_cast<u32>(operator_new(game, 0xD0u)));
    const Ptr<Object_089364AC> fourth = SpecDB_instance(game);
    const Ptr<Object_0880D054_2> object = word(game, kObject);
    load_record_by_key(game, fourth, 0u, word(game, frame.at(0u)), word(game, frame.at(4u)), object);
}

// Whether one of the entries of object a0, read one by one into a2 from the object's first one on, has a1 + 1 in its
// +4 word. a1 must be below the count 0x0893273C gives.
GT_FUNCTION(0x08935D44u, read_entry_at_position, Void, (Game &game, Ptr<Object_08932730> object, u32 position, Ptr<Object_08935D44_2> entry)) {
    GT_FRAME(0x20u);
    const s32 count = signed_of(func_0893273C(game, pointer_cast<Object_0893273C>(object)));
    if (signed_of(position) >= count) {
        return;
    }
    const Ptr<Object_08935D44_holder> holder = SpecDB_instance(game);
    const Ptr<Object_089382B0> table = holder->table;
    const u64 id = func_08932730(game, object);
    const u32 again = SpecDB_instance(game);
    const u32 record = func_08936578(game, again, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32));
    const u32 first = find_first_index_of_key(game, table, record);
    if (first != 0xFFFFFFFFu && count > 0) {
        const u32 wanted = position + 1u;
        for (u32 i = 0u; i != static_cast<u32>(count); ++i) {
            read_row_through_cache(game, table, first + i, pointer_cast<Object_0880D054_2>(entry));
            if (entry->f4 == wanted) {
                return;
            }
        }
    }
}

// Has 0x08B10170 build a 0x3C-byte block from attribute-a3, stores a2 and a3 at +4 and +8 of widget a0 and hands a copy of the
// block to 0x08937DCC. Answers a3 when that succeeds, else -1.
GT_FUNCTION(0x08937F60u, load_gtid_file, Word, (Game &game, Ptr<Object_08937F60> widget, u32 attribute, u32 field_4, u32 field_8)) {
    GT_FRAME(0xA0u);
    const u32 built = frame.at(0x40u);
    const u32 copy = frame.at(0u);
    build_file_record_with_empty_ranges(game, built, attribute, field_4, field_8, 1u);
    for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(game, copy + offset, word(game, built + offset));
    const u32 first = word(game, built + 0x30u);
    const u32 third = word(game, built + 0x38u);
    const u32 second = word(game, built + 0x34u);
    put(game, copy + 0x30u, first);
    put(game, copy + 0x38u, third);
    put(game, copy + 0x34u, second);
    widget->f4 = field_4;
    widget->f8 = field_8;
    const u32 done = has_gtid_magic(game, pointer_cast<Object_08937DCC>(widget));
    return done != 0u ? field_8 : 0xFFFFFFFFu;
}

// Binary search of the code a1 in the table of a0 (8-byte rows: bit length, symbol, code), trying lengths 9 to 32. Writes
// the symbol to a2 and answers the length, or 0 when no row matches.
GT_FUNCTION(0x089382B0u, find_symbol_by_code, Word, (Game &game, Ptr<Object_089382B0> self, Ptr<Object_089382B0_1> code, Ptr<u8> symbol)) {
    const Ptr<Object_089382B0_header> header = self->symbol_header;
    const Ptr<Object_089382B0_row> rows = self->rows;
    const u32 count = header->count;
    for (u32 length = 9u; length != 33u; ++length) {
        const u32 key = code & ((1u << (length & 31u)) - 1u);
        s32 below = -1;
        s32 above = signed_of(count);
        do {
            const s32 middle = signed_of(static_cast<u32>(below) + static_cast<u32>(above)) >> 1;
            const Ptr<Object_089382B0_row> row = rows + static_cast<u32>(middle) * 8u;
            const u32 row_length = row->f0;
            const u32 row_code = row->f4;
            const u32 row_symbol = row->symbol;
            if (row_code == key && row_length == length) {
                *symbol = row_symbol;
                return length;
            }
            if (row_length < length || (row_length == length && row_code < key)) {
                below = middle;
            } else {
                above = middle;
            }
        } while (static_cast<u32>(above) != static_cast<u32>(below) + 1u);
    }
    return 0u;
}

// Counts the entries of table a0 equal to a1, from the one 0x089386DC finds on; -1 when it finds none.
GT_FUNCTION(0x08938770u, count_entries_with_key, Word, (Game &game, Ptr<Object_089382B0> self, u32 wanted)) {
    GT_FRAME(0x10u);
    u32 index = find_first_index_of_key(game, self, wanted);
    if (index == 0xFFFFFFFFu) {
        return 0xFFFFFFFFu;
    }
    u32 matches = 1u;
    for (;;) {
        const u32 next = index + 1u;
        u32 value = 0xFFFFFFFFu;
        if (signed_of(next) >= 0) {
            const Ptr<Object_08938AA4_1> table = self->f4;
            if (signed_of(next) < signed_of(table->entry_count)) value = table->entries[next].f0;
        }
        if (value != wanted) break;
        if (signed_of(index) >= signed_of(self->f4->entry_count)) break;
        index = next;
        ++matches;
    }
    return matches;
}

} // namespace gt::game

