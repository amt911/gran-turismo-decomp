// Structured rewrites of functions from 08AD07B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Resets the object's transform at this+0x248, zeroes the two words at this+0x360, then tail-calls the rebuild at this+0x368.
GT_FUNCTION(0x08AD07B8u, reset_members, Void, (Game &game, Ptr<Object_08AD07B8> self)) {
    {
        GT_FRAME(0x10u);
        Class_08CD7B80_construct(game, address_of(self->f248));
        self->f248.archive_data.file_request.method_table = 0u;
        self->f248.archive_data.file_request.f4 = 0u;
    }
    func_08B1A5B4(game, self + 0x368u);
}

// Tail-calls 0x08AD3558 with a0 = 1, a1 = 0xFFFF.
GT_FUNCTION(0x08AD35B0u, func_08AD35B0, Word, (Game &game)) {
    return construct_or_destroy_global_2(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AD3558 with a0 = 0, a1 = 0xFFFF.
GT_FUNCTION(0x08AD35BCu, func_08AD35BC, Word, (Game &game)) {
    return construct_or_destroy_global_2(game, 0u, 0xFFFFu);
}

// Looks up the table at self+0x1C (count at self+0x18) for index a1; returns the entry word or 0 when out of range.
GT_FUNCTION(0x08AD39E4u, get_table_word_by_index, Word, (Game &game, Ptr<Object_08AD393C> self, u32 index)) {
    if (signed_of(index) < 0) {
        return 0u;
    }
    if (index >= self->table_count) {
        return 0u;
    }
    const Ptr<u32> table = self->table;
    return table[index];
}

// Finds the first entry in self's list (count +0x18, entries +0x1C) whose string equals a1 per guest::strcmp; its index or -1.
GT_FUNCTION(0x08AD3A14u, find_entry_by_string, Word, (Game &game, Ptr<Object_08AD393C> self, Ptr<u8> text)) {
    GT_FRAME(0x20u);
    const u32 count = self->table_count;
    if (count != 0u) {
        Ptr<u32> cursor = self->table;
        u32 index = 0u;
        for (;;) {
            const Ptr<Object_08AD3A14_entry> entry = *cursor;
            ++cursor;
            const Ptr<u8> entry_text = entry->f0;
            if (gt_libc_strcmp(game, entry_text, text) == 0u) {
                return index;
            }
            index += 1u;
            if (index == count) break;
        }
    }
    return 0xFFFFFFFFu;
}

// With the global context at 0x08D404CC loaded, tail-calls 0x08AD393C(context, a0); returns 0 without a context.
GT_FUNCTION(0x08AD3B5Cu, get_global_record_by_index, Word, (Game &game, u32 value)) {
    const Ptr<Object_08AD393C> context = g_global_record_table;
    if (context == 0u) {
        return 0u;
    }
    return get_record_by_index(game, context, value);
}

// With the global context at 0x08D404CC loaded, tail-calls 0x08AD3970(context, a0); returns -1 without a context.
GT_FUNCTION(0x08AD3B80u, find_global_record_index, Word, (Game &game, Ptr<u8> value)) {
    const Ptr<Object_08AD393C> context = g_global_record_table;
    if (context == 0u) {
        return 0xFFFFFFFFu;
    }
    return find_record_index_by_key_2(game, context, value);
}

// With the global context at 0x08D404CC loaded, tail-calls 0x08AD39E4(context, a0); returns 0 without a context.
GT_FUNCTION(0x08AD3C14u, get_global_table_by_index, Word, (Game &game, u32 value)) {
    const Ptr<Object_08AD393C> context = g_global_record_table;
    if (context == 0u) {
        return 0u;
    }
    return get_table_word_by_index(game, context, value);
}

} // namespace gt::game
