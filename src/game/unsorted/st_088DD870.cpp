// Structured rewrites of functions from 088DD870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Counts the records (0x2F8 bytes each, from word(self + 0xC0)) among the 0x088D9F80(self) entries whose word at +4 is 1
// and whose signed word at +0x1FC is at least -1; returns that count.
GT_FUNCTION(0x088DD870u, count_valid_type_one_entries, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    const s32 count = signed_of(func_088D9F80(game, self));
    u32 matched = 0u;
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_088E7E94> entry = address_of(self->slot_table->entries[index]);
        if (entry->entry_type == 1u && signed_of(entry->f1FC) >= -1) ++matched;
    }
    return matched;
}

// Tallies the records (0x2F8 bytes each, from word(block + 0xC0)) among the 0x088D9F80(block) entries by kind (+4) and
// zero flag (+0x1C): kind 1 adds to +0x5A4 and, with flag 0, to +0x5AC; every kind but 3 adds to +0x5A0 and, with flag 0,
// to +0x5A8. v0 is 0.
GT_FUNCTION(0x088DD8E0u, tally_entries_by_type, Void, (Game &game, Ptr<Object_08865F04_2> block)) {
    GT_FRAME(0x10u);
    const s32 count = signed_of(func_088D9F80(game, block));
    u32 kind_one = 0u;
    u32 kind_one_zero = 0u;
    u32 not_three = 0u;
    u32 not_three_zero = 0u;
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_088E7E94> entry = address_of(block->slot_table->entries[index]);
        const u32 kind = entry->entry_type;
        if (kind == 1u) {
            kind_one += 1u;
            if (entry->is_player == 0u) kind_one_zero += 1u;
        }
        if (kind != 3u) {
            not_three += 1u;
            if (entry->is_player == 0u) not_three_zero += 1u;
        }
    }
    block->kind_one_zero = kind_one_zero;
    block->not_three_count = not_three;
    block->kind_one_count = kind_one;
    block->not_three_zero = not_three_zero;
}

} // namespace gt::game
