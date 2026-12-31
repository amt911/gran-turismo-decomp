// Structured rewrites of functions from 088829A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// For each index below the big-endian count at table+0xE8 (table = 0x0888F548(self)), copies three big-endian fields of the
// record 0x08890C5C(self, index) into the entry 0x08890AC0(self, index) at +4, +0xC and +0x10.
GT_FUNCTION(0x08890CC8u, load_secondary_entry_fields, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08890CC8_table> table = func_0888F548(game, pointer_cast<Object_0888F53C>(self));
    for (u32 index = 0u;; ++index) {
        const u32 count = __builtin_bswap32(table->entry_count);
        if (!(signed_of(index) < signed_of(count))) break;
        const u32 record = get_secondary_entry_data(game, self, index);
        const Ptr<Object_08890CC8_entry> entry = get_secondary_entry_address(game, self, index);
        entry->f4 = __builtin_bswap32(get_fourth_word(game, record));
        entry->fC = __builtin_bswap32(get_third_word(game, record));
        entry->seventh_word = __builtin_bswap32(get_seventh_word(game, record));
    }
}

// Returns 2 when the byte at a0+0x6A is 0, otherwise -1.
GT_FUNCTION(0x08891488u, func_08891488, Word, (Game &game, Ptr<Object_08891014> self)) {
    return (self->f6A ^ 1u) != 0u ? 0xFFFFFFFFu : 2u;
}

} // namespace gt::game
