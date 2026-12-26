// Structured rewrites of functions from 08B0B1F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If table (arg 0) starts with the byte-swapped magic 0x33627067, takes the byte-swapped size at table+4 from arg 1, stores the rest there
// swapped and, when it is not zero, calls 0x08B0B1D8 on each 16-byte entry from table+0x20, as many as the swapped count at table+0xC.
GT_FUNCTION(0x08B0B1F8u, func_08B0B1F8, Word, (Game &game, u32 table, u32 available)) {
    Frame frame(game, 0x20u);
    constexpr u32 magic = 0x33627067u;
    if (__builtin_bswap32(word(game, table)) != magic) {
        return magic;
    }
    const u32 size = __builtin_bswap32(word(game, table + 4u));
    const u32 remaining = available - size;
    put(game, table + 4u, __builtin_bswap32(remaining));
    if (remaining == 0u) {
        return size;
    }
    u32 entry = table + 0x20u;
    for (s32 index = 0; index < signed_of(__builtin_bswap32(word(game, table + 0xCu))); ++index) {
        func_08B0B1D8(game, entry, remaining);
        entry += 0x10u;
    }
    return 0u;
}

// Initialises self (arg 0) with vtable 0x08CD7B98 and links its node at self+4 at the head of the list at 0x08D7734C.
GT_FUNCTION(0x08B0D800u, func_08B0D800, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD7B98u);
    const u32 next = word(game, 0x08D7734Cu);
    put(game, self + 8u, self);
    put(game, self + 4u, next);
    put(game, 0x08D7734Cu, self + 4u);
}

// Sets up the fields of the object at self (arg 0): +0x54, +0x6C, +0x74, +0x78 and +0x70.
GT_FUNCTION(0x08B0DBCCu, func_08B0DBCC, Word, (Game &game, u32 self)) {
    put(game, self + 0x54u, self + 0xF8u);
    put(game, self + 0x6Cu, 0x08B1094Cu);
    put(game, self + 0x74u, 0x08B10590u);
    put(game, self + 0x78u, 0u);
    put(game, self + 0x70u, 0u);
    return 0x08B1094Cu;
}

} // namespace gt::game
