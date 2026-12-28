// Functions that share the helpers of this file.
#include "gt/globals/08D73.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"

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
    GT_FRAME(0x10u);
    if (index >= 8u) { return (0x8044u << 16) | 5u;  }
    if (x >= 0x80u) { return (0x8044u << 16) | 0xAu;  }
    if (y >= 0x80u) { return (0x8044u << 16) | 0xAu;  }
    const Ptr<Object_08B82B54_cell> cell = table_08D73CD4 + (index << 6);
    if (cell->f0 == 0u && (cell->f18 & 0x400u) == 0u) {
        return (0x8044u << 16) | 6u;
    }
    if (cell->f1C != 0u) {
        const Ptr<Object_08B82B54_twin> twin = table_08D73ED4 + (index << 6);
        twin->f1C = 1u;
        twin->f2C = 0u;
        twin->f20 = 0u;
        twin->f30 = 0u;
        twin->f32 = 0u;
        cell->f18 |= 0x00110000u;
        twin->f8 = static_cast<u32>(scaled_coord(x));
        twin->fC = static_cast<u32>(scaled_coord(y));
        twin->f28 = 0u;
        return 0u;
    }
    const u32 owner = g_08D740E8;
    cell->f30 = 0u;
    cell->f1C = 1u;
    cell->f2C = 0u;
    cell->f20 = 0u;
    cell->f32 = 0u;
    cell->f8 = static_cast<u32>(scaled_coord(x));
    cell->fC = static_cast<u32>(scaled_coord(y));
    cell->f28 = 0u;
    platform::set_event_flag(game, owner, 1u);
    return 0u;
}

} // namespace gt::game
