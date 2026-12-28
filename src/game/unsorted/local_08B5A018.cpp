// Functions that share the helpers of this file.
#include "gt/types/08B5.hpp"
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
GT_FUNCTION(0x08B5A018u, func_08B5A018, Word, (Game &game, Ptr<Object_08B59B38> self, u32 budget)) {
    Frame frame(game, 0x20u);
    u32 index;
    if (static_cast<s32>(u16_at(game, self + 0x208u)) < static_cast<s32>(budget)) {
        index = self->f0[32u].f3[1u];
        if (index == 0xFFu) {
            return 0xFFu;
        }
        for (;;) {
            func_08B59BC0(game, self, self + 0x204u, index);
            func_08B59D6C(game, self, index);
            if (!(static_cast<s32>(u16_at(game, self + 0x208u)) < static_cast<s32>(budget))) break;
            index = self->f0[32u].f3[1u];
            if (index == 0xFFu) {
                return 0xFFu;
            }
        }
    }
    index = self->f0[32u].f0;

    // Walk past the nodes whose delay is below the budget; `longest` ends as the largest delay seen.
    s32 longest = 0;
    if (index != 0xFFu) {
        u32 delay = self->f0[index].f6;
        s32 over = static_cast<s32>(delay - budget);
        while (over < 0) {
            index = self->f0[index].f3[0u];
            longest = max_of(longest, static_cast<s32>(delay));
            if (index == 0xFFu) break;
            delay = self->f0[index].f6;
            over = static_cast<s32>(delay - budget);
        }
        if (over >= 0) longest = (longest < over ? over : longest);
    }
    const u32 offset = index << 4;
    for (u32 next = self->f0[0u].f3[offset]; next != 0xFFu;) {
        const Ptr<Object_08B59B38_1> node = address_of(self->f0[next]);
        const u32 delay = node->f6;
        next = node->f3[0u];
        longest = max_of(longest, static_cast<s32>(delay));
    }
    put16(game, self + 0x208u, static_cast<u32>(longest));

    const Ptr<Object_08B5A018_entry> entry = self + offset;
    if (budget == entry->f6) {
        func_08B59BC0(game, self, address_of(self->f0[32u]), index);
        return index;
    }
    const s32 free_index = static_cast<s8>(u8_at(game, self + 0x206u));
    if (free_index == 0xFF) {
        return 0xFFu;
    }
    const Ptr<Object_08B59B38_1> split = address_of(self->f0[free_index]);
    const u32 split_byte = static_cast<u32>(free_index) & 0xFFu;
    put8(game, self + 0x206u, split->f3[0u]);
    const u32 previous = entry->f4;
    const u32 value = entry->f8;
    split->f5 = index;
    split->f3[1u] = previous;
    const u32 link = entry->f4;
    split->f8 = value;
    split->f6 = budget;
    if (link != 0u) self->f0[link].f5 = split_byte;
    const u32 rest = u32(entry->f6) - budget;
    const u32 moved = entry->f8 + (budget << 13);
    entry->f8 = moved;
    entry->f4 = split_byte;
    entry->f6 = rest;
    return static_cast<u32>(free_index);
}

} // namespace gt::game
