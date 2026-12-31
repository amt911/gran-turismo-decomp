// Structured rewrites of functions from 088A26E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// `holder` (a0) points to the record, `out` (a1) is the destination: writes the byte-swapped word at record+4 to out and
// copies the 0x180-byte block record+0x30+384*(s8)(record+8)+8 to out+4 (word by word when out+4 is 16-byte aligned,
// otherwise in 16-byte runs of unaligned stores). v0 is left as the last loaded source word.
GT_FUNCTION(0x088A748Cu, get_setting_data, Void, (Game &game, Ptr<Object_088A748C> holder, Ptr<Object_088A748C_1> out)) {
    const Ptr<Object_088A748C_record> record = holder->setting_record;
    const s32 level = record->level;
    const u32 block = record + static_cast<u32>(level) * 384u + 0x30u;
    const u32 source = block + 8u;
    const u32 dest = out + 4u;
    out->f0 = __builtin_bswap32(record->f4);
    u32 last = 0u;
    if (((source | dest) & 3u) == 0u) {
        for (u32 offset = 0u; offset < 0x180u; offset += 0x10u) {
            last = word(game, source + offset);
            put(game, dest + offset, last);
            put(game, dest + offset + 4u, word(game, source + offset + 4u));
            put(game, dest + offset + 8u, word(game, source + offset + 8u));
            put(game, dest + offset + 0xCu, word(game, source + offset + 0xCu));
        }
    } else {
        for (u32 offset = 0u; offset < 0x180u; offset += 0x10u) {
            last = word(game, source + offset);
            put_unaligned(game, dest + offset, last);
            put_unaligned(game, dest + offset + 4u, word(game, source + offset + 4u));
            put_unaligned(game, dest + offset + 8u, word(game, source + offset + 8u));
            put_unaligned(game, dest + offset + 0xCu, word(game, source + offset + 0xCu));
        }
    }
}

} // namespace gt::game
