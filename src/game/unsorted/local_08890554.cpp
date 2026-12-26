// Functions that share the helpers of this file.
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 swapped(u32 value) {
    return (value >> 24) | ((value >> 8) & 0xFF00u) | ((value << 8) & 0xFF0000u) | (value << 24);
}

void unswap_sub(Runtime &rt, u32 address, u32 delta) {
    put(rt, address, swapped(swapped(word(rt, address)) + delta));
}

} // namespace

GT_FUNCTION(0x08890554u, func_08890554, Void, (Game &game, u32 a0)) {
    const u32 header = word(game, a0);
    const u32 stored = swapped(word(game, header + 0x4u));
    if (stored == 0u) {
        return;
    }
    const u32 delta = 0u - stored;
    const u32 first = swapped(word(game, header + 0xF4u));
    put(game, header + 0x4u, 0u);
    for (s32 i = 0; i < static_cast<s32>(swapped(word(game, header + 0xF0u))); ++i)
        unswap_sub(game, first + static_cast<u32>(i) * 0x10u + 0x8u, delta);
    const u32 second = swapped(word(game, header + 0xECu));
    for (s32 i = 0; i < static_cast<s32>(swapped(word(game, header + 0xE8u))); ++i)
        unswap_sub(game, second + static_cast<u32>(i) * 0x20u + 0x8u, delta);
    const u32 records = swapped(word(game, header + 0xDCu));
    for (s32 i = 0; i < static_cast<s32>(swapped(word(game, header + 0xD8u))); ++i) {
        const u32 record = records + static_cast<u32>(i) * 0x20u;
        const u32 entries = swapped(word(game, record + 0x14u));
        for (s32 j = 0; j < static_cast<s32>(swapped(word(game, record + 0x10u))); ++j) {
            unswap_sub(game, entries + static_cast<u32>(j) * 0x10u, delta);
            unswap_sub(game, entries + static_cast<u32>(j) * 0x10u + 0x4u, delta);
        }
        unswap_sub(game, record + 0x14u, delta);
        unswap_sub(game, record + 0xCu, delta);
        unswap_sub(game, record + 0x8u, delta);
        unswap_sub(game, record + 0x4u, delta);
    }
    unswap_sub(game, header + 0xF4u, delta);
    unswap_sub(game, header + 0xECu, delta);
    unswap_sub(game, header + 0xDCu, delta);
    unswap_sub(game, header + 0xCCu, delta);
    unswap_sub(game, header + 0xBCu, delta);
    unswap_sub(game, header + 0xACu, delta);
    unswap_sub(game, header + 0xB4u, delta);
    unswap_sub(game, header + 0xA4u, delta);
    unswap_sub(game, header + 0xA0u, delta);
}

} // namespace gt::game
