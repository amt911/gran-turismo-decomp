// Functions that share the helpers of this file.
#include "gt/render/state.hpp"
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
GT_FUNCTION(0x08B5A018u, func_08B5A018, Word, (Game &game, Ptr<render::VideoMemory> self, u32 wanted)) {
    GT_FRAME(0x20u);
    u32 index;
    if (static_cast<s32>(u32(self->largest)) < static_cast<s32>(wanted)) {
        index = self->kept.first;
        if (index == 0xFFu) {
            return 0xFFu;
        }
        for (;;) {
            func_08B59BC0(game, self, address_of(self->kept), index);
            func_08B59D6C(game, self, index);
            if (!(static_cast<s32>(u32(self->largest)) < static_cast<s32>(wanted))) break;
            index = self->kept.first;
            if (index == 0xFFu) {
                return 0xFFu;
            }
        }
    }
    index = self->free.first;

    // Walk past the free pieces that are too small; `longest` ends as the most blocks seen in one.
    s32 longest = 0;
    if (index != 0xFFu) {
        u32 blocks = self->pieces[index].blocks;
        s32 over = static_cast<s32>(blocks - wanted);
        while (over < 0) {
            index = self->pieces[index].after;
            longest = max_of(longest, static_cast<s32>(blocks));
            if (index == 0xFFu) break;
            blocks = self->pieces[index].blocks;
            over = static_cast<s32>(blocks - wanted);
        }
        if (over >= 0) longest = (longest < over ? over : longest);
    }
    // When none fits, `index` is 0xFF and the original goes on with what is 0xFF0 bytes after the first piece.
    const Ptr<render::VideoPiece> entry = address_of(self->pieces[0u]) + (index << 4);
    for (u32 next = entry->after; next != 0xFFu;) {
        const Ptr<render::VideoPiece> node = address_of(self->pieces[next]);
        const u32 blocks = node->blocks;
        next = node->after;
        longest = max_of(longest, static_cast<s32>(blocks));
    }
    self->largest = static_cast<u32>(longest);

    if (wanted == entry->blocks) {
        func_08B59BC0(game, self, address_of(self->free), index);
        return index;
    }
    const s32 free_index = static_cast<s8>(self->unused);
    if (free_index == 0xFF) {
        return 0xFFu;
    }
    const Ptr<render::VideoPiece> split = address_of(self->pieces[free_index]);
    const u32 split_byte = static_cast<u32>(free_index) & 0xFFu;
    self->unused = split->after;
    const u32 previous = entry->next;
    const u32 value = entry->place;
    split->previous = index;
    split->next = previous;
    const u32 link = entry->next;
    split->place = value;
    split->blocks = wanted;
    if (link != 0u) self->pieces[link].previous = split_byte;
    const u32 rest = u32(entry->blocks) - wanted;
    const u32 moved = entry->place + (wanted << 13);
    entry->place = moved;
    entry->next = split_byte;
    entry->blocks = rest;
    return static_cast<u32>(free_index);
}

} // namespace gt::game
