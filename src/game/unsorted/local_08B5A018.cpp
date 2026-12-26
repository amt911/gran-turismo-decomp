// Functions that share the helpers of this file.
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 max_of(s32 a, s32 b) {
    return a < b ? b : a;
}

} // namespace

// ---- 0x08B5A018 ----
GT_FUNCTION(0x08B5A018u, func_08B5A018, Word, (Game &game, u32 self, u32 budget)) {
    Frame frame(game, 0x20u);
    u32 index;
    if (static_cast<s32>(u16_at(game, self + 0x208u)) < static_cast<s32>(budget)) {
        index = u8_at(game, self + 0x204u);
        if (index == 0xFFu) {
            return 0xFFu;
        }
        for (;;) {
            func_08B59BC0(game, self, self + 0x204u, index);
            func_08B59D6C(game, self, index);
            if (!(static_cast<s32>(u16_at(game, self + 0x208u)) < static_cast<s32>(budget))) break;
            index = u8_at(game, self + 0x204u);
            if (index == 0xFFu) {
                return 0xFFu;
            }
        }
    }
    index = u8_at(game, self + 0x200u);

    // Walk past the nodes whose delay is below the budget; `longest` ends as the largest delay seen.
    s32 longest = 0;
    if (index != 0xFFu) {
        u32 delay = u16_at(game, self + (index << 4) + 6u);
        s32 over = static_cast<s32>(delay - budget);
        while (over < 0) {
            index = u8_at(game, self + (index << 4) + 3u);
            longest = max_of(longest, static_cast<s32>(delay));
            if (index == 0xFFu) break;
            delay = u16_at(game, self + (index << 4) + 6u);
            over = static_cast<s32>(delay - budget);
        }
        if (over >= 0) longest = (longest < over ? over : longest);
    }
    const u32 offset = index << 4;
    for (u32 next = u8_at(game, self + offset + 3u); next != 0xFFu;) {
        const u32 node = self + (next << 4);
        const u32 delay = u16_at(game, node + 6u);
        next = u8_at(game, node + 3u);
        longest = max_of(longest, static_cast<s32>(delay));
    }
    put16(game, self + 0x208u, static_cast<u32>(longest));

    const u32 entry = self + offset;
    if (budget == u16_at(game, entry + 6u)) {
        func_08B59BC0(game, self, self + 0x200u, index);
        return index;
    }
    const s32 free_index = static_cast<s8>(u8_at(game, self + 0x206u));
    if (free_index == 0xFF) {
        return 0xFFu;
    }
    const u32 split = self + (static_cast<u32>(free_index) << 4);
    const u32 split_byte = static_cast<u32>(free_index) & 0xFFu;
    put8(game, self + 0x206u, u8_at(game, split + 3u));
    const u32 previous = u8_at(game, entry + 4u);
    const u32 value = word(game, entry + 8u);
    put8(game, split + 5u, index);
    put8(game, split + 4u, previous);
    const u32 link = u8_at(game, entry + 4u);
    put(game, split + 8u, value);
    put16(game, split + 6u, budget);
    if (link != 0u) put8(game, self + (link << 4) + 5u, split_byte);
    const u32 rest = u16_at(game, entry + 6u) - budget;
    const u32 moved = word(game, entry + 8u) + (budget << 13);
    put(game, entry + 8u, moved);
    put8(game, entry + 4u, split_byte);
    put16(game, entry + 6u, rest);
    return static_cast<u32>(free_index);
}

} // namespace gt::game
