// Functions that share the helpers of this file.
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 scaled_coord(u32 value) {
    const s32 shifted = static_cast<s32>(value << 12);
    const s64 product = static_cast<s64>(shifted) * static_cast<s64>(static_cast<s32>(0x81020409u));
    const s32 high = static_cast<s32>(product >> 32);
    const s32 sum = static_cast<s32>(static_cast<u32>(high) + static_cast<u32>(shifted));
    return (sum >> 6) - (shifted >> 31);
}

} // namespace

// 0x08B82B54: seed one of the eight 0x40-byte grid cells (and its 0x08D73ED4 twin) with two scaled coordinates.
GT_FUNCTION(0x08B82B54u, func_08B82B54, Word, (Game &game, u32 index, u32 x, u32 y)) {
    Frame frame(game, 0x10u);
    if (index >= 8u) { return (0x8044u << 16) | 5u;  }
    if (x >= 0x80u) { return (0x8044u << 16) | 0xAu;  }
    if (y >= 0x80u) { return (0x8044u << 16) | 0xAu;  }
    const u32 cell = 0x08D73CD4u + (index << 6);
    if (word(game, cell) == 0u && (word(game, cell + 0x18u) & 0x400u) == 0u) {
        return (0x8044u << 16) | 6u;
    }
    if (word(game, cell + 0x1Cu) != 0u) {
        const u32 twin = 0x08D73ED4u + (index << 6);
        put(game, twin + 0x1Cu, 1u);
        put(game, twin + 0x2Cu, 0u);
        put(game, twin + 0x20u, 0u);
        put16(game, twin + 0x30u, 0u);
        put16(game, twin + 0x32u, 0u);
        put(game, cell + 0x18u, word(game, cell + 0x18u) | 0x00110000u);
        put(game, twin + 0x8u, static_cast<u32>(scaled_coord(x)));
        put(game, twin + 0xCu, static_cast<u32>(scaled_coord(y)));
        put(game, twin + 0x28u, 0u);
        return 0u;
    }
    const u32 owner = word(game, 0x08D740E8u);
    put16(game, cell + 0x30u, 0u);
    put(game, cell + 0x1Cu, 1u);
    put(game, cell + 0x2Cu, 0u);
    put(game, cell + 0x20u, 0u);
    put16(game, cell + 0x32u, 0u);
    put(game, cell + 0x8u, static_cast<u32>(scaled_coord(x)));
    put(game, cell + 0xCu, static_cast<u32>(scaled_coord(y)));
    put(game, cell + 0x28u, 0u);
    call_address(game, 0x08C7A9A0u, {owner, 1u});
    return 0u;
}

} // namespace gt::game
