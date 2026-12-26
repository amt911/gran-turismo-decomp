// Functions that share the helpers of this file.
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 swap_half_bytes(u32 value) {
    return ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu);
}

} // namespace

// 0x088D5AC8 (a0 = holder, a1-a3 = three 16-bit values): each value is byte-swapped into the word the holder points at, at
// +0x30, +0x32 and +0x34 (the word is reloaded before each store, so a store that changes it is seen); v0 = the last word.
GT_FUNCTION(0x088D5AC8u, RaceParameter_set_packet_timeouts, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    const u32 first = swap_half_bytes(a1 & 0xFFFFu);
    const u32 second = swap_half_bytes(a2 & 0xFFFFu);
    const u32 third = swap_half_bytes(a3 & 0xFFFFu);
    put16(game, word(game, self) + 0x30u, first);
    put16(game, word(game, self) + 0x32u, second);
    const u32 holder = word(game, self);
    put16(game, holder + 0x34u, third);
    return holder;
}

// 0x088D5D54 (a0 = holder, a1-a3 = three outputs): the halfwords at +0x30, +0x32 and +0x34 of the word the holder points at
// are byte-swapped out to a1, a2 and a3; v0 = the last one.
GT_FUNCTION(0x088D5D54u, RaceParameter_packet_timeouts, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    u32 answer = 0u;
    put16(game, a1, swap_half_bytes(u16_at(game, word(game, self) + 0x30u)));
    put16(game, a2, swap_half_bytes(u16_at(game, word(game, self) + 0x32u)));
    answer = swap_half_bytes(u16_at(game, word(game, self) + 0x34u));
    put16(game, a3, answer);
}

} // namespace gt::game
