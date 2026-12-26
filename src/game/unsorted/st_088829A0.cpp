// Structured rewrites of functions from 088829A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// For each index below the big-endian count at table+0xE8 (table = 0x0888F548(self)), copies three big-endian fields of the
// record 0x08890C5C(self, index) into the entry 0x08890AC0(self, index) at +4, +0xC and +0x10.
GT_FUNCTION(0x08890CC8u, func_08890CC8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 table = func_0888F548(game, self);
    for (u32 index = 0u;; ++index) {
        const u32 count = __builtin_bswap32(word(game, table + 0xE8u));
        if (!(signed_of(index) < signed_of(count))) break;
        const u32 record = func_08890C5C(game, self, index);
        const u32 entry = func_08890AC0(game, self, index);
        put(game, entry + 4u, __builtin_bswap32(func_08895098(game, record)));
        put(game, entry + 0xCu, __builtin_bswap32(func_088950BC(game, record)));
        put(game, entry + 0x10u, __builtin_bswap32(func_08895074(game, record)));
    }
}

// Returns 2 when the byte at a0+0x6A is 0, otherwise -1.
GT_FUNCTION(0x08891488u, func_08891488, Word, (Game &game, u32 self)) {
    return (u8_at(game, self + 0x6Au) ^ 1u) != 0u ? 0xFFFFFFFFu : 2u;
}

} // namespace gt::game
