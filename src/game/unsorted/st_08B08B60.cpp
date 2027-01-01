// Structured rewrites of functions from 08B08B60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B08B60 {

using namespace gt::game::structured;

static void copy_record_627_r2090(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        for (u32 part = 0u; part < 4u; ++part)
            put(rt, destination + offset + part * 4u, word(rt, source + offset + part * 4u));
    }
    put(rt, destination + 0x30u, word(rt, source + 0x30u));
    put(rt, destination + 0x34u, word(rt, source + 0x34u));
    put(rt, destination + 0x38u, word(rt, source + 0x38u));
}

} // namespace st_08B08B60
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B08B60;

// (record, callback): with a callback, calls it with each byte-swapped word at the start of the 0x10-byte entries from
// record+0x24; the count is the byte-swapped word at record+0xC. v0 is the raw count word unless a callback changes it.
GT_FUNCTION(0x08B0B7DCu, for_each_entry_word_2, Void, (Game &game, Ptr<Object_08B0B7DC> self, u32 callback)) {
    GT_FRAME(0x20u);
    if (callback == 0u) return;
    const u32 raw = self->count;
    const s32 count = signed_of(__builtin_bswap32(raw));
    if (count <= 0) return;
    Ptr<Object_08B0B7DC_entry> entry = address_of(self->entries);
    s32 index = 0;
    do {
        const u32 value = __builtin_bswap32(entry->f0);
        ++index;
        ++entry;
        call_address(game, callback, {value});
    } while (index != count);
}

} // namespace gt::game
